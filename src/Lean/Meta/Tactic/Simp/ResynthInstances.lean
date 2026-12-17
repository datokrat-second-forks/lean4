/-
Copyright (c) 2026 Lean FRO, LLC. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
-/
module
prelude
public import Lean.Meta.Tactic.Simp.Types
public section
namespace Lean.Meta.Simp

/-!
# Instance arguments after definitional rewrites (`backward.dsimp.preventMistypedInstances`)

When `simp` or `dsimp` rewrites an argument of an application definitionally, an instance argument
whose type depends on that argument can stop matching its expected type at `.instances`
transparency. This module keeps such instance arguments usable, in two phases.

Phase 1 (`fixInstanceArgs`) runs after every rebuild of an application whose arguments changed. It
checks the affected instance arguments from left to right and adopts a resynthesized instance where
the old one no longer matches. Most applications need nothing else.

Phase 2 (`resimplifyGuarded`) runs only if phase 1 finds an instance argument that does not match
and for which no usable replacement exists. It simplifies the arguments that the instance arguments
depend on again, from their original values, with the same steps as `dsimp`, but checks the
instance arguments of all enclosing applications after every single step. A step that would leave
one of them without a usable instance is refused: `rewrite?` tries the next candidate theorem
instead, and any other step is skipped. Refusals are local to the step, so the other rewrites of the
same argument survive. When an argument changes, the sibling arguments that contain a refusal are
simplified again, because the change can make a refused step admissible.

Phase 2 neither reads nor writes the caches of `simp` and `dsimp`: inside it, the result of a
subterm depends on the enclosing applications. Its result for the application where it started
depends only on that application, so `simp` may cache it as usual.
-/

/-- The binder domain of the `j`-th argument of `fType`, instantiated with `args[0..j-1]`. -/
private def instantiatedBinderDomain? (fType : Expr) (args : Array Expr) (j : Nat) :
    MetaM (Option Expr) := do
  let mut t := fType
  for i in [0:j] do
    t ← whnfD t
    let .forallE _ _ b _ := t | return none
    t := b.instantiate1 args[i]!
  t ← whnfD t
  let .forallE _ d _ _ := t | return none
  return some d

/--
Whether the argument described by `info` can hold an instance that the check compares. Explicit
arguments count as well, because `ParamInfo.isInstance` excludes explicit binders. Whether their
type is a class is decided once the binder domain is instantiated.
-/
private def isCandidate (info : ParamInfo) : Bool :=
  info.isInstance || info.binderInfo.isExplicit

/-- An instance argument that does not match its expected type and has no usable replacement. -/
structure BrokenInstanceArg where
  /-- Its position in the application. -/
  pos : Nat
  /-- The instance argument. -/
  inst : Expr
  /-- Its type. -/
  actual : Expr
  /-- The type it is expected to have. -/
  expected : Expr

/-- The outcome of checking one instance argument. -/
private inductive InstanceArgFix where
  | keep
  | adopt (inst : Expr)
  | broken (b : BrokenInstanceArg)

/--
Checks the `j`-th argument of `f` against its binder domain, instantiated with `args`: keep it if it
matches at `.instances` transparency (binder types of instance families excepted, see
`isInstanceTypeDefEq`), or if its type is not a class or is exempted by
`toleratesMistypedInstanceType`.
Otherwise synthesize an instance of the domain and adopt it if it is definitionally equal to the
current argument at `.implicit` transparency (at `.default` under
`backward.isDefEq.respectTransparency false`), as `isDefEq` compares instance-implicit arguments.
-/
private def fixInstanceArg (fType : Expr) (info : ParamInfo) (args : Array Expr) (j : Nat) :
    MetaM InstanceArgFix := do
  let some expected ← instantiatedBinderDomain? fType args j | return .keep
  match ← isClass? expected with
  | some className => if (← toleratesMistypedInstanceType className expected) then return .keep
  | none => unless info.isInstance do return .keep
  let inst := args[j]!
  let actual ← inferType inst
  if ← withNewMCtxDepth <| (try isInstanceTypeDefEq expected actual catch _ => pure false) then
    return .keep
  withNewMCtxDepth do
    let some inst' ← (try
        match ← trySynthInstance expected with
        | .some v => pure (some v)
        | _ => pure none
      catch _ => pure none)
      | return .broken { pos := j, inst, actual, expected }
    let mode := if (← getOptionFlags).respectTransparency then .implicit else .default
    if ← withTransparency mode <| isDefEqGuarded inst inst' then
      return .adopt inst'
    return .broken { pos := j, inst, actual, expected }

/--
Checks, from left to right, the candidate instance arguments of `f` that depend on a position marked
in `changed`, and adopts resynthesized instances. An adopted instance counts as changed itself, so
later instance arguments that depend on it are checked as well. Returns the new arguments, or the
first instance argument without a usable replacement.

Adoptions only affect positions further right, which the same pass reaches later, so one pass
suffices.
-/
def fixInstanceArgs (e fType : Expr) (infos : Array ParamInfo) (args : Array Expr)
    (changed : Array Bool) : MetaM (Except BrokenInstanceArg (Array Expr)) := do
  let n := min infos.size args.size
  let mut args := args
  let mut changed := changed
  for j in [0:n] do
    let info := infos[j]!
    unless isCandidate info && info.backDeps.any (fun i => changed[i]?.getD false) do continue
    match ← fixInstanceArg fType info args j with
    | .keep => pure ()
    | .adopt inst' =>
      if inst' != args[j]! then
        trace[Meta.Tactic.simp.mistypedInstances] "adopted resynthesized instance \
          in{indentExpr e}\nold instance{indentExpr args[j]!}\nnew instance{indentExpr inst'}"
        args := args.set! j inst'
        changed := changed.set! j true
    | .broken b => return .error b
  return .ok args

/--
Warns once per `simp` call about a refused rewrite, unless `warning.simp.mistypedInstance` is off.
-/
private def warnRefusal (msg : MessageData) : SimpM Unit := do
  unless (← get).resynthWarned do
    modify fun s => { s with resynthWarned := true }
    if warning.simp.mistypedInstance.get (← getOptions) then
      logWarning <| msg ++ .note m!"Disable this warning with `set_option \
        warning.simp.mistypedInstance false`, or the whole check with `set_option \
        backward.dsimp.preventMistypedInstances false`."

/-! ## Phase 2: guarded resimplification -/

/-- How to rebuild a term from the subterm that phase 2 is visiting. -/
private inductive Frame where
  /--
  The application `mkAppN f args` in its current state; phase 2 visits argument `pos`, or the
  function if `pos` is `none`. `e` is the application before phase 2 changed it, for messages.
  -/
  | app (e f fType : Expr) (infos : Array ParamInfo) (args : Array Expr) (pos : Option Nat)
  | mdata (d : MData)
  | proj (structName : Name) (idx : Nat)
  /--
  The binder term `value` in its current state; phase 2 visits a part of it below its binders.
  `rebuild` builds the whole term from that part. `lctx` and `localInsts` are the local context
  outside the binders, in which the levels further out are checked.
  -/
  | binder (lctx : LocalContext) (localInsts : LocalInstances) (rebuild : Expr → MetaM Expr)
      (value : Expr)
  deriving Inhabited

private structure GuardState where
  /-- The enclosing levels, outermost first. -/
  frames : Array Frame := #[]
  /--
  The visited subterm in its current state. The frames always hold the same term at the visited
  position. `rewrite?` only consults the guard for this subterm.
  -/
  current : Expr := default
  /-- The number of refused steps. -/
  numRefusals : Nat := 0
  /-- The first refusal, for the warning. -/
  refusal? : Option MessageData := none
  /-- The number of visited subterms, bounded by `Simp.Config.maxSteps`. -/
  numVisits : Nat := 0

private abbrev GuardRef := IO.Ref GuardState

builtin_initialize guardBudgetExceptionId : InternalExceptionId ←
  registerInternalExceptionId `Lean.Meta.Simp.resynthGuardBudget

/--
Rebuilds the levels `frames[0:i]` around the term `cur`, innermost first. At every application,
checks the instance arguments that depend on the changed position and adopts resynthesized
instances where needed. Returns the new state of the levels, or the application that has an
instance argument without a usable replacement.
-/
private def rebuildLevels (frames : Array Frame) (i : Nat) (cur : Expr) :
    MetaM (Except (Expr × BrokenInstanceArg) (Array Frame)) := do
  match i with
  | 0 => return .ok frames
  | i + 1 =>
    match frames[i]! with
    | .mdata d => rebuildLevels frames i (.mdata d cur)
    | .proj structName idx => rebuildLevels frames i (.proj structName idx cur)
    | .binder lctx localInsts rebuild _ =>
      let value ← rebuild cur
      let frames := frames.set! i (.binder lctx localInsts rebuild value)
      withLCtx lctx localInsts <| rebuildLevels frames i value
    | .app e f fType infos args pos =>
      let (f, fType, infos, args, changed) ← match pos with
        | some p =>
          pure (f, fType, infos, args.set! p cur, (Array.replicate args.size false).set! p true)
        | none =>
          pure (cur, ← inferType cur, (← getFunInfoNArgs cur args.size).paramInfo, args,
            Array.replicate args.size true)
      match ← fixInstanceArgs e fType infos args changed with
      | .ok args => rebuildLevels (frames.set! i (.app e f fType infos args pos)) i (mkAppN f args)
      | .error b => return .error (e, b)

/--
Tries to replace the visited subterm by `new`, the result of the step `cause`. If every enclosing
level keeps usable instance arguments, records the new state of all levels and returns `true`.
Otherwise records the refusal, changes nothing and returns `false`.
-/
private def tryStep (ref : GuardRef) (new : Expr) (cause : MessageData) : MetaM Bool := do
  let s ← ref.get
  match ← rebuildLevels s.frames s.frames.size new with
  | .ok frames =>
    ref.set { s with frames, current := new }
    return true
  | .error (e, b) =>
    trace[Meta.Tactic.simp.mistypedInstances] "refused {cause} in{indentExpr e}\n\
      instance argument{indentExpr b.inst}\nhas type{indentExpr b.actual}\n\
      but would be expected to have type{indentExpr b.expected}"
    let refusal := s.refusal?.getD m!"The simplifier did not apply {cause} \
      inside{indentExpr e}\nThe instance argument{indentExpr b.inst}\nwould then not have \
      the expected type at `.instances` transparency, and no usable replacement instance \
      was found."
    ref.set { s with numRefusals := s.numRefusals + 1, refusal? := some refusal }
    return false

/-- The guard that `rewrite?` consults during phase 2, see `Simp.Context.rewriteGuard?`. -/
private def rewriteGuard (ref : GuardRef) (old new : Expr) (cause : MessageData) : MetaM Bool := do
  -- A `dsimproc` can call `rewrite?` on other terms. `guardedStep` checks the result of the whole
  -- step.
  if old != (← ref.get).current then return true
  tryStep ref new cause

/-- The steps of `dsimp` that phase 2 repeats, and its traversal options. -/
structure DSimpSteps where
  pre : DSimproc
  post : DSimproc
  usedLetOnly : Bool
  skipInstances : Bool

/--
Runs a step of `dsimp` on the visited subterm `e`. If the result differs from what the guard
approved inside `rewrite?`, checks it. A refused result is replaced by the last approved state.
-/
private def guardedStep (ref : GuardRef) (step : DSimproc) (e : Expr) (isPre : Bool) :
    SimpM TransformStep := do
  ref.modify fun s => { s with current := e }
  -- `lastThm?` names the theorem of a step that does not go through `rewrite?`, such as unfolding.
  let lastThm? ← modifyGet fun s => (s.lastThm?, { s with lastThm? := none })
  let r ← step e
  let thm? ← modifyGet fun s => (s.lastThm?, { s with lastThm? := s.lastThm? <|> lastThm? })
  let new := match r with
    | .done e' | .visit e' => e'
    | .continue e? => e?.getD e
  if new == (← ref.get).current then return r
  let cause ← match thm? with
    | some thm => pure m!"a simplification step with {← ppOrigin thm}"
    | none => pure m!"a simplification step"
  if ← tryStep ref new cause then return r
  let e := (← ref.get).current
  return if isPre then .continue e else .done e

private def pushFrame (ref : GuardRef) (frame : Frame) : MetaM Nat := do
  let s ← ref.get
  ref.set { s with frames := s.frames.push frame }
  return s.frames.size

private def popFrame (ref : GuardRef) : MetaM Frame := do
  let s ← ref.get
  ref.set { s with frames := s.frames.pop }
  return s.frames.back!

/-- Makes `pos` the visited position of the application frame at `idx` and returns its value. -/
private def enterPos (ref : GuardRef) (idx : Nat) (pos : Option Nat) : MetaM Expr := do
  let s ← ref.get
  let .app e f fType infos args _ := s.frames[idx]! | unreachable!
  ref.set { s with frames := s.frames.set! idx (.app e f fType infos args pos) }
  return match pos with
    | some p => args[p]!
    | none => f

/-- The current value of the visited position of the application frame at `idx`. -/
private def posValue (ref : GuardRef) (idx : Nat) : MetaM Expr := do
  match (← ref.get).frames[idx]! with
  | .app _ _ _ _ args (some p) => return args[p]!
  | .app _ f _ _ _ none => return f
  | _ => unreachable!

mutual

/--
Simplifies `e`, which the frames hold at the visited position, with the steps of `dsimp`, and
checks every step against the enclosing levels. Mirrors `transformWithCache` without its cache.
-/
private partial def visit (ref : GuardRef) (steps : DSimpSteps) (e : Expr) : SimpM Expr :=
  withIncRecDepth do
  checkSystem "simp"
  let s ← ref.get
  if s.numVisits ≥ (← getConfig).maxSteps then
    throw (.internal guardBudgetExceptionId)
  ref.set { s with numVisits := s.numVisits + 1 }
  match ← guardedStep ref steps.pre e (isPre := true) with
  | .done e => return e
  | .visit e => visit ref steps e
  | .continue e? =>
    let e ← visitChildren ref steps (e?.getD e)
    match ← guardedStep ref steps.post e (isPre := false) with
    | .done e => return e
    | .visit e => visit ref steps e
    | .continue e? => return e?.getD e

/-- Visits the children of `e`; see `visit`. -/
private partial def visitChildren (ref : GuardRef) (steps : DSimpSteps) (e : Expr) :
    SimpM Expr := do
  match e with
  | .app .. =>
    let f := e.getAppFn
    let args := e.getAppArgs
    let infos := (← getFunInfoNArgs f args.size).paramInfo
    let idx ← pushFrame ref (.app e f (← inferType f) infos args none)
    discard <| visitPos ref steps idx none
    let positions := (Array.range args.size).filter fun i =>
      !(steps.skipInstances && (infos[i]?.map (·.isInstance) |>.getD false))
    visitArgs ref steps idx positions
    let .app _ f _ _ args _ ← popFrame ref | unreachable!
    return mkAppN f args
  | .mdata d b =>
    discard <| pushFrame ref (.mdata d)
    let b ← visit ref steps b
    discard <| popFrame ref
    return e.updateMData! b
  | .proj structName idx b =>
    discard <| pushFrame ref (.proj structName idx)
    let b ← visit ref steps b
    discard <| popFrame ref
    return e.updateProj! b
  | .lam .. | .forallE .. | .letE .. =>
    let idx ← pushFrame ref (.binder (← getLCtx) (← getLocalInstances) pure e)
    visitBinders ref steps idx e
    let .binder _ _ _ e ← popFrame ref | unreachable!
    return e
  | _ => return e

/--
Visits the parts of the binder telescope `e` as `transformWithCache` does. The binder frame at `idx`
holds the result.
-/
private partial def visitBinders (ref : GuardRef) (steps : DSimpSteps) (idx : Nat) (e : Expr) :
    SimpM Unit := do
  -- Visits `part`. `rebuild` builds the whole telescope from it.
  let visitPart (part : Expr) (rebuild : Expr → MetaM Expr) : SimpM Expr := do
    ref.modify fun s => { s with frames := s.frames.modify idx fun
      | .binder lctx localInsts _ value => .binder lctx localInsts rebuild value
      | frame => frame }
    visit ref steps part
  let rec lam (fvars : Array Expr) (e : Expr) : SimpM Unit := do
    match e with
    | .lam n d b c =>
      let d ← visitPart (d.instantiateRev fvars) fun d => do
        let .lam _ _ b _ := e.instantiateRev fvars | unreachable!
        mkLambdaFVars (usedLetOnly := steps.usedLetOnly) fvars (.lam n d b c)
      withLocalDecl n c d fun x => lam (fvars.push x) b
    | e =>
      discard <| visitPart (e.instantiateRev fvars)
        (mkLambdaFVars (usedLetOnly := steps.usedLetOnly) fvars ·)
  let rec all (fvars : Array Expr) (e : Expr) : SimpM Unit := do
    match e with
    | .forallE n d b c =>
      let d ← visitPart (d.instantiateRev fvars) fun d => do
        let .forallE _ _ b _ := e.instantiateRev fvars | unreachable!
        mkForallFVars (usedLetOnly := steps.usedLetOnly) fvars (.forallE n d b c)
      withLocalDecl n c d fun x => all (fvars.push x) b
    | e =>
      discard <| visitPart (e.instantiateRev fvars)
        (mkForallFVars (usedLetOnly := steps.usedLetOnly) fvars ·)
  let rec letE (fvars : Array Expr) (e : Expr) : SimpM Unit := do
    let mk := (mkLetFVars (usedLetOnly := steps.usedLetOnly) (generalizeNondepLet := false) fvars ·)
    match e with
    | .letE n t v b nondep =>
      let t ← visitPart (t.instantiateRev fvars) fun t => do
        let .letE _ _ v b _ := e.instantiateRev fvars | unreachable!
        mk (.letE n t v b nondep)
      let v ← visitPart (v.instantiateRev fvars) fun v => do
        let .letE _ _ _ b _ := e.instantiateRev fvars | unreachable!
        mk (.letE n t v b nondep)
      withLetDecl n t v (nondep := nondep) fun x => letE (fvars.push x) b
    | e => discard <| visitPart (e.instantiateRev fvars) mk
  match e with
  | .lam .. => lam #[] e
  | .forallE .. => all #[] e
  | _ => letE #[] e

/--
Visits position `pos` of the application frame at `idx`. Returns whether the position changed and
whether a step inside it was refused.
-/
private partial def visitPos (ref : GuardRef) (steps : DSimpSteps) (idx : Nat) (pos : Option Nat) :
    SimpM (Bool × Bool) := do
  let before ← enterPos ref idx pos
  let numRefusals := (← ref.get).numRefusals
  discard <| visit ref steps before
  return ((← posValue ref idx) != before, (← ref.get).numRefusals > numRefusals)

/--
Visits the given argument positions of the application frame at `idx` from left to right. A change
of one argument can make a refused step in another argument admissible. So afterwards, the positions
that contain a refusal and that were visited before the last change are visited again, until no
argument changes any more.
-/
private partial def visitArgs (ref : GuardRef) (steps : DSimpSteps) (idx : Nat)
    (positions : Array Nat) : SimpM Unit := do
  -- The number of changes so far, and the positions with a refusal, each with the number of changes
  -- at the end of its last visit.
  let mut numChanges := 0
  let mut refused : Array (Nat × Nat) := #[]
  let mut pending := positions
  while !pending.isEmpty do
    for p in pending do
      let (changed, r) ← visitPos ref steps idx (some p)
      if changed then numChanges := numChanges + 1
      if r then refused := refused.push (p, numChanges)
    pending := refused.filterMap fun (p, n) => if n < numChanges then some p else none
    refused := refused.filter (·.2 ≥ numChanges)

end

/--
Puts back the original value of every changed argument that holds an instance or that the type of
an instance argument depends on. Returns the arguments and the positions put back. An argument that
`simp` changed with a proof stays, because the proof of the enclosing rewrite is only valid for it.
-/
private def resetDependencies (infos : Array ParamInfo) (origArgs newArgs : Array Expr) :
    MetaM (Array Expr × Array Nat) := do
  let n := min infos.size newArgs.size
  -- Instance-implicit arguments, and explicit arguments whose type is a class.
  let instPositions ← (Array.range n).filterM fun j =>
    pure infos[j]!.isInstance <||>
      (pure infos[j]!.binderInfo.isExplicit <&&>
        return (← isClass? (← inferType origArgs[j]!)).isSome)
  let mut args := newArgs
  let mut reset := #[]
  for i in [0:n] do
    unless newArgs[i]! != origArgs[i]! do continue
    unless instPositions.any fun j => j == i || infos[j]!.backDeps.contains i do continue
    if ← withNewMCtxDepth <| withDefault <| isDefEqGuarded newArgs[i]! origArgs[i]! then
      args := args.set! i origArgs[i]!
      reset := reset.push i
  return (args, reset)

/--
Phase 2 for the application `e`, whose arguments changed from `origArgs` to `newArgs` and for which
`fixInstanceArgs` found an instance argument without a usable replacement. Simplifies the changed
arguments that candidate instance arguments depend on again from their original values, with every
step checked, and returns the new arguments. Returns `none` if the step budget is exhausted.
-/
private def resimplifyGuarded (steps : DSimpSteps) (e f : Expr) (infos : Array ParamInfo)
    (origArgs newArgs : Array Expr) : SimpM (Option (Array Expr)) := do
  let (args, reset) ← resetDependencies infos origArgs newArgs
  -- `dsimp` visits the positions put back, except instance arguments it skips.
  let positions := reset.filter fun i => !(steps.skipInstances && infos[i]!.isInstance)
  trace[Meta.Tactic.simp.mistypedInstances] "checking every step in the arguments of{indentExpr e}"
  let ref ← IO.mkRef ({} : GuardState)
  discard <| pushFrame ref (.app e f (← inferType f) infos args none)
  try
    withTheReader Simp.Context (·.setRewriteGuard (rewriteGuard ref)) <| withInDSimp do
      visitArgs ref steps 0 positions
  catch ex =>
    let .internal id _ := ex | throw ex
    unless id == guardBudgetExceptionId do throw ex
    trace[Meta.Tactic.simp.mistypedInstances] "step budget exhausted in{indentExpr e}"
    return none
  if let some msg := (← ref.get).refusal? then
    warnRefusal msg
  let .app _ _ _ _ args _ := (← ref.get).frames[0]! | unreachable!
  return some args

/--
Keeps the instance arguments of the application `orig` usable after its arguments changed to those
of `new`: phase 1, and phase 2 if phase 1 finds an instance argument without a usable replacement.
If even phase 2 leaves such an argument (for example because its step budget ran out), puts back
the original values of all changed arguments that instance arguments depend on.

All changes are definitional, so a proof of `orig = new` remains valid for the result. `steps` only
runs if phase 2 starts.
-/
private def fixInstanceArgsOfApp (steps : SimpM DSimpSteps) (orig new : Expr) : SimpM Expr := do
  unless (← readThe Simp.Context).resynthInstances do return new
  unless orig.isApp && new.isApp && new.getAppNumArgs == orig.getAppNumArgs do return new
  let origArgs := orig.getAppArgs
  let newArgs := new.getAppArgs
  if origArgs == newArgs then return new
  let f := new.getAppFn
  let infos := (← getFunInfoNArgs f newArgs.size).paramInfo
  let fType ← inferType f
  let changedFrom (args : Array Expr) :=
    (Array.range args.size).map fun i => args[i]! != origArgs[i]!
  if let .ok args ← fixInstanceArgs orig fType infos newArgs (changedFrom newArgs) then
    return mkAppN f args
  -- Phase 2, entered only because an instance argument has no usable replacement.
  if let some args ← resimplifyGuarded (← steps) orig f infos origArgs newArgs then
    if let .ok args ← fixInstanceArgs orig fType infos args (changedFrom args) then
      return mkAppN f args
  -- Safety net: the original arguments are consistent.
  return mkAppN f (← resetDependencies infos origArgs newArgs).1

/--
`backward.dsimp.preventMistypedInstances` for the result `r` of simplifying the application `e`
with `simp`.
-/
def fixResynthInstances (steps : SimpM DSimpSteps) (e : Expr) (r : Result) : SimpM Result := do
  let eNew ← fixInstanceArgsOfApp steps e r.expr
  if eNew == r.expr then return r
  if eNew == e then return { expr := e }
  return { r with expr := eNew }

/--
`backward.dsimp.preventMistypedInstances` for `dsimp`'s rebuild of the application `orig` as `new`.
-/
def fixResynthInstancesD (steps : SimpM DSimpSteps) (orig new : Expr) : SimpM Expr :=
  fixInstanceArgsOfApp steps orig new

end Lean.Meta.Simp
