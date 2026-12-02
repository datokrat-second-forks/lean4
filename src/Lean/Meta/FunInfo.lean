/-
Copyright (c) 2019 Microsoft Corporation. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
Authors: Leonardo de Moura
-/
module

prelude
public import Lean.Meta.InferType
import Init.Data.Range.Polymorphic.Iterators
import Lean.Util.CollectFVars
import Lean.Util.CollectMVars

public section

namespace Lean.Meta

private structure FunInfoEnvCacheKey where
  c : Name
  ls : List Level
  maxArgs? : Option Nat
deriving BEq, Hashable, TypeName

@[inline] private def checkFunInfoCache (fn : Expr) (maxArgs? : Option Nat) (k : MetaM FunInfo) : MetaM FunInfo := do
  let key ← mkInfoCacheKey fn maxArgs?
  match (← get).cache.funInfo.find? key with
  | some finfo => return finfo
  | none       => do
    let finfo ← match fn with
      | .const c ls =>
        -- If `fn` is only a single constant, we can share the result with any thread that can see `c`
        -- as well.
        if ls.any (·.hasMVar) then
          -- However, if any level mvars are present, other threads should not be able to encounter
          -- the same `fn` and sharing would just waste time.
          k
        else
          realizeValue c { c, ls, maxArgs? : FunInfoEnvCacheKey } k
      | _ => k
    modify fun s => { s with cache := { s.cache with funInfo := s.cache.funInfo.insert key finfo } }
    return finfo

@[inline] private def whenHasVar {α} (e : Expr) (deps : α) (k : α → α) : α :=
  if e.hasFVar then k deps else deps

private def collectDeps (fvars : Array Expr) (e : Expr) : Array Nat :=
  let rec visit (e : Expr) (deps : Array Nat) : Array Nat :=
    match e with
    | .app f a         => whenHasVar e deps (visit a ∘ visit f)
    | .forallE _ d b _ => whenHasVar e deps (visit b ∘ visit d)
    | .lam _ d b _     => whenHasVar e deps (visit b ∘ visit d)
    | .letE _ t v b _  => whenHasVar e deps (visit b ∘ visit v ∘ visit t)
    | .proj _ _ e      => visit e deps
    | .mdata _ e       => visit e deps
    | .fvar ..         =>
      match fvars.idxOf? e with
      | none   => deps
      | some i => if deps.contains i then deps else deps.push i
    | _ => deps
  let deps := visit e #[]
  deps.qsort (fun i j => i < j)

/-- Update `hasFwdDeps` fields using new `backDeps` -/
private def updateHasFwdDeps (pinfo : Array ParamInfo) (backDeps : Array Nat) : Array ParamInfo :=
  if backDeps.size == 0 then
    pinfo
  else
    -- update hasFwdDeps fields
    pinfo.mapIdx fun i info =>
      if info.hasFwdDeps then
        info
      else if backDeps.contains i then
        { info with hasFwdDeps := true }
      else
        info

private def getFunInfoAux (fn : Expr) (maxArgs? : Option Nat) : MetaM FunInfo :=
  checkFunInfoCache fn maxArgs? do
    let fnType ← inferType fn
    withAtLeastTransparency TransparencyMode.default do
      forallBoundedTelescope fnType maxArgs? fun fvars type => do
        let mut paramInfo := #[]
        let mut higherOrderOutParams : FVarIdSet := {}
        for h : i in *...fvars.size do
          let fvar := fvars[i]
          let decl ← getFVarLocalDecl fvar
          let backDeps := collectDeps fvars decl.type
          let dependsOnHigherOrderOutParam :=
            !higherOrderOutParams.isEmpty
            && Option.isSome (decl.type.find? fun e => e.isFVar && higherOrderOutParams.contains e.fvarId!)
          let className? ← isClass? decl.type
          /-
          **Note**: We use `isClass? decl.type` instead of relying solely on binder annotations
          (`[...]`) because users sometimes use implicit binders for class types when the instance
          is already available from context. For example:
          ```
          structure OrdSet (α : Type) [Hashable α] [BEq α] where ...
          def OrdSet.insert {_ : Hashable α} {_ : BEq α} (s : OrdSet α) (a : α) : OrdSet α := ...
          ```
          Here, `Hashable` and `BEq` are classes, but implicit binders are used because the
          instances come from `OrdSet`'s parameters.

          However, we also require the binder to be non-explicit because structures extending
          classes use explicit binders for their constructor parameters:
          ```
          structure MyGroupTopology (α : Type) extends MyTopology α, IsContinuousMul α
          -- Constructor type:
          -- MyGroupTopology.mk (toMyTopology : MyTopology α) (toIsContinuousMul : IsContinuousMul α) : ...
          ```
          These explicit parameters should not be treated as instances for automation purposes.

          -/
          let isInstance := className?.isSome && !decl.binderInfo.isExplicit
          paramInfo := updateHasFwdDeps paramInfo backDeps
          paramInfo := paramInfo.push {
            backDeps, dependsOnHigherOrderOutParam, isInstance
            binderInfo := decl.binderInfo
            isProp     := (← isProp decl.type)
            isDecInst  := (← forallTelescopeReducing decl.type fun _ type => return type.isAppOf ``Decidable)
          }
          if isInstance then
            /- Collect higher order output parameters of this class IF `isInstance` is `true` -/
            let some className := className? | unreachable!
            /- Collect higher order output parameters of this class IF `isInstance` is `true` -/
            if let some outParamPositions := getOutParamPositions? (← getEnv) className then
              unless outParamPositions.isEmpty do
                let args := decl.type.getAppArgs
                for h2 : i in *...args.size do
                  if outParamPositions.contains i then
                    let arg := args[i]
                    if let some idx := fvars.idxOf? arg then
                      if (← whnf (← inferType arg)).isForall then
                        paramInfo := paramInfo.modify idx fun info => { info with higherOrderOutParam := true }
                        higherOrderOutParams := higherOrderOutParams.insert arg.fvarId!
        let resultDeps := collectDeps fvars type
        paramInfo := updateHasFwdDeps paramInfo resultDeps
        return { resultDeps, paramInfo }

def getFunInfo (fn : Expr) (maxArgs? : Option Nat := none) : MetaM FunInfo :=
  getFunInfoAux fn maxArgs?

def getFunInfoNArgs (fn : Expr) (nargs : Nat) : MetaM FunInfo :=
  getFunInfoAux fn (some nargs)

def FunInfo.getArity (info : FunInfo) : Nat :=
  info.paramInfo.size

end Lean.Meta

/-!
# Splitting theorem parameters by instance group

When `simp` unifies the left-hand side of a theorem `∀ (A) [i : C A] (a : A), lhs = rhs` with a
term, `isDefEq` checks the type of the value for `?i` against `C ?A` at `.instances` transparency,
while it compares the other occurrences of `?A` at the ambient or at `.implicit` transparency. If
the term spells `A` in two ways that agree only at `.implicit`, the order of the comparisons
decides whether the unification succeeds.

This module splits such a parameter: the occurrences of `A` that an instance parameter fixes get
their own metavariable `?A'`, with `?A` as its *fallback*. Below `.implicit` transparency, `?A'` is
an independent metavariable. At `.implicit` or higher, `isDefEq` continues with `?A` when it meets
`?A'` unassigned. After the unification, `resolveMVarFallbacks` compares the two at the
transparency of ordinary type checks.
-/

namespace Lean.Meta

register_builtin_option rewrite.splitInstMVars : Bool := {
  defValue := true
  descr := "when `rw` instantiates a theorem, use separate metavariables for the occurrences of a \
    parameter that an instance parameter fixes at `.instances` transparency"
}

register_builtin_option simp.splitInstMVars : Bool := {
  defValue := true
  descr := "when `simp` instantiates a theorem, use separate metavariables for the occurrences of \
    a parameter that an instance parameter fixes at `.instances` transparency"
}

builtin_initialize registerTraceClass `Meta.splitInstMVars

/--
Is the instance type check at `.instances` transparency active? Without it, no instance parameter
fixes a spelling, and the split of metavariables has no purpose.
-/
def instanceTypeCheckIsStrict : CoreM Bool := do
  return (← getOptionFlags).respectTransparencyInstances

/-- Assigns `mvarId` its shared value (see `getSharedMVarValue?`), if there is one. -/
def assignMVarToFallback (mvarId : MVarId) : MetaM Unit := do
  if let some val ← getSharedMVarValue? mvarId then
    mvarId.assign val

/--
Assigns every unassigned metavariable in `e` that has a fallback, or is one, its shared value.
Instance synthesis for a type `e` needs this: no value from the unified term fixes these
metavariables.
-/
def assignMVarsToFallbacks (e : Expr) : MetaM Unit := do
  let ctx ← read
  if ctx.mvarFallbacks.isEmpty then return
  let e ← instantiateMVars e
  unless e.hasExprMVar do return
  for mvarId in (e.collectMVars {}).result do
    if ctx.mvarFallbacks.contains mvarId || ctx.mvarViews.contains mvarId then
      unless (← mvarId.isAssigned <||> mvarId.isReadOnly) do
        assignMVarToFallback mvarId

/--
Returns `e` with every unassigned metavariable that has a fallback, or is one, replaced by its
shared value. Assigns the metavariable if it is not read-only.
-/
def instantiateMVarFallbacks (e : Expr) : MetaM Expr := do
  if (← read).mvarFallbacks.isEmpty then return e
  assignMVarsToFallbacks e
  let e ← instantiateMVars e
  unless (← hasMVarWithFallback e) do return e
  let mut subst : Array (MVarId × Expr) := #[]
  for mvarId in (e.collectMVars {}).result do
    unless (← mvarId.isAssigned) do
      if let some val ← getSharedMVarValue? mvarId then
        subst := subst.push (mvarId, val)
  if subst.isEmpty then return e
  return e.replace fun
    | .mvar mvarId => (subst.find? (·.1 == mvarId)).map (·.2)
    | _ => none

/--
If the head of `e` is an unassigned metavariable with a shared value (see `getSharedMVarValue?`)
and the transparency is at least `.implicit`, returns `e` with that value as its head. If the
metavariable has arguments, the transparency does not matter: `isDefEq` cannot solve
`?f ?a =?= t` by an assignment of `?f`, so the shared value is the only candidate.
-/
def redirectToMVarFallback? (e : Expr) : MetaM (Option Expr) := do
  let .mvar mvarId := e.getAppFn | return none
  if (← read).mvarFallbacks.isEmpty then return none
  if (← mvarId.isAssigned) then return none
  -- `isDefEq` compares instances at a new metavariable depth. It cannot assign a read-only
  -- metavariable there, so the shared value is the only candidate at every transparency.
  let low := (← getTransparency).lt .implicit && !(← mvarId.isReadOnly)
  if !e.isApp && low then return none
  let some val ← getSharedMVarValue? mvarId | return none
  if low && val.isMVar then return none
  return some (mkAppN val e.getAppArgs).headBeta

/--
Runs after a unification under `withMVarFallbacks pairs`. Every assigned metavariable must agree
with its fallback at the transparency of ordinary type checks (`.implicit`, or `.default` under
`backward.isDefEq.respectTransparency.types false`). Every unassigned one gets the value of its
fallback.
-/
def resolveMVarFallbacks (pairs : Array (MVarId × MVarId)) : MetaM Bool := do
  if pairs.isEmpty then return true
  let atTypes (x : MetaM Bool) : MetaM Bool := do
    if (← respectTransparencyAtTypes) then withImplicitConfig x else withInferTypeConfig x
  -- No redirection here: this comparison assigns a fallback that has no value yet.
  let agree ← withReader (fun ctx => { ctx with mvarFallbacks := {}, mvarViews := {} }) do
    for (mvarId, fallback) in pairs do
      if (← mvarId.isAssigned) then
        unless (← atTypes <| isDefEq (mkMVar mvarId) (mkMVar fallback)) do
          trace[Meta.splitInstMVars] "the spellings{indentExpr (mkMVar mvarId)}\nand{indentExpr (mkMVar fallback)}\ndo not agree"
          return false
    return true
  unless agree do return false
  withMVarFallbacks pairs do
    for (mvarId, _) in pairs do
      unless (← mvarId.isAssigned) do
        assignMVarToFallback mvarId
  return true

namespace SplitInstMVars

structure Context where
  paramIdx : FVarIdMap Nat
  /-- Per parameter: is it an instance parameter? -/
  isInst   : Array Bool
  /-- `none` in the collecting pass. In the rewriting pass: the copy of a parameter for a group. -/
  copies?  : Option (Std.HashMap (Nat × Nat) Expr) := none

structure State where
  /-- Union-find over the instance parameters, by parameter index. A root is the least member. -/
  parent   : Array Nat
  /-- Per parameter: does it occur outside of all instance groups? -/
  ordinary : Array Bool
  /-- Per parameter: instance parameters in whose groups it occurs. -/
  groups   : Array (Array Nat)

abbrev M := ReaderT Context <| StateRefT State MetaM

partial def findRoot (parent : Array Nat) (i : Nat) : Nat :=
  let p := parent[i]!
  if p == i then i else findRoot parent p

def find (i : Nat) : M Nat :=
  return findRoot (← get).parent i

def union (i j : Nat) : M Unit := do
  let i ← find i
  let j ← find j
  unless i == j do
    modify fun s => { s with parent := s.parent.set! (max i j) (min i j) }

/--
The group of an instance argument: the group of the instance parameters that occur in it. An
instance argument without instance parameters has no group, since no value from a unified term
enters it.
-/
def instArgGroup? (e : Expr) : M (Option Nat) := do
  unless e.hasFVar do return none
  let ctx ← read
  let mut g? := none
  for fvarId in (collectFVars {} e).fvarIds do
    if let some k := ctx.paramIdx.get? fvarId then
      if ctx.isInst[k]! then
        match g? with
        | none => g? := some k
        | some g => union g k
  return g?

def visitParam (k : Nat) (e : Expr) (g? : Option Nat) : M Expr := do
  let ctx ← read
  if ctx.isInst[k]! then
    if let some g := g? then union g k
    return e
  match g?, ctx.copies? with
  | none, none =>
    modify fun s => { s with ordinary := s.ordinary.set! k true }
    return e
  | none, some _ => return e
  | some g, none =>
    modify fun s => { s with groups := s.groups.modify k (·.push g) }
    return e
  | some g, some copies => return copies.getD (k, ← find g) e

/--
Visits `e` at a position of the group `g?` (`none`: an ordinary position). The collecting pass
records the groups in which each parameter occurs, and merges groups. The rewriting pass returns
`e` with each split parameter replaced by its copy for the group of the position.

An argument belongs to the group of an instance argument of the same application if it is that
instance argument, or if the type of that instance argument depends on it. Everything else
inherits the group of the application.
-/
partial def visit (e : Expr) (g? : Option Nat) : M Expr := do
  unless e.hasFVar do return e
  match e with
  | .fvar fvarId =>
    match (← read).paramIdx.get? fvarId with
    | some k => visitParam k e g?
    | none => return e
  | .app .. => e.withApp fun f args => do
    let f' ← visit f g?
    let infos ← try pure (← getFunInfoNArgs f args.size).paramInfo catch _ => pure #[]
    let mut argGroups : Array (Option Nat) := .replicate args.size g?
    for j in *...(min infos.size args.size) do
      let info := infos[j]!
      if info.binderInfo.isInstImplicit || info.isInstance then
        if let some gj ← instArgGroup? args[j]! then
          if let some g := g? then union g gj
          argGroups := argGroups.set! j (some gj)
          for k in info.backDeps do
            if let some g' := argGroups[k]! then union g' gj
            argGroups := argGroups.set! k (some gj)
    let mut args' := args
    for j in *...args.size do
      args' := args'.set! j (← visit args[j]! argGroups[j]!)
    return mkAppN f' args'
  | .lam n d b bi =>
    let d' ← visit d g?
    withLocalDecl n bi d fun x => do
      return .lam n d' ((← visit (b.instantiate1 x) g?).abstract #[x]) bi
  | .forallE n d b bi =>
    let d' ← visit d g?
    withLocalDecl n bi d fun x => do
      return .forallE n d' ((← visit (b.instantiate1 x) g?).abstract #[x]) bi
  | .letE n t v b nondep =>
    let t' ← visit t g?
    let v' ← visit v g?
    withLetDecl n t v fun x => do
      return .letE n t' v' ((← visit (b.instantiate1 x) g?).abstract #[x]) nondep
  | .mdata d b => return .mdata d (← visit b g?)
  | .proj s i b => return .proj s i (← visit b g?)
  | _ => return e

end SplitInstMVars

open SplitInstMVars in
/--
Computes the split telescope of a theorem of type `type`, or `none` if no parameter needs a split.
The statement must be an equation, or an `Iff` if `allowIff` is set.

A non-instance parameter is split if it occurs in the group of an instance parameter and also in
another group or at an ordinary position. Two instance parameters are in one group if one occurs
in the type of the other or in the same instance argument, or if some position belongs to both.
-/
def mkSplitTelescope? (type : Expr) (levelParams : List Name) (allowIff := false) :
    MetaM (Option SplitTelescopeInfo) :=
  withReducible <| forallTelescopeReducing type fun xs body => do
    let body ← if allowIff && body.isAppOfArity ``Iff 2 then pure body else whnfR body
    unless body.isAppOfArity ``Eq 3 || (allowIff && body.isAppOfArity ``Iff 2) do return none
    let n := xs.size
    let decls ← xs.mapM (·.fvarId!.getDecl)
    let mut isInst := #[]
    for decl in decls do
      isInst := isInst.push (decl.binderInfo.isInstImplicit || (← isClass? decl.type).isSome)
    unless isInst.any id do return none
    let mut paramIdx : FVarIdMap Nat := {}
    for k in *...n do
      paramIdx := paramIdx.insert xs[k]!.fvarId! k
    let run : M (Array Expr × Expr) := do
      let mut types := #[]
      for k in *...n do
        types := types.push (← visit decls[k]!.type (if isInst[k]! then some k else none))
      return (types, ← visit body none)
    let s₀ : SplitInstMVars.State := { parent := Array.range n, ordinary := .replicate n false, groups := .replicate n #[] }
    let (_, s) ← (run.run { paramIdx, isInst }).run s₀
    let mut copies : Std.HashMap (Nat × Nat) Expr := {}
    let mut roots : Array (Array Nat) := #[]
    for k in *...n do
      let mut rs : Array Nat := #[]
      for g in s.groups[k]! do
        let r := findRoot s.parent g
        unless rs.contains r do rs := rs.push r
      if rs.size + (if s.ordinary[k]! then 1 else 0) ≥ 2 then
        for r in rs do
          copies := copies.insert (k, r) (mkFVar (← mkFreshFVarId))
        roots := roots.push rs
      else
        roots := roots.push #[]
    if copies.isEmpty then return none
    let ((types, body), _) ← (run.run { paramIdx, isInst, copies? := some copies }).run s
    let mut ys := #[]
    let mut names := #[]
    let mut bis := #[]
    let mut tys := #[]
    let mut fallback := #[]
    for k in *...n do
      let i := ys.size
      ys := ys.push xs[k]!
      names := names.push decls[k]!.userName
      bis := bis.push decls[k]!.binderInfo
      tys := tys.push types[k]!
      fallback := fallback.push none
      for r in roots[k]! do
        ys := ys.push copies[(k, r)]!
        names := names.push (decls[k]!.userName.appendIndexAfter r)
        bis := bis.push .implicit
        tys := tys.push types[k]!
        fallback := fallback.push (some i)
    let mut result := body
    for i in *...ys.size do
      let i := ys.size - 1 - i
      result := .forallE names[i]! tys[i]! (result.abstract #[ys[i]!]) bis[i]!
    trace[Meta.splitInstMVars] "{type}\n==>\n{result}"
    return some { levelParams, type := result, fallback }

/--
Returns the split telescope of the theorem with proof `proof`, or `none` if no parameter needs a
split. If `proof` is a constant and `levelParams` is empty, the universe parameters are those of the
constant. The result is cached.
-/
def getSplitTelescope? (proof : Expr) (levelParams : Array Name) : MetaM (Option SplitTelescopeInfo) := do
  if let some info? := (← get).cache.splitTelescope.find? proof then
    return info?
  let info? ← try
      if proof.isConst && levelParams.isEmpty then
        let info ← getConstVal proof.constName!
        mkSplitTelescope? info.type info.levelParams
      else
        mkSplitTelescope? (← inferType proof) levelParams.toList
    catch _ => pure none
  modifyCache fun cache => { cache with splitTelescope := cache.splitTelescope.insert proof info? }
  return info?

/--
Instantiates the split telescope with metavariables. Returns the metavariables for the parameters of
the theorem, their binder annotations, the instantiated statement `lhs = rhs`, and the pairs
`(mvarId, fallback)` for `withMVarFallbacks`.
-/
def SplitTelescopeInfo.instantiate (info : SplitTelescopeInfo) (us : List Level) :
    MetaM (Array Expr × Array BinderInfo × Expr × Array (MVarId × MVarId)) := do
  let type := info.type.instantiateLevelParams info.levelParams us
  let (ys, ybis, body) ← forallMetaBoundedTelescope type info.fallback.size
  let mut xs := #[]
  let mut bis := #[]
  let mut pairs := #[]
  for i in *...info.fallback.size do
    match info.fallback[i]! with
    | none =>
      xs := xs.push ys[i]!
      bis := bis.push ybis[i]!
    | some j => pairs := pairs.push (ys[i]!.mvarId!, ys[j]!.mvarId!)
  return (xs, bis, body, pairs)

end Lean.Meta
