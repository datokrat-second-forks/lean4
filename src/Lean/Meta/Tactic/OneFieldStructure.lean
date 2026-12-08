/-
Copyright (c) 2026 Lean FRO, LLC. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
Authors: Paul Reichert
-/
module

prelude
public import Lean.Meta.Basic
public import Lean.Meta.VirtualStructure
import Lean.Meta.WHNF
import Lean.Structure
import Lean.ProjFns

public section

namespace Lean.Meta.OneFieldStructure

inductive OneFieldStructureInfo where
  | realStructure : ConstructorVal → OneFieldStructureInfo
  | virtualStructure : VirtualStructureInfo → OneFieldStructureInfo

/--
A one-field-structure or `+defeq`-structure constructor or projection, together with
a choice of parameters and universe levels for the underlying structure.
-/
structure Bijection where
  isCtor : Bool
  structureInfo : OneFieldStructureInfo
  us : List Level
  params : Array Expr

def Bijection.inv (b : Bijection) : Bijection :=
  { b with isCtor := !b.isCtor }

protected def Bijection.mkApp (b : Bijection) (e : Expr) : CoreM Expr :=
  match b.isCtor, b.structureInfo with
  | true, .realStructure ctorVal =>
    return mkApp (mkAppN (mkConst ctorVal.name b.us) b.params) e
  | false, .realStructure ctorVal =>
    mkProjFn ctorVal b.us b.params 0 e
  | true, .virtualStructure structureInfo =>
    return mkApp (mkAppN (mkConst structureInfo.ctorName b.us) b.params) e
  | false, .virtualStructure structureInfo =>
    return mkApp (mkAppN (mkConst structureInfo.projName b.us) b.params) e

/-- The constructor of `structName` if it is a non-recursive one-field structure but not a class. -/
private def oneFieldCtor? (structName : Name) : CoreM (Option ConstructorVal) := do
  let env ← getEnv
  -- Inverting a class would replace a local instance by a plain variable.
  if isClass env structName then return none
  let some ctorVal := getNonRecStructureCtor? env structName | return none
  if ctorVal.numFields ≠ 1 then return none
  return some ctorVal

private def buildBijection? (isCtor : Bool) (ctorVal : ConstructorVal) (us : List Level)
    (params : Array Expr) :
    MetaM (Option Bijection) := do
  if ctorVal.numParams ≠ params.size then return none
  -- In a proposition with a data field, the projection would turn a proof into data, which the
  -- kernel rejects.
  if ← isProp (mkAppN (.const ctorVal.induct us) params) then
    let .forallE _ fieldType _ _ ← whnfD (← instantiateForall (← inferType (mkConst ctorVal.name us)) params)
      | return none
    unless ← isProp fieldType do return none
  return some { isCtor, structureInfo := .realStructure ctorVal, us, params }

structure BijectionWrappedFVar where
  fvarId : FVarId
  bijectionsInsideOut : List Bijection

/--
Parses a bijection chain around an fvar into a `BijectionWrappedFVar` object or returns `none` if
parsing fails. A bijection chain is a chain of constructor and projection
applications of one-field structures or `+defeq` structures.
-/
partial def bijectionWrappedFVar? (e : Expr) (outer : List Bijection := []) :
    MetaM (Option BijectionWrappedFVar) := do
  let e := e.consumeMData
  match e with
  | .fvar x =>
    return some ⟨x, outer⟩
  | .proj structName 0 x =>
    let some ctorVal ← oneFieldCtor? structName | return none
    -- `whnfD` does not unfold irreducible definitions, so the head can be an alias of `structName`.
    let xType ← whnfD (← inferType x)
    let .const declName us := xType.getAppFn | return none
    if declName ≠ structName then return none
    let some b ← buildBijection? (isCtor := false) ctorVal us xType.getAppArgs
      | return none
    bijectionWrappedFVar? x (b :: outer)
  | .app .. =>
    let .const declName us := e.getAppFn | return none
    let args := e.getAppArgs
    -- `args` must be the structure's parameters followed by the argument `x` of the bijection.
    let step (isCtor : Bool) (ctorVal : ConstructorVal) := do
      if args.size ≠ ctorVal.numParams + 1 then return none
      let some ctorVal ← oneFieldCtor? ctorVal.induct | return none
      let some b ← buildBijection? isCtor ctorVal us (args.extract 0 ctorVal.numParams)
        | return none
      bijectionWrappedFVar? args[ctorVal.numParams]! (b :: outer)
    let virtualStep (info : VirtualStructureInfo) (isCtor : Bool) := do
      if args.size ≠ info.numParams + 1 then return none
      let b := { isCtor, structureInfo := .virtualStructure info, us, params := args.extract 0 info.numParams }
      bijectionWrappedFVar? args[info.numParams]! (b :: outer)
    if let some projInfo := (← getEnv).getProjectionFnInfo? declName then
      let some ctorVal ← isCtor? projInfo.ctorName | return none
      step (isCtor := false) ctorVal
    else if let some ctorVal ← isCtor? declName then
      step (isCtor := true) ctorVal
    else if let some info := (← getEnv).getVirtualProjInfo? declName then
      virtualStep info (isCtor := false)
    else if let some info := (← getEnv).getVirtualCtorInfo? declName then
      virtualStep info (isCtor := true)
    else
      return none
  | _ =>
    return none

end Lean.Meta.OneFieldStructure
