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

/-!
Stress test for `newtype_inst`, `via_inst`, `deriving_newtype` and `deriving_via` on a small
algebraic hierarchy and a small order hierarchy. The hierarchies copy the shape of the Mathlib
definitions: multiple inheritance with diamonds, data fields with default values (`npow`, `nsmul`,
`zsmul`, `natCast`, `intCast`, `min`, `max`, `compare`), and a mixin class for ordered rings.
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
universe u v
variable {α : Type u} {M : Type u} {G : Type u} {R : Type u}

/-! ## 1. Hierarchy -/

/-! ### Multiplicative and additive structures -/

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

instance Monoid.Pow [Monoid M] : Pow M Nat := ⟨fun x n => Monoid.npow n x⟩

class AddMonoid (M : Type u) extends AddSemigroup M, AddZeroClass M where
  protected nsmul : Nat → M → M := nsmulRec
  protected nsmul_zero : ∀ x, nsmul 0 x = 0 := by intros; rfl
  protected nsmul_succ : ∀ (n : Nat) (x), nsmul (n + 1) x = nsmul n x + x := by intros; rfl

instance AddMonoid.toNatSMul [AddMonoid M] : SMul Nat M := ⟨AddMonoid.nsmul⟩

class CommMonoid (M : Type u) extends Monoid M, CommSemigroup M
class AddCommMonoid (M : Type u) extends AddMonoid M, AddCommSemigroup M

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

instance SubNegMonoid.toZSMul [SubNegMonoid G] : SMul Int G := ⟨SubNegMonoid.zsmul⟩

class AddGroup (A : Type u) extends SubNegMonoid A where
  protected neg_add_cancel : ∀ a : A, -a + a = 0

class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

/-! ### Casts -/

class AddMonoidWithOne (R : Type u) extends NatCast R, AddMonoid R, One R where
  natCast_zero : natCast 0 = 0
  natCast_succ : ∀ n, natCast (n + 1) = natCast n + 1

class AddCommMonoidWithOne (R : Type u) extends AddMonoidWithOne R, AddCommMonoid R

class AddGroupWithOne (R : Type u) extends IntCast R, AddMonoidWithOne R, AddGroup R where
  intCast_ofNat : ∀ n : Nat, intCast (n : Int) = Nat.cast n
  intCast_negSucc : ∀ n : Nat, intCast (Int.negSucc n) = -Nat.cast (n + 1)

/-! ### Rings -/

class MulZeroClass (M₀ : Type u) extends Mul M₀, Zero M₀ where
  protected zero_mul : ∀ a : M₀, 0 * a = 0
  protected mul_zero : ∀ a : M₀, a * 0 = 0

class SemigroupWithZero (S₀ : Type u) extends Semigroup S₀, MulZeroClass S₀
class MulZeroOneClass (M₀ : Type u) extends MulOneClass M₀, MulZeroClass M₀
class MonoidWithZero (M₀ : Type u) extends Monoid M₀, MulZeroOneClass M₀, SemigroupWithZero M₀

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

instance (priority := 100) CommRing.toCommSemiring [s : CommRing α] : CommSemiring α :=
  { s with }

/-! ### Order -/

class Preorder (α : Type u) extends LE α, LT α where
  le_refl : ∀ a : α, a ≤ a
  le_trans : ∀ a b c : α, a ≤ b → b ≤ c → a ≤ c
  lt := fun a b => a ≤ b ∧ ¬b ≤ a
  lt_iff_le_not_ge : ∀ a b : α, a < b ↔ a ≤ b ∧ ¬b ≤ a := by intros; rfl

class PartialOrder (α : Type u) extends Preorder α where
  le_antisymm : ∀ a b : α, a ≤ b → b ≤ a → a = b

class LinearOrder (α : Type u) extends PartialOrder α, Min α, Max α, Ord α where
  le_total (a b : α) : a ≤ b ∨ b ≤ a
  toDecidableLE : DecidableLE α
  toDecidableEq : DecidableEq α
  toDecidableLT : DecidableLT α
  min := fun a b => if a ≤ b then a else b
  max := fun a b => if a ≤ b then b else a
  min_def : ∀ a b, min a b = if a ≤ b then a else b := by intros; rfl
  max_def : ∀ a b, max a b = if a ≤ b then b else a := by intros; rfl
  compare a b := compareOfLessAndEq a b
  compare_eq_compareOfLessAndEq : ∀ a b, compare a b = compareOfLessAndEq a b := by
    intros; rfl

attribute [instance_reducible, instance] LinearOrder.toDecidableLE LinearOrder.toDecidableEq LinearOrder.toDecidableLT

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

/-! ### Mixins for ordered algebra -/

class IsOrderedAddMonoid (α : Type u) [AddCommMonoid α] [PartialOrder α] : Prop where
  add_le_add_left : ∀ a b : α, a ≤ b → ∀ c, a + c ≤ b + c

class ZeroLEOneClass (α : Type u) [Zero α] [One α] [LE α] : Prop where
  zero_le_one : (0 : α) ≤ 1

class IsOrderedRing (R : Type u) [Semiring R] [PartialOrder R] : Prop
    extends IsOrderedAddMonoid R, ZeroLEOneClass R where
  mul_le_mul_of_nonneg_left : ∀ a b c : R, a ≤ b → 0 ≤ c → c * a ≤ c * b
  mul_le_mul_of_nonneg_right : ∀ a b c : R, a ≤ b → 0 ≤ c → a * c ≤ b * c

/-- The bundled class of old Mathlib. It joins the algebra tower and the order tower. -/
class LinearOrderedCommRing (α : Type u) extends CommRing α, LinearOrder α where
  add_le_add_left' : ∀ a b : α, a ≤ b → ∀ c : α, c + a ≤ c + b
  zero_lt_one : (0 : α) < 1
  mul_pos : ∀ a b : α, 0 < a → 0 < b → 0 < a * b

/-! ### A class with two type arguments and instance arguments -/

class MulAction (M : Type u) (A : Type v) [Monoid M] extends SMul M A where
  one_smul : ∀ a : A, (1 : M) • a = a
  mul_smul : ∀ (x y : M) (a : A), (x * y) • a = x • y • a

class Module (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M] extends MulAction R M where
  smul_add : ∀ (r : R) (x y : M), r • (x + y) = r • x + r • y
  add_smul : ∀ (r s : R) (x : M), (r + s) • x = r • x + s • x
  smul_zero : ∀ r : R, r • (0 : M) = 0
  zero_smul : ∀ x : M, (0 : R) • x = 0

instance Mul.toSMul (α : Type u) [Mul α] : SMul α α := ⟨fun a b => a * b⟩

/-! ### A class with a field that takes a predicate -/

class SupSet (α : Type u) where
  sSup : (α → Prop) → α
export SupSet (sSup)

class CompleteSemilatticeSup (α : Type u) extends PartialOrder α, SupSet α where
  le_sSup : ∀ (s : α → Prop) (a : α), s a → a ≤ sSup s
  sSup_le : ∀ (s : α → Prop) (a : α), (∀ b, s b → b ≤ a) → sSup s ≤ a

/-! ### Lemmas for the general hierarchy -/

theorem mul_assoc [Semigroup G] (a b c : G) : a * b * c = a * (b * c) := Semigroup.mul_assoc a b c
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem mul_comm [CommMagma G] (a b : G) : a * b = b * a := CommMagma.mul_comm a b
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
@[simp] theorem one_mul [MulOneClass M] (a : M) : 1 * a = a := MulOneClass.one_mul a
@[simp] theorem mul_one [MulOneClass M] (a : M) : a * 1 = a := MulOneClass.mul_one a
@[simp] theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
@[simp] theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
@[simp] theorem zero_mul [MulZeroClass M] (a : M) : 0 * a = 0 := MulZeroClass.zero_mul a
@[simp] theorem mul_zero [MulZeroClass M] (a : M) : a * 0 = 0 := MulZeroClass.mul_zero a
theorem mul_add [Distrib R] (a b c : R) : a * (b + c) = a * b + a * c := Distrib.left_distrib a b c
theorem add_mul [Distrib R] (a b c : R) : (a + b) * c = a * c + b * c :=
  Distrib.right_distrib a b c
@[simp] theorem pow_zero [Monoid M] (a : M) : a ^ 0 = 1 := Monoid.npow_zero a
theorem pow_succ [Monoid M] (a : M) (n : Nat) : a ^ (n + 1) = a ^ n * a := Monoid.npow_succ n a
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b :=
  SubNegMonoid.sub_eq_add_neg a b
@[simp] theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
@[simp] theorem add_neg_cancel [AddCommGroup G] (a : G) : a + -a = 0 := by
  rw [add_comm, neg_add_cancel]
@[simp] theorem sub_self [AddCommGroup G] (a : G) : a - a = 0 := by
  rw [sub_eq_add_neg, add_neg_cancel]
theorem two_mul [Semiring R] (a : R) : (1 + 1) * a = a + a := by rw [add_mul, one_mul]
theorem add_sq [CommSemiring R] (a b : R) :
    (a + b) ^ 2 = a ^ 2 + (1 + 1) * (a * b) + b ^ 2 := by
  simp only [pow_succ, pow_zero, one_mul, add_mul, mul_add, mul_comm b a, add_assoc]

@[simp] theorem le_refl [Preorder α] (a : α) : a ≤ a := Preorder.le_refl a
theorem le_trans [Preorder α] {a b c : α} : a ≤ b → b ≤ c → a ≤ c := Preorder.le_trans a b c
theorem lt_iff_le_not_ge [Preorder α] {a b : α} : a < b ↔ a ≤ b ∧ ¬b ≤ a :=
  Preorder.lt_iff_le_not_ge a b
theorem le_antisymm [PartialOrder α] {a b : α} : a ≤ b → b ≤ a → a = b :=
  PartialOrder.le_antisymm a b
theorem le_total [LinearOrder α] (a b : α) : a ≤ b ∨ b ≤ a := LinearOrder.le_total a b
theorem le_of_not_ge [LinearOrder α] {a b : α} (h : ¬a ≤ b) : b ≤ a :=
  (le_total a b).resolve_left h
theorem max_def [LinearOrder α] (a b : α) : max a b = if a ≤ b then b else a :=
  LinearOrder.max_def a b
theorem min_def [LinearOrder α] (a b : α) : min a b = if a ≤ b then a else b :=
  LinearOrder.min_def a b
theorem le_max_left [LinearOrder α] (a b : α) : a ≤ max a b := by
  rw [max_def]; split <;> simp [*]
theorem le_max_right [LinearOrder α] (a b : α) : b ≤ max a b := by
  rw [max_def]; split <;> simp [le_of_not_ge, *]
theorem add_le_add_left [AddCommMonoid α] [PartialOrder α] [IsOrderedAddMonoid α] {a b : α}
    (h : a ≤ b) (c : α) : a + c ≤ b + c := IsOrderedAddMonoid.add_le_add_left a b h c
theorem zero_le_one [Zero α] [One α] [LE α] [ZeroLEOneClass α] : (0 : α) ≤ 1 :=
  ZeroLEOneClass.zero_le_one
theorem zero_le_two [Semiring α] [PartialOrder α] [IsOrderedRing α] : (0 : α) ≤ 1 + 1 := by
  have h := add_le_add_left (zero_le_one (α := α)) 1
  rw [zero_add] at h
  exact le_trans zero_le_one h

instance Semiring.toModule [Semiring R] : Module R R where
  one_smul := one_mul
  mul_smul := mul_assoc
  smul_add := mul_add
  add_smul := add_mul
  smul_zero := mul_zero
  zero_smul := zero_mul

theorem smul_add [Semiring R] [AddCommMonoid M] [Module R M] (r : R) (x y : M) :
    r • (x + y) = r • x + r • y := Module.smul_add r x y

/-! ### Instances for function types -/

namespace Pi
variable {ι : Type v} {β : Type u}
instance instMul [Mul β] : Mul (ι → β) := ⟨fun f g i => f i * g i⟩
instance instOne [One β] : One (ι → β) := ⟨fun _ => 1⟩
instance instSemigroup [Semigroup β] : Semigroup (ι → β) where
  mul_assoc _ _ _ := funext fun _ => mul_assoc ..
instance instMulOneClass [MulOneClass β] : MulOneClass (ι → β) where
  one_mul _ := funext fun _ => one_mul _
  mul_one _ := funext fun _ => mul_one _
instance instMonoid [Monoid β] : Monoid (ι → β) where
  npow n f i := f i ^ n
  npow_zero _ := funext fun _ => pow_zero _
  npow_succ _ _ := funext fun _ => pow_succ ..
instance instCommMonoid [CommMonoid β] : CommMonoid (ι → β) where
  mul_comm _ _ := funext fun _ => mul_comm ..
end Pi

instance (priority := 100) LinearOrder.toLattice [LinearOrder α] : Lattice α where
  sup := max
  le_sup_left := le_max_left
  le_sup_right := le_max_right
  sup_le a b c h₁ h₂ := by rw [max_def]; split <;> assumption
  inf := min
  inf_le_left a b := by rw [min_def]; split <;> simp [le_of_not_ge, *]
  inf_le_right a b := by rw [min_def]; split <;> simp [*]
  le_inf a b c h₁ h₂ := by rw [min_def]; split <;> assumption

/-! ## 2. Instances for `Int` -/

instance : Semigroup Int where mul_assoc := Int.mul_assoc
instance : AddSemigroup Int where add_assoc := Int.add_assoc
instance : CommMagma Int where mul_comm := Int.mul_comm
instance : AddCommMagma Int where add_comm := Int.add_comm
instance : CommSemigroup Int where
instance : AddCommSemigroup Int where
instance : MulOneClass Int where
  one_mul := Int.one_mul
  mul_one := Int.mul_one
instance : AddZeroClass Int where
  zero_add := Int.zero_add
  add_zero := Int.add_zero
instance : Monoid Int where
  npow n x := x ^ n
  npow_zero := Int.pow_zero
  npow_succ n x := Int.pow_succ x n
instance : AddMonoid Int where
  nsmul n x := n * x
  nsmul_zero := by simp
  nsmul_succ := by intros; simp [Int.add_mul]
instance : CommMonoid Int where
instance : AddCommMonoid Int where
instance : SubNegMonoid Int where
  sub_eq_add_neg _ _ := Int.sub_eq_add_neg
  zsmul n x := n * x
  zsmul_zero' := by simp
  zsmul_succ' := by intros; simp [Int.add_mul]
  zsmul_neg' := by intros; simp [Int.negSucc_eq, Int.neg_mul]
instance : AddGroup Int where neg_add_cancel := Int.add_left_neg
instance : AddCommGroup Int where
instance : AddMonoidWithOne Int where
  natCast_zero := rfl
  natCast_succ _ := rfl
instance : AddCommMonoidWithOne Int where
instance : AddGroupWithOne Int where
  intCast_ofNat _ := rfl
  intCast_negSucc _ := rfl
instance : MulZeroClass Int where
  zero_mul := Int.zero_mul
  mul_zero := Int.mul_zero
instance : SemigroupWithZero Int where
instance : MulZeroOneClass Int where
instance : MonoidWithZero Int where
instance : Distrib Int where
  left_distrib := Int.mul_add
  right_distrib := Int.add_mul
instance : NonUnitalNonAssocSemiring Int where
instance : NonUnitalSemiring Int where
instance : NonAssocSemiring Int where
instance : Semiring Int where
instance : Ring Int where
instance : CommSemiring Int where
instance : CommRing Int where

instance : Preorder Int where
  le_refl := Int.le_refl
  le_trans _ _ _ := Int.le_trans
  lt_iff_le_not_ge := by intros; omega
instance : PartialOrder Int where
  le_antisymm _ _ := Int.le_antisymm
instance : LinearOrder Int where
  le_total := Int.le_total
  toDecidableLE := inferInstance
  toDecidableEq := inferInstance
  toDecidableLT := inferInstance
  min_def := by intros; exact Int.min_def ..
  max_def := by intros; exact Int.max_def ..
  compare_eq_compareOfLessAndEq := by intros; rfl

instance : IsOrderedAddMonoid Int where
  add_le_add_left := by intros; omega
instance : ZeroLEOneClass Int where
  zero_le_one := by decide
instance : IsOrderedRing Int where
  mul_le_mul_of_nonneg_left _ _ _ := Int.mul_le_mul_of_nonneg_left
  mul_le_mul_of_nonneg_right _ _ _ := Int.mul_le_mul_of_nonneg_right
instance : LinearOrderedCommRing Int where
  add_le_add_left' := by intros; omega
  zero_lt_one := by decide
  mul_pos _ _ := Int.mul_pos

/-- One instance that gives all fields at once, as Mathlib does for `Nat`. -/
instance : CommSemiring Nat where
  add_assoc := Nat.add_assoc
  zero_add := Nat.zero_add
  add_zero := Nat.add_zero
  nsmul n x := n * x
  nsmul_zero := Nat.zero_mul
  nsmul_succ n x := Nat.succ_mul n x
  add_comm := Nat.add_comm
  left_distrib := Nat.mul_add
  right_distrib := Nat.add_mul
  zero_mul := Nat.zero_mul
  mul_zero := Nat.mul_zero
  mul_assoc := Nat.mul_assoc
  one_mul := Nat.one_mul
  mul_one := Nat.mul_one
  natCast n := n
  natCast_zero := rfl
  natCast_succ _ := rfl
  npow n x := x ^ n
  npow_zero := Nat.pow_zero
  npow_succ _ _ := rfl
  mul_comm := Nat.mul_comm

instance : Preorder Bool where
  le_refl := by decide
  le_trans := by decide
  lt_iff_le_not_ge := by decide
instance : PartialOrder Bool where
  le_antisymm := by decide
open Classical in
noncomputable instance : CompleteSemilatticeSup Bool where
  sSup s := decide (s true)
  le_sSup s a h := by cases a <;> simp_all
  sSup_le s a h := by
    cases a
    · have := h true
      by_cases hs : s true
      · exact absurd (this hs) (by decide)
      · simp [hs]
    · cases decide (s true) <;> decide

example : ((2 : Int) ^ 3 : Int) = 8 := by decide
example : ((3 : Nat) • (2 : Int) : Int) = 6 := by decide

/-! ## 3. One-field structures -/

/-! ### 3.1 `Money`: bottom-up, one class at a time -/

structure +defeq Money where
  cents : Int

-- Notation classes of core. All three entry points are used.
instance : Add Money := newtype_inst
instance : Mul Money := via_inst (Mul Int)
deriving_newtype instance Zero, One, Neg for Money
deriving_via Int instance Sub, LE, LT for Money
instance : NatCast Money := newtype_inst
instance : IntCast Money := newtype_inst
instance : Min Money := newtype_inst
instance : Max Money := newtype_inst
instance : Ord Money := newtype_inst

-- Algebra.
instance : Semigroup Money := newtype_inst
instance : AddSemigroup Money := via_inst (AddSemigroup Int)
deriving_newtype instance CommMagma, AddCommMagma, CommSemigroup, AddCommSemigroup for Money
deriving_via Int instance MulOneClass, AddZeroClass for Money
instance : Monoid Money := newtype_inst
instance : AddMonoid Money := newtype_inst
deriving_newtype instance CommMonoid, AddCommMonoid, SubNegMonoid, AddGroup, AddCommGroup for Money
deriving_newtype instance AddMonoidWithOne, AddCommMonoidWithOne, AddGroupWithOne for Money
deriving_newtype instance MulZeroClass, SemigroupWithZero, MulZeroOneClass, MonoidWithZero,
  Distrib for Money
deriving_newtype instance NonUnitalNonAssocSemiring, NonUnitalSemiring, NonAssocSemiring,
  Semiring, Ring, CommSemiring, CommRing for Money

-- Order.
instance : Preorder Money := newtype_inst
instance : PartialOrder Money := newtype_inst

-- The laws `compare_eq_compareOfLessAndEq`, `min_def` and `max_def` mention definitions that take
-- instance arguments. The solver proves them with `Money` unsealed.
instance : LinearOrder Money := newtype_inst
instance : SemilatticeSup Money := newtype_inst
instance : SemilatticeInf Money := newtype_inst
instance : Lattice Money := newtype_inst

-- Mixins and the bundled class.
instance : IsOrderedAddMonoid Money := newtype_inst
instance : ZeroLEOneClass Money := newtype_inst
instance : IsOrderedRing Money := newtype_inst
instance : LinearOrderedCommRing Money := newtype_inst

/-! ### 3.2 `Price`: top-down. `CommRing` first, with no other instance declared -/

structure +defeq Price where
  cents : Int

instance : CommRing Price := newtype_inst
-- Bottom-up instances after the top-down instance. The checks are in section 4.1.
instance instMonoidPrice : Monoid Price := newtype_inst
instance instAddPrice : Add Price := newtype_inst
instance : LinearOrderedCommRing Price := newtype_inst

/-! ### 3.3 `Cost`: small instances written by hand in a compatible way -/

structure +defeq Cost where
  cents : Int

instance : Add Cost := ⟨fun a b => ⟨a.cents + b.cents⟩⟩
instance : Zero Cost := ⟨⟨0⟩⟩
instance : One Cost where one := Cost.mk 1
instance : Neg Cost where neg a := Cost.mk (-a.cents)
instance : LE Cost := ⟨fun a b => a.cents ≤ b.cents⟩
-- An instance that uses pattern matching is also compatible.
instance : Mul Cost := ⟨fun a b => ⟨a.cents * b.cents⟩⟩
instance : AddCommMonoid Cost := newtype_inst
instance : CommRing Cost := newtype_inst
instance : PartialOrder Cost := newtype_inst

/-! ### 3.4 `Count`: over `Nat`, whose source instance is one big structure instance -/

structure +defeq Count where
  n : Nat

instance : CommSemiring Count := newtype_inst
instance : Monoid Count := newtype_inst
instance : AddCommMonoid Count := newtype_inst

/-! ### 3.5 `Wrap`: a parametrized one-field structure -/

structure +defeq Wrap (α : Type u) where
  val : α

namespace Wrap
instance [Add α] : Add (Wrap α) := newtype_inst
instance [Mul α] : Mul (Wrap α) := newtype_inst
instance [LE α] : LE (Wrap α) := newtype_inst
instance [LT α] : LT (Wrap α) := newtype_inst
instance [Monoid α] : Monoid (Wrap α) := newtype_inst
instance [AddCommMonoid α] : AddCommMonoid (Wrap α) := newtype_inst
instance [Semiring α] : Semiring (Wrap α) := newtype_inst
instance [CommRing α] : CommRing (Wrap α) := newtype_inst
instance [Preorder α] : Preorder (Wrap α) := newtype_inst
instance [PartialOrder α] : PartialOrder (Wrap α) := newtype_inst

instance [LinearOrder α] : LinearOrder (Wrap α) := newtype_inst
instance [AddCommMonoid α] [PartialOrder α] [IsOrderedAddMonoid α] :
    IsOrderedAddMonoid (Wrap α) := newtype_inst
instance [Semiring α] [PartialOrder α] [IsOrderedRing α] : IsOrderedRing (Wrap α) := newtype_inst
instance [LinearOrderedCommRing α] : LinearOrderedCommRing (Wrap α) := newtype_inst
end Wrap

/-! ### 3.6 `Euro`: a chain `Euro → Money → Int` -/

structure +defeq Euro where
  toMoney : Money

instance : CommRing Euro := via_inst (CommRing Int)
deriving_via Int instance PartialOrder for Euro
instance : LinearOrder Euro := newtype_inst
instance : IsOrderedRing Euro := newtype_inst

/-! ### 3.7 Siblings: `A` and `B` have the same field type -/

structure +defeq A where
  v : Int
structure +defeq B where
  v : Int

instance : CommRing A := newtype_inst
instance : CommRing B := via_inst (CommRing A)
instance : PartialOrder A := newtype_inst
instance : PartialOrder B := via_inst (PartialOrder A)

/-! ### 3.8 `OD`: the algebra is transported, the order is written by hand (reversed) -/

structure +defeq OD (α : Type u) where
  val : α

namespace OD
instance [CommRing α] : CommRing (OD α) := newtype_inst
instance [LE α] : LE (OD α) := ⟨fun a b => b.val ≤ a.val⟩
instance [LT α] : LT (OD α) := ⟨fun a b => b.val < a.val⟩
instance [Preorder α] : Preorder (OD α) where
  le_refl a := le_refl a.val
  le_trans _ _ _ h₁ h₂ := le_trans h₂ h₁
  lt_iff_le_not_ge _ _ := lt_iff_le_not_ge
instance [PartialOrder α] : PartialOrder (OD α) where
  le_antisymm := fun _ _ h₁ h₂ => congrArg OD.mk (le_antisymm h₂ h₁)
instance [AddCommMonoid α] : AddCommMonoid (OD α) := newtype_inst
-- This is not a transport, because the order of `OD α` is the reverse of the order of `α`. The
-- solver fails in the law, and the hint asks the user to give it.
expect_failure "add_le_add_left" in
instance [AddCommMonoid α] [PartialOrder α] [IsOrderedAddMonoid α] :
    IsOrderedAddMonoid (OD α) := newtype_inst
end OD

/-! ### 3.9 `Module`: a class with two type arguments -/

instance instModuleIntMoney : Module Int Money := newtype_inst
instance instModuleMoneyMoney : Module Money Money := newtype_inst
instance instModuleMoneyEuro : Module Money Euro := newtype_inst
instance instModuleIntEuro : Module Int Euro := via_inst (Module Int Int)
instance instModuleEuroMoney : Module Euro Money := via_inst (Module Int Int)
instance instModuleEuroMoney' : Module Euro Money := via_inst (Module Money Money)
instance [Semiring α] : Module α (Wrap α) := newtype_inst
instance [Semiring α] : Module (Wrap α) α := newtype_inst

/-! ### 3.10 `Fn`: the field is a function type, the source instances are the `Pi` instances -/

structure +defeq Fn where
  toFun : Nat → Int

instance : CommMonoid Fn := newtype_inst

/-! ### 3.11 `Flag`: a field of the class takes a predicate on the structure -/

structure +defeq Flag where
  on : Bool

noncomputable instance : CompleteSemilatticeSup Flag := newtype_inst

/-! ### 3.12 `convert%` on functions and theorems -/

def Money.ofInt (z : Int) : Money := convert% z
def Euro.toInt (e : Euro) : Int := convert% e
def Euro.ofInt (z : Int) : Euro := convert% z
def Money.addInt : Money → Int → Money := convert% Int.add
theorem Money.add_mul' : ∀ a b c : Money, (a + b) * c = a * c + b * c := convert% Int.add_mul
theorem Euro.add_mul' : ∀ a b c : Euro, (a + b) * c = a * c + b * c := convert% Money.add_mul'
theorem Money.lt_irrefl' : ∀ a : Money, ¬a < a := convert% Int.lt_irrefl
theorem Money.le_total' : ∀ a b : Money, a ≤ b ∨ b ≤ a := convert% Int.le_total
theorem Money.exists_gt : ∀ a : Money, ∃ b, a < b :=
  convert% (fun a : Int => (⟨a + 1, by omega⟩ : ∃ b, a < b))
theorem Money.natAbs_mul : ∀ a b : Money,
    (a * b).cents.natAbs = a.cents.natAbs * b.cents.natAbs := convert% Int.natAbs_mul
theorem Money.mul_le_mul_of_nonneg_left : ∀ (a b c : Money), a ≤ b → 0 ≤ c → c * a ≤ c * b :=
  convert% @Int.mul_le_mul_of_nonneg_left

/-! ## 4. Sanity checks -/

/-! ### 4.1 Diamonds: all paths to a notation class agree at instances transparency -/

section Diamonds
abbrev cr : CommRing Money := inferInstance
abbrev lo : LinearOrder Money := inferInstance
abbrev locr : LinearOrderedCommRing Money := inferInstance

-- `Add Money`
example : cr.toRing.toSemiring.toNonUnitalSemiring.toNonUnitalNonAssocSemiring.toDistrib.toAdd
    = instAddMoney := by with_reducible_and_instances rfl
example : (cr.toRing.toSemiring.toNonAssocSemiring.toNonUnitalNonAssocSemiring.toAddCommMonoid
    |>.toAddMonoid.toAddSemigroup.toAdd) = instAddMoney := by with_reducible_and_instances rfl
example : cr.toRing.toAddCommGroup.toAddGroup.toSubNegMonoid.toAddMonoid.toAddZeroClass.toAdd
    = instAddMoney := by with_reducible_and_instances rfl
example : cr.toRing.toAddGroupWithOne.toAddMonoidWithOne.toAddMonoid.toAddSemigroup.toAdd
    = (inferInstance : Add Money) := by with_reducible_and_instances rfl
example : (locr.toCommRing.toRing.toSemiring.toNonAssocSemiring.toAddCommMonoidWithOne
    |>.toAddCommMonoid.toAddCommSemigroup.toAddCommMagma.toAdd) = instAddMoney := by
  with_reducible_and_instances rfl
-- `Mul Money`
example : cr.toCommMonoid.toMonoid.toSemigroup.toMul = instMulMoney := by
  with_reducible_and_instances rfl
example : cr.toRing.toSemiring.toMonoidWithZero.toMulZeroOneClass.toMulOneClass.toMul
    = instMulMoney := by with_reducible_and_instances rfl
example : cr.toCommMonoid.toCommSemigroup.toCommMagma.toMul
    = cr.toRing.toSemiring.toNonUnitalSemiring.toSemigroupWithZero.toMulZeroClass.toMul := by
  with_reducible_and_instances rfl
example : (CommRing.toCommSemiring : CommSemiring Money) = instCommSemiringMoney := by
  with_reducible_and_instances rfl
-- `Zero Money`, `One Money`, `Neg Money`, `Sub Money`
example : cr.toRing.toSemiring.toMonoidWithZero.toSemigroupWithZero.toMulZeroClass.toZero
    = instZeroMoney := by with_reducible_and_instances rfl
example : cr.toRing.toAddCommGroup.toAddCommMonoid.toAddMonoid.toAddZeroClass.toZero
    = instZeroMoney := by with_reducible_and_instances rfl
example : cr.toRing.toAddGroupWithOne.toAddMonoidWithOne.toOne
    = cr.toCommMonoid.toMonoid.toMulOneClass.toOne := by with_reducible_and_instances rfl
example : cr.toRing.toAddGroupWithOne.toAddMonoidWithOne.toOne = instOneMoney := by
  with_reducible_and_instances rfl
example : cr.toRing.toAddCommGroup.toAddGroup.toSubNegMonoid.toNeg = instNegMoney := by
  with_reducible_and_instances rfl
example : cr.toRing.toAddGroupWithOne.toAddGroup.toSubNegMonoid.toSub = instSubMoney := by
  with_reducible_and_instances rfl
-- Casts and scalar actions
example : cr.toRing.toAddGroupWithOne.toAddMonoidWithOne.toNatCast = instNatCastMoney := by
  with_reducible_and_instances rfl
example : cr.toRing.toAddGroupWithOne.toIntCast = instIntCastMoney := by
  with_reducible_and_instances rfl
example : (AddMonoid.toNatSMul : SMul Nat Money) = ⟨fun n a => ⟨n * a.cents⟩⟩ := by
  with_reducible_and_instances rfl
example : (Monoid.Pow : Pow Money Nat) = ⟨fun a n => ⟨a.cents ^ n⟩⟩ := by
  with_reducible_and_instances rfl
-- Order
example : lo.toPartialOrder.toPreorder.toLE = instLEMoney := by with_reducible_and_instances rfl
example : locr.toLinearOrder.toPartialOrder.toPreorder.toLT = instLTMoney := by
  with_reducible_and_instances rfl
example : lo.toMin = instMinMoney := by with_reducible_and_instances rfl
example : locr.toLinearOrder.toMax = instMaxMoney := by with_reducible_and_instances rfl
example : lo.toOrd = instOrdMoney := by with_reducible_and_instances rfl
example : (LinearOrder.toLattice : Lattice Money) = instLatticeMoney := by
  with_reducible_and_instances rfl
example : (Lattice.toSemilatticeSup : SemilatticeSup Money).toPartialOrder
    = instPartialOrderMoney := by with_reducible_and_instances rfl
-- The two towers of the bundled class
example : locr.toCommRing = instCommRingMoney := by with_reducible_and_instances rfl
example : locr.toLinearOrder = instLinearOrderMoney := by with_reducible_and_instances rfl

-- Top-down: the notation classes of `Price` come from `CommRing Price`.
example : (inferInstance : Add Price) = ⟨fun a b => ⟨a.cents + b.cents⟩⟩ := by
  with_reducible_and_instances rfl
example : (inferInstance : Mul Price) = ⟨fun a b => ⟨a.cents * b.cents⟩⟩ := by
  with_reducible_and_instances rfl
example : (inferInstance : Zero Price) = ⟨⟨0⟩⟩ := by with_reducible_and_instances rfl
example (a b : Price) : (a * b + 1).cents = a.cents * b.cents + 1 := by
  with_reducible_and_instances rfl

example : instMonoidPrice = (inferInstance : CommRing Price).toCommMonoid.toMonoid := by
  with_reducible_and_instances rfl
example : instAddPrice = ((inferInstance : CommRing Price).toRing.toSemiring.toNonUnitalSemiring
    |>.toNonUnitalNonAssocSemiring.toDistrib.toAdd) := by with_reducible_and_instances rfl
example : (inferInstance : LinearOrderedCommRing Price).toCommRing = instCommRingPrice := by
  with_reducible_and_instances rfl

-- Mixed: `CommRing Cost` uses the instances that were written by hand.
example : ((inferInstance : CommRing Cost).toRing.toSemiring.toNonUnitalSemiring
    |>.toNonUnitalNonAssocSemiring.toDistrib.toAdd) = instAddCost := by
  with_reducible_and_instances rfl
example : (inferInstance : CommRing Cost).toRing.toAddCommGroup.toAddCommMonoid
    = instAddCommMonoidCost := by with_reducible_and_instances rfl

-- Chain: the instance of `Euro` from `Int` agrees with the one from `Money`.
example : (inferInstance : CommRing Euro) = (via_inst (CommRing Money) : CommRing Euro) := by
  with_reducible_and_instances rfl
example : (via_inst (Add Int) : Add Euro) = (newtype_inst : Add Euro) := by
  with_reducible_and_instances rfl
-- `Module`: the scalar actions agree with the existing ones.
example : (instModuleIntMoney.toMulAction.toSMul : SMul Int Money) = SubNegMonoid.toZSMul := by
  with_reducible_and_instances rfl
example : instModuleMoneyMoney = Semiring.toModule := by with_reducible_and_instances rfl
example : instModuleEuroMoney = instModuleEuroMoney' := by with_reducible_and_instances rfl
-- Parametrized: `Wrap Money` and `Wrap (Wrap Int)`.
example : (inferInstance : CommRing (Wrap Money)).toRing.toSemiring = Wrap.instSemiring := by
  with_reducible_and_instances rfl
example : (inferInstance : LinearOrderedCommRing (Wrap (Wrap Int))).toLinearOrder
    = Wrap.instLinearOrder := by with_reducible_and_instances rfl
end Diamonds

/-! ### 4.2 Computation -/

example : (⟨2⟩ * ⟨3⟩ + 1 : Money).cents = 7 := by decide
example : (⟨2⟩ * ⟨3⟩ + 1 : Money).cents = 7 := rfl
example : (⟨2⟩ * ⟨3⟩ + 1 : Money) = ⟨7⟩ := by decide
example : ((⟨2⟩ : Money) ^ 10).cents = 1024 := by decide
example : ((3 : Nat) • (⟨2⟩ : Money)).cents = 6 := by decide
example : ((-3 : Int) • (⟨2⟩ : Money)).cents = -6 := by decide
example : (((5 : Nat) : Money)).cents = 5 := by decide
example : (((-5 : Int) : Money)).cents = -5 := by decide
example : (⟨2⟩ : Money) ≤ ⟨3⟩ := by decide
example : (⟨2⟩ : Money) < ⟨3⟩ := by decide
example : max (⟨2⟩ : Money) ⟨3⟩ = ⟨3⟩ := by decide
example : compare (⟨2⟩ : Money) ⟨3⟩ = .lt := by decide
example : SemilatticeSup.sup (⟨2⟩ : Money) ⟨3⟩ = ⟨3⟩ := by decide
example : ((⟨⟨2⟩⟩ - ⟨⟨3⟩⟩ : Euro) * ⟨⟨4⟩⟩).toMoney.cents = -4 := by decide
example : ((⟨⟨⟨2⟩⟩⟩ : Wrap (Wrap Money)) * ⟨⟨⟨3⟩⟩⟩ + 1).val.val.cents = 7 := by decide
example : ((⟨2⟩ : B) * ⟨3⟩ + 1).v = 7 := by decide
example : ((⟨2⟩ : Count) * ⟨3⟩ + 1).n = 7 := by decide
example : ((⟨2⟩ : OD Int) * ⟨3⟩ + 1).val = 7 := by decide
example : (⟨3⟩ : OD Int) ≤ ⟨2⟩ := by decide

/-- info: 7 -/
#guard_msgs in #eval (⟨2⟩ * ⟨3⟩ + 1 : Money).cents
/-- info: 1024 -/
#guard_msgs in #eval ((⟨2⟩ : Money) ^ 10).cents
/-- info: (3, true, Ordering.lt) -/
#guard_msgs in #eval ((max (⟨2⟩ : Money) ⟨3⟩).cents, decide ((⟨2⟩ : Money) ≤ ⟨3⟩), compare (⟨2⟩ : Money) ⟨3⟩)
/-- info: -4 -/
#guard_msgs in #eval ((⟨⟨2⟩⟩ - ⟨⟨3⟩⟩ : Euro) * ⟨⟨4⟩⟩).toMoney.cents
/-- info: 49 -/
#guard_msgs in #eval (((⟨⟨2⟩⟩ * ⟨⟨3⟩⟩ + 1 : Wrap Money)) ^ 2).val.cents

/-! ### 4.3 Unfolding lemmas -/

section Unfold
variable (a b : Money) (n : Nat) (z : Int)
example : (a + b).cents = a.cents + b.cents := rfl
example : (a + b).cents = a.cents + b.cents := by with_reducible_and_instances rfl
example : (a * b).cents = a.cents * b.cents := by with_reducible_and_instances rfl
example : (a - b).cents = a.cents - b.cents := by with_reducible_and_instances rfl
example : (-a).cents = -a.cents := by with_reducible_and_instances rfl
example : (0 : Money).cents = 0 := by with_reducible_and_instances rfl
example : (1 : Money).cents = 1 := by with_reducible_and_instances rfl
example : (a ^ n).cents = a.cents ^ n := by with_reducible_and_instances rfl
example : (n • a).cents = n * a.cents := by with_reducible_and_instances rfl
example : (z • a).cents = z * a.cents := by with_reducible_and_instances rfl
example : ((n : Money)).cents = n := by with_reducible_and_instances rfl
example : ((z : Money)).cents = z := by with_reducible_and_instances rfl
example : (a ≤ b) = (a.cents ≤ b.cents) := by with_reducible_and_instances rfl
example : (a < b) = (a.cents < b.cents) := by with_reducible_and_instances rfl
example : (max a b).cents = max a.cents b.cents := by with_reducible_and_instances rfl
example : (min a b).cents = min a.cents b.cents := by with_reducible_and_instances rfl
example : compare a b = compare a.cents b.cents := by with_reducible_and_instances rfl
example : (SemilatticeSup.sup a b).cents = max a.cents b.cents := by
  with_reducible_and_instances rfl
example (x y : Euro) : (x * y).toMoney.cents = x.toMoney.cents * y.toMoney.cents := by
  with_reducible_and_instances rfl
example (x y : Euro) : (x * y).toMoney = x.toMoney * y.toMoney := by
  with_reducible_and_instances rfl
example [CommRing α] (x y : Wrap α) : (x * y + 1).val = x.val * y.val + 1 := by
  with_reducible_and_instances rfl
example [LinearOrder α] (x y : Wrap α) : (max x y).val = max x.val y.val := by
  with_reducible_and_instances rfl
example (x y : B) : (x * y).v = x.v * y.v := by with_reducible_and_instances rfl
example (x y : Cost) : (x * y).cents = x.cents * y.cents := by with_reducible_and_instances rfl
example (f g : Fn) : (f * g).toFun 3 = f.toFun 3 * g.toFun 3 := by
  with_reducible_and_instances rfl
example (f : Fn) : (f ^ 2).toFun = fun i => f.toFun i ^ 2 := by with_reducible_and_instances rfl
example (s : Flag → Prop) : (sSup s).on = sSup (fun b => s ⟨b⟩) := by
  with_reducible_and_instances rfl
example (z : Int) (x : Euro) : (z • x).toMoney.cents = z * x.toMoney.cents := by
  with_reducible_and_instances rfl
example (x : Money) (y : Euro) : (x • y).toMoney = x * y.toMoney := by
  with_reducible_and_instances rfl
end Unfold

/-! ### 4.4 Proofs that use the lemmas of the general hierarchy -/

section Proofs
variable (a b c : Money)
example : (a + b) ^ 2 = a ^ 2 + (1 + 1) * (a * b) + b ^ 2 := add_sq a b
example : a * b + 0 = b * a * 1 := by simp [mul_comm]
example : a * (b + 0) - a * b = 0 := by rw [add_zero, sub_self]
example : (a + b) * c = c * a + c * b := by rw [mul_comm, mul_add]
example : 0 * a + 1 * b = b := by simp
example : a ^ 0 * b = b := by simp
example (h : a ≤ b) : a + c ≤ b + c := add_le_add_left h c
example : (0 : Money) ≤ 1 + 1 := zero_le_two
example : a ≤ max a b := le_max_left a b
example (h₁ : a ≤ b) (h₂ : b ≤ a) : a = b := le_antisymm h₁ h₂
example (x y : Euro) : (x + y) ^ 2 = x ^ 2 + (1 + 1) * (x * y) + y ^ 2 := add_sq x y
example (x y : Euro) (h : x ≤ y) : x + 1 ≤ y + 1 := add_le_add_left h 1
example [LinearOrderedCommRing α] [IsOrderedRing α] (x y : Wrap α) (h : x ≤ y) :
    x * y + 0 + x ≤ y * x + y := by
  rw [add_zero, mul_comm, add_comm, add_comm (y * x)]
  exact add_le_add_left h _
example (x y : Wrap (Wrap Money)) : x * y = y * x := mul_comm x y
example (x y : Count) : (x + y) ^ 2 = x ^ 2 + (1 + 1) * (x * y) + y ^ 2 := add_sq x y
example (f g : Fn) : f * g * 1 = g * f := by simp [mul_comm]
example (z : Int) (a b : Money) : z • (a + b) = z • a + z • b := smul_add z a b
example (x : Money) (a b : Euro) : x • (a + b) = x • a + x • b := smul_add x a b
example (s : Flag → Prop) (a : Flag) (h : s a) : a ≤ sSup s :=
  CompleteSemilatticeSup.le_sSup s a h
-- A proof about `Money` that goes through the field with `omega`.
example (h : a ≤ b) : a + c ≤ b + c := by
  show (a + c).cents ≤ (b + c).cents
  have : a.cents ≤ b.cents := h
  show a.cents + c.cents ≤ b.cents + c.cents
  omega
end Proofs

/-! ### 4.5 Term shape -/

/-
Output of some of the `#print` commands below, when this file was written:

@[instance_reducible] def Mini.instAddMoney : Add Money :=
{ add := fun a a_1 => { cents := a.cents + a_1.cents } }

@[instance_reducible] def Mini.instMonoidMoney : Monoid Money :=
{ toSemigroup := instSemigroupMoney, toOne := instOneMoney, one_mul := instMonoidMoney._proof_1,
  mul_one := instMonoidMoney._proof_2, npow := fun a a_1 => { cents := Monoid.npow a a_1.cents },
  npow_zero := instMonoidMoney._proof_3, npow_succ := instMonoidMoney._proof_4 }

@[instance_reducible] def Mini.instLinearOrderMoney : LinearOrder Money :=
{ toPartialOrder := instPartialOrderMoney, toMin := instMinMoney, toMax := instMaxMoney, toOrd := instOrdMoney,
  le_total := instLinearOrderMoney._proof_3, toDecidableLE := fun a b => LinearOrder.toDecidableLE a.cents b.cents,
  toDecidableEq := fun a b => decidable_of_iff (a.cents = b.cents) ⋯,
  toDecidableLT := fun a b => LinearOrder.toDecidableLT a.cents b.cents, min_def := instLinearOrderMoney._proof_5,
  max_def := instLinearOrderMoney._proof_6, compare_eq_compareOfLessAndEq := instLinearOrderMoney._proof_7 }

theorem Mini.instIsOrderedRingMoney : IsOrderedRing Money :=
{ toIsOrderedAddMonoid := instIsOrderedAddMonoidMoney, toZeroLEOneClass := instZeroLEOneClassMoney,
  mul_le_mul_of_nonneg_left := fun a =>
    id fun b => id fun c => id (IsOrderedRing.mul_le_mul_of_nonneg_left a.cents b.cents c.cents),
  mul_le_mul_of_nonneg_right := fun a =>
    id fun b => id fun c => id (IsOrderedRing.mul_le_mul_of_nonneg_right a.cents b.cents c.cents) }

Top-down (`instCommRingPrice`, first fields only): the structure is flat.
{ add := fun a a_1 => { cents := a.cents + a_1.cents }, add_assoc := instCommRingPrice._proof_1,
  zero := { cents := Zero.zero }, zero_add := instCommRingPrice._proof_2, add_zero := instCommRingPrice._proof_3,
  nsmul := fun a a_1 => { cents := AddMonoid.nsmul a a_1.cents }, ...

Siblings (`instCommRingB`, first fields only): the operations go through the instance of `A`.
{ add := fun a a_1 => { v := ({ v := a.v } + { v := a_1.v }).v }, add_assoc := instCommRingB._proof_1,
  zero := { v := Zero.zero.v }, ...
  nsmul := fun a a_1 => { v := (AddMonoid.nsmul a { v := a_1.v }).v }, ...

theorem Mini.Money.mul_le_mul_of_nonneg_left : ∀ (a b c : Money), a ≤ b → 0 ≤ c → c * a ≤ c * b :=
fun a => id fun b => id fun c => id Int.mul_le_mul_of_nonneg_left
-/

#print instAddMoney
#print instMonoidMoney
#print instCommRingMoney
#print instLinearOrderMoney
#print instIsOrderedRingMoney
#print instCommRingPrice
#print instCommRingEuro
#print instCommRingB
#print Wrap.instCommRing
#print instModuleEuroMoney
#print instCompleteSemilatticeSupFlag
#print Money.mul_le_mul_of_nonneg_left

/-! ## 5. Expected failures and questionable results

Each `expect_failure` command requires an error. The comment below each command is the message
that the solver gave when this file was written.
-/

namespace Failures

/-! ### F2. `deriving DecidableEq` or `deriving Ord` on the structure, then `LinearOrder` -/

structure +defeq Tagged where
  cents : Int
deriving_newtype instance DecidableEq for Tagged
deriving_newtype instance PartialOrder for Tagged

instance : LinearOrder Tagged := newtype_inst

-- With `convertible.reuseInstances false` the solver succeeds. Then `Tagged` has two instances of
-- `DecidableEq` that are not definitionally equal at instances transparency.
set_option convertible.reuseInstances false in
instance : LinearOrder Tagged := newtype_inst
-- With `structure +defeq` the two instances agree.
example : (LinearOrder.toDecidableEq : DecidableEq Tagged) = instDecidableEqTagged := by
  with_reducible_and_instances rfl
/- Message:
Tactic `rfl` failed: The left-hand side
  LinearOrder.toDecidableEq
is not definitionally equal to the right-hand side
  instDecidableEqTagged

α M G R : Type u
⊢ LinearOrder.toDecidableEq = instDecidableEqTagged
-/

structure +defeq Tagged2 where
  cents : Int
deriving_newtype instance Ord for Tagged2
deriving_newtype instance PartialOrder for Tagged2

-- With `structure +defeq` the solver succeeds.
instance : LinearOrder Tagged2 := newtype_inst
/- Message:
Convertible: cannot convert in field `toOrd`: the existing instance
  instOrdTagged2
of
  Ord Tagged2
is not definitionally equal at instances transparency to the converted instance
  { compare := fun a a_1 => compare a.cents a_1.cents }

The failure occurred while the solver converted a value of type
  LinearOrder Int
to type
  LinearOrder Tagged2
-/

/-! ### F3. An instance written by hand that goes through an auxiliary definition -/

structure +defeq C8 where
  cents : Int
protected def C8.add (a b : C8) : C8 := ⟨a.cents + b.cents⟩
instance : Add C8 := ⟨C8.add⟩

-- The existing `Add C8` agrees with the converted `Add` only at default transparency, because
-- `C8.add` is semireducible. Unification compares instances at implicit transparency, so the
-- solver rejects the existing instance. With `@[implicit_reducible]` on `C8.add` it passes.
expect_failure "is not definitionally equal to the converted instance" in
instance : AddSemigroup C8 := newtype_inst
attribute [local implicit_reducible] C8.add in
instance : AddSemigroup C8 := newtype_inst

-- The solver accepts the instance when the auxiliary definition is reducible.
structure +defeq C9 where
  cents : Int
@[reducible] protected def C9.add (a b : C9) : C9 := ⟨a.cents + b.cents⟩
instance : Add C9 := ⟨C9.add⟩
instance : AddSemigroup C9 := newtype_inst

/-! ### F4. An instance written by hand that is not compatible -/

structure +defeq Bad where
  cents : Int
instance instAddBad : Add Bad := ⟨fun a b => ⟨b.cents + a.cents⟩⟩

expect_failure "toAdd" in
instance : AddSemigroup Bad := newtype_inst
/- Message:
Convertible: cannot convert in field `toAdd`: the existing instance
  instAddBad
of
  Add Bad
is not definitionally equal at instances transparency to the converted instance
  { add := fun a a_1 => { cents := a.cents + a_1.cents } }

The failure occurred while the solver converted a value of type
  AddSemigroup Int
to type
  AddSemigroup Bad
-/

expect_failure "toAdd" in
instance : CommRing Bad := newtype_inst
/- Message:
Convertible: cannot convert in field `toRing.toSemiring.toNonUnitalSemiring.toNonUnitalNonAssocSemiring.toAddCommMonoid.toAddMonoid.toAddSemigroup.toAdd`: the existing instance
  instAddBad
of
  Add Bad
is not definitionally equal at instances transparency to the converted instance
  { add := fun a a_1 => { cents := a.cents + a_1.cents } }

The failure occurred while the solver converted a value of type
  CommRing Int
to type
  CommRing Bad
-/

/-! ### F5. A class instance written by hand with the default value of a data field -/

structure +defeq C6 where
  cents : Int
instance : Add C6 := ⟨fun a b => ⟨a.cents + b.cents⟩⟩
instance : Zero C6 := ⟨⟨0⟩⟩
instance : AddCommMonoid C6 where  -- `nsmul` has the default value `nsmulRec`
  add_assoc a b c := congrArg C6.mk (Int.add_assoc ..)
  zero_add a := congrArg C6.mk (Int.zero_add ..)
  add_zero a := congrArg C6.mk (Int.add_zero ..)
  add_comm a b := congrArg C6.mk (Int.add_comm ..)

-- The error is correct. The message does not name the field (`nsmul`) that differs.
expect_failure "toAddMonoid" in
instance : Semiring C6 := newtype_inst
/- Message:
Convertible: cannot convert in field `toNonUnitalSemiring.toNonUnitalNonAssocSemiring.toAddCommMonoid.toAddMonoid`: the existing instance
  instAddCommMonoidC6.toAddMonoid
of
  AddMonoid C6
is not definitionally equal at instances transparency to the converted instance
  { toAddSemigroup := instAddCommMonoidC6.toAddSemigroup, toZero := instZeroC6, zero_add := ⋯, add_zero := ⋯,
    nsmul := fun a a_1 => { cents := AddMonoid.nsmul a a_1.cents }, nsmul_zero := ⋯, nsmul_succ := ⋯ }

The failure occurred while the solver converted a value of type
  Semiring Int
to type
  Semiring C6
-/

/-! ### F6. A diamond through a parent that is not a constructor field

`Monoid` is a parent of `Semiring`, but not a field of the constructor of `Semiring`. The solver
compares each such parent with the existing instance, and it reports the conflict with the
`Monoid C7` instance that was written by hand.
-/

structure +defeq C7 where
  cents : Int
instance : Mul C7 := ⟨fun a b => ⟨a.cents * b.cents⟩⟩
instance : One C7 := ⟨⟨1⟩⟩
instance instMonoidC7 : Monoid C7 where  -- `npow` has the default value `npowRec`
  mul_assoc a b c := congrArg C7.mk (Int.mul_assoc ..)
  one_mul a := congrArg C7.mk (Int.one_mul ..)
  mul_one a := congrArg C7.mk (Int.mul_one ..)
expect_failure "This parent is not a field of the constructor of `MonoidWithZero`" in
instance instSemiringC7 : Semiring C7 := newtype_inst

/-! ### F7. QUESTIONABLE: `convertible.reuseInstances false` gives a diamond without a warning -/

set_option convertible.reuseInstances false in
instance instAddSemigroupBad : AddSemigroup Bad := newtype_inst

expect_failure "Type mismatch" in
example (a b c : Bad) : a + b + c = a + (b + c) := add_assoc a b c
/- Message:
Type mismatch
  add_assoc a b c
has type
  @HAdd.hAdd Bad Bad Bad (@instHAdd Bad instAddSemigroupBad.toAdd) a b + c = a + (b + c)
but is expected to have type
  @HAdd.hAdd Bad Bad Bad (@instHAdd Bad instAddBad) a b + c = a + (b + c)
-/

/-! ### F8. The commands on a parametrized structure that needs an instance argument -/

deriving_newtype instance Semigroup for Wrap

expect_failure "failed to synthesize the source instance" in
deriving_via α instance Semigroup for Wrap
/- Message:
Application type mismatch: The argument
  Wrap
has type
  Type ?u.6 → Type ?u.6
but is expected to have type
  Type ?u.6
in the application
  Semigroup Wrap
Convertible: failed to synthesize the source instance
  Semigroup α
failed to synthesize
  Semigroup α

Hint: Additional diagnostic information may be available using the `set_option diagnostics true` command.
-/

/-! ### F9. `newtype_inst` for `DecidableEq` and for `Decidable` -/

structure +defeq D where
  cents : Int
deriving_newtype instance LE for D

instance : DecidableEq D := newtype_inst

instance : DecidableLE D := newtype_inst

expect_failure "no argument of" in
instance (a b : D) : Decidable (a ≤ b) := newtype_inst
/- Message:
newtype_inst: no argument of
  Decidable (a ≤ b)
is a one-field structure
-/

-- `via_inst` with an explicit source works.
instance : DecidableEq D := via_inst (DecidableEq Int)
instance : DecidableLE D := via_inst (DecidableLE Int)

/-! ### F10. `newtype_inst` unwraps only the last argument that is a one-field structure -/

example : Module Euro Money := newtype_inst

/-! ### F11. `convert%` when the expected type starts with implicit binders -/

theorem Money.mul_le_mul_of_nonneg_left' : ∀ {a b c : Money}, a ≤ b → 0 ≤ c → c * a ≤ c * b :=
  convert% @Int.mul_le_mul_of_nonneg_left

/-! ### F12. Reversed order: the solver must not transport the order classes -/

-- Correct rejection: the `LE` instance of `OD Int` is not the converted one.
expect_failure "toLE" in
example : Preorder (OD Int) := newtype_inst
/- Message:
Convertible: cannot convert in field `toLE`: the existing instance
  OD.instLE
of
  LE (OD Int)
is not definitionally equal at instances transparency to the converted instance
  { le := fun a a_1 => a.val ≤ a_1.val }

The failure occurred while the solver converted a value of type
  Preorder Int
to type
  Preorder (OD Int)
-/

expect_failure "toLE" in
example : LinearOrder (OD Int) := newtype_inst
/- Message:
Convertible: cannot convert in field `toPartialOrder.toPreorder.toLE`: the existing instance
  OD.instLE
of
  LE (OD Int)
is not definitionally equal at instances transparency to the converted instance
  { le := fun a a_1 => a.val ≤ a_1.val }

The failure occurred while the solver converted a value of type
  LinearOrder Int
to type
  LinearOrder (OD Int)
-/

-- The law is true for the reversed order, but it is not the transported law.
expect_failure "add_le_add_left" in
example : IsOrderedAddMonoid (OD Int) := newtype_inst

-- The same law for a copy of `OD` whose `AddCommMonoid` instance comes from `CommRing`.
structure +defeq OD' (α : Type u) where
  val : α
instance [CommRing α] : CommRing (OD' α) := newtype_inst
instance [LE α] : LE (OD' α) := ⟨fun a b => b.val ≤ a.val⟩
instance [LT α] : LT (OD' α) := ⟨fun a b => b.val < a.val⟩
instance [Preorder α] : Preorder (OD' α) where
  le_refl a := le_refl a.val
  le_trans _ _ _ h₁ h₂ := le_trans h₂ h₁
  lt_iff_le_not_ge _ _ := lt_iff_le_not_ge
instance [PartialOrder α] : PartialOrder (OD' α) where
  le_antisymm := fun _ _ h₁ h₂ => congrArg OD'.mk (le_antisymm h₂ h₁)

expect_failure "add_le_add_left" in
example : IsOrderedAddMonoid (OD' Int) := newtype_inst

-- Correct rejection: the laws are false for the reversed order.
expect_failure "add_le_add_left" in
example : IsOrderedRing (OD Int) := newtype_inst
/- Message:
Convertible: cannot convert in field `toZeroLEOneClass.zero_le_one`: no rule converts a value of type
  (1 - 0).NonNeg
to type
  (OD.val 0 - OD.val 1).NonNeg

The failure occurred while the solver converted a value of type
  IsOrderedRing Int
to type
  IsOrderedRing (OD Int)
-/

expect_failure "cannot convert" in
example [CommRing α] [PartialOrder α] [IsOrderedRing α] : IsOrderedRing (OD α) := newtype_inst
/- Message:
Convertible: cannot convert in field `toZeroLEOneClass.zero_le_one`: no rule converts a value of type
  inst✝¹.toLE.1 0 1
to type
  inst✝¹.toLE.1 (OD.val 1) (OD.val 0)

The failure occurred while the solver converted a value of type
  IsOrderedRing α
to type
  IsOrderedRing (OD α)
-/

/-! ### F13. Wrong source, and a structure with two fields (quality of the messages) -/

structure +defeq M2 where
  cents : Int

expect_failure "no rule converts" in
instance : Semigroup M2 := via_inst (Semigroup Nat)
/- Message:
Convertible: cannot convert in field `toMul.mul`: no rule converts a value of type
  Int
to type
  Nat

The failure occurred while the solver converted a value of type
  Semigroup Nat
to type
  Semigroup M2
-/

expect_failure "failed to synthesize" in
instance : Semigroup M2 := via_inst (Semigroup String)
/- Message:
Convertible: failed to synthesize the source instance
  Semigroup String
failed to synthesize
  Semigroup String

Hint: Additional diagnostic information may be available using the `set_option diagnostics true` command.
-/

expect_failure "no rule converts" in
instance : Semigroup M2 := via_inst (AddSemigroup Int)
/- Message:
Convertible: cannot convert: no rule converts a value of type
  AddSemigroup Int
to type
  Semigroup M2

The failure occurred while the solver converted a value of type
  AddSemigroup Int
to type
  Semigroup M2
-/

structure Pair where
  a : Int
  b : Int

expect_failure "no argument of" in
instance : Add Pair := newtype_inst
/- Message:
newtype_inst: no argument of
  Add Pair
is a one-field structure
-/

expect_failure "no rule converts" in
instance : Add Pair := via_inst (Add Int)
/- Message:
Convertible: cannot convert in field `add`: no rule converts a value of type
  Pair
to type
  Int

The failure occurred while the solver converted a value of type
  Add Int
to type
  Add Pair
-/

end Failures

end Mini
