import Lean
/-! `Convertible` solver tests with `structure +defeq` wrappers. -/

/-! Test support: anonymous constructor notation `⟨x⟩` for a `structure +defeq`. -/
section DefeqShim
open Lean Elab Term Meta

elab_rules : term <= expectedType
  | `(⟨$x⟩) => do
    tryPostponeIfMVar expectedType
    let ty ← whnfR (← instantiateMVars expectedType)
    let .const n _ := ty.getAppFn | throwUnsupportedSyntax
    let some info := (← getEnv).getVirtualStructureInfo? n | throwUnsupportedSyntax
    elabTerm (← `($(mkIdent info.ctorName) $x)) expectedType
end DefeqShim

set_option linter.unusedVariables false

/-!
`deriving via` in the style of Haskell: the instance comes from a different wrapper of the same
type, not from the field type.
-/

class Semigroup' (α : Type) where
  op : α → α → α
  op_assoc : ∀ a b c : α, op (op a b) c = op a (op b c)

class Monoid' (α : Type) extends Semigroup' α where
  unit : α
  unit_op : ∀ a : α, op unit a = a
  op_unit : ∀ a : α, op a unit = a

/-- The additive monoid. -/
structure +defeq Sum' (α : Type) where
  getSum : α

/-- The multiplicative monoid. -/
structure +defeq Prod' (α : Type) where
  getProd : α

instance : Monoid' (Sum' Nat) where
  op a b := ⟨a.getSum + b.getSum⟩
  op_assoc a b c := congrArg Sum'.mk (Nat.add_assoc ..)
  unit := ⟨0⟩
  unit_op a := congrArg Sum'.mk (Nat.zero_add ..)
  op_unit a := congrArg Sum'.mk (Nat.add_zero ..)

instance : Monoid' (Prod' Nat) where
  op a b := ⟨a.getProd * b.getProd⟩
  op_assoc a b c := congrArg Prod'.mk (Nat.mul_assoc ..)
  unit := ⟨1⟩
  unit_op a := congrArg Prod'.mk (Nat.one_mul ..)
  op_unit a := congrArg Prod'.mk (Nat.mul_one ..)

structure +defeq Score where
  points : Nat

structure +defeq Scale where
  factor : Nat

deriving_via (Sum' Nat) instance Semigroup', Monoid' for Score
deriving_via (Prod' Nat) instance Monoid' for Scale

example : (Semigroup'.op ⟨2⟩ ⟨3⟩ : Score).points = 5 := rfl
example : (Semigroup'.op ⟨2⟩ ⟨3⟩ : Scale).factor = 6 := rfl
example : (Monoid'.unit : Scale).factor = 1 := by with_reducible_and_instances rfl
-- The parent instance of the second derivation is the instance from the first derivation.
example : (Monoid'.toSemigroup' : Semigroup' Score) = instSemigroup'Score := by
  with_reducible_and_instances rfl
/--
info: @[instance_reducible] def instMonoid'Score : Monoid' Score :=
{ toSemigroup' := instSemigroup'Score, unit := { points := Monoid'.unit.getSum }, unit_op := instMonoid'Score._proof_1,
  op_unit := instMonoid'Score._proof_2 }
-/
#guard_msgs in
#print instMonoid'Score

/-! A reversed order through a `Down` wrapper. -/

structure +defeq Down (α : Type) where
  getDown : α

instance [Ord α] : Ord (Down α) := ⟨fun a b => compare b.getDown a.getDown⟩
instance [Ord α] [Std.TransOrd α] : Std.TransOrd (Down α) where
  eq_swap {a b} := Std.OrientedCmp.eq_swap (cmp := (compare : α → α → Ordering))
  isLE_trans {a b c} h₁ h₂ := Std.TransCmp.isLE_trans (cmp := (compare : α → α → Ordering)) h₂ h₁

structure +defeq Priority where
  level : Nat

instance : Ord Priority := via_inst (Ord (Down Nat))
instance : Std.TransOrd Priority := via_inst (Std.TransOrd (Down Nat))

example : compare (⟨1⟩ : Priority) ⟨2⟩ = .gt := by decide

/-! `convert%` between two wrappers and under type constructors. -/

def toScale (xs : List (Score × Option Score)) : List (Scale × Option Scale) := convert% xs
example : toScale [(⟨1⟩, some ⟨2⟩)] = [(⟨1⟩, some ⟨2⟩)] := rfl
#print toScale

def liftFn (f : Nat → Nat → Nat) : Score → Score → Score := convert% f
example : liftFn (· + ·) ⟨1⟩ ⟨2⟩ = ⟨3⟩ := rfl

/-- A local hypothesis `[Convertible α β]` is a rule too. -/
def mapPairs [Convertible α β] (xs : Array (α × α)) : Array (β × β) := convert% xs
