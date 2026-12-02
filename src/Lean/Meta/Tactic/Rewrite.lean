/-
Copyright (c) 2020 Microsoft Corporation. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
Authors: Leonardo de Moura
-/
module

prelude
public import Lean.Meta.AppBuilder
public import Lean.Meta.MatchUtil
public import Lean.Meta.KAbstract
public import Lean.Meta.Tactic.Apply
public import Lean.Meta.BinderNameHint
import Lean.Meta.AbstractMVars

public section

namespace Lean.Meta

structure RewriteResult where
  eNew     : Expr
  eqProof  : Expr
  mvarIds  : List MVarId -- new goals

/--
Checks whether `fun _a : α => eAbst` is type correct, assuming the subterms of `eAbst` without loose
bound variables are. This holds when `eAbst` is the result of abstracting a type correct term with
`kabstract`. Only the subterms containing `_a` are checked, while `check` traverses the whole term.

Returns `false` if the check fails or is inconclusive. Binders whose type or value contains `_a` are
not supported. The metavariable context is restored when `false` is returned.
-/
private partial def checkMotive? (α : Expr) (eAbst : Expr) : MetaM Bool := do
  let s ← saveState
  try
    withTransparency .all <| withLocalDeclD `_a α fun a => do
      /-
      We don't eagerly instantiate `a` because we want to quickly check which parts
      don't depend on this binder by using `hasLooseBVars`.
      -/
      discard <| (visit a eAbst).run {}
    return true
  catch _ =>
    s.restore
    return false
where
  /--
  Checks `e` and returns `e.instantiate1 a`. Binders are instantiated with free variables during the
  traversal, so `_a` is the only loose bound variable of `e`.
  -/
  visit (a : Expr) (e : Expr) : StateRefT (Std.HashMap ExprStructEq Expr) MetaM Expr := do
    unless e.hasLooseBVars do return e
    if let some r := (← get)[(e : ExprStructEq)]? then return r
    let r ← match e with
      | .bvar _ => pure a
      | .app .. => e.withApp fun f args => do
        let f' ← visit a f
        let mut args' := Array.mkEmpty args.size
        -- The arguments only need to be checked after the first change. `fType?` is then the type of
        -- `mkAppN f' args'[:j]`, with loose bound variables for `args'[j:]`.
        let mut fType? ← if f.hasLooseBVars then pure (some (← inferType f')) else pure none
        let mut j := 0
        for arg in args do
          let arg' ← visit a arg
          let i := args'.size
          if fType?.isNone && arg.hasLooseBVars then
            fType? := some (← inferType (mkAppN f' args'))
            j := i
          if let some fType := fType? then
            let mut fType := fType
            unless fType.isForall do
              fType ← whnf (fType.instantiateRevRange j i args')
              j := i
            let .forallE _ d b _ := fType | throwError "function expected"
            unless (← isDefEq (d.instantiateRevRange j i args') (← inferType arg')) do
              throwError "application type mismatch"
            fType? := some b
          args' := args'.push arg'
        pure (mkAppN f' args')
      | .mdata d b => pure (.mdata d (← visit a b))
      | .proj s i b =>
        let b' ← visit a b
        checkProj s i b'
        pure (.proj s i b')
      | .lam .. | .forallE .. | .letE .. =>
        visitBinders a #[] false e
        pure (e.instantiate1 a)
      | _ => throwError "unexpected loose bound variable"
    modify (·.insert e r)
    return r
  /--
  Checks the maximal sequence of binders `e`, where the loose bound variables of `e` are `xs` and `_a`.
  Binder types and values are instantiated one at a time, and the body only once.
  -/
  visitBinders (a : Expr) (xs : Array Expr) (isType : Bool) (e : Expr) :
      StateRefT (Std.HashMap ExprStructEq Expr) MetaM Unit := do
    match e with
    | .lam n d b bi | .forallE n d b bi =>
      let d := d.instantiateRev xs
      if d.hasLooseBVars then throwError "unsupported binder"
      withLocalDecl n bi d fun x => visitBinders a (xs.push x) (isType || e.isForall) b
    | .letE n t v b nondep =>
      let t := t.instantiateRev xs
      let v := v.instantiateRev xs
      if t.hasLooseBVars || v.hasLooseBVars then throwError "unsupported binder"
      withLetDecl n t v (nondep := nondep) fun x => visitBinders a (xs.push x) isType b
    | _ =>
      let b ← visit a (e.instantiateRev xs)
      if isType then
        unless (← whnf (← inferType b)).isSort do throwError "type expected"

/--
A rewrite rule instantiated with a split telescope (see `mkSplitTelescope?`). The metavariables that
the rule `heq` contained before are parameters as well, since the elaborator has already instantiated
the leading implicit parameters of a theorem.
-/
private structure SplitRewriteRule where
  heq         : Expr
  newMVars    : Array Expr
  binderInfos : Array BinderInfo
  heqType     : Expr
  fallbacks   : Array (MVarId × MVarId)
  /-- The metavariables of the original rule, with the metavariables that replace them in `heq`. -/
  abstracted  : Array (MVarId × MVarId)

private def splitRewriteRule? (heq : Expr) (numParams : Nat) : MetaM (Option SplitRewriteRule) := do
  unless rewrite.splitInstMVars.get (← getOptions) do return none
  unless (← instanceTypeCheckIsStrict) do return none
  try
    -- For a named argument after an omitted one, the elaborator produces `fun a => thm a (?m a)`.
    -- The metavariables of such a term are functions, and the split does not handle them yet.
    if (← instantiateMVars heq).isLambda then return none
    let abs ← abstractMVars heq (levels := false)
    let k := abs.mvars.size
    let lctx ← getLCtx
    let mut bis := #[]
    for mvar in abs.mvars do
      -- These metavariables do not stay meaningful as parameters.
      if (← mvar.mvarId!.isDelayedAssigned) then return none
      if (← mvar.mvarId!.getDecl).lctx.any (!lctx.contains ·.fvarId) then return none
      match (← mvar.mvarId!.getKind) with
      | .natural => bis := bis.push BinderInfo.default
      | .synthetic =>
        -- An instance metavariable that the elaborator created under a binder is a function. The
        -- split does not handle the higher-order patterns that it leads to.
        if (← whnfR (← instantiateMVars (← mvar.mvarId!.getType))).isForall then return none
        bis := bis.push BinderInfo.instImplicit
      | .syntheticOpaque => return none
    let rec setBinderInfos (e : Expr) (i : Nat) : Expr :=
      match e with
      | .lam n d b bi => if h : i < bis.size then .lam n d (setBinderInfos b (i+1)) bis[i] else .lam n d b bi
      | e => e
    let absHeq := setBinderInfos abs.expr 0
    let some info ← mkSplitTelescope? (← inferType absHeq) [] (allowIff := true) | return none
    unless (info.fallback.filter (·.isNone)).size == k + numParams do return none
    let (xs, xbis, heqType, fallbacks) ← info.instantiate []
    return some {
      heq := mkAppN (absHeq.beta (xs.extract 0 k)) (xs.extract k xs.size)
      newMVars := xs.extract k xs.size
      binderInfos := xbis.extract k xbis.size
      heqType, fallbacks
      abstracted := (abs.mvars.map (·.mvarId!)).zip ((xs.extract 0 k).map (·.mvarId!)) }
  catch _ => return none

/--
Assigns the metavariables of the original rule. The elaborator later synthesizes each pending
instance metavariable from its declared type, which contains the one original metavariable for a
split parameter. So a pending instance metavariable gets the type of its replacement, which contains
the spelling of its instance group.
-/
private def SplitRewriteRule.assignAbstracted (split : SplitRewriteRule) : MetaM Unit := do
  for (orig, new) in split.abstracted do
    unless (← orig.isAssigned) do
      if (← orig.getKind) matches .synthetic then
        orig.setType (← instantiateMVars (← new.getType))
      orig.assign (← instantiateMVars (mkMVar new))

private def rewriteCore (mvarId : MVarId) (e : Expr) (heq : Expr)
    (symm : Bool) (config : Rewrite.Config) (useSplit : Bool) : MetaM RewriteResult :=
  mvarId.withContext do
    mvarId.checkNotAssigned `rewrite
    let heqIn := heq
    let heqType ← instantiateMVars (← inferType heq)
    let (newMVars, binderInfos, heqType) ← forallMetaTelescopeReducing heqType
    let heq := mkAppN heq newMVars
    let (heq, newMVars, binderInfos, heqType, split?) ←
      match (← if useSplit then splitRewriteRule? heqIn newMVars.size else pure none) with
      | some split => pure (split.heq, split.newMVars, split.binderInfos, split.heqType, some split)
      | none => pure (heq, newMVars, binderInfos, heqType, none)
    let fallbacks := split?.elim #[] (·.fallbacks)
    let cont (heq heqType : Expr) : MetaM RewriteResult := do
      match (← matchEq? heqType) with
      | none =>
        let valueDescr := if (← Meta.isProp heqType) then "a proof of" else "a value of type"
        throwError m!"Invalid rewrite argument: Expected an equality or iff proof \
          or definition name, but{inlineExpr heq}is {valueDescr}{indentExpr heqType}"
      | some (α, lhs, rhs) =>
        let cont (heq heqType lhs rhs : Expr) : MetaM RewriteResult := do
          if lhs.getAppFn.isMVar then
            throwError "Invalid rewrite argument: The pattern to be substituted is a metavariable (`{lhs}`) in this equality{indentExpr heqType}"
          let e ← instantiateMVars e
          let eAbst ← withMVarFallbacks fallbacks <|
            withConfig (fun oldConfig => { config, oldConfig with }) <|
              kabstract e lhs config.occs (post := resolveMVarFallbacks fallbacks)
          unless eAbst.hasLooseBVars do
            let (tgt, pat) ← withConfig (fun oldConfig => { config, oldConfig with }) <|
              addPPExplicitToExposeDiff e lhs
            throwTacticEx `rewrite mvarId m!"Did not find an occurrence of the pattern{indentExpr pat}\nin the target expression{indentExpr tgt}"
          unless (← resolveMVarFallbacks fallbacks) do
            throwTacticEx `rewrite mvarId m!"The occurrence of the pattern{indentExpr lhs}\nuses spellings of a parameter that do not agree at `.implicit` transparency"
          if let some split := split? then split.assignAbstracted
          -- construct rewrite proof
          let eNew := eAbst.instantiate1 rhs
          let eNew ← instantiateMVars eNew
          let eNew ← if rhs.hasBinderNameHint then eNew.resolveBinderNameHint else pure eNew
          let eType ← inferType e
          let motive := Lean.mkLambda `_a BinderInfo.default α eAbst
          try
            unless (← checkMotive? α eAbst) do
              -- Handles binders whose type or value contains `_a`, and produces the error message
              -- when the motive is not type correct.
              check motive
          catch ex =>
            throwTacticEx `rewrite mvarId m!"\
              motive is not type correct:{indentD motive}\nError: {ex.toMessageData}\
              \n\n\
              Explanation: The rewrite tactic rewrites an expression 'e' using an equality 'a = b' by the following process. \
              First, it looks for all 'a' in 'e'. Second, it tries to abstract these occurrences of 'a' to create a function 'm := fun _a => ...', called the *motive*, \
              with the property that 'm a' is definitionally equal to 'e'. \
              Third, we observe that '{.ofConstName ``congrArg}' implies that 'm a = m b', which can be used with lemmas such as '{.ofConstName ``Eq.mpr}' to change the goal. \
              However, if 'e' depends on specific properties of 'a', then the motive 'm' might not typecheck.\
              \n\n\
              Possible solutions: use rewrite's 'occs' configuration option to limit which occurrences are rewritten, \
              or use 'simp' or 'conv' mode, which have strategies for certain kinds of dependencies \
              (these tactics can handle proofs and '{.ofConstName ``Decidable}' instances whose types depend on the rewritten term, \
              and 'simp' can apply user-defined '@[congr]' theorems as well)."
          unless (← withLocalDeclD `_a α fun a => do isDefEq (← inferType (eAbst.instantiate1 a)) eType) do
            -- NB: using motive.arrow? would disallow motives where the dependency
            -- can be reduced away
            throwTacticEx `rewrite mvarId <| m!"Motive is dependent:{indentD motive}"
              ++ MessageData.note m!"The rewrite tactic cannot substitute terms on which the type of the target expression depends. \
                  The type of the expression{indentExpr e}\ndepends on the value{indentExpr lhs}"
          let u1 ← getLevel α
          let u2 ← getLevel eType
          let eqPrf := mkApp6 (.const ``congrArg [u1, u2]) α eType lhs rhs motive heq
          postprocessAppMVars `rewrite mvarId newMVars binderInfos
            (synthAssignedInstances := !tactic.skipAssignedInstances.get (← getOptions))
          let newMVarIds ← newMVars.map Expr.mvarId! |>.filterM fun mvarId => not <$> mvarId.isAssigned
          appendParentTag mvarId newMVars binderInfos
          let otherMVarIds ← getMVarsNoDelayed heqIn
          let otherMVarIds := otherMVarIds.filter (!newMVarIds.contains ·)
          let newMVarIds := newMVarIds ++ otherMVarIds
          pure { eNew := eNew, eqProof := eqPrf, mvarIds := newMVarIds.toList }
        match symm with
        | false => cont heq heqType lhs rhs
        | true  => do
          let heq ← mkEqSymm heq
          let heqType ← mkEq rhs lhs
          cont heq heqType rhs lhs
    match heqType.iff? with
    | some (lhs, rhs) =>
      let heqType ← mkEq lhs rhs
      let heq := mkApp3 (mkConst `propext) lhs rhs heq
      cont heq heqType
    | none =>
      cont heq heqType

/--
Rewrite `e` using `heq` in the context of `mvarId`.
Returns the result of the rewrite, the metavariable `mvarId` is not assigned.
-/
def _root_.Lean.MVarId.rewrite (mvarId : MVarId) (e : Expr) (heq : Expr)
    (symm : Bool := false) (config := { : Rewrite.Config }) : MetaM RewriteResult := do
  unless rewrite.splitInstMVars.get (← getOptions) && (← instanceTypeCheckIsStrict) do
    return (← rewriteCore mvarId e heq symm config (useSplit := false))
  -- Without the split, `isDefEq` accepts some instances through instance synthesis that the split
  -- rejects because their spellings do not agree at `.implicit` transparency.
  let s ← saveState
  try
    rewriteCore mvarId e heq symm config (useSplit := true)
  catch ex =>
    if ex.isRuntime then throw ex
    s.restore
    trace[Meta.splitInstMVars] "`rw` failed with split metavariables, retrying without"
    rewriteCore mvarId e heq symm config (useSplit := false)

end Lean.Meta
