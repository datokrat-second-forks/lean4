import Lean
open Lean Meta

/-!
`isDefEq` gives the same results for a `+defeq` structure as for a real one-field structure at
every transparency. In particular, at `.none` transparency `isDefEq` does not reduce the projection
of a `+defeq` structure, just as it does not unfold the `@[reducible]` projection function of a
real structure.
-/

structure R where val : Nat
structure +defeq N where val : Nat

@[instance_reducible] def rI : R := R.mk 1
@[instance_reducible] def nI : N := N.mk 1
@[implicit_reducible] def rJ : R := R.mk 1
@[implicit_reducible] def nJ : N := N.mk 1
def rD : R := R.mk 1
def nD : N := N.mk 1

def modes : List (String × TransparencyMode) :=
  [("none", .none), ("reducible", .reducible), ("instances", .instances),
   ("implicit", .implicit), ("default", .default), ("all", .all)]

/-- Runs `isDefEq` on the pair that `mk` returns, at each transparency in `modes`. `mk` gets a local
variable `x : S`. -/
def results (S : Name) (mk : Expr → MetaM (Expr × Expr)) : MetaM (List Bool) :=
  modes.mapM fun (_, t) => withoutModifyingState <| withLocalDeclD `x (mkConst S) fun x => do
    let (a, b) ← mk x
    withTransparency t <| isDefEq a b

def problems (S : Name) (pre : String) : List (String × (Expr → MetaM (Expr × Expr))) :=
  let mk := mkConst (S ++ `mk)
  let val := mkConst (S ++ `val)
  let one := mkNatLit 1
  let c (suffix : String) := mkConst (.mkSimple (pre ++ suffix))
  [ ("val (mk 1) =?= 1", fun _ => pure (mkApp val (mkApp mk one), one)),
    ("val ?m =?= 1", fun _ => do return (mkApp val (← mkFreshExprMVar (mkConst S)), one)),
    ("val instanceReducible =?= 1", fun _ => pure (mkApp val (c "I"), one)),
    ("val implicitReducible =?= 1", fun _ => pure (mkApp val (c "J"), one)),
    ("val plainDef =?= 1", fun _ => pure (mkApp val (c "D"), one)),
    ("val instanceReducible =?= val (mk 1)", fun _ => pure (mkApp val (c "I"), mkApp val (mkApp mk one))),
    ("mk (val x) =?= x", fun x => pure (mkApp mk (mkApp val x), x)) ]

/--
info: val (mk 1) =?= 1: [false, true, true, true, true, true]
val ?m =?= 1: [false, true, true, true, true, true]
val instanceReducible =?= 1: [false, false, true, true, true, true]
val implicitReducible =?= 1: [false, false, false, true, true, true]
val plainDef =?= 1: [false, false, false, false, true, true]
val instanceReducible =?= val (mk 1): [false, false, true, true, true, true]
mk (val x) =?= x: [true, true, true, true, true, true]
-/
#guard_msgs in
run_meta do
  let mut lines := #[]
  for ((name, r), (_, n)) in (problems `R "r").zip (problems `N "n") do
    let r ← results `R r
    let n ← results `N n
    unless r == n do
      throwError "{name}: real structure {r}, `+defeq` structure {n}"
    lines := lines.push s!"{name}: {r}"
  logInfo ("\n".intercalate lines.toList)
