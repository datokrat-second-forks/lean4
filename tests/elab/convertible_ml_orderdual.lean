import Lean

/-!
Mathlib-free copy of the `OrderDual` migration to `structure +defeq OrderDual α where toDual' ::
ofDual' : α`. This file covers the definitions and the instances:

* `Mathlib/Order/OrderDual.lean`: the structure, the equivalences `toDual`/`ofDual`, the custom
  recursor, the order instances written by hand against the sealed structure, and the `via_inst`
  instances (`Nonempty`, `Subsingleton`, `DecidableEq`, `Inhabited`, `Nontrivial`, `Unique`);
* `Mathlib/Order/Lattice.lean`, `Mathlib/Order/CompleteLattice/Defs.lean`,
  `Mathlib/Order/ConditionallyCompleteLattice/Basic.lean`: dual instances whose proof fields are
  closed by `convert%`;
* the synonym files `Algebra/Order/Group/Synonym.lean`, `Algebra/Order/Ring/Synonym.lean`,
  `Algebra/Order/GroupWithZero/Synonym.lean`, `Algebra/Order/GroupWithZero/Action/Synonym.lean`,
  `Algebra/Order/Group/Action/Synonym.lean`, `Algebra/Order/Module/Synonym.lean`,
  `Algebra/CharP/Synonym.lean`, `Algebra/Field/Basic.lean`, and the topological, metric,
  measurable and normed instances of `OrderDual` (`Topology/Constructions.lean`,
  `Topology/Order/OrderClosed.lean`, `Topology/EMetricSpace/Defs.lean`,
  `Topology/MetricSpace/Pseudo/Defs.lean`, `Topology/Bornology/Basic.lean`,
  `MeasureTheory/MeasurableSpace/Defs.lean`, `Analysis/Normed/Group/Constructions.lean`);
* lemmas that were `Iff.rfl`/`rfl` before and the `@[csimp]` lemmas that need
  `unsealing_structure OrderDual` (`Data/Ordmap/Invariants.lean`,
  `Order/Interval/Finset/Defs.lean`).

The downstream proof patterns (`unseal OrderDual … in`) are in
`convertible_ml_orderdual_proofs.lean`.
-/

open Lean Elab Command in
/--
`expect_failure "text" in cmd` elaborates `cmd` and requires an error that contains `text`.
It reports each error as an information message and then restores the environment. The
environment must be restored, because a failed `instance` command still adds the instance with
the value `sorry`, and later derivations then find that instance.
-/
elab "expect_failure " txt:str " in " c:command : command => do
  let s ← get
  modify fun st => { st with messages := {} }
  -- Without this option the errors of a theorem body arrive after this command ends.
  withScope (fun sc => { sc with opts := Elab.async.set sc.opts false }) do elabCommand c
  let msgs := (← get).messages
  set s
  let mut found := false
  let mut texts := #[]
  for m in msgs.toList do
    if m.severity == .error then
      let t ← m.data.toString
      texts := texts.push t
      if (t.splitOn txt.getString).length > 1 then found := true
  if texts.isEmpty then throwError "expect_failure: the command succeeded"
  unless found do
    throwError "expect_failure: no error contains {txt}. The errors are:\n{"\n".intercalate texts.toList}"
  logInfo m!"expected failure ({texts.size} error(s)):\n{"\n".intercalate texts.toList}"

namespace Mini
universe u v w
variable {α : Type u} {β : Type v} {M : Type u} {G : Type u} {R : Type u}

/-! ## 1. Mini hierarchy -/

/-! ### Sets and equivalences (`Data/Set/Defs.lean`, `Logic/Equiv/Defs.lean`) -/

structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

namespace Set
instance : Membership α (Set α) := ⟨fun s a => s.Mem a⟩
theorem ext {s t : Set α} (h : ∀ x, x ∈ s ↔ x ∈ t) : s = t := by
  cases s; cases t; exact congrArg ofPred (funext fun x => propext (h x))
def preimage (f : α → β) (s : Set β) : Set α := ofPred fun a => f a ∈ s
infixl:80 " ⁻¹' " => preimage
def univ : Set α := ofPred fun _ => True
protected def inter (s t : Set α) : Set α := ofPred fun a => a ∈ s ∧ a ∈ t
instance : Inter (Set α) := ⟨Set.inter⟩
def sUnion (S : Set (Set α)) : Set α := ofPred fun a => ∃ t, t ∈ S ∧ a ∈ t
prefix:110 "⋃₀ " => sUnion
def compl (s : Set α) : Set α := ofPred fun a => ¬a ∈ s
protected def Subset (s t : Set α) : Prop := ∀ ⦃a⦄, a ∈ s → a ∈ t
instance : LE (Set α) := ⟨Set.Subset⟩
def Nonempty (s : Set α) : Prop := ∃ a, a ∈ s
def empty : Set α := ofPred fun _ => False
end Set

structure Equiv (α : Sort u) (β : Sort v) where
  toFun : α → β
  invFun : β → α
  left_inv : ∀ x, invFun (toFun x) = x
  right_inv : ∀ x, toFun (invFun x) = x

infixl:25 " ≃ " => Equiv

namespace Equiv
instance : CoeFun (α ≃ β) (fun _ => α → β) := ⟨Equiv.toFun⟩
@[implicit_reducible] protected def symm (e : α ≃ β) : β ≃ α :=
  ⟨e.invFun, e.toFun, e.right_inv, e.left_inv⟩
protected def refl (α : Sort u) : α ≃ α := ⟨id, id, fun _ => rfl, fun _ => rfl⟩
theorem injective (e : α ≃ β) {a b : α} (h : e a = e b) : a = b := by
  rw [← e.left_inv a, ← e.left_inv b]; exact congrArg e.invFun h
end Equiv

/-! ### Algebra (`Algebra/Group/Defs.lean`, `Algebra/Ring/Defs.lean`, `Algebra/Field/Defs.lean`) -/

def IsLeftRegular [Mul M] (a : M) : Prop := ∀ ⦃b c : M⦄, a * b = a * c → b = c
def IsRightRegular [Mul M] (a : M) : Prop := ∀ ⦃b c : M⦄, b * a = c * a → b = c

class Nontrivial (α : Type u) : Prop where
  exists_pair_ne : ∃ x y : α, x ≠ y

class Semigroup (G : Type u) extends Mul G where
  protected mul_assoc : ∀ a b c : G, a * b * c = a * (b * c)

class AddSemigroup (G : Type u) extends Add G where
  protected add_assoc : ∀ a b c : G, a + b + c = a + (b + c)

class CommMagma (G : Type u) extends Mul G where
  protected mul_comm : ∀ a b : G, a * b = b * a

class AddCommMagma (G : Type u) extends Add G where
  protected add_comm : ∀ a b : G, a + b = b + a

class CommSemigroup (G : Type u) extends Semigroup G, CommMagma G
class AddCommSemigroup (G : Type u) extends AddSemigroup G, AddCommMagma G

class IsLeftCancelMul (G : Type u) [Mul G] : Prop where
  protected mul_left_cancel : ∀ a : G, IsLeftRegular a

class MulOneClass (M : Type u) extends One M, Mul M where
  protected one_mul : ∀ a : M, 1 * a = a
  protected mul_one : ∀ a : M, a * 1 = a

class AddZeroClass (M : Type u) extends Zero M, Add M where
  protected zero_add : ∀ a : M, 0 + a = a
  protected add_zero : ∀ a : M, a + 0 = a

def npowRec [One M] [Mul M] : Nat → M → M
  | 0, _ => 1
  | n + 1, a => npowRec n a * a

def nsmulRec [Zero M] [Add M] : Nat → M → M
  | 0, _ => 0
  | n + 1, a => nsmulRec n a + a

class Monoid (M : Type u) extends Semigroup M, MulOneClass M where
  protected npow : Nat → M → M := npowRec
  protected npow_zero : ∀ x, npow 0 x = 1 := by intros; rfl
  protected npow_succ : ∀ (n : Nat) (x), npow (n + 1) x = npow n x * x := by intros; rfl

instance Monoid.toNatPow [Monoid M] : Pow M Nat := ⟨fun x n => Monoid.npow n x⟩

class AddMonoid (M : Type u) extends AddSemigroup M, AddZeroClass M where
  protected nsmul : Nat → M → M := nsmulRec
  protected nsmul_zero : ∀ x, nsmul 0 x = 0 := by intros; rfl
  protected nsmul_succ : ∀ (n : Nat) (x), nsmul (n + 1) x = nsmul n x + x := by intros; rfl

class CommMonoid (M : Type u) extends Monoid M, CommSemigroup M
class AddCommMonoid (M : Type u) extends AddMonoid M, AddCommSemigroup M

def zpowRec [One G] [Mul G] [Inv G] (npow : Nat → G → G := npowRec) : Int → G → G
  | Int.ofNat n, a => npow n a
  | Int.negSucc n, a => (npow n.succ a)⁻¹

def DivInvMonoid.div' [Monoid G] [Inv G] (a b : G) : G := a * b⁻¹

class DivInvMonoid (G : Type u) extends Monoid G, Inv G, Div G where
  protected div := DivInvMonoid.div'
  protected div_eq_mul_inv : ∀ a b : G, a / b = a * b⁻¹ := by intros; rfl
  protected zpow : Int → G → G := zpowRec npowRec
  protected zpow_zero' : ∀ a : G, zpow 0 a = 1 := by intros; rfl
  protected zpow_succ' (n : Nat) (a : G) : zpow (n.succ : Nat) a = zpow n a * a := by
    intros; rfl
  protected zpow_neg' (n : Nat) (a : G) : zpow (Int.negSucc n) a = (zpow (n.succ : Nat) a)⁻¹ := by
    intros; rfl

class Group (G : Type u) extends DivInvMonoid G where
  protected inv_mul_cancel : ∀ a : G, a⁻¹ * a = 1

class CommGroup (G : Type u) extends Group G, CommMonoid G

def zsmulRec [Zero G] [Add G] [Neg G] (nsmul : Nat → G → G := nsmulRec) : Int → G → G
  | Int.ofNat n, a => nsmul n a
  | Int.negSucc n, a => -nsmul n.succ a

def SubNegMonoid.sub' [AddMonoid G] [Neg G] (a b : G) : G := a + -b

class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G where
  protected sub := SubNegMonoid.sub'
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl
  protected zsmul : Int → G → G := zsmulRec
  protected zsmul_zero' : ∀ a : G, zsmul 0 a = 0 := by intros; rfl
  protected zsmul_succ' (n : Nat) (a : G) : zsmul (n.succ : Nat) a = zsmul n a + a := by
    intros; rfl
  protected zsmul_neg' (n : Nat) (a : G) : zsmul (Int.negSucc n) a = -zsmul (n.succ : Nat) a := by
    intros; rfl

class AddGroup (A : Type u) extends SubNegMonoid A where
  protected neg_add_cancel : ∀ a : A, -a + a = 0

class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

class AddMonoidWithOne (R : Type u) extends NatCast R, AddMonoid R, One R where
  natCast_zero : natCast 0 = 0
  natCast_succ : ∀ n, natCast (n + 1) = natCast n + 1

class AddCommMonoidWithOne (R : Type u) extends AddMonoidWithOne R, AddCommMonoid R

class AddGroupWithOne (R : Type u) extends IntCast R, AddMonoidWithOne R, AddGroup R where
  intCast_ofNat : ∀ n : Nat, intCast (n : Int) = Nat.cast n
  intCast_negSucc : ∀ n : Nat, intCast (Int.negSucc n) = -Nat.cast (n + 1)

class MulZeroClass (M₀ : Type u) extends Mul M₀, Zero M₀ where
  protected zero_mul : ∀ a : M₀, 0 * a = 0
  protected mul_zero : ∀ a : M₀, a * 0 = 0

class NoZeroDivisors (M₀ : Type u) [Mul M₀] [Zero M₀] : Prop where
  eq_zero_or_eq_zero_of_mul_eq_zero : ∀ {a b : M₀}, a * b = 0 → a = 0 ∨ b = 0

class IsLeftCancelMulZero (M₀ : Type u) [Mul M₀] [Zero M₀] : Prop where
  protected mul_left_cancel_of_ne_zero : ∀ {a : M₀}, a ≠ 0 → IsLeftRegular a

class IsRightCancelMulZero (M₀ : Type u) [Mul M₀] [Zero M₀] : Prop where
  protected mul_right_cancel_of_ne_zero : ∀ {a : M₀}, a ≠ 0 → IsRightRegular a

class IsCancelMulZero (M₀ : Type u) [Mul M₀] [Zero M₀] : Prop
  extends IsLeftCancelMulZero M₀, IsRightCancelMulZero M₀

class SemigroupWithZero (S₀ : Type u) extends Semigroup S₀, MulZeroClass S₀
class MulZeroOneClass (M₀ : Type u) extends MulOneClass M₀, MulZeroClass M₀
class MonoidWithZero (M₀ : Type u) extends Monoid M₀, MulZeroOneClass M₀, SemigroupWithZero M₀
class CommMonoidWithZero (M₀ : Type u) extends CommMonoid M₀, MonoidWithZero M₀

class GroupWithZero (G₀ : Type u) extends MonoidWithZero G₀, DivInvMonoid G₀, Nontrivial G₀ where
  protected inv_zero : (0 : G₀)⁻¹ = 0
  protected mul_inv_cancel (a : G₀) : a ≠ 0 → a * a⁻¹ = 1

class CommGroupWithZero (G₀ : Type u) extends CommMonoidWithZero G₀, GroupWithZero G₀

class Distrib (R : Type u) extends Mul R, Add R where
  protected left_distrib : ∀ a b c : R, a * (b + c) = a * b + a * c
  protected right_distrib : ∀ a b c : R, (a + b) * c = a * c + b * c

class NonUnitalNonAssocSemiring (α : Type u) extends AddCommMonoid α, Distrib α, MulZeroClass α
class NonUnitalSemiring (α : Type u) extends NonUnitalNonAssocSemiring α, SemigroupWithZero α
class NonAssocSemiring (α : Type u) extends NonUnitalNonAssocSemiring α, MulZeroOneClass α,
    AddCommMonoidWithOne α
class Semiring (α : Type u) extends NonUnitalSemiring α, NonAssocSemiring α, MonoidWithZero α
class Ring (R : Type u) extends Semiring R, AddCommGroup R, AddGroupWithOne R
class CommSemiring (R : Type u) extends Semiring R, CommMonoid R
class CommRing (α : Type u) extends Ring α, CommMonoid α

class IsDomain (α : Type u) [Semiring α] : Prop extends IsCancelMulZero α, Nontrivial α

class RatCast (K : Type u) where
  protected ratCast : Rat → K

def qsmulRec [Mul K] (coe : Rat → K) (a : Rat) (x : K) : K := coe a * x

class DivisionRing (K : Type u) extends Ring K, DivInvMonoid K, Nontrivial K, RatCast K where
  protected mul_inv_cancel : ∀ a : K, a ≠ 0 → a * a⁻¹ = 1
  protected inv_zero : (0 : K)⁻¹ = 0
  protected ratCast_def (q : Rat) : (RatCast.ratCast q : K) = (q.num : K) / (q.den : K)
  protected qsmul : Rat → K → K := qsmulRec RatCast.ratCast
  protected qsmul_def (a : Rat) (x : K) : qsmul a x = RatCast.ratCast a * x := by intros; rfl

class Field (K : Type u) extends CommRing K, DivisionRing K

/-! ### Characteristic (`Algebra/CharP/Defs.lean`, `Algebra/CharP/Lemmas.lean`) -/

class CharZero (R : Type u) [AddMonoidWithOne R] : Prop where
  cast_injective : ∀ {m n : Nat}, (m : R) = n → m = n

class CharP (R : Type u) [AddMonoidWithOne R] (p : Nat) : Prop where
  cast_eq_zero_iff' : ∀ x : Nat, (x : R) = 0 ↔ p ∣ x

/-- An inductive predicate with two constructors, not a structure. -/
class inductive ExpChar (R : Type u) [AddMonoidWithOne R] : Nat → Prop
  | zero [CharZero R] : ExpChar R 1
  | prime {q : Nat} (hprime : 2 ≤ q) [hchar : CharP R q] : ExpChar R q

/-! ### Actions (`Algebra/Group/Action/Defs.lean`, `Algebra/GroupWithZero/Action/Defs.lean`,
`Algebra/Module/Defs.lean`) -/

class MulAction (α : Type u) (β : Type v) [Monoid α] extends SMul α β where
  protected one_smul : ∀ b : β, (1 : α) • b = b
  protected mul_smul : ∀ (x y : α) (b : β), (x * y) • b = x • y • b

class SMulCommClass (M : Type u) (N : Type v) (α : Type w) [SMul M α] [SMul N α] : Prop where
  smul_comm : ∀ (m : M) (n : N) (a : α), m • n • a = n • m • a

class IsScalarTower (M : Type u) (N : Type v) (α : Type w) [SMul M N] [SMul N α] [SMul M α] :
    Prop where
  smul_assoc : ∀ (x : M) (y : N) (z : α), (x • y) • z = x • y • z

class SMulZeroClass (M : Type u) (A : Type v) [Zero A] extends SMul M A where
  smul_zero : ∀ a : M, a • (0 : A) = 0

class SMulWithZero (R : Type u) (M : Type v) [Zero R] [Zero M] extends SMulZeroClass R M where
  zero_smul : ∀ m : M, (0 : R) • m = 0

class DistribSMul (M : Type u) (A : Type v) [AddZeroClass A] extends SMulZeroClass M A where
  smul_add : ∀ (a : M) (x y : A), a • (x + y) = a • x + a • y

class DistribMulAction (M : Type u) (A : Type v) [Monoid M] [AddMonoid A] extends MulAction M A where
  smul_zero : ∀ a : M, a • (0 : A) = 0
  smul_add : ∀ (a : M) (x y : A), a • (x + y) = a • x + a • y

class MulActionWithZero (R : Type u) (M : Type v) [MonoidWithZero R] [Zero M]
    extends MulAction R M where
  smul_zero : ∀ r : R, r • (0 : M) = 0
  zero_smul : ∀ m : M, (0 : R) • m = 0

class Module (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M] extends
    DistribMulAction R M where
  protected add_smul : ∀ (r s : R) (x : M), (r + s) • x = r • x + s • x
  protected zero_smul : ∀ x : M, (0 : R) • x = 0

/-! ### Order (`Order/Defs/*.lean`, `Order/Lattice.lean`, `Order/Bounds/Defs.lean`,
`Order/ConditionallyCompleteLattice/Defs.lean`) -/

class Preorder (α : Type u) extends LE α, LT α where
  le_refl : ∀ a : α, a ≤ a
  le_trans : ∀ a b c : α, a ≤ b → b ≤ c → a ≤ c
  lt := fun a b => a ≤ b ∧ ¬b ≤ a
  lt_iff_le_not_ge : ∀ a b : α, a < b ↔ a ≤ b ∧ ¬b ≤ a := by intros; rfl

class PartialOrder (α : Type u) extends Preorder α where
  le_antisymm : ∀ a b : α, a ≤ b → b ≤ a → a = b

def compareOfLessAndEq' [LT α] [DecidableEq α] [DecidableLT α] (a b : α) : Ordering :=
  if a < b then .lt else if a = b then .eq else .gt

class LinearOrder (α : Type u) extends PartialOrder α, Min α, Max α, Ord α where
  le_total (a b : α) : a ≤ b ∨ b ≤ a
  toDecidableLE : DecidableLE α
  toDecidableEq : DecidableEq α
  toDecidableLT : DecidableLT α
  min := fun a b => if a ≤ b then a else b
  max := fun a b => if a ≤ b then b else a
  min_def : ∀ a b, min a b = if a ≤ b then a else b := by intros; rfl
  max_def : ∀ a b, max a b = if a ≤ b then b else a := by intros; rfl
  compare a b := compareOfLessAndEq' a b
  compare_eq_compareOfLessAndEq : ∀ a b, compare a b = compareOfLessAndEq' a b := by
    intros; rfl

attribute [instance_reducible, instance] LinearOrder.toDecidableLE LinearOrder.toDecidableEq
  LinearOrder.toDecidableLT

class SemilatticeSup (α : Type u) extends PartialOrder α where
  sup : α → α → α
  le_sup_left : ∀ a b : α, a ≤ sup a b
  le_sup_right : ∀ a b : α, b ≤ sup a b
  sup_le : ∀ a b c : α, a ≤ c → b ≤ c → sup a b ≤ c

class SemilatticeInf (α : Type u) extends PartialOrder α where
  inf : α → α → α
  inf_le_left : ∀ a b : α, inf a b ≤ a
  inf_le_right : ∀ a b : α, inf a b ≤ b
  le_inf : ∀ a b c : α, a ≤ b → a ≤ c → a ≤ inf b c

class Lattice (α : Type u) extends SemilatticeSup α, SemilatticeInf α

def upperBounds [LE α] (s : Set α) : Set α := Set.ofPred fun x => ∀ ⦃a⦄, a ∈ s → a ≤ x
def lowerBounds [LE α] (s : Set α) : Set α := Set.ofPred fun x => ∀ ⦃a⦄, a ∈ s → x ≤ a
def IsLeast [LE α] (s : Set α) (a : α) : Prop := a ∈ s ∧ a ∈ lowerBounds s
def IsGreatest [LE α] (s : Set α) (a : α) : Prop := a ∈ s ∧ a ∈ upperBounds s
def IsLUB [LE α] (s : Set α) : α → Prop := IsLeast (upperBounds s)
def IsGLB [LE α] (s : Set α) : α → Prop := IsGreatest (lowerBounds s)
def BddAbove [LE α] (s : Set α) : Prop := (upperBounds s).Nonempty
def BddBelow [LE α] (s : Set α) : Prop := (lowerBounds s).Nonempty

class SupSet (α : Type u) where
  sSup : Set α → α
class InfSet (α : Type u) where
  sInf : Set α → α
export SupSet (sSup)
export InfSet (sInf)

class OrderSupSet (α : Type u) [LE α] extends SupSet α where
  protected isLUB_sSup_of_isLUB s a : IsLUB s a → IsLUB s (sSup s)
class OrderInfSet (α : Type u) [LE α] extends InfSet α where
  protected isGLB_sInf_of_isGLB s a : IsGLB s a → IsGLB s (sInf s)

class ConditionallyCompleteLattice (α : Type u) extends Lattice α, OrderSupSet α, OrderInfSet α where
  exists_isLUB_of_nonempty_bddAbove : ∀ s : Set α, s.Nonempty → BddAbove s → ∃ a, IsLUB s a
  exists_isGLB_of_nonempty_bddBelow : ∀ s : Set α, s.Nonempty → BddBelow s → ∃ a, IsGLB s a

class ConditionallyCompleteLinearOrder (α : Type u)
    extends ConditionallyCompleteLattice α, Ord α where
  le_total (a b : α) : a ≤ b ∨ b ≤ a
  toDecidableLE : DecidableLE α
  csSup_of_not_bddAbove : ∀ s, ¬BddAbove s → sSup s = sSup (Set.empty : Set α)
  csInf_of_not_bddBelow : ∀ s, ¬BddBelow s → sInf s = sInf (Set.empty : Set α)

attribute [instance_reducible, instance] ConditionallyCompleteLinearOrder.toDecidableLE

theorem le_refl [Preorder α] (a : α) : a ≤ a := Preorder.le_refl a
theorem le_trans [Preorder α] {a b c : α} : a ≤ b → b ≤ c → a ≤ c := Preorder.le_trans a b c
theorem le_antisymm [PartialOrder α] {a b : α} : a ≤ b → b ≤ a → a = b :=
  PartialOrder.le_antisymm a b
theorem le_total [LinearOrder α] (a b : α) : a ≤ b ∨ b ≤ a := LinearOrder.le_total a b
theorem max_def' [LinearOrder α] (a b : α) : max a b = if b ≤ a then a else b := by
  rw [LinearOrder.max_def]
  by_cases h₁ : a ≤ b <;> by_cases h₂ : b ≤ a <;> simp [h₁, h₂]
  · exact le_antisymm h₂ h₁
  · exact absurd ((le_total a b).resolve_left h₁) h₂
theorem min_def' [LinearOrder α] (a b : α) : min a b = if b ≤ a then b else a := by
  rw [LinearOrder.min_def]
  by_cases h₁ : a ≤ b <;> by_cases h₂ : b ≤ a <;> simp [h₁, h₂]
  · exact le_antisymm h₁ h₂
  · exact absurd ((le_total a b).resolve_left h₁) h₂
theorem IsGLB.isGLB_sInf [Preorder α] [OrderInfSet α] {s : Set α} {a : α} (h : IsGLB s a) :
    IsGLB s (sInf s) := OrderInfSet.isGLB_sInf_of_isGLB s a h
theorem IsLUB.isLUB_sSup [Preorder α] [OrderSupSet α] {s : Set α} {a : α} (h : IsLUB s a) :
    IsLUB s (sSup s) := OrderSupSet.isLUB_sSup_of_isLUB s a h

/-! ### Topology, uniformity, metric, measurability (`Topology/Defs/Basic.lean`,
`Topology/UniformSpace/Defs.lean`, `Topology/MetricSpace/Pseudo/Defs.lean`, …) -/

class TopologicalSpace (X : Type u) where
  protected IsOpen : Set X → Prop
  protected isOpen_univ : IsOpen Set.univ
  protected isOpen_inter : ∀ s t, IsOpen s → IsOpen t → IsOpen (s ∩ t)
  protected isOpen_sUnion : ∀ s : Set (Set X), (∀ t, t ∈ s → IsOpen t) → IsOpen (⋃₀ s)

def IsOpen [TopologicalSpace X] (s : Set X) : Prop := TopologicalSpace.IsOpen s

class DiscreteTopology (X : Type u) [TopologicalSpace X] : Prop where
  isOpen_all : ∀ s : Set X, IsOpen s

def Continuous [TopologicalSpace X] [TopologicalSpace Y] (f : X → Y) : Prop :=
  ∀ s : Set Y, IsOpen s → IsOpen (f ⁻¹' s)

/-- A mixin with a countability condition, reduced to a predicate on the open sets. -/
class SecondCountableTopology (X : Type u) [TopologicalSpace X] : Prop where
  is_open_generated_countable : ∃ b : Nat → Set X, ∀ n, IsOpen (b n)

class ContinuousInv (G : Type u) [TopologicalSpace G] [Inv G] : Prop where
  continuous_inv : Continuous fun a : G => a⁻¹

class ContinuousConstSMul (Γ : Type u) (T : Type v) [TopologicalSpace T] [SMul Γ T] : Prop where
  continuous_const_smul : ∀ γ : Γ, Continuous fun x : T => γ • x

/-- The filter structure, reduced to the sets and one law. -/
structure Filter (α : Type u) where
  sets : Set (Set α)
  univ_sets : Set.univ ∈ sets

class UniformSpace (α : Type u) extends TopologicalSpace α where
  uniformity : Filter (α × α)
  uniformity_refl : ∀ s, s ∈ uniformity.sets → ∀ x : α, (x, x) ∈ s

/-- Distances in `Nat`, so that no real numbers are necessary. -/
class Dist (α : Type u) where
  dist : α → α → Nat
class EDist (α : Type u) where
  edist : α → α → Nat
export Dist (dist)
export EDist (edist)

@[instance_reducible] def UniformSpace.ofDist (dist : α → α → Nat) : UniformSpace α where
  IsOpen s := ∀ x, x ∈ s → ∃ ε, 0 < ε ∧ ∀ y, dist x y < ε → y ∈ s
  isOpen_univ _ _ := ⟨1, Nat.one_pos, fun _ _ => trivial⟩
  isOpen_inter s t hs ht x hx := by
    obtain ⟨ε₁, h₁, k₁⟩ := hs x hx.1
    obtain ⟨ε₂, h₂, k₂⟩ := ht x hx.2
    exact ⟨min ε₁ ε₂, Nat.lt_min.2 ⟨h₁, h₂⟩, fun y hy =>
      ⟨k₁ y (Nat.lt_of_lt_of_le hy (Nat.min_le_left ..)),
        k₂ y (Nat.lt_of_lt_of_le hy (Nat.min_le_right ..))⟩⟩
  isOpen_sUnion S h x := fun ⟨t, ht, hx⟩ => by
    obtain ⟨ε, hε, k⟩ := h t ht x hx
    exact ⟨ε, hε, fun y hy => ⟨t, ht, k y hy⟩⟩
  uniformity := ⟨Set.ofPred fun s => ∀ x y, x = y → (x, y) ∈ s, fun _ _ _ => trivial⟩
  uniformity_refl _ hs x := hs x x rfl

class Bornology (α : Type u) where
  cobounded : Filter α
  le_cofinite : ∀ s, s ∈ cobounded.sets → Set.univ ∈ cobounded.sets

class PseudoMetricSpace (α : Type u) extends Dist α where
  dist_self : ∀ x : α, dist x x = 0
  dist_comm : ∀ x y : α, dist x y = dist y x
  edist : α → α → Nat := fun x y => dist x y
  edist_dist : ∀ x y : α, edist x y = dist x y := by intros; rfl
  toUniformSpace : UniformSpace α := .ofDist dist
  uniformity_dist : toUniformSpace.uniformity = (UniformSpace.ofDist dist).uniformity := by
    intros; rfl

attribute [instance_reducible, instance] PseudoMetricSpace.toUniformSpace

class MetricSpace (α : Type u) extends PseudoMetricSpace α where
  eq_of_dist_eq_zero : ∀ {x y : α}, dist x y = 0 → x = y

class Norm (E : Type u) where
  norm : E → Nat

class SeminormedAddGroup (E : Type u) extends Norm E, AddGroup E, PseudoMetricSpace E where
  dist := fun x y => Norm.norm (-x + y)
  dist_eq : ∀ x y, dist x y = Norm.norm (-x + y) := by intros; rfl

class MeasurableSpace (α : Type u) where
  MeasurableSet' : Set α → Prop
  measurableSet_empty : MeasurableSet' Set.empty
  measurableSet_compl : ∀ s, MeasurableSet' s → MeasurableSet' (Set.compl s)
  measurableSet_iUnion : ∀ f : Nat → Set α, (∀ i, MeasurableSet' (f i)) →
    MeasurableSet' (Set.ofPred fun a => ∃ i, a ∈ f i)

/-! ## 2. `OrderDual` (`Mathlib/Order/OrderDual.lean`) -/

-- Mathlib/Order/OrderDual.lean: OrderDual
structure +defeq OrderDual (α : Type u) where
  toDual' ::
  ofDual' : α

notation:max α "ᵒᵈ" => OrderDual α

namespace OrderDual

-- Mathlib/Order/OrderDual.lean: OrderDual.toDual, OrderDual.ofDual
@[implicit_reducible] def toDual : α ≃ αᵒᵈ := ⟨toDual', ofDual', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible] def ofDual : αᵒᵈ ≃ α := toDual.symm

-- Mathlib/Order/OrderDual.lean: instNonempty, instSubsingleton
instance (α : Type u) [Nonempty α] : Nonempty αᵒᵈ := via_inst (Nonempty α)
instance (α : Type u) [Subsingleton α] : Subsingleton αᵒᵈ := via_inst (Subsingleton α)

-- Mathlib/Order/OrderDual.lean: instLE, instLT, instOrd, instMax (with `to_dual`: instMin)
instance (α : Type u) [h : LE α] : LE αᵒᵈ := ⟨fun a b => h.le b.ofDual' a.ofDual'⟩
instance (α : Type u) [h : LT α] : LT αᵒᵈ := ⟨fun a b => h.lt b.ofDual' a.ofDual'⟩
instance (α : Type u) [h : Ord α] : Ord αᵒᵈ := ⟨fun a b => h.compare b.ofDual' a.ofDual'⟩
instance (α : Type u) [h : Min α] : Max αᵒᵈ := ⟨fun a b => toDual' (h.min a.ofDual' b.ofDual')⟩
instance (α : Type u) [h : Max α] : Min αᵒᵈ := ⟨fun a b => toDual' (h.max a.ofDual' b.ofDual')⟩

-- Mathlib/Order/OrderDual.lean: instPreorder, instPartialOrder
instance (α : Type u) [Preorder α] : Preorder αᵒᵈ where
  le_refl _ := le_refl (α := α) _
  le_trans _ _ _ hab hbc := le_trans (α := α) hbc hab
  lt_iff_le_not_ge _ _ := Preorder.lt_iff_le_not_ge (α := α) _ _

instance (α : Type u) [PartialOrder α] : PartialOrder αᵒᵈ where
  le_antisymm a b hab hba := congrArg toDual' (@le_antisymm α _ a.ofDual' b.ofDual' hba hab)

-- Mathlib/Order/OrderDual.lean: instDecidableEq, instDecidableLT, instDecidableLE
instance (α : Type u) [DecidableEq α] : DecidableEq αᵒᵈ := via_inst (DecidableEq α)
instance (α : Type u) [LT α] [h : DecidableLT α] : DecidableLT αᵒᵈ :=
  fun a b => h b.ofDual' a.ofDual'
instance (α : Type u) [LE α] [h : DecidableLE α] : DecidableLE αᵒᵈ :=
  fun a b => h b.ofDual' a.ofDual'

-- Mathlib/Order/OrderDual.lean: instLinearOrder
instance (α : Type u) [LinearOrder α] : LinearOrder αᵒᵈ where
  le_total a b := le_total (α := α) b.ofDual' a.ofDual'
  min_def a b := by
    change toDual' (max a.ofDual' b.ofDual') = _
    rw [max_def' (α := α), apply_ite toDual']
    rfl
  max_def a b := by
    change toDual' (min a.ofDual' b.ofDual') = _
    rw [min_def' (α := α), apply_ite toDual']
    rfl
  toDecidableLE := inferInstance
  toDecidableLT := inferInstance
  toDecidableEq := inferInstance
  compare_eq_compareOfLessAndEq a b := by
    have e : (a = b) = (b.ofDual' = a.ofDual') :=
      propext ⟨fun h => h ▸ rfl, fun h => congrArg toDual' h.symm⟩
    simp only [compare, LinearOrder.compare_eq_compareOfLessAndEq, compareOfLessAndEq', e]
    rfl

-- Mathlib/Order/OrderDual.lean: instInhabited, instNontrivial, instUnique
instance [Inhabited α] : Inhabited αᵒᵈ := via_inst (Inhabited α)
instance [Nontrivial α] : Nontrivial αᵒᵈ := via_inst (Nontrivial α)

-- Mathlib/Order/OrderDual.lean: Preorder.dual_dual (restated: the instances are not equal)
theorem _root_.Mini.Preorder.dual_dual (α : Type u) [H : Preorder α] :
    (instPreorder αᵒᵈ).le = fun a b => H.le (ofDual (ofDual a)) (ofDual (ofDual b)) :=
  rfl

-- Mathlib/Order/OrderDual.lean: OrderDual.ext (was `h`, now injectivity)
theorem ext {a b : αᵒᵈ} (h : ofDual a = ofDual b) : a = b := ofDual.injective h

theorem toDual_inj {a b : α} : toDual a = toDual b ↔ a = b :=
  ⟨toDual.injective, congrArg toDual⟩

-- Mathlib/Order/OrderDual.lean: toDual_le_toDual (stays `Iff.rfl`, because the elaborator
-- reduces `ofDual' (toDual' a)` to `a`)
theorem toDual_le_toDual [LE α] {a b : α} : toDual a ≤ toDual b ↔ b ≤ a := .rfl
theorem toDual_lt_toDual [LT α] {a b : α} : toDual a < toDual b ↔ b < a := .rfl

-- Mathlib/Order/OrderDual.lean: OrderDual.rec. A `structure +defeq` has no recursor, so the
-- name `OrderDual.rec` is free for this custom eliminator.
@[elab_as_elim, cases_eliminator, induction_eliminator]
protected def rec {motive : αᵒᵈ → Sort w} (toDual : ∀ a : α, motive (toDual a)) :
    ∀ a : αᵒᵈ, motive a := fun a => toDual (ofDual a)

example [Preorder α] (a : αᵒᵈ) : a ≤ a := by
  cases a with
  | toDual a => exact le_refl (α := α) a

-- Mathlib/Order/OrderDual.lean: OrderDual.forall, OrderDual.exists (were `Iff.rfl`)
protected theorem «forall» {p : αᵒᵈ → Prop} : (∀ a, p a) ↔ ∀ a, p (toDual a) :=
  ⟨fun h _ => h _, fun h a => h (ofDual a)⟩
protected theorem «exists» {p : αᵒᵈ → Prop} : (∃ a, p a) ↔ ∃ a, p (toDual a) :=
  ⟨fun ⟨a, ha⟩ => ⟨ofDual a, ha⟩, fun ⟨a, ha⟩ => ⟨toDual a, ha⟩⟩

end OrderDual

open OrderDual

-- Mathlib/Order/Lattice.lean: OrderDual.instSemilatticeSup (with `to_dual`: instSemilatticeInf)
instance OrderDual.instSemilatticeSup (α : Type u) [h : SemilatticeInf α] : SemilatticeSup αᵒᵈ where
  sup a b := toDual' (h.inf a.ofDual' b.ofDual')
  le_sup_left a b := h.inf_le_left a.ofDual' b.ofDual'
  le_sup_right a b := h.inf_le_right a.ofDual' b.ofDual'
  sup_le _ _ _ hac hbc := h.le_inf _ _ _ hac hbc

instance OrderDual.instSemilatticeInf (α : Type u) [h : SemilatticeSup α] : SemilatticeInf αᵒᵈ where
  inf a b := toDual' (h.sup a.ofDual' b.ofDual')
  inf_le_left a b := h.le_sup_left a.ofDual' b.ofDual'
  inf_le_right a b := h.le_sup_right a.ofDual' b.ofDual'
  le_inf _ _ _ hac hbc := h.sup_le _ _ _ hac hbc

instance OrderDual.instLattice (α : Type u) [Lattice α] : Lattice αᵒᵈ :=
  { OrderDual.instSemilatticeSup α, OrderDual.instSemilatticeInf α with }

-- Mathlib/Order/Lattice.lean: SemilatticeSup.dual_dual (restated, `rfl`)
theorem SemilatticeSup.dual_dual (α : Type u) [H : SemilatticeSup α] :
    (OrderDual.instSemilatticeSup αᵒᵈ).sup = fun a b =>
      toDual (toDual (H.sup (ofDual (ofDual a)) (ofDual (ofDual b)))) :=
  rfl

-- Mathlib/Order/CompleteLattice/Defs.lean: OrderDual.supSet (with `to_dual`: infSet)
instance OrderDual.supSet (α : Type u) [h : InfSet α] : SupSet αᵒᵈ :=
  ⟨fun s => toDual' (h.sInf (⇑toDual ⁻¹' s))⟩
instance OrderDual.infSet (α : Type u) [h : SupSet α] : InfSet αᵒᵈ :=
  ⟨fun s => toDual' (h.sSup (⇑toDual ⁻¹' s))⟩

-- Mathlib/Order/CompleteLattice/Defs.lean: OrderDual.orderSupSet. The source is a lemma about
-- `α`, the target is the proof field about `αᵒᵈ`: the solver unseals `OrderDual`.
instance OrderDual.orderSupSet (α : Type u) [Preorder α] [OrderInfSet α] : OrderSupSet αᵒᵈ where
  isLUB_sSup_of_isLUB := convert% @IsGLB.isGLB_sInf α _ _

instance OrderDual.orderInfSet (α : Type u) [Preorder α] [OrderSupSet α] : OrderInfSet αᵒᵈ where
  isGLB_sInf_of_isGLB := convert% @IsLUB.isLUB_sSup α _ _

-- Before the migration the proof field was the lemma itself.
expect_failure "Type mismatch" in
instance (α : Type u) [Preorder α] [OrderInfSet α] : OrderSupSet αᵒᵈ where
  isLUB_sSup_of_isLUB _ _ := IsGLB.isGLB_sInf (α := α)

-- Mathlib/Order/ConditionallyCompleteLattice/Basic.lean:
-- OrderDual.instConditionallyCompleteLattice
instance OrderDual.instConditionallyCompleteLattice (α : Type u) [ConditionallyCompleteLattice α] :
    ConditionallyCompleteLattice αᵒᵈ where
  exists_isLUB_of_nonempty_bddAbove :=
    convert% ConditionallyCompleteLattice.exists_isGLB_of_nonempty_bddBelow (α := α)
  exists_isGLB_of_nonempty_bddBelow :=
    convert% ConditionallyCompleteLattice.exists_isLUB_of_nonempty_bddAbove (α := α)

-- Mathlib/Order/ConditionallyCompleteLattice/Basic.lean: instConditionallyCompleteLinearOrder
instance (α : Type u) [ConditionallyCompleteLinearOrder α] :
    ConditionallyCompleteLinearOrder αᵒᵈ where
  csSup_of_not_bddAbove := convert% ConditionallyCompleteLinearOrder.csInf_of_not_bddBelow (α := α)
  csInf_of_not_bddBelow := convert% ConditionallyCompleteLinearOrder.csSup_of_not_bddAbove (α := α)
  le_total a b := ConditionallyCompleteLinearOrder.le_total (α := α) b.ofDual' a.ofDual'
  toDecidableLE := inferInstance

-- Mathlib/Order/OrderDual.lean: OrderDual.denselyOrdered. Mathlib proves it by hand; `convert%`
-- proves it from a function that swaps the arguments.
class DenselyOrdered (α : Type u) [LT α] : Prop where
  dense : ∀ a₁ a₂ : α, a₁ < a₂ → ∃ a, a₁ < a ∧ a < a₂

instance OrderDual.denselyOrdered (α : Type u) [LT α] [h : DenselyOrdered α] :
    DenselyOrdered αᵒᵈ :=
  ⟨convert% fun (a b : α) (hab : b < a) => (h.dense b a hab).imp fun _ hc => And.intro hc.2 hc.1⟩

-- The dual order swaps the arguments of `<`, so the field `dense` of the source is not
-- definitionally equal to the field of the target.
expect_failure "cannot convert in field `dense`" in
instance (α : Type u) [LT α] [DenselyOrdered α] : DenselyOrdered αᵒᵈ :=
  via_inst (DenselyOrdered α)

-- With the field given by hand, `via_inst` succeeds.
example (α : Type u) [LT α] [DenselyOrdered α] : DenselyOrdered αᵒᵈ :=
  via_inst (DenselyOrdered α) {
    dense := convert% fun (a b : α) (hab : b < a) =>
      (DenselyOrdered.dense b a hab).imp fun _ hc => And.intro hc.2 hc.1
  }

/-! ## 3. Instances by `via_inst` -/

namespace OrderDual

/-! ### `Mathlib/Algebra/Order/Group/Synonym.lean` (the additive copies come from `to_additive`) -/

-- Mathlib/Algebra/Order/Group/Synonym.lean: OrderDual.instOne, instMul, instInv, instDiv
instance [One α] : One αᵒᵈ := via_inst (One α)
instance [Mul α] : Mul αᵒᵈ := via_inst (Mul α)
instance [Inv α] : Inv αᵒᵈ := via_inst (Inv α)
instance [Div α] : Div αᵒᵈ := via_inst (Div α)
instance [Zero α] : Zero αᵒᵈ := via_inst (Zero α)
instance [Add α] : Add αᵒᵈ := via_inst (Add α)
instance [Neg α] : Neg αᵒᵈ := via_inst (Neg α)
instance [Sub α] : Sub αᵒᵈ := via_inst (Sub α)

-- Mathlib/Algebra/Order/Group/Synonym.lean: OrderDual.instPow, instPow' and their `to_additive`
-- images OrderDual.instSMul, instSMul' (the wrapper in the base and in the exponent)
instance [Pow α β] : Pow αᵒᵈ β := via_inst (Pow α β)
instance [Pow α β] : Pow α βᵒᵈ := via_inst (Pow α β)
instance instSMul [SMul α β] : SMul α βᵒᵈ := via_inst (SMul α β)
instance instSMul' [SMul α β] : SMul αᵒᵈ β := via_inst (SMul α β)

-- Mathlib/Algebra/Order/Group/Synonym.lean: instSemigroup … instCommGroup
instance [Semigroup α] : Semigroup αᵒᵈ := via_inst (Semigroup α)
instance [CommSemigroup α] : CommSemigroup αᵒᵈ := via_inst (CommSemigroup α)
instance [Mul α] [IsLeftCancelMul α] : IsLeftCancelMul αᵒᵈ := via_inst (IsLeftCancelMul α)
instance [MulOneClass α] : MulOneClass αᵒᵈ := via_inst (MulOneClass α)
instance [Monoid α] : Monoid αᵒᵈ := via_inst (Monoid α)
instance [CommMonoid α] : CommMonoid αᵒᵈ := via_inst (CommMonoid α)
instance [DivInvMonoid α] : DivInvMonoid αᵒᵈ := via_inst (DivInvMonoid α)
instance [Group α] : Group αᵒᵈ := via_inst (Group α)
instance [CommGroup α] : CommGroup αᵒᵈ := via_inst (CommGroup α)
instance [AddSemigroup α] : AddSemigroup αᵒᵈ := via_inst (AddSemigroup α)
instance [AddCommSemigroup α] : AddCommSemigroup αᵒᵈ := via_inst (AddCommSemigroup α)
instance [AddZeroClass α] : AddZeroClass αᵒᵈ := via_inst (AddZeroClass α)
instance [AddMonoid α] : AddMonoid αᵒᵈ := via_inst (AddMonoid α)
instance [AddCommMonoid α] : AddCommMonoid αᵒᵈ := via_inst (AddCommMonoid α)
instance [SubNegMonoid α] : SubNegMonoid αᵒᵈ := via_inst (SubNegMonoid α)
instance [AddGroup α] : AddGroup αᵒᵈ := via_inst (AddGroup α)
instance [AddCommGroup α] : AddCommGroup αᵒᵈ := via_inst (AddCommGroup α)

/-! ### `Mathlib/Algebra/Order/Ring/Synonym.lean` -/

-- Mathlib/Algebra/Order/Ring/Synonym.lean: instDistrib … instIsDomain
instance [Distrib R] : Distrib Rᵒᵈ := via_inst (Distrib R)
instance [NonUnitalNonAssocSemiring R] : NonUnitalNonAssocSemiring Rᵒᵈ :=
  via_inst (NonUnitalNonAssocSemiring R)
instance [NatCast R] : NatCast Rᵒᵈ := via_inst (NatCast R)
instance [IntCast R] : IntCast Rᵒᵈ := via_inst (IntCast R)
instance [AddMonoidWithOne R] : AddMonoidWithOne Rᵒᵈ := via_inst (AddMonoidWithOne R)
instance [AddCommMonoidWithOne R] : AddCommMonoidWithOne Rᵒᵈ := via_inst (AddCommMonoidWithOne R)
instance [AddGroupWithOne R] : AddGroupWithOne Rᵒᵈ := via_inst (AddGroupWithOne R)
instance [NonUnitalSemiring R] : NonUnitalSemiring Rᵒᵈ := via_inst (NonUnitalSemiring R)
instance [NonAssocSemiring R] : NonAssocSemiring Rᵒᵈ := via_inst (NonAssocSemiring R)
instance [Semiring R] : Semiring Rᵒᵈ := via_inst (Semiring R)
instance [CommSemiring R] : CommSemiring Rᵒᵈ := via_inst (CommSemiring R)
instance [Ring R] : Ring Rᵒᵈ := via_inst (Ring R)
instance [CommRing R] : CommRing Rᵒᵈ := via_inst (CommRing R)
-- The class argument of the target is `Ring.toSemiring` of the transported ring.
instance [Ring R] [IsDomain R] : IsDomain Rᵒᵈ := via_inst (IsDomain R)

/-! ### `Mathlib/Algebra/Order/GroupWithZero/Synonym.lean` -/

-- Mathlib/Algebra/Order/GroupWithZero/Synonym.lean: instMulZeroClass … instCommGroupWithZero
instance [MulZeroClass α] : MulZeroClass αᵒᵈ := via_inst (MulZeroClass α)
instance [MulZeroOneClass α] : MulZeroOneClass αᵒᵈ := via_inst (MulZeroOneClass α)
instance [Mul α] [Zero α] [NoZeroDivisors α] : NoZeroDivisors αᵒᵈ := via_inst (NoZeroDivisors α)
instance [SemigroupWithZero α] : SemigroupWithZero αᵒᵈ := via_inst (SemigroupWithZero α)
instance [MonoidWithZero α] : MonoidWithZero αᵒᵈ := via_inst (MonoidWithZero α)
instance [Mul α] [Zero α] [IsLeftCancelMulZero α] : IsLeftCancelMulZero αᵒᵈ :=
  via_inst (IsLeftCancelMulZero α)
instance [Mul α] [Zero α] [IsRightCancelMulZero α] : IsRightCancelMulZero αᵒᵈ :=
  via_inst (IsRightCancelMulZero α)
-- Written with `where`: instance synthesis finds both parents.
instance [Mul α] [Zero α] [IsCancelMulZero α] : IsCancelMulZero αᵒᵈ where
instance [CommMonoidWithZero α] : CommMonoidWithZero αᵒᵈ := via_inst (CommMonoidWithZero α)
instance [GroupWithZero α] : GroupWithZero αᵒᵈ := via_inst (GroupWithZero α)
instance [CommGroupWithZero α] : CommGroupWithZero αᵒᵈ := via_inst (CommGroupWithZero α)

/-! ### `Mathlib/Algebra/Field/Basic.lean`, `Mathlib/Algebra/CharP/Synonym.lean` -/

-- Mathlib/Algebra/Field/Basic.lean: OrderDual.instRatCast … instField
instance [RatCast K] : RatCast Kᵒᵈ := via_inst (RatCast K)
instance [DivisionRing K] : DivisionRing Kᵒᵈ := via_inst (DivisionRing K)
instance [Field K] : Field Kᵒᵈ := via_inst (Field K)

-- Mathlib/Algebra/CharP/Synonym.lean: OrderDual.instCharZero, instCharP, instExpChar.
-- `ExpChar` is an inductive predicate, not a structure. The solver unseals `OrderDual` and uses
-- the source proof as it is.
instance [AddMonoidWithOne R] [CharZero R] : CharZero Rᵒᵈ := via_inst (CharZero R)
instance {p : Nat} [AddMonoidWithOne R] [CharP R p] : CharP Rᵒᵈ p := via_inst (CharP R p)
instance {p : Nat} [AddMonoidWithOne R] [ExpChar R p] : ExpChar Rᵒᵈ p := via_inst (ExpChar R p)

/-! ### Actions: `Algebra/Order/Group/Action/Synonym.lean`,
`Algebra/Order/GroupWithZero/Action/Synonym.lean`, `Algebra/Order/Module/Synonym.lean` -/

variable {N : Type v} {G₀ M₀ : Type u}

-- Mathlib/Algebra/Order/Group/Action/Synonym.lean: the wrapper on the acting monoid and on the
-- acted-on type
instance [Monoid M] [MulAction M α] : MulAction Mᵒᵈ α := via_inst (MulAction M α)
instance [Monoid M] [MulAction M α] : MulAction M αᵒᵈ := via_inst (MulAction M α)

-- Mathlib/Algebra/Order/Group/Action/Synonym.lean: Prop classes with three type arguments and
-- instance arguments; the wrapper is at each of the three positions in turn.
instance [SMul M α] [SMul N α] [SMulCommClass M N α] : SMulCommClass Mᵒᵈ N α :=
  via_inst (SMulCommClass M N α)
instance [SMul M α] [SMul N α] [SMulCommClass M N α] : SMulCommClass M Nᵒᵈ α :=
  via_inst (SMulCommClass M N α)
instance [SMul M α] [SMul N α] [SMulCommClass M N α] : SMulCommClass M N αᵒᵈ :=
  via_inst (SMulCommClass M N α)
instance [SMul M N] [SMul M α] [SMul N α] [IsScalarTower M N α] : IsScalarTower Mᵒᵈ N α :=
  via_inst (IsScalarTower M N α)
instance [SMul M N] [SMul M α] [SMul N α] [IsScalarTower M N α] : IsScalarTower M Nᵒᵈ α :=
  via_inst (IsScalarTower M N α)
instance [SMul M N] [SMul M α] [SMul N α] [IsScalarTower M N α] : IsScalarTower M N αᵒᵈ :=
  via_inst (IsScalarTower M N α)

-- Mathlib/Algebra/Order/GroupWithZero/Action/Synonym.lean
instance [Zero M₀] [SMulZeroClass G₀ M₀] : SMulZeroClass G₀ᵒᵈ M₀ := via_inst (SMulZeroClass G₀ M₀)
instance [Zero M₀] [SMulZeroClass G₀ M₀] : SMulZeroClass G₀ M₀ᵒᵈ := via_inst (SMulZeroClass G₀ M₀)
instance [Zero G₀] [Zero M₀] [SMulWithZero G₀ M₀] : SMulWithZero G₀ᵒᵈ M₀ :=
  via_inst (SMulWithZero G₀ M₀)
instance [Zero G₀] [Zero M₀] [SMulWithZero G₀ M₀] : SMulWithZero G₀ M₀ᵒᵈ :=
  via_inst (SMulWithZero G₀ M₀)
instance [AddZeroClass M₀] [DistribSMul G₀ M₀] : DistribSMul G₀ᵒᵈ M₀ := via_inst (DistribSMul G₀ M₀)
instance [AddZeroClass M₀] [DistribSMul G₀ M₀] : DistribSMul G₀ M₀ᵒᵈ := via_inst (DistribSMul G₀ M₀)
instance [Monoid G₀] [AddMonoid M₀] [DistribMulAction G₀ M₀] : DistribMulAction G₀ᵒᵈ M₀ :=
  via_inst (DistribMulAction G₀ M₀)
instance [Monoid G₀] [AddMonoid M₀] [DistribMulAction G₀ M₀] : DistribMulAction G₀ M₀ᵒᵈ :=
  via_inst (DistribMulAction G₀ M₀)
instance [MonoidWithZero G₀] [AddMonoid M₀] [MulActionWithZero G₀ M₀] :
    MulActionWithZero G₀ᵒᵈ M₀ := via_inst (MulActionWithZero G₀ M₀)
instance [MonoidWithZero G₀] [AddMonoid M₀] [MulActionWithZero G₀ M₀] :
    MulActionWithZero G₀ M₀ᵒᵈ := via_inst (MulActionWithZero G₀ M₀)

-- Mathlib/Algebra/Order/Module/Synonym.lean: instModule, instModule' (were written with `where`
-- and two proof fields)
instance instModule [Semiring α] [AddCommMonoid β] [Module α β] : Module αᵒᵈ β :=
  via_inst (Module α β)
instance instModule' [Semiring α] [AddCommMonoid β] [Module α β] : Module α βᵒᵈ :=
  via_inst (Module α β)

end OrderDual

/-! ### Topology, uniformity, metric, bornology, measurability, norm -/

section
variable {X : Type u} {E : Type u}

-- Mathlib/Topology/Constructions.lean: OrderDual.instTopologicalSpace (was `‹_›`). The proof
-- field `isOpen_sUnion` is about the preimage of `⋃₀`: the solver closes it by unsealing.
instance OrderDual.instTopologicalSpace [TopologicalSpace X] : TopologicalSpace Xᵒᵈ :=
  via_inst (TopologicalSpace X)

-- Mathlib/Topology/Constructions.lean: OrderDual.isOpen_preimage_toDual (stays `Iff.rfl`)
theorem OrderDual.isOpen_preimage_toDual [TopologicalSpace X] {s : Set Xᵒᵈ} :
    IsOpen (⇑toDual ⁻¹' s) ↔ IsOpen s := Iff.rfl

-- Mathlib/Topology/Constructions.lean: continuous_toDual (was `continuous_id`)
theorem continuous_toDual [TopologicalSpace X] : Continuous (toDual : X → Xᵒᵈ) := fun _ h => h

-- Mathlib/Topology/Constructions.lean: OrderDual.instDiscreteTopology
instance [TopologicalSpace X] [DiscreteTopology X] : DiscreteTopology Xᵒᵈ :=
  via_inst (DiscreteTopology X)

-- Mathlib/Topology/Order/OrderClosed.lean: Prop mixins with a class argument
-- (FirstCountableTopology, SecondCountableTopology, SeparableSpace)
instance [TopologicalSpace X] [SecondCountableTopology X] : SecondCountableTopology Xᵒᵈ :=
  via_inst (SecondCountableTopology X)

-- Mathlib/Topology/Algebra/Group/ContinuousInv.lean: OrderDual.instContinuousInv
instance [TopologicalSpace G] [Inv G] [ContinuousInv G] : ContinuousInv Gᵒᵈ :=
  via_inst (ContinuousInv G)

-- Mathlib/Topology/Algebra/ConstMulAction.lean: the wrapper on the space and on the scalars
instance [TopologicalSpace X] [SMul M X] [ContinuousConstSMul M X] : ContinuousConstSMul M Xᵒᵈ :=
  via_inst (ContinuousConstSMul M X)
instance [TopologicalSpace X] [SMul M X] [ContinuousConstSMul M X] : ContinuousConstSMul Mᵒᵈ X :=
  via_inst (ContinuousConstSMul M X)

-- Mathlib/Topology/UniformSpace/Basic.lean: OrderDual.instUniformSpace
instance OrderDual.instUniformSpace [UniformSpace X] : UniformSpace Xᵒᵈ := via_inst (UniformSpace X)

-- Mathlib/Topology/Bornology/Basic.lean: OrderDual.instBornology
instance [Bornology X] : Bornology Xᵒᵈ := via_inst (Bornology X)

-- Mathlib/Topology/EMetricSpace/Defs.lean, Mathlib/Topology/MetricSpace/Defs.lean,
-- Mathlib/Topology/MetricSpace/Pseudo/Defs.lean: `edist` has a default value, `toUniformSpace`
-- is a field of class type with a default value, for which `OrderDual.instUniformSpace` exists.
instance [EDist X] : EDist Xᵒᵈ := via_inst (EDist X)
instance [Dist X] : Dist Xᵒᵈ := via_inst (Dist X)
instance [PseudoMetricSpace X] : PseudoMetricSpace Xᵒᵈ := via_inst (PseudoMetricSpace X)
instance [MetricSpace X] : MetricSpace Xᵒᵈ := via_inst (MetricSpace X)

-- Mathlib/MeasureTheory/MeasurableSpace/Defs.lean: OrderDual.instMeasurableSpace
instance [MeasurableSpace X] : MeasurableSpace Xᵒᵈ := via_inst (MeasurableSpace X)

-- Mathlib/Analysis/Normed/Group/Constructions.lean: OrderDual.toNorm (was `where norm x :=
-- ‖ofDual x‖`), and the normed group whose `toNorm` parent must be this instance
instance OrderDual.toNorm [Norm E] : Norm Eᵒᵈ := via_inst (Norm E)
instance [SeminormedAddGroup E] : SeminormedAddGroup Eᵒᵈ := via_inst (SeminormedAddGroup E)

-- The solver puts the existing instances into the parent fields, so there is no diamond.
example [SeminormedAddGroup E] : (SeminormedAddGroup.toNorm : Norm Eᵒᵈ) = OrderDual.toNorm := by
  with_reducible_and_instances rfl
example [PseudoMetricSpace X] :
    (PseudoMetricSpace.toUniformSpace : UniformSpace Xᵒᵈ) = OrderDual.instUniformSpace := by
  with_reducible_and_instances rfl

end

/-! ## 4. Lemmas that were `rfl` or `Iff.rfl` -/

section
open OrderDual

-- Mathlib/Algebra/Order/Group/Synonym.lean: toDual_one (stays `rfl`)
theorem toDual_one [One α] : toDual (1 : α) = 1 := rfl
theorem ofDual_one [One α] : (ofDual 1 : α) = 1 := rfl
theorem toDual_mul [Mul α] (a b : α) : toDual (a * b) = toDual a * toDual b := rfl
theorem toDual_smul [SMul α β] (a : α) (b : β) : toDual (a • b) = a • toDual b := rfl

-- Mathlib/Algebra/Order/Group/Synonym.lean: toDual_eq_one (was `.rfl`; the proof now
-- uses the injectivity of `toDual`)
theorem toDual_eq_one [One α] {a : α} : toDual a = 1 ↔ a = 1 := toDual_inj

expect_failure "Type mismatch" in
theorem toDual_eq_one' [One α] {a : α} : toDual a = 1 ↔ a = 1 := .rfl

-- Mathlib/Algebra/Order/Group/Synonym.lean: isLeftRegular_toDual (was `.rfl`), proof by hand
theorem isLeftRegular_toDual [Mul α] {a : α} : IsLeftRegular (toDual a) ↔ IsLeftRegular a :=
  ⟨fun h _ _ hxy => congrArg ofDual' (h (congrArg toDual' hxy)),
    fun h _ _ hxy => congrArg toDual' (h (congrArg ofDual' hxy))⟩

-- The same lemma by `convert%`: the solver unseals `OrderDual` and uses `Iff.rfl` as it is.
example [Mul α] {a : α} : IsLeftRegular (toDual a) ↔ IsLeftRegular a :=
  convert% (Iff.rfl : IsLeftRegular a ↔ IsLeftRegular a)
example [Mul α] {a : αᵒᵈ} : IsLeftRegular (ofDual a) ↔ IsLeftRegular a :=
  convert% (Iff.rfl : IsLeftRegular (ofDual a) ↔ IsLeftRegular (ofDual a))

-- Mathlib/Order/CompleteLattice/Defs.lean: ofDual_sSup (stays `rfl`)
example [InfSet α] (s : Set αᵒᵈ) : ofDual (sSup s) = sInf (⇑toDual ⁻¹' s) := rfl

end

/-! ## 5. `@[csimp]` lemmas: `unsealing_structure OrderDual` -/

section
-- Mathlib/Data/Ordmap/Invariants.lean: Ordnode.toDual, toDualImpl, toDual_eq_toDualImpl
-- (the same in Mathlib/Order/Interval/Finset/Defs.lean: Finset.mapToDual). The implementation is
-- a cast along `OrderDual.eq_def α : αᵒᵈ = α`; only the unsealed structure unfolds to its field
-- type.
def List.mapToDual (l : List α) : List αᵒᵈ := l.map OrderDual.toDual
def List.mapToDualImpl (l : List α) : List αᵒᵈ := cast (congrArg List (OrderDual.eq_def α)).symm l

@[csimp]
theorem List.mapToDual_eq_mapToDualImpl : @List.mapToDual = @List.mapToDualImpl := by
  unsealing_structure OrderDual =>
    funext α l
    change List.map id l = l
    induction l with
    | nil => rfl
    | cons _ _ ih => rw [List.map, ih]; rfl

expect_failure "'change' tactic failed" in
theorem List.mapToDual_eq_mapToDualImpl' : @List.mapToDual = @List.mapToDualImpl := by
  funext α l
  change List.map id l = l
end

end Mini
