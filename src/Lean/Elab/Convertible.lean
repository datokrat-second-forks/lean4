/-
Copyright (c) 2026 Lean FRO, LLC. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
Authors: Paul Reichert
-/
module

prelude
public import Init.Convertible
public import Lean.Elab.Command
public import Lean.Meta.VirtualStructure
import Lean.Elab.SyntheticMVars
import Lean.Elab.Tactic.UnsealingStructure
import Lean.Compiler.ExternAttr

public section

/-!
# The `Convertible` solver

This file implements the solver for `Convertible` (see `Init.Convertible`) and the elaborators for
`convert% e`, `via_inst (C T)`, `newtype_inst`, `deriving_newtype instance C for N` and
`deriving_via T instance C for N`.

The fixed rules of the solver for data are: definitional equality, the constructor and the
projection of a one-field structure, function types, and structures field by field. All other type
constructors are covered by instances of `Convertible`.

The solver proves a proof obligation only when the two propositions are definitionally equal at
default transparency with every `structure +defeq` unsealed. Only the kernel reads a proof, and the
kernel unfolds these structures. The user gives the other proof fields.

In `via_inst (C T) { f := v }` the user gives the field `f`. The solver elaborates `v` against the
field type of the target and transports the other fields.
-/

namespace Lean.Elab.Convertible
open Meta Term Command


register_builtin_option convertible.reuseInstances : Bool := {
  defValue := true
  descr := "when the `Convertible` solver builds a class instance, use an existing instance for a \
    parent or a field of class type if that instance agrees with the converted value"
}

register_builtin_option convertible.check : Bool := {
  defValue := true
  descr := "check that the data that the `Convertible` solver produces is type-correct at \
    instances transparency"
}

builtin_initialize registerTraceClass `Convertible

/-- A field that the user gives in `via_inst (C T) { f := v }`. -/
structure UserField where
  name : Name
  /-- The whole field, for error messages. -/
  ref : Syntax
  val : Syntax

structure Context where
  /-- The fields that the solver entered, innermost first. Used in error messages. -/
  path : List Name := []
  depth : Nat := 0
  /-- The solver builds the value only to compare it with an existing instance. Proofs are not
  needed for this, so the solver puts `sorry` in their place. -/
  skipProofs : Bool := false
  /-- The solver converts the argument of a function backward. A value in this position does not
  come from the source instance, so the solver does not put an existing instance in its place. -/
  contra : Bool := false
  /-- The value at this position is part of the instance that the user declares: the whole
  value, or a field of an opted-in structure. Only here does the solver build an instance that
  instance synthesis does not find. -/
  optIn : Bool := false
  /-- The type, constructor and projection of every `structure +defeq` in the environment. The
  solver unseals all of them when it compares two propositions. -/
  unsealNames : Array Name := #[]
  /-- The fields that the user gives. -/
  userFields : Array UserField := #[]
  /-- The value is the declared instance or one of its parents, where the user can give a field. -/
  atUserLevel : Bool := false
  /-- The field that contains the current position and that the user can give. -/
  userField? : Option Name := none
  /-- `userField?` is a data field, and a later field of the same structure is a proof. -/
  userFieldIsData : Bool := false
  /-- The entry point as the user can write it with fields, for example `via_inst (C T)`. -/
  entry? : Option MessageData := none

structure State where
  /-- Number of proof obligations closed by unsealing. -/
  unsealUses : Nat := 0
  /-- The fields of `Context.userFields` that the solver used. -/
  usedFields : Array Name := #[]
  /-- The hint of the last error, shown after the other parts of the message. -/
  hint : MessageData := m!""

abbrev ConvertM := ReaderT Context <| StateRefT State TermElabM

def whnfI (e : Expr) : MetaM Expr := withTransparency .instances <| whnf e

/-- Decides whether two instances are the same: at implicit transparency, as unification does for
instance arguments. -/
def isDefEqInst (a b : Expr) : ConvertM Bool :=
  withTransparency .implicit (isDefEq a b)

/-- Information about a type `S ps` where `S` is a one-field structure. -/
structure OneField where
  structName : Name
  /-- `S.mk ps` -/
  ctor : Expr
  /-- `S.proj ps` -/
  proj : Expr
  fieldType : Expr

/--
`@[convertible_nominal]` on a structure: the solver does not convert the structure field by field
and does not use its constructor or projection. The author of an abstract type uses this
attribute when the type has an invariant that its fields do not state. A `Convertible` instance
can then say which conversions are correct. This is the analog of `type role T nominal` in Haskell.
-/
builtin_initialize nominalAttr : TagAttribute ←
  registerTagAttribute `convertible_nominal "the `Convertible` solver does not open this structure"

/--
Structures that the solver does not open. The solver treats them like inductive types that are
not structures: they need a `Convertible` instance. This is the analog of a nominal role in Haskell.

* Structures with a special run-time representation, for example `Task`, `Thunk`, `Array` and
  `ST.Ref`. A field-by-field copy of such a structure is wrong or expensive.
* Structures whose constructor is private and belongs to a different module. This is the analog
  of "the constructor must be in scope" in Haskell.
* Structures with the attribute `@[convertible_nominal]`.
-/
def isOpaqueStructure (env : Environment) (n : Name) : Bool :=
  [``ST.Ref, ``Task, ``Thunk, ``IO.Promise].contains n || nominalAttr.hasTag env n ||
    (match env.getVirtualStructureInfo? n with
     | some _ => false
     | none =>
      (match env.find? n with
       | some (.inductInfo iv) => iv.ctors.any fun c => isPrivateName c && (env.getModuleIdxFor? c).isSome
       | _ => false) ||
      match getStructureInfo? env n with
      | some info => info.fieldInfo.any fun f => isExtern env f.projFn
      | none => false)

/--
Recognizes `S ps` where `S` is a one-field structure that is not a class, or a
`structure +defeq`.
-/
def oneField? (ty : Expr) : MetaM (Option OneField) := do
  let .const n us := ty.getAppFn | return none
  let env ← getEnv
  let ps := ty.getAppArgs
  if let some info := env.getVirtualStructureInfo? n then
    if nominalAttr.hasTag env n then return none
    unless ps.size == info.numParams do return none
    let mk := mkAppN (.const info.ctorName us) ps
    let .forallE _ fieldTy _ _ ← whnf (← inferType mk) | return none
    return some { structName := n, ctor := mk, proj := mkAppN (.const info.projName us) ps, fieldType := fieldTy }
  unless isStructure env n do return none
  if isClass env n then return none
  if isOpaqueStructure env n then return none
  let some info := getStructureInfo? env n | return none
  let iv ← getConstInfoInduct n
  let [ctor] := iv.ctors | return none
  let cv ← getConstInfoCtor ctor
  unless cv.numFields == 1 do return none
  unless ps.size == iv.numParams do return none
  -- The analog of "the constructor must be in scope" in Haskell.
  if isPrivateName ctor && (env.getModuleIdxFor? ctor).isSome then
    return none
  let mk := mkAppN (.const ctor us) ps
  let .forallE _ fieldTy _ _ ← whnf (← inferType mk) | return none
  let some projFn := info.getProjFn? 0 | return none
  return some { structName := n, ctor := mk, proj := mkAppN (.const projFn us) ps, fieldType := fieldTy }

/-- Class operations that have a heterogeneous notation class: `Add.add ↦ (HAdd.hAdd, instHAdd)`. -/
def binopTable : List (Name × Name × Name) := [
  (``Add.add, ``HAdd.hAdd, ``instHAdd), (``Sub.sub, ``HSub.hSub, ``instHSub),
  (``Mul.mul, ``HMul.hMul, ``instHMul), (``Div.div, ``HDiv.hDiv, ``instHDiv),
  (``Mod.mod, ``HMod.hMod, ``instHMod), (``Append.append, ``HAppend.hAppend, ``instHAppendOfAppend)]

/--
The `i`-th field of the structure value `v : S ps`, as a projection.
For `Add.add` and similar operations, the result is written with the notation class, so that
the converted instance contains `a.val + b.val` and not `Add.add a.val b.val`.
-/
def fieldOf (structName : Name) (us : List Level) (ps : Array Expr) (v : Expr) (i : Nat) : MetaM Expr := do
  match (getStructureInfo? (← getEnv) structName).bind (·.getProjFn? i) with
  | some projFn =>
    if let some (_, hop, hinst) := binopTable.find? (·.1 == projFn) then
      if let [u] := us then
        if h : ps.size = 1 then
          let α := ps[0]
          let e := mkApp4 (.const hop [u, u, u]) α α α (mkApp2 (.const hinst [u]) α v)
          return e
    return mkApp (mkAppN (.const projFn us) ps) v
  | none => return .proj structName i v

/-- `S.proj ps (S.mk ps x)` for a structure or a `structure +defeq`: returns `x`. -/
def projOfCtor? (e : Expr) : MetaM (Option Expr) := do
  let .const f _ := e.getAppFn | return none
  let env ← getEnv
  if let some info := env.getVirtualProjInfo? f then
    let args := e.getAppArgs
    if h : info.numParams < args.size then
      let s := args[info.numParams]
      if s.isAppOfArity info.ctorName (info.numParams + 1) then
        return some (mkAppN s.appArg! (args.extract (info.numParams + 1) args.size))
    return none
  let some info := env.getProjectionFnInfo? f | return none
  let args := e.getAppArgs
  if h : info.numParams < args.size then
    let s := args[info.numParams]
    let .const c _ := s.getAppFn | return none
    unless c == info.ctorName do return none
    let cargs := s.getAppArgs
    if h' : info.numParams + info.i < cargs.size then
      return some (mkAppN cargs[info.numParams + info.i] (args.extract (info.numParams + 1) args.size))
  return none

/--
Removes the administrative redexes that the solver leaves behind: beta redexes,
`convert (Convertible.mk f) x`, a projection applied to a constructor, and `fun x => f x`.
-/
def cleanup (e : Expr) : MetaM Expr := do
  let e ← instantiateMVars e
  Meta.transform e
    (pre := fun e => do
      let e := e.headBeta
      if e.isAppOf ``Convertible.convert && e.getAppNumArgs ≥ 3 then
        let inst := e.getArg! 2
        if inst.isAppOfArity ``Convertible.mk 3 then
          return .visit (mkAppN inst.appArg! (e.getAppArgs.extract 3 e.getAppNumArgs)).headBeta
      if let some e' ← projOfCtor? e then
        return .visit e'
      return .continue e)
    (post := fun e => do
      let e := e.headBeta
      if e.isAppOf ``Convertible.convert && e.getAppNumArgs ≥ 3 then
        let inst := e.getArg! 2
        if inst.isAppOfArity ``Convertible.mk 3 then
          return .visit (mkAppN inst.appArg! (e.getAppArgs.extract 3 e.getAppNumArgs)).headBeta
      if let some e' ← projOfCtor? e then
        return .visit e'
      if e.isLambda then
        return .done e.eta
      return .done e)

/--
Reports a failure at the current position. If the user can give the field that contains the
position, the hint shows how.
-/
def throwAt {α} (msg : MessageData) : ConvertM α := do
  let ctx ← read
  let path := ctx.path
  let loc := if path.isEmpty then m!""
    else m!" in field `{".".intercalate (path.reverse.map toString)}`"
  let hint := match ctx.entry?, ctx.userField? with
    | some entry, some f =>
      let data := if ctx.userFieldIsData then
          m!"\nThen the solver converts the later proof fields against your value. Give them too \
            if the solver cannot prove them."
        else m!""
      m!"\n\nHint: Give the field `{f}` yourself:\n  {entry} \{ {f} := _ }{data}"
    | _, _ => m!""
  modify fun st => { st with hint }
  throwError "Convertible: cannot convert{loc}: {msg}"

/-- Applies the constructor of a one-field structure. -/
def OneField.wrap (o : OneField) (v : Expr) : Expr :=
  mkApp o.ctor v

/-- Applies the projection of a one-field structure. -/
def OneField.unwrap (o : OneField) (v : Expr) : Expr :=
  mkApp o.proj v

/-- Does `ty` occur in the chain of field types below the one-field structure type `start`? -/
partial def inUnwrapChain (start ty : Expr) (isDefEqI : Expr → Expr → MetaM Bool) (fuel : Nat := 16) : MetaM Bool := do
  if fuel == 0 then return false
  let some o ← oneField? (← whnfI start) | return false
  if ← isDefEqI o.fieldType ty then return true
  inUnwrapChain o.fieldType ty isDefEqI (fuel - 1)

/-- `S us' ps'` and `S us ps` for the same structure `S` that the solver opens field by field. -/
def sameStructure? (src tgt : Expr) : MetaM (Option (Name × List Level × List Level)) := do
  let (.const n us, .const n' us') := (tgt.getAppFn, src.getAppFn) | return none
  let env ← getEnv
  unless n == n' && isStructure env n && (env.getVirtualStructureInfo? n).isNone
      && !isOpaqueStructure env n do return none
  return some (n, us, us')

mutual

/--
`solve v src tgt` takes `v : src` and returns a term of type `tgt`.

Data must be type-correct at instances transparency, so the solver compares types of data at
that transparency. The solver never unfolds `v`.
-/
partial def solve (v src tgt : Expr) : ConvertM Expr := do
  let tgt₀ ← instantiateMVars tgt
  let src₀ ← instantiateMVars src
  let tgt ← whnfI tgt₀
  let src ← whnfI src₀
  if (← read).depth > 128 then throwAt m!"maximum depth reached at{indentExpr src}\n⟹{indentExpr tgt}"
  withReader (fun c => { c with depth := c.depth + 1 }) do
  withTraceNode `Convertible (fun _ => return m!"{src} ⟹ {tgt}") do
  if ← isProp tgt then
    if (← read).skipProofs then return ← mkSorry tgt₀ false
    let userLevel := (← read).atUserLevel
    unless userLevel && !(← read).userFields.isEmpty do
      if let some r ← solveByUnsealing v src₀ tgt₀ then return r
    -- A class in `Prop` that the user declares: field by field, so that the user can give fields.
    if userLevel then
      if let some (n, us, us') ← sameStructure? src tgt then
        return ← withReader (fun c => { c with atUserLevel := false }) do
          solveStructure n us us' v src tgt (userLevel := true)
    let (src₀, tgt₀) ← addPPExplicitToExposeDiff (← Core.betaReduce src₀) (← Core.betaReduce tgt₀)
    throwAt m!"the proof of{indentExpr src₀}\nis not a proof of{indentExpr tgt₀}\n\
      The two propositions are not definitionally equal, also with every `structure +defeq` unsealed."
  else
    let userLevel := (← read).atUserLevel
    withReader (fun c => { c with atUserLevel := false }) do
    if !(← read).optIn then
      if let some r ← solveInstanceInContext? v src tgt₀ tgt then return r
    solveCore v src tgt userLevel

/--
An instance at a position that the user did not opt into, for example the argument of a function.
The solver does not build a new instance there. The converted value must be definitionally equal at
implicit transparency to the instance that instance synthesis finds in the local context, and the
solver puts the synthesized instance in its place.
-/
partial def solveInstanceInContext? (v src tgt₀ tgt : Expr) : ConvertM (Option Expr) := do
  let some cls ← isClass? tgt | return none
  if ← withTransparency .instances (isDefEq src tgt) then return none
  let inst? ← (try synthInstance? tgt₀ catch _ => pure none)
  -- All instances of `Decidable p` are equal.
  if cls == ``Decidable then return inst?
  let some inst := inst?
    | throwAt m!"the solver would build an instance of{indentExpr tgt₀}\nfrom{indentExpr v}\nbut \
        instance synthesis finds no instance of this class in this context. The solver builds a \
        new instance only for the instance that is declared and for its fields."
  let built ← withReader (fun c => { c with skipProofs := true, optIn := true }) do
    cleanup (← solve v src tgt₀)
  unless ← isDefEqInst inst built do
    throwAt m!"the solver would build the instance{indentExpr built}\nof{indentExpr tgt₀}\nbut \
      instance synthesis in this context gives the instance{indentExpr inst}\nand the two are not \
      definitionally equal at implicit transparency."
  return inst

/--
The rule for proofs. Unseals every `structure +defeq` and compares `src` and `tgt` at default
transparency. Only the kernel reads a proof, and the kernel unfolds the definitions of the
structure, its constructor and its projection.
-/
partial def solveByUnsealing (v src tgt : Expr) : ConvertM (Option Expr) := do
  let names := (← read).unsealNames
  let s ← (saveState : TermElabM _)
  let ok ← try
      Lean.Elab.Tactic.unsealingStructure names .semireducible (withDefault (isDefEq src tgt))
    catch ex =>
      if ex.isRuntime then throw ex
      pure false
  unless ok do
    s.restore
    return none
  modify fun st => { st with unsealUses := st.unsealUses + 1 }
  mkExpectedTypeHint v tgt

/--
The structural rules. `src` and `tgt` are in weak head normal form at instances transparency.
With `userLevel`, the user can give fields of the value.
-/
partial def solveCore (v src tgt : Expr) (userLevel := false) : ConvertM Expr := do
  let isDefEqI (a b : Expr) : MetaM Bool := withTransparency .instances (isDefEq a b)
  -- Rule 1: reflexivity.
  if ← isDefEqI src tgt then return v
  -- Rule 2: functions. The argument is converted backward and the result forward.
  if tgt.isForall && src.isForall then
    -- A function type that is a class, such as `DecidableEq α`, is the type of an instance with
    -- parameters. Its body keeps the position of the whole value.
    let bodyOptIn := (← read).optIn && (← isClass? tgt).isSome
    return ← withLocalDecl tgt.bindingName! tgt.bindingInfo! tgt.bindingDomain! fun x => do
      let x' ← withReader (fun c => { c with contra := true, optIn := false }) do
        solve x tgt.bindingDomain! src.bindingDomain!
      let body ← withReader (fun c => { c with optIn := bodyOptIn }) do
        solve (mkApp v x').headBeta (src.bindingBody!.instantiate1 x') (tgt.bindingBody!.instantiate1 x)
      mkLambdaFVars #[x] body
  -- Rule 4: an instance of `Convertible` for the type constructor.
  if let some r ← solveByInstance v src tgt (generic := false) then return r
  -- Rule 5: the same structure on both sides. Field by field.
  if let some (n, us, us') ← sameStructure? src tgt then
    return ← solveStructure n us us' v src tgt userLevel
  -- Rule 6: a one-field structure. Constructor or projection.
  let tgtOF ← oneField? tgt
  let srcOF ← oneField? src
  if let some o := tgtOF then
    if ← isDefEqI o.fieldType src then return o.wrap v
  if let some o := srcOF then
    if ← isDefEqI o.fieldType tgt then return o.unwrap v
  match srcOF, tgtOF with
  | some so, some to =>
    if ← inUnwrapChain tgt src isDefEqI then
      return to.wrap (← solve v src to.fieldType)
    else
      return ← solve (so.unwrap v) so.fieldType tgt
  | some so, none => return ← solve (so.unwrap v) so.fieldType tgt
  | none, some to => return to.wrap (← solve v src to.fieldType)
  | none, none => pure ()
  -- Rule 7: an instance of `Convertible` with a variable head, or a local instance.
  if let some r ← solveByInstance v src tgt (generic := true) then return r
  let mut hint := m!""
  if ← withDefault (isDefEq src tgt) then
    hint := m!"\n\nHint: The two types are definitionally equal at default transparency, but not at \
      instances transparency. The solver does not unfold such a type synonym for data."
  else if let (.const n _, .const n' _) := (tgt.getAppFn, src.getAppFn) then
    if n == n' then
      hint := m!"\n\nHint: The solver does not convert `{.ofConstName n}` field by field. The \
        possible causes: it is not a structure, it has a special run-time representation, its \
        constructor is private, or it has the attribute `@[convertible_nominal]`. An instance of \
        `Convertible` can say how a conversion of the arguments lifts to `{.ofConstName n}`."
  let (src, tgt) ← addPPExplicitToExposeDiff src tgt
  throwAt m!"no rule converts a value of type{indentExpr src}\nto type{indentExpr tgt}{hint}"

/--
Rule 5. Both `src` and `tgt` are applications of the structure `n`. With `userLevel`, the solver
takes the fields that the user gives, and the user can also give fields of a parent.
-/
partial def solveStructure (n : Name) (us us' : List Level) (v src tgt : Expr)
    (userLevel := false) : ConvertM Expr := do
  let env ← getEnv
  let iv ← getConstInfoInduct n
  let cv ← getConstInfoCtor iv.ctors.head!
  let ps := tgt.getAppArgs
  let ps' := src.getAppArgs
  unless ps.size == iv.numParams && ps'.size == iv.numParams do
    throwAt m!"unexpected number of arguments in{indentExpr tgt}"
  -- An instance argument of the structure can carry an invariant that no field states, for
  -- example the order of a sorted container. The instance argument of the target must be the
  -- converted instance argument of the source. The fields of a proposition state everything.
  unless ← isProp tgt do
    let mut t := iv.type
    for i in [0:iv.numParams] do
      let .forallE _ _ b bi := t | break
      t := b
      unless bi.isInstImplicit do continue
      if ← withTransparency .instances (isDefEq ps[i]! ps'[i]!) then continue
      let tyT ← inferType ps[i]!
      let tyS ← inferType ps'[i]!
      let ok ← try
          let c ← withReader (fun c => { c with skipProofs := true, contra := true, optIn := true }) do
            cleanup (← solve ps'[i]! tyS tyT)
          isDefEqInst ps[i]! c
        catch ex =>
          if ex.isRuntime then throw ex
          pure false
      unless ok do
        throwAt m!"the instance argument{indentExpr ps[i]!}\nof the target type{indentExpr tgt}\nis \
          not the converted instance argument{indentExpr ps'[i]!}\nof the source type. \
          `{.ofConstName n}` can depend on this instance in a way that its fields do not state."
  let fieldNames := getStructureFields env n
  let mut e := mkAppN (.const cv.name us) ps
  let mut ty ← inferType e
  let mut ty' ← inferType (mkAppN (.const cv.name us') ps')
  let userFields := (← read).userFields
  for i in [0:cv.numFields] do
    let .forallE _ d b _ ← whnf ty | throwAt "unexpected constructor type"
    let .forallE _ d' b' _ ← whnf ty' | throwAt "unexpected constructor type"
    let f' ← fieldOf n us' ps' v i
    let fieldName := fieldNames[i]?.getD (Name.mkSimple s!"field{i}")
    let user? := if userLevel then userFields.find? (·.name == fieldName) else none
    let f ← if let some uf := user? then
        elabUserField uf d
      else
        let isParent := userLevel && (isSubobjectField? env n fieldName).isSome
        let isUserField := userLevel && !isParent
        let isData ← if isUserField && !(← isProp d) then
            withLocalDeclD fieldName d fun x => forallTelescopeReducing (b.instantiate1 x) fun xs _ =>
              xs.anyM fun x => do isProp (← inferType x)
          else pure false
        withReader (fun c => { c with
            path := fieldName :: c.path
            atUserLevel := isParent
            userField? := if isUserField then some fieldName else c.userField?
            userFieldIsData := if isUserField then isData else c.userFieldIsData }) do
          solveField f' d' d
    e := mkApp e f
    ty := b.instantiate1 f
    ty' := b'.instantiate1 f'
  if isClass env n && convertible.reuseInstances.get (← getOptions) && !(← read).skipProofs && !(← read).contra then
    checkFlattenedParents n us ps e (all := false) (← IO.mkRef {})
  return e

/-- Elaborates the value that the user gives for a field, against the field type `d` of the target. -/
partial def elabUserField (uf : UserField) (d : Expr) : ConvertM Expr := do
  modify fun st => { st with usedFields := st.usedFields.push uf.name }
  withRef uf.val do
    let e ← elabTermEnsuringType uf.val d
    synthesizeSyntheticMVarsNoPostponing
    instantiateMVars e

/--
Converts one field of a structure. If the field has class type and an instance for the target
type exists, the solver uses that instance, so that no second instance arises. For data, the
existing instance must be definitionally equal to the converted value. The exception is a
`Decidable` instance: all such instances are equal, and the laws are then proved for the
existing one.
-/
partial def solveField (f' d' d : Expr) : ConvertM Expr := do
  let reuse := convertible.reuseInstances.get (← getOptions) && (← read).optIn && !(← read).contra
  let dW ← whnfI d
  if reuse && (← isClass? dW).isSome then
    if let some inst ← (try synthInstance? d catch _ => pure none) then
      if ← isProp d then return inst
      let f ← withReader (fun c => { c with skipProofs := true, atUserLevel := false }) do
        cleanup (← solve f' d' d)
      if ← isDefEqInst inst f then
        return inst
      if ← forallTelescopeReducing dW fun _ b => pure (b.isAppOf ``Decidable) then
        return inst
      throwAt m!"the existing instance{indentExpr inst}\nof{indentExpr d}\nis not definitionally \
        equal to the converted instance{indentExpr f}"
  solve f' d' d

/--
A parent that is not a field of the constructor cannot be replaced by an existing instance,
because its fields are part of `e` itself. If an instance for such a parent exists, it must be
definitionally equal to the projection of `e` at instances transparency. If it is not, the
result is a second, different instance of the parent class, and the solver reports an error.
-/
partial def checkFlattenedParents (n : Name) (us : List Level) (ps : Array Expr) (e : Expr)
    (all : Bool) (visited : IO.Ref NameSet) : ConvertM Unit := do
  let env ← getEnv
  for p in getStructureParentInfo env n do
    if p.subobject && !all then continue
    if (← visited.get).contains p.structName then continue
    visited.modify (·.insert p.structName)
    let proj := mkApp (mkAppN (.const p.projFn us) ps) e
    let ty ← whnfI (← inferType proj)
    if ← isProp ty then continue
    let .const pn pus := ty.getAppFn | continue
    if isClass env pn then
      if let some inst ← (try synthInstance? ty catch _ => pure none) then
        unless ← isDefEqInst inst proj do
          throwAt m!"the existing instance{indentExpr inst}\nof the parent class{indentExpr ty}\nis \
            not definitionally equal at implicit transparency to the parent of the converted \
            instance. This parent is not a field of the constructor of `{.ofConstName n}`, so the \
            solver cannot use the existing instance in its place."
        continue
    checkFlattenedParents pn pus ty.getAppArgs proj (all := true) visited

/--
Rules 4 and 7. Looks for an instance of `Convertible src tgt`. The solver itself solves each
premise of the form `Convertible a b`, and instance synthesis solves the other premises.

With `generic := false` only global instances whose source type has a constant head are tried.
With `generic := true` the other instances are tried, which includes local instances.
-/
partial def solveByInstance (v src tgt : Expr) (generic : Bool) : ConvertM (Option Expr) := do
  let goal ← mkAppM ``Convertible #[src, tgt]
  let insts ← try SynthInstance.getInstances goal catch _ => pure #[]
  for inst in insts.reverse do
    let instTy ← inferType inst.val
    let isSpecific ← do
      if !inst.val.getAppFn.isConst then pure false
      else forallTelescopeReducing instTy fun _ concl => do
        match concl.getAppFnArgs with
        | (``Convertible, #[a, _]) => pure a.getAppFn.isConst
        | _ => pure false
    if isSpecific == generic then continue
    let s ← (saveState : TermElabM _)
    let (xs, bis, concl) ← forallMetaTelescopeReducing instTy
    let unifies ← withTransparency .instances (isDefEq concl goal)
    unless unifies do
      s.restore
      continue
    let mut applicable := true
    for x in xs, bi in bis do
      if (← instantiateMVars x).isMVar |> not then continue
      let xTy ← instantiateMVars (← inferType x)
      if !bi.isInstImplicit then
        applicable := false
        break
      let isConvertible ← forallTelescopeReducing xTy fun _ body => pure (body.isAppOfArity ``Convertible 2)
      if isConvertible then
        let r ← forallTelescopeReducing xTy fun ys body => do
          let a := body.appFn!.appArg!.headBeta
          let b := body.appArg!.headBeta
          let f ← withLocalDeclD `y a fun y => withReader (fun c => { c with optIn := false }) do
            mkLambdaFVars #[y] (← solve y (← cleanup a) (← cleanup b))
          let c ← mkAppOptM ``Convertible.mk #[a, b, f]
          mkLambdaFVars ys c
        unless ← isDefEq x r do
          throwAt m!"internal error: cannot assign premise{indentExpr xTy}"
      else
        match ← (try synthInstance? xTy catch _ => pure none) with
        | some r =>
          unless ← isDefEq x r do
            applicable := false
            break
        | none =>
          applicable := false
          break
    unless applicable do
      s.restore
      continue
    let instE ← instantiateMVars (mkAppN inst.val xs)
    let instW ← whnfI instE
    if instW.isAppOfArity ``Convertible.mk 3 then
      return some (← cleanup (instW.appArg!.beta #[v]))
    return some (← mkAppOptM ``Convertible.convert #[src, tgt, instE, v])
  return none

end

/--
Checks that `e` is type-correct at the ambient transparency, except for proofs. A proof that is
an argument is not checked, and its type is not compared with the expected type, because only
the kernel reads a proof.

The check concerns the part that the solver built. It does not look into the source value
`atom`, and it takes `atomType` as the type of `atom`.
-/
partial def checkData (atom atomType : Expr) (e : Expr) : MetaM Unit := do
  if e == atom then return
  let checkData := checkData atom atomType
  match e with
  | .app .. =>
    let f := e.getAppFn
    let args := e.getAppArgs
    checkData f
    let mut fType ← inferType f
    let mut j := 0
    for i in [0:args.size] do
      let a := args[i]!
      unless fType.isForall do
        fType ← whnf (fType.instantiateRevRange j i args)
        j := i
      let .forallE _ d b _ := fType
        | throwError "function expected at{indentExpr (mkAppN f (args.extract 0 (i + 1)))}"
      let d := d.instantiateRevRange j i args
      unless ← isProp d do
        checkData a
        let aType ← if a == atom then pure atomType else inferType a
        unless ← isDefEq d aType do
          throwError "the argument{indentExpr a}\nhas type{indentExpr aType}\nbut the type\
            {indentExpr d}\nis necessary, in the application{indentExpr (mkAppN f (args.extract 0 (i + 1)))}"
      fType := b
  | .lam .. => lambdaTelescope e fun xs b => do
    for x in xs do checkData (← inferType x)
    checkData b
  | .forallE .. => forallTelescope e fun xs b => do
    for x in xs do checkData (← inferType x)
    checkData b
  | .letE .. => lambdaLetTelescope e fun xs b => do
    for x in xs do
      checkData (← inferType x)
      if let some v ← x.fvarId!.getValue? then checkData v
    checkData b
  | .mdata _ e => checkData e
  | .proj _ _ s => checkData s
  | _ => pure ()

/-- Every `structure +defeq` in the environment. -/
def allVirtualStructures (env : Environment) : Array VirtualStructureInfo := Id.run do
  let mut r := #[]
  for i in [0:env.header.moduleNames.size] do
    for (_, info) in virtualStructureTypeExt.getModuleEntries env i do
      r := r.push info
  for (_, info) in virtualStructureTypeExt.getState env |>.toList do
    r := r.push info
  return r

/--
Runs the solver and returns the cleaned term and the final solver state. `entry?` is the entry
point as the user can write it with fields, and `userFields` are the fields that the user gives.
-/
def run (v src tgt : Expr) (entry? : Option MessageData := none)
    (userFields : Array UserField := #[]) : TermElabM (Expr × State) := do
  let src ← instantiateMVars src
  let tgt ← instantiateMVars tgt
  let env ← getEnv
  let mut unsealNames := #[]
  for info in allVirtualStructures env do
    unsealNames := unsealNames ++ #[info.typeName, info.ctorName, info.projName]
  let v ← instantiateMVars v
  let go : ConvertM (Expr × State) := do
    try
      let r ← solve v src tgt
      return (r, ← get)
    catch ex =>
      if ex.isRuntime then throw ex
      throwError "{ex.toMessageData}\n\nThe failure occurred while the solver converted a value of \
        type{indentExpr src}\nto type{indentExpr tgt}{(← get).hint}"
  if !userFields.isEmpty then
    let .const n _ := (← whnfI tgt).getAppFn
      | throwError "the solver cannot take fields for the type{indentExpr tgt}"
    for uf in userFields do
      if (findField? env n uf.name).isNone then
        throwErrorAt uf.ref "`{uf.name}` is not a field of the structure `{.ofConstName n}`"
  let ctx : Context := { optIn := true, unsealNames, userFields, entry?
                         atUserLevel := entry?.isSome }
  let (r, s) ← go.run ctx |>.run' {}
  for uf in userFields do
    unless s.usedFields.contains uf.name do
      throwErrorAt uf.ref "the solver did not use the field `{uf.name}`, because instance \
        synthesis finds an existing instance for the parent class that contains it, and the solver \
        uses that instance. Remove the field."
  let r ← cleanup r
  if convertible.check.get (← getOptions) then
    unless ← isProp tgt do
      try
        withTransparency .instances <| checkData v src r
      catch ex =>
        throwError "Convertible: the result is not type-correct at instances transparency{indentExpr r}\n{ex.toMessageData}"
  return (r, s)

@[builtin_term_elab Lean.Parser.Term.convertCore] def elabConvertCore : TermElab := fun stx expectedType? => do
  match stx with
  | `(convert_core% $e) =>
    let some expectedType := expectedType? | throwError "convert%: the expected type is not known"
    let e ← elabTerm e none
    synthesizeSyntheticMVarsNoPostponing
    let src ← instantiateMVars (← inferType e)
    let tgt ← instantiateMVars expectedType
    if tgt.hasExprMVar then throwError "convert%: the expected type{indentExpr tgt}\ncontains metavariables"
    let (r, _) ← run (← instantiateMVars e) src tgt
    return r
  | _ => throwUnsupportedSyntax

/--
If `a` is a type function `fun xs => S ps` for a one-field structure `S`, returns the
corresponding function to the field type, eta-reduced. Example: `MyState σ ↦ StateM σ`.
-/
def unwrapTypeFn? (a : Expr) : MetaM (Option Expr) := do
  let ty ← whnf (← inferType a)
  forallTelescopeReducing ty fun xs s => do
    unless s.isSort do return none
    let app ← whnfI (mkAppN a xs).headBeta
    let some o ← oneField? app | return none
    return some (← mkLambdaFVars xs o.fieldType).eta

/--
Computes the source class application for `newtype_inst`, for the one-field structure `newtype`.

The solver replaces each class argument that is an application of `newtype` by the field type.
An argument whose type changes because of this is synthesized if it is an instance, and converted
backward otherwise.
-/
def newtypeSourceFor (tgt : Expr) (newtype : Name) : TermElabM Expr := do
  let tgt := (← instantiateMVars tgt).cleanupAnnotations.headBeta
  tgt.withApp fun c args => do
    let .const cName _ := c
      | throwError "newtype_inst: the expected type{indentExpr tgt}\nis not an application of a constant"
    let (_, bis, _) ← forallMetaTelescopeReducing (← inferType c) (some args.size)
    -- The field type can be in a different universe, so the universe levels are solved again.
    let cinfo ← getConstInfo cName
    let mut src : Expr := .const cName (← cinfo.levelParams.mapM fun _ => mkFreshLevelMVar)
    let mut srcTy ← inferType src
    for a in args, bi in bis do
      let .forallE _ d' b' _ ← whnf srcTy | throwError "newtype_inst: unexpected type of{indentExpr c}"
      let d ← inferType a
      let a' ← do
        if (← whnfI a).getAppFn.constName? == some newtype then
          let some a' ← unwrapTypeFn? a
            | throwError "newtype_inst: cannot replace{indentExpr a}\nby the field type"
          unless ← isDefEq (← inferType a') d' do
            throwError "newtype_inst: the field type{indentExpr a'}\nof{indentExpr a}\nhas type\
              {indentExpr (← inferType a')}\nbut{indentExpr d'}\nis necessary"
          pure a'
        else if ← withTransparency .instances (isDefEq d d') then pure a
        else if bi.isInstImplicit then
          synthInstance d'
        else
          let (r, _) ← run a d d'
          pure r
      src := mkApp src a'
      srcTy := b'.instantiate1 a'
    instantiateMVars src

/-- The one-field structures among the arguments of `tgt`, from the last argument to the first. -/
def newtypeCandidates (tgt : Expr) : MetaM (List Name) := do
  let tgt := (← instantiateMVars tgt).cleanupAnnotations.headBeta
  let mut r : List Name := []
  for a in tgt.getAppArgs.reverse do
    if (← unwrapTypeFn? a).isSome then
      if let some n := (← whnfI a).getAppFn.constName? then
        unless r.contains n do r := r ++ [n]
  return r

/--
Computes the source class application for `newtype_inst`.

Several class arguments can be one-field structures, for example `ForIn m MyFVarIdSet FVarId`.
The solver tries each of them, from the last argument to the first, and takes the first one for
which the source instance exists. With `newtype?` the caller names the structure.
-/
def newtypeSource (tgt : Expr) (newtype? : Option Name := none) : TermElabM Expr := do
  let cands ← match newtype? with
    | some n => pure [n]
    | none => newtypeCandidates tgt
  match cands with
  | [] => throwError "newtype_inst: no argument of{indentExpr tgt}\nis a one-field structure"
  | [n] => newtypeSourceFor tgt n
  | first :: _ =>
    for n in cands do
      let s ← (saveState : TermElabM _)
      try
        let src ← newtypeSourceFor tgt n
        if (← synthInstance? src).isSome then return src
      catch _ => pure ()
      s.restore
    newtypeSourceFor tgt first

/--
Reads the field block `{ f := v, … }` of `via_inst` and `newtype_inst`. The structure instance
notation expands abbreviations, binders and equations.
-/
def getUserFields (block? : Syntax) : TermElabM (Array UserField) := do
  if block?.isNone then return #[]
  -- Each field is `ident (binder* structInstFieldDecl)?`. It becomes a `structInstField`, so that
  -- the macro of the structure instance notation expands binders and equations.
  let binder (b : Syntax) := if b.isOfKind ``Lean.binderIdent then b[0] else b
  let fields : Array (TSyntax ``Lean.Parser.Term.structInstField) :=
    block?[0][1].getArgs.map fun g =>
      let rest := if g[1].isNone then mkNullNode else
        mkNullNode #[mkNullNode (g[1][0].getArgs.map binder), mkNullNode, g[1][1]]
      ⟨mkNode ``Lean.Parser.Term.structInstField #[
        mkNode ``Lean.Parser.Term.structInstLVal #[g[0], mkNullNode], rest]⟩
  if fields.isEmpty then return #[]
  let sep : Syntax.TSepArray ``Lean.Parser.Term.structInstField ", " := .ofElems fields
  let si ← `({ $sep:structInstField,* })
  let si := (← liftMacroM <| expandMacro? si).getD si
  let mut r := #[]
  for (stx, orig) in si[2][0].getSepArgs.zip fields do
    let `(Lean.Parser.Term.structInstField| $lval:structInstLVal := $val) := stx
      | throwErrorAt orig "unexpected field syntax"
    let `(Lean.Parser.Term.structInstLVal| $id:ident) := lval
      | throwErrorAt lval "write the name of the field without a path or an index"
    unless id.getId.isAtomic do
      throwErrorAt lval "write the name of the field without a path or an index"
    if r.any (·.name == id.getId) then
      throwErrorAt orig "the field `{id.getId}` is given twice"
    r := r.push { name := id.getId, ref := orig, val }
  return r

def elabViaInst (srcTy : Expr) (expectedType : Expr) (entry? : Option MessageData := none)
    (userFields : Array UserField := #[]) : TermElabM Expr := do
  let inst ← try synthInstance srcTy catch ex =>
    throwError "Convertible: failed to synthesize the source instance{indentExpr srcTy}\n{ex.toMessageData}"
  let (r, s) ← run inst srcTy expectedType entry? userFields
  if s.unsealUses > 0 then
    trace[Convertible] "{s.unsealUses} proof obligation(s) closed by unsealing"
  return r

/--
`via_inst (C T)` synthesizes an instance of `C T` and converts it to the expected type.
This is the analog of `deriving via` in Haskell. If `C T` contains `_`, the solver fills the
holes from the source that `newtype_inst` computes.
-/
def elabViaInstSource (src : Term) (expectedType : Expr) : TermElabM Expr := do
  let srcTy ← elabType src
  let srcTy ← instantiateMVars srcTy
  if srcTy.hasExprMVar then
    -- Fill the holes from the source that `newtype_inst` computes, before pending instance
    -- problems of the source are solved.
    if let some hint ← (try some <$> newtypeSource expectedType catch _ => pure none) then
      discard <| isDefEq srcTy hint
    -- The other direction: the wrapper is in the source, and the expected type has the field type.
    if (← instantiateMVars srcTy).hasExprMVar then
      if let some hint ← (try some <$> newtypeSource srcTy catch _ => pure none) then
        discard <| isDefEq hint expectedType
  synthesizeSyntheticMVarsNoPostponing
  let srcTy ← instantiateMVars srcTy
  if srcTy.hasExprMVar then
    throwError "via_inst: the source type{indentExpr srcTy}\ncontains metavariables. Write the \
      source type in full."
  return srcTy

@[builtin_term_elab Lean.Parser.Term.viaInst] def elabViaInstTerm : TermElab := fun stx expectedType? => do
  let some expectedType := expectedType? | throwError "via_inst: the expected type is not known"
  let expectedType ← instantiateMVars expectedType
  if expectedType.hasExprMVar then throwError "via_inst: the expected type{indentExpr expectedType}\ncontains metavariables"
  let srcTy ← elabViaInstSource ⟨stx[1]⟩ expectedType
  elabViaInst srcTy expectedType m!"via_inst ({srcTy})" (← getUserFields stx[2])

/--
`newtype_inst` replaces each one-field structure among the class arguments of the expected type
by its field type, synthesizes that instance, and converts it to the expected type.
This is the analog of `GeneralizedNewtypeDeriving` in Haskell.
-/
@[builtin_term_elab Lean.Parser.Term.newtypeInst] def elabNewtypeInst : TermElab := fun stx expectedType? => do
  let some expectedType := expectedType? | throwError "newtype_inst: the expected type is not known"
  let expectedType ← instantiateMVars expectedType
  if expectedType.hasExprMVar then throwError "newtype_inst: the expected type{indentExpr expectedType}\ncontains metavariables"
  let srcTy ← newtypeSource expectedType
  elabViaInst srcTy expectedType m!"newtype_inst" (← getUserFields stx[1])

/-- `newtype_inst_for% N` is `newtype_inst` with the one-field structure `N` named. -/
@[builtin_term_elab Lean.Parser.Term.newtypeInstFor] def elabNewtypeInstFor : TermElab := fun stx expectedType? => do
  let n : Ident := ⟨stx[1]⟩
  let some expectedType := expectedType? | throwError "newtype_inst: the expected type is not known"
  let expectedType ← instantiateMVars expectedType
  if expectedType.hasExprMVar then throwError "newtype_inst: the expected type{indentExpr expectedType}\ncontains metavariables"
  let declName ← realizeGlobalConstNoOverloadWithInfo n
  let srcTy ← newtypeSource expectedType (some declName)
  elabViaInst srcTy expectedType

/--
Applies `n` to as many of its parameters as the class accepts, and emits the instance command.
If the plain command fails, the command is tried again with an instance binder `[C p]` for each
parameter `p` for which `C p` is a class application. Haskell infers this context in the same
situation.
-/
def elabDerivingFor (cls : Term) (n : Ident) (body : Term) : CommandElabM Unit := do
  let declName ← liftCoreM <| realizeGlobalConstNoOverloadWithInfo n
  let numParams ← liftTermElabM do
    let ty ← inferType (← mkConstWithLevelParams declName)
    forallTelescopeReducing ty fun xs _ => pure xs.size
  -- The parameters `p` for which `cls p` is a class application.
  let instIdxs ← liftTermElabM do
    try
      let ty ← inferType (← mkConstWithLevelParams declName)
      forallTelescopeReducing ty fun xs _ => do
        let mut r := #[]
        for h : i in [0:xs.size] do
          let ok ← try
              let c ← Term.withoutErrToSorry <| Term.elabTerm cls none
              let app := mkApp c xs[i]
              pure ((← isTypeCorrect app) && (← isClass? (← inferType app |>.bind fun _ => pure app)).isSome)
            catch _ => pure false
          if ok then r := r.push i
        return r
    catch _ => pure #[]
  let s ← get
  let mut firstMsgs : Option MessageLog := none
  for i in [0:numParams + 1] do
    let k := numParams - i
    let names : Array Ident := (Array.range k).map fun i => mkIdent (Name.mkSimple s!"p{i + 1}")
    let idxs := instIdxs.filter (· < k)
    for withInsts in (if idxs.isEmpty then [false] else [false, true]) do
      let instBinders ← if withInsts then idxs.mapM fun i => do
          let x : Ident := names[i]!
          `(Lean.Parser.Term.bracketedBinderF| [$cls $x])
        else pure #[]
      let cmd ← if k == 0 then `(command| instance : $cls $n := $body)
        else `(command| instance {$names*} $instBinders:bracketedBinder* : $cls (@$n $names*) := $body)
      modify fun st => { st with messages := {} }
      elabCommand cmd
      let msgs := (← get).messages
      if msgs.hasErrors then
        if firstMsgs.isNone then firstMsgs := some msgs
        set s
      else
        modify fun st => { st with messages := s.messages ++ msgs }
        return
  -- Each attempt failed. The first attempt has the most useful message.
  modify fun st => { st with messages := s.messages ++ firstMsgs.getD {} }

/-- `deriving_newtype instance C₁, C₂ for N` derives each instance with `newtype_inst`. -/
@[builtin_command_elab Lean.Parser.Command.derivingNewtype] def elabDerivingNewtype : CommandElab := fun stx => do
  let cls : Syntax.TSepArray `term "," := ⟨stx[2].getArgs⟩
  let n : Ident := ⟨stx[4]⟩
  for c in cls.getElems do
    elabDerivingFor c n (← `(newtype_inst_for% $n))

/-- `deriving_via T instance C₁, C₂ for N` derives each `C N` from `C T` with `via_inst`. -/
@[builtin_command_elab Lean.Parser.Command.derivingVia] def elabDerivingVia : CommandElab := fun stx => do
  let t : Term := ⟨stx[1]⟩
  let cls : Syntax.TSepArray `term "," := ⟨stx[3].getArgs⟩
  let n : Ident := ⟨stx[5]⟩
  for c in cls.getElems do
    elabDerivingFor c n (← `(via_inst ($c $t)))

end Lean.Elab.Convertible
