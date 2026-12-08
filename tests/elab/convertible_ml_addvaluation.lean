import Lean

/-!
Mathlib-free test of the `AddValuation` migration to `structure +defeq`. It mirrors `Mathlib/RingTheory/Valuation/Basic.lean` (the
`AddValuation` part and `Valuation.toAddValuation`) and `Mathlib/RingTheory/Valuation/Quotient.lean`.

`AddValuation R Γ₀` is a `structure +defeq` over `Valuation R (Multiplicative Γ₀ᵒᵈ)`, and
`Multiplicative` and `OrderDual` are `structure +defeq` too. So the `Convertible` solver must see
through two nested synonyms whose order is reversed (`OrderDual`).

The file tests:
* the `FunLike` instance by `via_inst`, with a source `FunLike` whose codomain differs;
* `AddValuation.of` with `convert%` proof fields;
* `AddValuation.map` with the `monotone'` field that keeps `unsealing_structure`, and the direct
  `convert%` attempt under `expect_failure` (the dual order swaps the arguments of `≤`);
* the `revert` + single `convert%` pattern with explicit implicit arguments;
* equalities of `AddValuation` values by `congrArg ofValuation'`;
* `Iff` lemmas, `IsEquiv` lemmas, the rfl lemmas (`toAddValuation_apply`, ...);
* the Quotient lemmas, which need no `convert%`;
* the old situation, `AddValuation` as a `def` synonym, where `via_inst` for `FunLike` fails.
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
universe u v w u₁ u₂ u₃
variable {α : Type u} {β : Type v} {γ : Type w} {M : Type u} {G : Type u}

/-! ## 1. Functions and equivalences -/

-- Mathlib/Data/FunLike/Basic.lean
class DFunLike (F : Sort u₁) (α : outParam (Sort u₂)) (β : outParam <| α → Sort u₃) where
  coe : F → ∀ a : α, β a
  coe_injective' : Function.Injective coe

abbrev FunLike (F : Sort u₁) (α : outParam (Sort u₂)) (β : outParam (Sort u₃)) :=
  DFunLike F α fun _ => β

instance (priority := 100) DFunLike.hasCoeToFun {F α β} [i : DFunLike F α β] :
    CoeFun F (fun _ => ∀ a : α, β a) where
  coe := @DFunLike.coe _ _ β _

theorem DFunLike.coe_injective {F α β} [i : DFunLike F α β] :
    Function.Injective (DFunLike.coe : F → ∀ a : α, β a) :=
  DFunLike.coe_injective'

-- Mathlib/Logic/Equiv/Defs.lean
structure Equiv (α : Sort u₁) (β : Sort u₂) where
  toFun : α → β
  invFun : β → α
  left_inv : ∀ x, invFun (toFun x) = x := by intro; rfl
  right_inv : ∀ x, toFun (invFun x) = x := by intro; rfl

infixl:25 " ≃ " => Equiv

namespace Equiv
variable {α : Sort u₁} {β : Sort u₂} {γ : Sort u₃}

instance : FunLike (α ≃ β) α β where
  coe := Equiv.toFun
  coe_injective' := by
    intro ⟨f₁, g₁, l₁, r₁⟩ ⟨f₂, g₂, l₂, r₂⟩ h
    change f₁ = f₂ at h
    subst h
    have : g₁ = g₂ := funext fun y => by
      have := l₁ (g₂ y)
      rw [r₂ y] at this
      exact this
    subst this
    rfl

-- Mathlib: `@[symm, implicit_reducible] protected def Equiv.symm`.
@[implicit_reducible] def symm (e : α ≃ β) : β ≃ α := ⟨e.invFun, e.toFun, e.right_inv, e.left_inv⟩

def trans (e₁ : α ≃ β) (e₂ : β ≃ γ) : α ≃ γ :=
  ⟨fun a => e₂.toFun (e₁.toFun a), fun c => e₁.invFun (e₂.invFun c),
    fun a => by simp [e₂.left_inv, e₁.left_inv], fun c => by simp [e₁.right_inv, e₂.right_inv]⟩

theorem apply_symm_apply (e : α ≃ β) (x : β) : e (e.symm x) = x := e.right_inv x

theorem injective (e : α ≃ β) : Function.Injective e := fun a b h => by
  have := congrArg e.invFun h
  rwa [show e.invFun (e a) = a from e.left_inv a, show e.invFun (e b) = b from e.left_inv b] at this

end Equiv

/-! ## 2. Algebra -/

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

def SubNegMonoid.sub' [AddMonoid G] [Neg G] (a b : G) : G := a + -b

class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G where
  protected sub := SubNegMonoid.sub'
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl

class AddGroup (A : Type u) extends SubNegMonoid A where
  protected neg_add_cancel : ∀ a : A, -a + a = 0

class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

class MulZeroClass (M₀ : Type u) extends Mul M₀, Zero M₀ where
  protected zero_mul : ∀ a : M₀, 0 * a = 0
  protected mul_zero : ∀ a : M₀, a * 0 = 0

class SemigroupWithZero (S₀ : Type u) extends Semigroup S₀, MulZeroClass S₀
class MulZeroOneClass (M₀ : Type u) extends MulOneClass M₀, MulZeroClass M₀
class MonoidWithZero (M₀ : Type u) extends Monoid M₀, MulZeroOneClass M₀, SemigroupWithZero M₀
class CommMonoidWithZero (M₀ : Type u) extends CommMonoid M₀, MonoidWithZero M₀

def DivInvMonoid.div' [Monoid G] [Inv G] (a b : G) : G := a * b⁻¹

class DivInvMonoid (G : Type u) extends Monoid G, Inv G, Div G where
  protected div := DivInvMonoid.div'
  protected div_eq_mul_inv : ∀ a b : G, a / b = a * b⁻¹ := by intros; rfl

class Nontrivial (α : Type u) : Prop where
  exists_pair_ne : ∃ x y : α, x ≠ y

class GroupWithZero (G₀ : Type u) extends MonoidWithZero G₀, DivInvMonoid G₀, Nontrivial G₀ where
  protected inv_zero : (0 : G₀)⁻¹ = 0
  protected mul_inv_cancel (a : G₀) : a ≠ 0 → a * a⁻¹ = 1

class CommGroupWithZero (G₀ : Type u) extends CommMonoidWithZero G₀, GroupWithZero G₀

/-
The rings `R` are never the object of a transport (they are the same in the source and in the
target), so their classes only provide what the source proofs need.
-/
class Semiring (α : Type u) extends AddCommMonoid α, MonoidWithZero α where
  protected left_distrib : ∀ a b c : α, a * (b + c) = a * b + a * c
  protected right_distrib : ∀ a b c : α, (a + b) * c = a * c + b * c

class Ring (R : Type u) extends Semiring R, AddCommGroup R where
  protected neg_mul : ∀ a b : R, -a * b = -(a * b)
  protected neg_neg : ∀ a : R, -(-a) = a

class CommRing (R : Type u) extends Ring R, CommMonoid R

class DivisionRing (K : Type u) extends Ring K, Inv K, Div K, Nontrivial K where
  protected mul_inv_cancel : ∀ a : K, a ≠ 0 → a * a⁻¹ = 1
  protected inv_zero : (0 : K)⁻¹ = 0
  protected div_eq_mul_inv : ∀ a b : K, a / b = a * b⁻¹

section AlgebraLemmas

theorem mul_assoc [Semigroup G] (a b c : G) : a * b * c = a * (b * c) := Semigroup.mul_assoc a b c
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem mul_comm [CommMagma G] (a b : G) : a * b = b * a := CommMagma.mul_comm a b
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
theorem one_mul [MulOneClass M] (a : M) : 1 * a = a := MulOneClass.one_mul a
theorem mul_one [MulOneClass M] (a : M) : a * 1 = a := MulOneClass.mul_one a
theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
theorem zero_mul [MulZeroClass M] (a : M) : 0 * a = 0 := MulZeroClass.zero_mul a
theorem mul_zero [MulZeroClass M] (a : M) : a * 0 = 0 := MulZeroClass.mul_zero a
theorem pow_zero [Monoid M] (a : M) : a ^ 0 = 1 := Monoid.npow_zero a
theorem pow_succ [Monoid M] (a : M) (n : Nat) : a ^ (n + 1) = a ^ n * a := Monoid.npow_succ n a
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b := SubNegMonoid.sub_eq_add_neg a b
theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
theorem add_neg_cancel [AddCommGroup G] (a : G) : a + -a = 0 := by
  rw [add_comm]; exact neg_add_cancel a
theorem neg_mul [Ring G] (a b : G) : -a * b = -(a * b) := Ring.neg_mul a b
theorem neg_neg [Ring G] (a : G) : -(-a) = a := Ring.neg_neg a

theorem zero_ne_one_of_nontrivial [MonoidWithZero M] [Nontrivial M] : (0 : M) ≠ 1 := by
  intro h
  obtain ⟨x, y, hxy⟩ := Nontrivial.exists_pair_ne (α := M)
  apply hxy
  rw [← mul_one x, ← mul_one y, ← h, mul_zero, mul_zero]

end AlgebraLemmas

/-! ## 3. Order -/

class Preorder (α : Type u) extends LE α, LT α where
  le_refl : ∀ a : α, a ≤ a
  le_trans : ∀ a b c : α, a ≤ b → b ≤ c → a ≤ c
  lt := fun a b => a ≤ b ∧ ¬b ≤ a
  lt_iff_le_not_ge : ∀ a b : α, a < b ↔ a ≤ b ∧ ¬b ≤ a := by intros; rfl

class PartialOrder (α : Type u) extends Preorder α where
  le_antisymm : ∀ a b : α, a ≤ b → b ≤ a → a = b

def compareOfLessAndEq' [LT α] [DecidableLT α] [DecidableEq α] (a b : α) : Ordering :=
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

class Bot (α : Type u) where
  bot : α

class Top (α : Type u) where
  top : α

notation "⊥" => Bot.bot
notation "⊤" => Top.top

class OrderBot (α : Type u) [LE α] extends Bot α where
  bot_le : ∀ a : α, ⊥ ≤ a

class OrderTop (α : Type u) [LE α] extends Top α where
  le_top : ∀ a : α, a ≤ ⊤

def Monotone [Preorder α] [Preorder β] (f : α → β) : Prop := ∀ ⦃a b⦄, a ≤ b → f a ≤ f b
def StrictMono [Preorder α] [Preorder β] (f : α → β) : Prop := ∀ ⦃a b⦄, a < b → f a < f b
def IsBot [LE α] (a : α) : Prop := ∀ b, a ≤ b

section OrderLemmas

theorem le_refl [Preorder α] (a : α) : a ≤ a := Preorder.le_refl a
theorem le_rfl [Preorder α] {a : α} : a ≤ a := Preorder.le_refl a
theorem le_trans [Preorder α] {a b c : α} : a ≤ b → b ≤ c → a ≤ c := Preorder.le_trans a b c
theorem lt_iff_le_not_ge [Preorder α] {a b : α} : a < b ↔ a ≤ b ∧ ¬b ≤ a :=
  Preorder.lt_iff_le_not_ge a b
theorem le_of_lt [Preorder α] {a b : α} (h : a < b) : a ≤ b := (lt_iff_le_not_ge.1 h).1
theorem lt_irrefl [Preorder α] (a : α) : ¬a < a := fun h => (lt_iff_le_not_ge.1 h).2 le_rfl
theorem lt_of_le_of_lt [Preorder α] {a b c : α} (h₁ : a ≤ b) (h₂ : b < c) : a < c :=
  lt_iff_le_not_ge.2 ⟨le_trans h₁ (le_of_lt h₂),
    fun h => (lt_iff_le_not_ge.1 h₂).2 (le_trans h h₁)⟩
theorem lt_of_lt_of_le [Preorder α] {a b c : α} (h₁ : a < b) (h₂ : b ≤ c) : a < c :=
  lt_iff_le_not_ge.2 ⟨le_trans (le_of_lt h₁) h₂,
    fun h => (lt_iff_le_not_ge.1 h₁).2 (le_trans h₂ h)⟩
theorem ne_of_gt [Preorder α] {a b : α} (h : a < b) : b ≠ a := fun e => lt_irrefl a (e ▸ h)
theorem ne_of_lt [Preorder α] {a b : α} (h : a < b) : a ≠ b := fun e => lt_irrefl a (e ▸ h)
theorem le_antisymm [PartialOrder α] {a b : α} : a ≤ b → b ≤ a → a = b :=
  PartialOrder.le_antisymm a b
theorem lt_of_le_of_ne [PartialOrder α] {a b : α} (h₁ : a ≤ b) (h₂ : a ≠ b) : a < b :=
  lt_iff_le_not_ge.2 ⟨h₁, fun h => h₂ (le_antisymm h₁ h)⟩
theorem le_total [LinearOrder α] (a b : α) : a ≤ b ∨ b ≤ a := LinearOrder.le_total a b
theorem lt_of_not_ge [LinearOrder α] {a b : α} (h : ¬b ≤ a) : a < b :=
  lt_iff_le_not_ge.2 ⟨(le_total a b).resolve_right h, h⟩
theorem lt_trichotomy [LinearOrder α] (a b : α) : a < b ∨ a = b ∨ b < a := by
  by_cases h₁ : b ≤ a
  · by_cases h₂ : a ≤ b
    · exact Or.inr (Or.inl (le_antisymm h₂ h₁))
    · exact Or.inr (Or.inr (lt_of_not_ge h₂))
  · exact Or.inl (lt_of_not_ge h₁)
theorem max_def [LinearOrder α] (a b : α) : max a b = if a ≤ b then b else a :=
  LinearOrder.max_def a b
theorem min_def [LinearOrder α] (a b : α) : min a b = if a ≤ b then a else b :=
  LinearOrder.min_def a b
theorem max_def' [LinearOrder α] (a b : α) : max a b = if b ≤ a then a else b := by
  rw [max_def]; split <;> split
  · exact le_antisymm ‹_› ‹_›
  · rfl
  · rfl
  · cases (le_total a b) <;> contradiction
theorem min_def' [LinearOrder α] (a b : α) : min a b = if b ≤ a then b else a := by
  rw [min_def]; split <;> split
  · exact le_antisymm ‹_› ‹_›
  · rfl
  · rfl
  · cases (le_total a b) <;> contradiction
theorem le_max_left [LinearOrder α] (a b : α) : a ≤ max a b := by
  rw [max_def]; split
  · assumption
  · exact le_rfl
theorem le_max_right [LinearOrder α] (a b : α) : b ≤ max a b := by
  rw [max_def]; split
  · exact le_rfl
  · exact (le_total b a).resolve_right ‹_›
theorem max_le [LinearOrder α] {a b c : α} (h₁ : a ≤ c) (h₂ : b ≤ c) : max a b ≤ c := by
  rw [max_def]; split <;> assumption
theorem max_lt [LinearOrder α] {a b c : α} (h₁ : a < c) (h₂ : b < c) : max a b < c := by
  rw [max_def]; split <;> assumption
theorem max_eq_left [LinearOrder α] {a b : α} (h : b ≤ a) : max a b = a := by
  rw [max_def]; split
  · exact le_antisymm h ‹_›
  · rfl
theorem max_comm [LinearOrder α] (a b : α) : max a b = max b a := by
  rw [max_def, max_def]; split <;> split
  · exact le_antisymm ‹_› ‹_›
  · rfl
  · rfl
  · cases (le_total a b) <;> contradiction

theorem Monotone.map_max [LinearOrder α] [LinearOrder β] {f : α → β} (hf : Monotone f) (a b : α) :
    f (max a b) = max (f a) (f b) := by
  rw [max_def a b]; split
  · exact (max_eq_left (hf ‹_›)).symm.trans (max_comm _ _)
  · exact (max_eq_left (hf ((le_total a b).resolve_left ‹_›))).symm

theorem Monotone.strictMono_of_injective [Preorder α] [PartialOrder β] {f : α → β}
    (hf : Monotone f) (hi : Function.Injective f) : StrictMono f := fun _ _ h =>
  lt_of_le_of_ne (hf (le_of_lt h)) fun e => ne_of_lt h (hi e)

theorem StrictMono.le_iff_le [LinearOrder α] [Preorder β] {f : α → β} (hf : StrictMono f)
    {a b : α} : f a ≤ f b ↔ a ≤ b := by
  constructor
  · intro h
    by_cases h' : a ≤ b
    · exact h'
    · exact absurd h (lt_iff_le_not_ge.1 (hf (lt_of_not_ge h'))).2
  · intro h
    by_cases e : a = b
    · subst e; exact le_rfl
    · exact le_of_lt (hf (lt_of_le_of_ne h e))

end OrderLemmas

/-! ## 4. The synonyms `Multiplicative`, `Additive` and `OrderDual` (all `structure +defeq`) -/

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive
structure +defeq Additive (α : Type u) where
  ofMul' ::
  toMul' : α

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative
structure +defeq Multiplicative (α : Type u) where
  ofAdd' ::
  toAdd' : α

-- Mathlib/Order/OrderDual.lean: OrderDual
structure +defeq OrderDual (α : Type u) where
  toDual' ::
  ofDual' : α

notation:max α "ᵒᵈ" => OrderDual α

namespace Additive
@[implicit_reducible] def ofMul : α ≃ Additive α := ⟨ofMul', toMul', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible] def toMul : Additive α ≃ α := ofMul.symm
theorem ext {a b : Additive α} (hab : a.toMul = b.toMul) : a = b := toMul.injective hab
end Additive

namespace Multiplicative
@[implicit_reducible] def ofAdd : α ≃ Multiplicative α := ⟨ofAdd', toAdd', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible] def toAdd : Multiplicative α ≃ α := ofAdd.symm
theorem ext {a b : Multiplicative α} (hab : a.toAdd = b.toAdd) : a = b := toAdd.injective hab
end Multiplicative

namespace OrderDual
@[implicit_reducible] def toDual : α ≃ αᵒᵈ := ⟨toDual', ofDual', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible] def ofDual : αᵒᵈ ≃ α := toDual.symm
end OrderDual

section TypeTags
open Additive (ofMul toMul)
open Multiplicative (ofAdd toAdd)

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: hand-written algebra instances
instance Additive.add [Mul α] : Add (Additive α) where
  add x y := ofMul (x.toMul * y.toMul)

instance Multiplicative.mul [Add α] : Mul (Multiplicative α) where
  mul x y := ofAdd (x.toAdd + y.toAdd)

instance Additive.addSemigroup [Semigroup α] : AddSemigroup (Additive α) :=
  { Additive.add with add_assoc a b c := Additive.ext (mul_assoc a.toMul b.toMul c.toMul) }

instance Multiplicative.semigroup [AddSemigroup α] : Semigroup (Multiplicative α) :=
  { Multiplicative.mul with
    mul_assoc a b c := Multiplicative.ext (add_assoc a.toAdd b.toAdd c.toAdd) }

instance Additive.addCommSemigroup [CommSemigroup α] : AddCommSemigroup (Additive α) :=
  { Additive.addSemigroup with add_comm a b := Additive.ext (mul_comm a.toMul b.toMul) }

instance Multiplicative.commSemigroup [AddCommSemigroup α] : CommSemigroup (Multiplicative α) :=
  { Multiplicative.semigroup with mul_comm a b := Multiplicative.ext (add_comm a.toAdd b.toAdd) }

instance [One α] : Zero (Additive α) := ⟨Additive.ofMul 1⟩

instance [Zero α] : One (Multiplicative α) := ⟨Multiplicative.ofAdd 0⟩

instance Additive.addZeroClass [MulOneClass α] : AddZeroClass (Additive α) where
  zero_add a := Additive.ext (one_mul a.toMul)
  add_zero a := Additive.ext (mul_one a.toMul)

instance Multiplicative.mulOneClass [AddZeroClass α] : MulOneClass (Multiplicative α) where
  one_mul a := Multiplicative.ext (zero_add a.toAdd)
  mul_one a := Multiplicative.ext (add_zero a.toAdd)

instance Additive.addMonoid [h : Monoid α] : AddMonoid (Additive α) where
  nsmul n a := ofMul (a.toMul ^ n)
  nsmul_zero a := Additive.ext (h.npow_zero a.toMul)
  nsmul_succ n a := Additive.ext (h.npow_succ n a.toMul)

instance Multiplicative.monoid [h : AddMonoid α] : Monoid (Multiplicative α) where
  npow n a := ofAdd (n • a.toAdd)
  npow_zero a := Multiplicative.ext (h.nsmul_zero a.toAdd)
  npow_succ n a := Multiplicative.ext (h.nsmul_succ n a.toAdd)

instance Additive.addCommMonoid [CommMonoid α] : AddCommMonoid (Additive α) :=
  { Additive.addMonoid, Additive.addCommSemigroup with }

instance Multiplicative.commMonoid [AddCommMonoid α] : CommMonoid (Multiplicative α) :=
  { Multiplicative.monoid, Multiplicative.commSemigroup with }

instance Multiplicative.inv [Neg α] : Inv (Multiplicative α) := ⟨fun x => ofAdd (-x.toAdd)⟩

instance Multiplicative.div [Sub α] : Div (Multiplicative α) where
  div x y := ofAdd (x.toAdd - y.toAdd)

instance Multiplicative.divInvMonoid [h : SubNegMonoid α] : DivInvMonoid (Multiplicative α) where
  div_eq_mul_inv a b := Multiplicative.ext (h.sub_eq_add_neg a.toAdd b.toAdd)

instance Multiplicative.instNontrivial [Nontrivial α] : Nontrivial (Multiplicative α) :=
  let ⟨x, y, h⟩ := Nontrivial.exists_pair_ne (α := α)
  ⟨⟨ofAdd x, ofAdd y, fun e => h (ofAdd.injective e)⟩⟩

-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: order instances by `via_inst`
instance [LE α] : LE (Multiplicative α) :=
  via_inst (LE α)

instance [LE α] : LE (Additive α) :=
  via_inst (LE α)

instance [LT α] : LT (Multiplicative α) :=
  via_inst (LT α)

instance [LT α] : LT (Additive α) :=
  via_inst (LT α)

instance Multiplicative.preorder [Preorder α] : Preorder (Multiplicative α) :=
  via_inst (Preorder α)

instance Additive.preorder [Preorder α] : Preorder (Additive α) :=
  via_inst (Preorder α)

instance Multiplicative.partialOrder [PartialOrder α] : PartialOrder (Multiplicative α) :=
  via_inst (PartialOrder α)

instance Additive.partialOrder [PartialOrder α] : PartialOrder (Additive α) :=
  via_inst (PartialOrder α)

instance Multiplicative.linearOrder [LinearOrder α] : LinearOrder (Multiplicative α) :=
  via_inst (LinearOrder α)

instance Additive.linearOrder [LinearOrder α] : LinearOrder (Additive α) :=
  via_inst (LinearOrder α)

instance Multiplicative.orderBot [LE α] [OrderBot α] : OrderBot (Multiplicative α) :=
  via_inst (OrderBot α)

instance Additive.orderBot [LE α] [OrderBot α] : OrderBot (Additive α) :=
  via_inst (OrderBot α)

end TypeTags

namespace OrderDual
open OrderDual (toDual ofDual)

-- Mathlib/Order/OrderDual.lean: the reversed order is written by hand
instance (α : Type u) [h : LE α] : LE αᵒᵈ :=
  ⟨fun a b => h.le b.ofDual' a.ofDual'⟩

instance (α : Type u) [h : LT α] : LT αᵒᵈ :=
  ⟨fun a b => h.lt b.ofDual' a.ofDual'⟩

instance (α : Type u) [h : Ord α] : Ord αᵒᵈ :=
  ⟨fun a b => h.compare b.ofDual' a.ofDual'⟩

instance (α : Type u) [h : Min α] : Max αᵒᵈ :=
  ⟨fun a b => toDual' (h.min a.ofDual' b.ofDual')⟩

instance (α : Type u) [h : Max α] : Min αᵒᵈ :=
  ⟨fun a b => toDual' (h.max a.ofDual' b.ofDual')⟩

instance (α : Type u) [Preorder α] : Preorder αᵒᵈ where
  le_refl _ := le_refl _
  le_trans _ _ _ hab hbc := le_trans hbc hab
  lt_iff_le_not_ge _ _ := lt_iff_le_not_ge

instance (α : Type u) [PartialOrder α] : PartialOrder αᵒᵈ where
  le_antisymm a b hab hba := congrArg toDual' (@le_antisymm α _ a.ofDual' b.ofDual' hba hab)

instance (α : Type u) [DecidableEq α] : DecidableEq αᵒᵈ := via_inst (DecidableEq α)

instance (α : Type u) [LT α] [h : DecidableLT α] : DecidableLT (αᵒᵈ) :=
  fun a b => h b.ofDual' a.ofDual'

instance (α : Type u) [LE α] [h : DecidableLE α] : DecidableLE (αᵒᵈ) :=
  fun a b => h b.ofDual' a.ofDual'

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
    have e : a = b ↔ b.ofDual' = a.ofDual' :=
      ⟨fun h => by subst h; rfl, fun h => congrArg toDual' h.symm⟩
    show compare b.ofDual' a.ofDual' = _
    rw [LinearOrder.compare_eq_compareOfLessAndEq]
    unfold compareOfLessAndEq'
    by_cases h₁ : b.ofDual' < a.ofDual'
    · rw [ite_eq_left h₁, ite_eq_left (show a < b from h₁)]
    · rw [ite_eq_right h₁, ite_eq_right (show ¬a < b from h₁)]
      by_cases h₂ : b.ofDual' = a.ofDual'
      · rw [ite_eq_left h₂, ite_eq_left (e.2 h₂)]
      · rw [ite_eq_right h₂, ite_eq_right (mt e.1 h₂)]

-- Mathlib/Order/BoundedOrder/Basic.lean
instance [h : Bot α] : Top αᵒᵈ := ⟨toDual' h.bot⟩
instance [h : Top α] : Bot αᵒᵈ := ⟨toDual' h.top⟩
instance [LE α] [h : OrderBot α] : OrderTop αᵒᵈ where
  le_top a := h.bot_le a.ofDual'
instance [LE α] [h : OrderTop α] : OrderBot αᵒᵈ where
  bot_le a := h.le_top a.ofDual'

instance [Nontrivial α] : Nontrivial αᵒᵈ := via_inst (Nontrivial α)

-- Mathlib/Algebra/Order/Group/Synonym.lean: algebra instances by `via_inst`
instance [Zero α] : Zero αᵒᵈ := via_inst (Zero α)
instance [Add α] : Add αᵒᵈ := via_inst (Add α)
instance [Neg α] : Neg αᵒᵈ := via_inst (Neg α)
instance [One α] : One αᵒᵈ := via_inst (One α)
instance [Mul α] : Mul αᵒᵈ := via_inst (Mul α)
instance [AddSemigroup α] : AddSemigroup αᵒᵈ := via_inst (AddSemigroup α)
instance [AddCommSemigroup α] : AddCommSemigroup αᵒᵈ := via_inst (AddCommSemigroup α)
instance [AddZeroClass α] : AddZeroClass αᵒᵈ := via_inst (AddZeroClass α)
instance [AddMonoid α] : AddMonoid αᵒᵈ := via_inst (AddMonoid α)
instance [AddCommMonoid α] : AddCommMonoid αᵒᵈ := via_inst (AddCommMonoid α)
instance [Sub α] : Sub αᵒᵈ := via_inst (Sub α)
instance [SubNegMonoid α] : SubNegMonoid αᵒᵈ := via_inst (SubNegMonoid α)

end OrderDual

/-! ## 5. Ordered algebra -/

class IsOrderedAddMonoid (α : Type u) [AddCommMonoid α] [Preorder α] : Prop where
  add_le_add_left : ∀ a b : α, a ≤ b → ∀ c, a + c ≤ b + c

class IsOrderedMonoid (α : Type u) [CommMonoid α] [Preorder α] : Prop where
  mul_le_mul_left : ∀ a b : α, a ≤ b → ∀ c, a * c ≤ b * c

class PosMulStrictMono (α : Type u) [Mul α] [Zero α] [Preorder α] : Prop where
  mul_lt_mul_of_pos_left : ∀ ⦃a : α⦄, 0 < a → ∀ ⦃b c : α⦄, b < c → a * b < a * c

class IsBotZeroClass (α : Type u) [Zero α] [LE α] : Prop where
  isBot_zero : IsBot (0 : α)

def IsAddLeftRegular [Add α] (a : α) : Prop := Function.Injective (a + ·)

-- Mathlib/Algebra/Order/GroupWithZero/Canonical.lean
class LinearOrderedCommMonoidWithZero (α : Type u) extends CommMonoidWithZero α, LinearOrder α,
    PosMulStrictMono α, OrderBot α, IsBotZeroClass α

-- Mathlib/Algebra/Order/AddGroupWithTop.lean
class LinearOrderedAddCommMonoidWithTop (α : Type u) extends
    AddCommMonoid α, LinearOrder α, IsOrderedAddMonoid α, OrderTop α where
  protected top_add' : ∀ x : α, ⊤ + x = ⊤
  protected isAddLeftRegular_of_ne_top ⦃x : α⦄ : x ≠ ⊤ → IsAddLeftRegular x

theorem LT.lt.ne' [Preorder α] {a b : α} (h : a < b) : b ≠ a := ne_of_gt h

section LinearOrderedAddCommMonoidWithTop
variable [LinearOrderedAddCommMonoidWithTop α] {a b c : α}

theorem top_add (a : α) : ⊤ + a = ⊤ := LinearOrderedAddCommMonoidWithTop.top_add' a
theorem add_top (a : α) : a + ⊤ = ⊤ := (add_comm _ _).trans (top_add _)
theorem le_top' (a : α) : a ≤ ⊤ := OrderTop.le_top a

theorem add_right_strictMono_of_ne_top (ha : a ≠ ⊤) : StrictMono (a + ·) := fun b c h => by
  refine lt_of_le_of_ne ?_ fun e => ne_of_lt h
    (LinearOrderedAddCommMonoidWithTop.isAddLeftRegular_of_ne_top ha e)
  show a + b ≤ a + c
  rw [add_comm a b, add_comm a c]
  exact IsOrderedAddMonoid.add_le_add_left b c (le_of_lt h) a

end LinearOrderedAddCommMonoidWithTop

section LinearOrderedCommMonoidWithZero
variable [LinearOrderedCommMonoidWithZero α] {a b c : α}

theorem zero_le' : 0 ≤ a := IsBotZeroClass.isBot_zero a
theorem bot_eq_zero : (⊥ : α) = 0 := le_antisymm (OrderBot.bot_le _) zero_le'
theorem pos_of_ne_zero (h : a ≠ 0) : 0 < a := lt_of_le_of_ne zero_le' (Ne.symm h)

instance (priority := 100) LinearOrderedCommMonoidWithZero.toIsOrderedMonoid :
    IsOrderedMonoid α where
  mul_le_mul_left a b hab c := by
    by_cases hc : c = 0
    · subst hc; rw [mul_zero, mul_zero]; exact le_rfl
    by_cases e : a = b
    · subst e; exact le_rfl
    rw [mul_comm a c, mul_comm b c]
    exact le_of_lt (PosMulStrictMono.mul_lt_mul_of_pos_left (pos_of_ne_zero hc)
      (lt_of_le_of_ne hab e))

theorem mul_left_cancel_of_ne_zero (ha : a ≠ 0) (h : a * b = a * c) : b = c := by
  rcases lt_trichotomy b c with h' | h' | h'
  · exact absurd h (ne_of_lt (PosMulStrictMono.mul_lt_mul_of_pos_left (pos_of_ne_zero ha) h'))
  · exact h'
  · exact absurd h.symm (ne_of_lt (PosMulStrictMono.mul_lt_mul_of_pos_left (pos_of_ne_zero ha) h'))

end LinearOrderedCommMonoidWithZero

-- Mathlib/Algebra/Order/Monoid/OrderDual.lean
instance OrderDual.isOrderedAddMonoid [AddCommMonoid α] [Preorder α] [IsOrderedAddMonoid α] :
    IsOrderedAddMonoid αᵒᵈ where
  add_le_add_left a b h c := IsOrderedAddMonoid.add_le_add_left (α := α) b.ofDual' a.ofDual' h c.ofDual'

-- Mathlib/Algebra/Order/Monoid/TypeTags.lean
instance Additive.isOrderedAddMonoid [CommMonoid α] [Preorder α] [IsOrderedMonoid α] :
    IsOrderedAddMonoid (Additive α) where
  add_le_add_left a b h c := IsOrderedMonoid.mul_le_mul_left a.toMul b.toMul h c.toMul

-- Mathlib/Algebra/Order/GroupWithZero/Canonical.lean: instLinearOrderedCommMonoidWithZeroMultiplicativeOrderDual
instance instLinearOrderedCommMonoidWithZeroMultiplicativeOrderDual
    [LinearOrderedAddCommMonoidWithTop α] :
    LinearOrderedCommMonoidWithZero (Multiplicative αᵒᵈ) where
  zero := .ofAdd <| .toDual ⊤
  zero_mul a :=
    congrArg (fun x => Multiplicative.ofAdd (OrderDual.toDual x))
      (top_add (OrderDual.ofDual a.toAdd))
  mul_zero a :=
    congrArg (fun x => Multiplicative.ofAdd (OrderDual.toDual x))
      (add_top (OrderDual.ofDual a.toAdd))
  isBot_zero _ := (le_top' _ : _ ≤ ⊤)
  -- Mathlib writes `ha.ne'`; here the elaborator gives `ha` a binder type that is unfolded to `α`.
  mul_lt_mul_of_pos_left := @fun _ ha _ _ hbc => add_right_strictMono_of_ne_top (ne_of_lt ha) hbc

-- Mathlib/Algebra/Order/GroupWithZero/Canonical.lean: instLinearOrderedAddCommMonoidWithTopOrderDualAdditive
instance instLinearOrderedAddCommMonoidWithTopOrderDualAdditive
    [LinearOrderedCommMonoidWithZero α] :
    LinearOrderedAddCommMonoidWithTop (Additive α)ᵒᵈ where
  top_add' a := by
    show OrderDual.toDual' (Additive.ofMul' (⊥ * a.ofDual'.toMul')) = OrderDual.toDual' (Additive.ofMul' ⊥)
    rw [bot_eq_zero, zero_mul]
  isAddLeftRegular_of_ne_top x hx a b h := by
    have hx' : x.ofDual'.toMul' ≠ 0 := fun e => hx (by
      show x = OrderDual.toDual' (Additive.ofMul' ⊥)
      rw [bot_eq_zero, ← e])
    have h' : x.ofDual'.toMul' * a.ofDual'.toMul' = x.ofDual'.toMul' * b.ofDual'.toMul' :=
      congrArg (fun y : (Additive α)ᵒᵈ => y.ofDual'.toMul') h
    have := mul_left_cancel_of_ne_zero hx' h'
    show OrderDual.toDual' (Additive.ofMul' a.ofDual'.toMul') =
      OrderDual.toDual' (Additive.ofMul' b.ofDual'.toMul')
    rw [this]

-- Mathlib/Algebra/Order/GroupWithZero/Canonical.lean
class LinearOrderedCommGroupWithZero (α : Type u) extends LinearOrderedCommMonoidWithZero α,
  CommGroupWithZero α

-- Mathlib/Algebra/Order/AddGroupWithTop.lean
class LinearOrderedAddCommGroupWithTop (α : Type u)
    extends AddCommMonoid α, LinearOrder α, IsOrderedAddMonoid α, OrderTop α, SubNegMonoid α,
    Nontrivial α where
  protected top_add' (x : α) : ⊤ + x = ⊤
  neg_top : -(⊤ : α) = ⊤
  add_neg_cancel_of_ne_top ⦃x : α⦄ : x ≠ ⊤ → x + -x = 0

instance LinearOrderedAddCommGroupWithTop.toLinearOrderedAddCommMonoidWithTop
    [LinearOrderedAddCommGroupWithTop α] : LinearOrderedAddCommMonoidWithTop α where
  top_add' := LinearOrderedAddCommGroupWithTop.top_add'
  isAddLeftRegular_of_ne_top a ha b c h := by
    have h' := congrArg (-a + ·) h
    simp only at h'
    rwa [← add_assoc, ← add_assoc, add_comm (-a) a,
      LinearOrderedAddCommGroupWithTop.add_neg_cancel_of_ne_top ha, zero_add, zero_add] at h'

-- Mathlib/Algebra/Order/GroupWithZero/Canonical.lean
instance [LinearOrderedAddCommGroupWithTop α] :
    LinearOrderedCommGroupWithZero (Multiplicative αᵒᵈ) where
  inv_zero := congrArg (fun x => Multiplicative.ofAdd (OrderDual.toDual x))
    (LinearOrderedAddCommGroupWithTop.neg_top (α := α))
  mul_inv_cancel _ ha := congrArg (fun x => Multiplicative.ofAdd (OrderDual.toDual x))
    (LinearOrderedAddCommGroupWithTop.add_neg_cancel_of_ne_top
      (fun h => ha (congrArg (fun x => Multiplicative.ofAdd (OrderDual.toDual x)) h)))

theorem eq_one_of_mul_self_eq_one [LinearOrderedCommMonoidWithZero α] {a : α} (h : a * a = 1) :
    a = 1 := by
  rcases lt_trichotomy a 1 with h' | h' | h'
  · by_cases ha : a = 0
    · subst ha
      rw [zero_mul] at h
      rw [h] at h'
      exact absurd h' (lt_irrefl _)
    · have := PosMulStrictMono.mul_lt_mul_of_pos_left (pos_of_ne_zero ha) h'
      rw [h, mul_one] at this
      exact absurd (lt_of_lt_of_le this (le_of_lt h')) (lt_irrefl _)
  · exact h'
  · have ha : 0 < a := lt_of_le_of_lt zero_le' h'
    have := PosMulStrictMono.mul_lt_mul_of_pos_left ha h'
    rw [h, mul_one] at this
    exact absurd (lt_of_lt_of_le this (le_of_lt h')) (lt_irrefl _)

/-! ## 6. Homomorphisms -/

structure ZeroHom (M : Type u) (N : Type v) [Zero M] [Zero N] where
  toFun : M → N
  map_zero' : toFun 0 = 0

structure OneHom (M : Type u) (N : Type v) [One M] [One N] where
  toFun : M → N
  map_one' : toFun 1 = 1

structure AddHom (M : Type u) (N : Type v) [Add M] [Add N] where
  toFun : M → N
  map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y

structure MulHom (M : Type u) (N : Type v) [Mul M] [Mul N] where
  toFun : M → N
  map_mul' : ∀ x y, toFun (x * y) = toFun x * toFun y

structure AddMonoidHom (M : Type u) (N : Type v) [AddZeroClass M] [AddZeroClass N] extends
  ZeroHom M N, AddHom M N

structure MonoidHom (M : Type u) (N : Type v) [MulOneClass M] [MulOneClass N] extends
  OneHom M N, MulHom M N

-- Mathlib/Algebra/GroupWithZero/Hom.lean
structure MonoidWithZeroHom (M : Type u) (N : Type v) [MulZeroOneClass M] [MulZeroOneClass N]
  extends ZeroHom M N, MonoidHom M N

infixr:25 " →+ " => AddMonoidHom
infixr:25 " →*₀ " => MonoidWithZeroHom

structure RingHom (α : Type u) (β : Type v) [Semiring α] [Semiring β] extends α →*₀ β where
  map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y

infixr:25 " →+* " => RingHom

-- Mathlib/Algebra/Order/Hom/Monoid.lean
structure OrderAddMonoidHom (α : Type u) (β : Type v) [Preorder α] [Preorder β] [AddZeroClass α]
    [AddZeroClass β] extends α →+ β where
  monotone' : Monotone toFun

structure OrderMonoidWithZeroHom (α : Type u) (β : Type v) [Preorder α] [Preorder β]
    [MulZeroOneClass α] [MulZeroOneClass β] extends α →*₀ β where
  monotone' : Monotone toFun

infixr:25 " →+o " => OrderAddMonoidHom
infixr:25 " →*₀o " => OrderMonoidWithZeroHom

structure MulEquiv (M : Type u) (N : Type v) [Mul M] [Mul N] extends M ≃ N where
  map_mul' : ∀ x y, toFun (x * y) = toFun x * toFun y

structure OrderMonoidIso (α : Type u) (β : Type v) [Preorder α] [Preorder β] [Mul α] [Mul β]
    extends MulEquiv α β where
  map_le_map_iff' {a b : α} : toFun a ≤ toFun b ↔ a ≤ b

infixl:25 " ≃*o " => OrderMonoidIso

section Homs
variable [MulZeroOneClass α] [MulZeroOneClass β] [MulZeroOneClass γ]

instance MonoidWithZeroHom.funLike : FunLike (α →*₀ β) α β where
  coe f := f.toFun
  coe_injective' f g h := by
    rcases f with ⟨⟨f, _⟩, _, _⟩; rcases g with ⟨⟨g, _⟩, _, _⟩
    change f = g at h; subst h; rfl

def MonoidWithZeroHom.comp (g : β →*₀ γ) (f : α →*₀ β) : α →*₀ γ where
  toFun x := g (f x)
  map_zero' := by show g.toFun (f.toFun 0) = 0; rw [f.map_zero', g.map_zero']
  map_one' := by show g.toFun (f.toFun 1) = 1; rw [f.map_one', g.map_one']
  map_mul' x y := by
    show g.toFun (f.toFun (x * y)) = g.toFun (f.toFun x) * g.toFun (f.toFun y)
    rw [f.map_mul', g.map_mul']

end Homs

section RingHoms
variable {R : Type u} {S : Type v} {T : Type w} [Semiring R] [Semiring S] [Semiring T]

instance RingHom.funLike : FunLike (R →+* S) R S where
  coe f := f.toFun
  coe_injective' f g h := by
    rcases f with ⟨⟨⟨f, _⟩, _, _⟩, _⟩; rcases g with ⟨⟨⟨g, _⟩, _, _⟩, _⟩
    change f = g at h; subst h; rfl

def RingHom.id (R : Type u) [Semiring R] : R →+* R where
  toFun x := x
  map_zero' := rfl
  map_one' := rfl
  map_mul' _ _ := rfl
  map_add' _ _ := rfl

def RingHom.comp (g : S →+* T) (f : R →+* S) : R →+* T :=
  { g.toMonoidWithZeroHom.comp f.toMonoidWithZeroHom with
    map_add' x y := by
      show g.toFun (f.toFun (x + y)) = g.toFun (f.toFun x) + g.toFun (f.toFun y)
      rw [f.map_add', g.map_add'] }

end RingHoms

section OrderHoms
variable [Preorder α] [Preorder β]

instance OrderAddMonoidHom.funLike [AddZeroClass α] [AddZeroClass β] : FunLike (α →+o β) α β where
  coe f := f.toFun
  coe_injective' f g h := by
    rcases f with ⟨⟨⟨f, _⟩, _⟩, _⟩; rcases g with ⟨⟨⟨g, _⟩, _⟩, _⟩
    change f = g at h; subst h; rfl

protected theorem OrderAddMonoidHom.map_add [AddZeroClass α] [AddZeroClass β] (f : α →+o β)
    (a b : α) : f (a + b) = f a + f b :=
  f.map_add' a b

protected theorem OrderAddMonoidHom.map_zero [AddZeroClass α] [AddZeroClass β] (f : α →+o β) :
    f 0 = 0 :=
  f.map_zero'

instance OrderMonoidWithZeroHom.funLike [MulZeroOneClass α] [MulZeroOneClass β] :
    FunLike (α →*₀o β) α β where
  coe f := f.toFun
  coe_injective' f g h := by
    rcases f with ⟨⟨⟨f, _⟩, _, _⟩, _⟩; rcases g with ⟨⟨⟨g, _⟩, _, _⟩, _⟩
    change f = g at h; subst h; rfl

def OrderMonoidIso.symm [Mul α] [Mul β] (f : α ≃*o β) : β ≃*o α where
  toFun := f.invFun
  invFun := f.toFun
  left_inv := f.right_inv
  right_inv := f.left_inv
  map_mul' x y := by
    rw [← f.left_inv (f.invFun x * f.invFun y), f.map_mul', f.right_inv, f.right_inv]
  map_le_map_iff' {a b} := by
    rw [← f.map_le_map_iff', f.right_inv, f.right_inv]

def OrderMonoidIso.toOrderMonoidWithZeroHom [MulZeroOneClass α] [MulZeroOneClass β]
    (f : α ≃*o β) : α →*₀o β where
  toFun := f.toFun
  map_zero' := by
    have := f.map_mul' 0 (f.invFun 0)
    rwa [zero_mul, f.right_inv, mul_zero] at this
  map_one' := by
    have := f.map_mul' 1 (f.invFun 1)
    rwa [one_mul, f.right_inv, mul_one, eq_comm] at this
  map_mul' := f.map_mul'
  monotone' _ _ h := f.map_le_map_iff'.2 h

end OrderHoms

/-! ## 7. `Finset` and `Ideal` stubs -/

structure Finset (α : Type u) where
  val : List α

instance : Membership α (Finset α) := ⟨fun s a => a ∈ s.val⟩

def Finset.sum [AddCommMonoid β] (s : Finset α) (f : α → β) : β := s.val.foldr (fun a b => f a + b) 0

syntax "∑ " ident " ∈ " term ", " term:67 : term
macro_rules
  | `(∑ $x ∈ $s, $b) => `(Finset.sum $s (fun $x => $b))

structure Ideal (R : Type u) [Semiring R] where
  carrier : R → Prop
  zero_mem' : carrier 0
  add_mem' : ∀ {a b}, carrier a → carrier b → carrier (a + b)
  smul_mem' : ∀ (c : R) {x}, carrier x → carrier (c * x)

namespace Ideal
variable {R : Type u} {S : Type v} [CommRing R] [CommRing S]

instance : Membership R (Ideal R) := ⟨fun I x => I.carrier x⟩
instance : LE (Ideal R) := ⟨fun I J => ∀ ⦃x⦄, x ∈ I → x ∈ J⟩

theorem ext {I J : Ideal R} (h : ∀ x, x ∈ I ↔ x ∈ J) : I = J := by
  rcases I with ⟨I, _, _, _⟩; rcases J with ⟨J, _, _, _⟩
  have : I = J := funext fun x => propext (h x)
  subst this; rfl

theorem neg_mem {I : Ideal R} {x : R} (h : x ∈ I) : -x ∈ I := by
  have := I.smul_mem' (-1) h
  rwa [neg_mul, one_mul] at this

def comap (f : R →+* S) (I : Ideal S) : Ideal R where
  carrier x := f x ∈ I
  zero_mem' := by show f.toFun 0 ∈ I; rw [f.map_zero']; exact I.zero_mem'
  add_mem' {a b} ha hb := by show f.toFun (a + b) ∈ I; rw [f.map_add']; exact I.add_mem' ha hb
  smul_mem' c x hx := by show f.toFun (c * x) ∈ I; rw [f.map_mul']; exact I.smul_mem' _ hx

/-- Stub: `R ⧸ J`, the quotient by the relation of `QuotientAddGroup.leftRel`. -/
def Quotient (J : Ideal R) : Type u := Quot fun a b : R => -a + b ∈ J

end Ideal

macro:35 R:term:36 " ⧸ " J:term:36 : term => `(Ideal.Quotient (R := $R) $J)

/-
Stub: the ring structure of `R ⧸ J`. The source proofs only need `Ideal.Quotient.mk J` to be a
ring hom whose function is `Quot.mk`, so the ring structure is an axiom here.
-/
axiom Ideal.Quotient.commRing {R : Type u} [CommRing R] (J : Ideal R) : CommRing (R ⧸ J)
noncomputable instance {R : Type u} [CommRing R] (J : Ideal R) : CommRing (R ⧸ J) :=
  Ideal.Quotient.commRing J

namespace Ideal.Quotient
variable {R : Type u} [CommRing R] {J : Ideal R}
axiom mk_zero : @Eq (R ⧸ J) (Quot.mk _ 0) 0
axiom mk_one : @Eq (R ⧸ J) (Quot.mk _ 1) 1
axiom mk_mul (a b : R) :
  @Eq (R ⧸ J) (Quot.mk _ (a * b)) (@HMul.hMul (R ⧸ J) (R ⧸ J) _ _ (Quot.mk _ a) (Quot.mk _ b))
axiom mk_add (a b : R) :
  @Eq (R ⧸ J) (Quot.mk _ (a + b)) (@HAdd.hAdd (R ⧸ J) (R ⧸ J) _ _ (Quot.mk _ a) (Quot.mk _ b))

noncomputable def mk (J : Ideal R) : R →+* R ⧸ J where
  toFun := Quot.mk _
  map_zero' := mk_zero
  map_one' := mk_one
  map_mul' := mk_mul
  map_add' := mk_add
end Ideal.Quotient

/-! ## 8. `Valuation` (Mathlib/RingTheory/Valuation/Basic.lean) -/

variable {K : Type u} {F : Type u} {R : Type u} [DivisionRing K]

section
variable (F R) (Γ₀ : Type v) [LinearOrderedCommMonoidWithZero Γ₀] [Ring R]

structure Valuation extends R →*₀ Γ₀ where
  map_add_le_max' : ∀ x y, toFun (x + y) ≤ max (toFun x) (toFun y)

end

namespace Valuation
open Function

variable {Γ₀ : Type v} {Γ'₀ : Type w} {Γ''₀ : Type u₁}

section Basic
variable [Ring R]

section Monoid
variable [LinearOrderedCommMonoidWithZero Γ₀] [LinearOrderedCommMonoidWithZero Γ'₀]

theorem toMonoidWithZeroHom_injective :
    Injective (toMonoidWithZeroHom : Valuation R Γ₀ → R →*₀ Γ₀) := by
  rintro ⟨f, _⟩ g hfg; cases g; cases hfg; rfl

@[macro_inline]
instance : FunLike (Valuation R Γ₀) R Γ₀ where
  coe f := f.toMonoidWithZeroHom
  coe_injective' := DFunLike.coe_injective.comp toMonoidWithZeroHom_injective

@[ext]
theorem ext {v₁ v₂ : Valuation R Γ₀} (h : ∀ r, v₁ r = v₂ r) : v₁ = v₂ :=
  DFunLike.coe_injective (funext h)

variable (v : Valuation R Γ₀)

protected theorem map_zero : v 0 = 0 :=
  v.map_zero'

protected theorem map_one : v 1 = 1 :=
  v.map_one'

protected theorem map_mul : ∀ x y, v (x * y) = v x * v y :=
  v.map_mul'

protected theorem map_add : ∀ x y, v (x + y) ≤ max (v x) (v y) :=
  v.map_add_le_max'

theorem map_add_le {x y g} (hx : v x ≤ g) (hy : v y ≤ g) : v (x + y) ≤ g :=
  le_trans (v.map_add x y) <| max_le hx hy

theorem map_add_lt {x y g} (hx : v x < g) (hy : v y < g) : v (x + y) < g :=
  lt_of_le_of_lt (v.map_add x y) <| max_lt hx hy

theorem map_sum_le {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀}
    (hf : ∀ i ∈ s, v (f i) ≤ g) : v (∑ i ∈ s, f i) ≤ g := by
  obtain ⟨l⟩ := s
  induction l with
  | nil => exact v.map_zero ▸ zero_le'
  | cons a l ih =>
    exact v.map_add_le (hf a (List.mem_cons_self ..))
      (ih fun i hi => hf i (List.mem_cons_of_mem _ hi))

theorem map_sum_lt {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀} (hg : g ≠ 0)
    (hf : ∀ i ∈ s, v (f i) < g) : v (∑ i ∈ s, f i) < g := by
  obtain ⟨l⟩ := s
  induction l with
  | nil => exact v.map_zero ▸ pos_of_ne_zero hg
  | cons a l ih =>
    exact v.map_add_lt (hf a (List.mem_cons_self ..))
      (ih fun i hi => hf i (List.mem_cons_of_mem _ hi))

theorem map_sum_lt' {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀} (hg : 0 < g)
    (hf : ∀ i ∈ s, v (f i) < g) : v (∑ i ∈ s, f i) < g :=
  v.map_sum_lt (ne_of_gt hg) hf

protected theorem map_pow : ∀ (x) (n : Nat), v (x ^ n) = v x ^ n := by
  intro x n
  induction n with
  | zero => rw [pow_zero, pow_zero, v.map_one]
  | succ n ih => rw [pow_succ, pow_succ, v.map_mul, ih]

theorem zero_iff [Nontrivial Γ₀] (v : Valuation K Γ₀) {x : K} : v x = 0 ↔ x = 0 := by
  constructor
  · intro h
    by_cases hx : x = 0
    · exact hx
    · have := v.map_mul x x⁻¹
      rw [DivisionRing.mul_inv_cancel x hx, v.map_one, h, zero_mul] at this
      exact absurd this.symm zero_ne_one_of_nontrivial
  · intro h; subst h; exact v.map_zero

theorem ne_zero_iff [Nontrivial Γ₀] (v : Valuation K Γ₀) {x : K} : v x ≠ 0 ↔ x ≠ 0 :=
  not_congr v.zero_iff

/-- A ring homomorphism `S → R` induces a map `Valuation R Γ₀ → Valuation S Γ₀`. -/
def comap {S : Type u₁} [Ring S] (f : S →+* R) (v : Valuation R Γ₀) : Valuation S Γ₀ where
  toMonoidWithZeroHom := .comp v.toMonoidWithZeroHom f.toMonoidWithZeroHom
  map_add_le_max' x y := by
    show v (f (x + y)) ≤ max (v (f x)) (v (f y))
    rw [show f (x + y) = f x + f y from f.map_add' x y]
    exact v.map_add _ _

@[simp]
theorem comap_apply {S : Type u₁} [Ring S] (f : S →+* R) (v : Valuation R Γ₀) (s : S) :
    v.comap f s = v (f s) := rfl

@[simp]
theorem comap_id : v.comap (RingHom.id R) = v :=
  ext fun _r => rfl

theorem comap_comp {S₁ : Type u₁} {S₂ : Type u₂} [Ring S₁] [Ring S₂] (f : S₁ →+* S₂)
    (g : S₂ →+* R) : v.comap (g.comp f) = (v.comap g).comap f :=
  ext fun _r => rfl

/-- A `≤`-preserving group homomorphism `Γ₀ → Γ'₀` induces a map `Valuation R Γ₀ → Valuation R Γ'₀`.
-/
def map (f : Γ₀ →*₀o Γ'₀) (v : Valuation R Γ₀) : Valuation R Γ'₀ where
  toMonoidWithZeroHom := .comp f.toMonoidWithZeroHom v.toMonoidWithZeroHom
  map_add_le_max' r s :=
    calc
      f (v (r + s)) ≤ f (max (v r) (v s)) := f.monotone' (v.map_add r s)
      _ = max (f (v r)) (f (v s)) := f.monotone'.map_max _ _

@[simp]
theorem map_apply (f : Γ₀ →*₀o Γ'₀) (v : Valuation R Γ₀) (r : R) :
    v.map f r = f (v r) := rfl

/-- Two valuations on `R` are defined to be equivalent if they induce the same preorder on `R`. -/
def IsEquiv (v₁ : Valuation R Γ₀) (v₂ : Valuation R Γ'₀) : Prop :=
  ∀ r s, v₁ r ≤ v₁ s ↔ v₂ r ≤ v₂ s

@[simp]
theorem map_neg (x : R) : v (-x) = v x := by
  have h₁ : v (-1) * v (-1) = 1 := by rw [← v.map_mul, neg_mul, one_mul, neg_neg, v.map_one]
  rw [show -x = -1 * x by rw [neg_mul, one_mul], v.map_mul, eq_one_of_mul_self_eq_one h₁, one_mul]

theorem map_sub (x y : R) : v (x - y) ≤ max (v x) (v y) := by
  rw [sub_eq_add_neg, ← v.map_neg y]
  exact v.map_add _ _

theorem map_sub_le {x y g} (hx : v x ≤ g) (hy : v y ≤ g) : v (x - y) ≤ g := by
  rw [sub_eq_add_neg]
  exact v.map_add_le hx <| (v.map_neg y).symm ▸ hy

variable {x y : R}

theorem sub_add_cancel' (x y : R) : y - x + x = y := by
  rw [sub_eq_add_neg, add_assoc, neg_add_cancel, add_zero]

theorem map_add_of_distinct_val (h : v x ≠ v y) : v (x + y) = max (v x) (v y) := by
  have key : ∀ {a b : R}, v a < v b → v (a + b) = v b := fun {a b} hab => by
    have h₁ : v (a + b) ≤ v b := by
      have := v.map_add a b
      rwa [max_comm, max_eq_left (le_of_lt hab)] at this
    refine le_antisymm h₁ ?_
    have h₂ := v.map_add (-a) (a + b)
    rw [← add_assoc, neg_add_cancel, zero_add, v.map_neg] at h₂
    rw [max_def] at h₂
    split at h₂
    · exact h₂
    · exact absurd (lt_of_lt_of_le hab h₂) (lt_irrefl _)
  rcases lt_trichotomy (v x) (v y) with hxy | hxy | hxy
  · rw [key hxy, max_comm, max_eq_left (le_of_lt hxy)]
  · exact absurd hxy h
  · rw [add_comm, key hxy, max_eq_left (le_of_lt hxy)]

theorem map_eq_of_sub_lt (h : v (y - x) < v x) : v y = v x := by
  have := Valuation.map_add_of_distinct_val v (ne_of_gt h).symm
  rw [max_comm, max_eq_left (le_of_lt h), sub_add_cancel'] at this
  exact this

/-- An ordered monoid isomorphism `Γ₀ ≃ Γ'₀` induces an equivalence
`Valuation R Γ₀ ≃ Valuation R Γ'₀`. -/
def congr (f : Γ₀ ≃*o Γ'₀) : Valuation R Γ₀ ≃ Valuation R Γ'₀ where
  toFun := map f.toOrderMonoidWithZeroHom
  invFun := map f.symm.toOrderMonoidWithZeroHom
  left_inv _ := ext fun _ => f.left_inv _
  right_inv _ := ext fun _ => f.right_inv _

end Monoid

end Basic

namespace IsEquiv

variable [Ring R] [LinearOrderedCommMonoidWithZero Γ₀] [LinearOrderedCommMonoidWithZero Γ'₀]
  [LinearOrderedCommMonoidWithZero Γ''₀]
  {v : Valuation R Γ₀} {v₁ : Valuation R Γ₀} {v₂ : Valuation R Γ'₀} {v₃ : Valuation R Γ''₀}

theorem refl : v.IsEquiv v := fun _ _ => Iff.refl _

theorem symm (h : v₁.IsEquiv v₂) : v₂.IsEquiv v₁ := fun _ _ => Iff.symm (h _ _)

theorem trans (h₁₂ : v₁.IsEquiv v₂) (h₂₃ : v₂.IsEquiv v₃) : v₁.IsEquiv v₃ := fun _ _ =>
  Iff.trans (h₁₂ _ _) (h₂₃ _ _)

theorem of_eq {v' : Valuation R Γ₀} (h : v = v') : v.IsEquiv v' := by subst h; exact refl

theorem map {v' : Valuation R Γ₀} (f : Γ₀ →*₀o Γ'₀) (inf : Injective f)
    (h : v.IsEquiv v') : (v.map f).IsEquiv (v'.map f) :=
  let H : StrictMono f := f.monotone'.strictMono_of_injective inf
  fun r s => by
    show f (v r) ≤ f (v s) ↔ f (v' r) ≤ f (v' s)
    rw [H.le_iff_le, H.le_iff_le]
    exact h r s

/-- `comap` preserves equivalence. -/
theorem comap {S : Type u₁} [Ring S] (f : S →+* R) (h : v₁.IsEquiv v₂) :
    (v₁.comap f).IsEquiv (v₂.comap f) := fun r s => h (f r) (f s)

theorem eq_iff (h : v₁.IsEquiv v₂) {r s : R} : v₁ r = v₁ s ↔ v₂ r = v₂ s :=
  ⟨fun e => le_antisymm ((h r s).1 (e ▸ le_rfl)) ((h s r).1 (e ▸ le_rfl)),
   fun e => le_antisymm ((h r s).2 (e ▸ le_rfl)) ((h s r).2 (e ▸ le_rfl))⟩

theorem eq_zero (h : v₁.IsEquiv v₂) {r : R} : v₁ r = 0 ↔ v₂ r = 0 := by
  have : v₁ r = v₁ 0 ↔ v₂ r = v₂ 0 := h.eq_iff
  rwa [v₁.map_zero, v₂.map_zero] at this

end IsEquiv

section Supp

variable [CommRing R] [LinearOrderedCommMonoidWithZero Γ₀] (v : Valuation R Γ₀)

/-- The support of a valuation `v : R → Γ₀` is the ideal of `R` where `v` vanishes. -/
def supp : Ideal R where
  carrier x := v x = 0
  zero_mem' := v.map_zero
  add_mem' {x y} hx hy := by
    have := v.map_add x y
    rw [show v x = 0 from hx, show v y = 0 from hy, max_eq_left le_rfl] at this
    exact le_antisymm this zero_le'
  smul_mem' c x hx := by
    show v (c * x) = 0
    rw [v.map_mul, show v x = 0 from hx, mul_zero]

@[simp]
theorem mem_supp_iff (x : R) : x ∈ supp v ↔ v x = 0 :=
  Iff.rfl

theorem map_add_supp (a : R) {s : R} (h : s ∈ supp v) : v (a + s) = v a := by
  have aux : ∀ a s, v s = 0 → v (a + s) ≤ v a := by
    intro a' s' h'
    refine le_trans (v.map_add a' s') (max_le le_rfl ?_)
    rw [h']; exact zero_le'
  apply le_antisymm (aux a s h)
  have := aux (a + s) (-s) (by rw [v.map_neg]; exact h)
  rwa [add_assoc, add_neg_cancel, add_zero] at this

theorem comap_supp {S : Type u₁} [CommRing S] (f : S →+* R) :
    supp (v.comap f) = Ideal.comap f v.supp :=
  Ideal.ext fun _ => Iff.rfl

end Supp

end Valuation

section Group
variable {Γ₀ : Type v} [LinearOrderedCommGroupWithZero Γ₀]

theorem inv_mul_cancel₀ {a : Γ₀} (h : a ≠ 0) : a⁻¹ * a = 1 := by
  rw [mul_comm]; exact GroupWithZero.mul_inv_cancel a h

-- Mathlib/Algebra/GroupWithZero/Units/Lemmas.lean: map_inv₀, map_div₀ (for valuations only)
theorem map_inv₀ (v : Valuation K Γ₀) (x : K) : v x⁻¹ = (v x)⁻¹ := by
  by_cases hx : x = 0
  · subst hx; rw [DivisionRing.inv_zero, v.map_zero, GroupWithZero.inv_zero]
  · have h₁ : v x * v x⁻¹ = 1 := by rw [← v.map_mul, DivisionRing.mul_inv_cancel x hx, v.map_one]
    have h₂ : v x ≠ 0 := (v.ne_zero_iff).2 hx
    rw [← one_mul (v x⁻¹), ← inv_mul_cancel₀ h₂, mul_assoc, h₁, mul_one]

theorem map_div₀ (v : Valuation K Γ₀) (x y : K) : v (x / y) = v x / v y := by
  rw [DivisionRing.div_eq_mul_inv, v.map_mul, map_inv₀, DivInvMonoid.div_eq_mul_inv]

end Group

/-! ## 9. Quotient valuations (Mathlib/RingTheory/Valuation/Quotient.lean) -/

noncomputable section
namespace Valuation

variable {R : Type u} {Γ₀ : Type v} [CommRing R] [LinearOrderedCommMonoidWithZero Γ₀]
variable (v : Valuation R Γ₀)

/-- If `hJ : J ⊆ supp v` then `onQuotVal hJ` is the induced function on `R / J` as a function.
Note: it's just the function; the valuation is `onQuot hJ`. -/
def onQuotVal {J : Ideal R} (hJ : J ≤ supp v) : R ⧸ J → Γ₀ := fun q =>
  Quot.liftOn q v fun a b h => by
    have := v.map_add_supp a (hJ h)
    rwa [← add_assoc, add_neg_cancel, zero_add, eq_comm] at this

/-- The extension of valuation `v` on `R` to valuation on `R / J` if `J ⊆ supp v`. -/
def onQuot {J : Ideal R} (hJ : J ≤ supp v) : Valuation (R ⧸ J) Γ₀ where
  toFun := v.onQuotVal hJ
  map_zero' := by rw [← Ideal.Quotient.mk_zero]; exact v.map_zero
  map_one' := by rw [← Ideal.Quotient.mk_one]; exact v.map_one
  map_mul' xbar ybar := by
    induction xbar using Quot.ind; induction ybar using Quot.ind
    rw [← Ideal.Quotient.mk_mul]; exact v.map_mul _ _
  map_add_le_max' xbar ybar := by
    induction xbar using Quot.ind; induction ybar using Quot.ind
    rw [← Ideal.Quotient.mk_add]; exact v.map_add _ _

@[simp]
theorem onQuot_comap_eq {J : Ideal R} (hJ : J ≤ supp v) :
    (v.onQuot hJ).comap (Ideal.Quotient.mk J) = v :=
  ext fun _ => rfl

theorem self_le_supp_comap (J : Ideal R) (v : Valuation (R ⧸ J) Γ₀) :
    J ≤ (v.comap (Ideal.Quotient.mk J)).supp := by
  intro x hx
  show v (Quot.mk _ x) = 0
  have : (Quot.mk _ x : R ⧸ J) = Quot.mk _ 0 :=
    Quot.sound (show -x + 0 ∈ J by rw [add_zero]; exact Ideal.neg_mem hx)
  rw [this, Ideal.Quotient.mk_zero]
  exact v.map_zero

@[simp]
theorem comap_onQuot_eq (J : Ideal R) (v : Valuation (R ⧸ J) Γ₀) :
    (v.comap (Ideal.Quotient.mk J)).onQuot (v.self_le_supp_comap J) = v :=
  ext fun q => Quot.inductionOn q fun _ => rfl

end Valuation
end

theorem _root_.Iff.ne {a b : α} {c d : β} (h : a = b ↔ c = d) : a ≠ b ↔ c ≠ d := not_congr h

/-! ## 10. `AddValuation` as a `structure +defeq` (Mathlib/RingTheory/Valuation/Basic.lean) -/

section AddMonoid

variable (R) [Ring R] (Γ₀ : Type v) [LinearOrderedAddCommMonoidWithTop Γ₀]

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation
/-- The type of `Γ₀`-valued additive valuations on `R`. -/
structure +defeq AddValuation where
  /-- The `AddValuation` with the given underlying `Valuation`. Use `AddValuation.ofValuation`. -/
  ofValuation' ::
  /-- The underlying `Valuation`. Use `AddValuation.toValuation`. -/
  toValuation' : Valuation R (Multiplicative Γ₀ᵒᵈ)

end AddMonoid

namespace AddValuation
open Function

variable {Γ₀ : Type v} {Γ'₀ : Type w}

section Basic

section Monoid
variable [Ring R] [LinearOrderedAddCommMonoidWithTop Γ₀] [LinearOrderedAddCommMonoidWithTop Γ'₀]
  (v : AddValuation R Γ₀)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.instFunLike
-- The source instance has another domain (`Valuation` instead of `AddValuation`) and another
-- codomain (`Multiplicative Γ₀ᵒᵈ` instead of `Γ₀`); the solver opens both synonyms of the codomain.
@[macro_inline]
instance : FunLike (AddValuation R Γ₀) R Γ₀ :=
  via_inst (FunLike (Valuation R (Multiplicative Γ₀ᵒᵈ)) R (Multiplicative Γ₀ᵒᵈ))

section

variable (f : R → Γ₀) (h0 : f 0 = ⊤) (h1 : f 1 = 0)
variable (hadd : ∀ x y, min (f x) (f y) ≤ f (x + y)) (hmul : ∀ x y, f (x * y) = f x + f y)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.of
-- `convert%` on hypotheses: the solver turns `⊤`/`0`/`min`/`+` of `Γ₀` into `0`/`1`/`max`/`*` of
-- `Multiplicative Γ₀ᵒᵈ`, and `min (f x) (f y) ≤ f (x + y)` into `v (x + y) ≤ max ...`.
/-- An alternate constructor of `AddValuation`, that doesn't reference `Multiplicative Γ₀ᵒᵈ` -/
def of : AddValuation R Γ₀ := ofValuation' {
  toFun r := Multiplicative.ofAdd (OrderDual.toDual (f r))
  map_one' := convert% h1
  map_zero' := convert% h0
  map_add_le_max' := convert% hadd
  map_mul' := convert% hmul }

variable {h0} {h1} {hadd} {hmul} {r : R}

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.of_apply
@[simp]
theorem of_apply : (of f h0 h1 hadd hmul) r = f r := rfl

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.toValuation
/-- The `Valuation` associated to an `AddValuation` (useful if the latter is constructed using
`AddValuation.of`). -/
def toValuation : AddValuation R Γ₀ ≃ Valuation R (Multiplicative Γ₀ᵒᵈ) :=
  ⟨toValuation', ofValuation', fun _ => rfl, fun _ => rfl⟩

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.ofValuation
/-- The `AddValuation` associated to a `Valuation`.
-/
def ofValuation : Valuation R (Multiplicative Γ₀ᵒᵈ) ≃ AddValuation R Γ₀ :=
  toValuation.symm

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.ofValuation_symm_eq ... ofValuation_apply
@[simp]
theorem ofValuation_symm_eq : ofValuation.symm = toValuation (R := R) (Γ₀ := Γ₀) := rfl

@[simp]
theorem toValuation_symm_eq : toValuation.symm = ofValuation (R := R) (Γ₀ := Γ₀) := rfl

@[simp]
theorem ofValuation_toValuation : ofValuation (toValuation v) = v := rfl

@[simp]
theorem toValuation_ofValuation (v : Valuation R (Multiplicative Γ₀ᵒᵈ)) :
    toValuation (ofValuation v) = v := rfl

@[simp]
theorem toValuation_apply (r : R) :
    toValuation v r = Multiplicative.ofAdd (OrderDual.toDual (v r)) :=
  rfl

@[simp]
theorem ofValuation_apply (v : Valuation R (Multiplicative Γ₀ᵒᵈ)) (r : R) :
    ofValuation v r = OrderDual.ofDual (Multiplicative.toAdd (v r)) :=
  rfl

end

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_zero ... map_add
-- `convert% Valuation.foo v.toValuation'`: a lemma about the underlying valuation.
@[simp]
theorem map_zero : v 0 = (⊤ : Γ₀) :=
  convert% Valuation.map_zero v.toValuation'

@[simp]
theorem map_one : v 1 = (0 : Γ₀) :=
  convert% Valuation.map_one v.toValuation'

@[simp]
theorem map_mul : ∀ (x y : R), v (x * y) = v x + v y :=
  convert% Valuation.map_mul v.toValuation'

-- `simp`-normal form is `map_add'`
theorem map_add : ∀ (x y : R), min (v x) (v y) ≤ v (x + y) :=
  convert% Valuation.map_add v.toValuation'

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_le_add ... map_lt_sum'
-- `revert` + a single `convert%`: after `revert`, the hypotheses about `v` are premises of the
-- converted statement, and the author gives the implicit arguments of the source lemma explicitly.
theorem map_le_add {x y : R} {g : Γ₀} (hx : g ≤ v x) (hy : g ≤ v y) : g ≤ v (x + y) := by
  revert hx hy; exact convert% v.toValuation'.map_add_le (x := x) (y := y) (g := .ofAdd (.toDual g))

theorem map_lt_add {x y : R} {g : Γ₀} (hx : g < v x) (hy : g < v y) : g < v (x + y) := by
  revert hx hy; exact convert% v.toValuation'.map_add_lt (x := x) (y := y) (g := .ofAdd (.toDual g))

theorem map_le_sum {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀}
    (hf : ∀ i ∈ s, g ≤ v (f i)) : g ≤ v (∑ i ∈ s, f i) := by
  revert hf; exact convert% v.toValuation'.map_sum_le (s := s) (f := f) (g := .ofAdd (.toDual g))

theorem map_lt_sum {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀} (hg : g ≠ ⊤)
    (hf : ∀ i ∈ s, g < v (f i)) : g < v (∑ i ∈ s, f i) := by
  revert hg hf; exact convert% v.toValuation'.map_sum_lt (s := s) (f := f) (g := .ofAdd (.toDual g))

theorem map_lt_sum' {ι : Type u₁} {s : Finset ι} {f : ι → R} {g : Γ₀} (hg : g < ⊤)
    (hf : ∀ i ∈ s, g < v (f i)) : g < v (∑ i ∈ s, f i) := by
  revert hg hf; exact convert% v.toValuation'.map_sum_lt' (s := s) (f := f) (g := .ofAdd (.toDual g))

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_pow
-- The solver turns `npow` of `Multiplicative Γ₀ᵒᵈ` into `nsmul` of `Γ₀`.
@[simp]
theorem map_pow : ∀ (x : R) (n : Nat), v (x ^ n) = n • (v x) :=
  convert% Valuation.map_pow v.toValuation'

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.ext
-- An equality of `AddValuation` values: `congrArg` of the constructor, `convert%` on the
-- hypothesis only.
@[ext]
theorem ext {v₁ v₂ : AddValuation R Γ₀} (h : ∀ r, v₁ r = v₂ r) : v₁ = v₂ :=
  congrArg ofValuation' (Valuation.ext (v₁ := v₁.toValuation') (v₂ := v₂.toValuation') (convert% h))

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.top_iff, ne_top_iff
-- `Iff` statements; the source needs the instance `Nontrivial (Multiplicative Γ₀ᵒᵈ)`.
/-- If `v` is an additive valuation on a division ring then `v(x) = ⊤` iff `x = 0`. -/
@[simp]
theorem top_iff [Nontrivial Γ₀] (v : AddValuation K Γ₀) {x : K} : v x = (⊤ : Γ₀) ↔ x = 0 :=
  convert% v.toValuation'.zero_iff

theorem ne_top_iff [Nontrivial Γ₀] (v : AddValuation K Γ₀) {x : K} : v x ≠ (⊤ : Γ₀) ↔ x ≠ 0 :=
  convert% v.toValuation'.ne_zero_iff

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.comap, comap_id, comap_comp
/-- A ring homomorphism `S → R` induces a map `AddValuation R Γ₀ → AddValuation S Γ₀`. -/
def comap {S : Type u₁} [Ring S] (f : S →+* R) (v : AddValuation R Γ₀) : AddValuation S Γ₀ :=
  ofValuation' (Valuation.comap f v.toValuation')

@[simp]
theorem comap_id : v.comap (RingHom.id R) = v :=
  congrArg ofValuation' (Valuation.comap_id v.toValuation')

theorem comap_comp {S₁ : Type u₁} {S₂ : Type u₂} [Ring S₁] [Ring S₂] (f : S₁ →+* S₂)
    (g : S₂ →+* R) : v.comap (g.comp f) = (v.comap g).comap f :=
  congrArg ofValuation' (Valuation.comap_comp v.toValuation' f g)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map
-- The data field contains explicit conversions, the proof fields `map_mul'`, `map_one'` and
-- `map_zero'` use `convert%`, and `monotone'` uses `unsealing_structure` (see the
-- `expect_failure` below).
/-- A `≤`-preserving, `⊤`-preserving group homomorphism `Γ₀ → Γ'₀` induces a map
  `AddValuation R Γ₀ → AddValuation R Γ'₀`.
-/
def map (f : Γ₀ →+o Γ'₀) (ht : f ⊤ = ⊤) (v : AddValuation R Γ₀) :
    AddValuation R Γ'₀ := ofValuation' <|
  @Valuation.map R (Multiplicative Γ₀ᵒᵈ) (Multiplicative Γ'₀ᵒᵈ) _ _ _
    { toFun x :=
        Multiplicative.ofAdd (OrderDual.toDual (f (OrderDual.ofDual (Multiplicative.toAdd x))))
      map_mul' := convert% f.map_add
      map_one' := convert% f.map_zero
      map_zero' := convert% ht
      monotone' := by
        unsealing_structure Multiplicative => unsealing_structure OrderDual =>
          exact fun _ _ h => f.monotone' h } v.toValuation'

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_apply
@[simp]
theorem map_apply (f : Γ₀ →+o Γ'₀) (ht : f ⊤ = ⊤) (v : AddValuation R Γ₀) (r : R) :
    v.map f ht r = f (v r) := rfl

/-
The solver fails on the direct `convert%` for `monotone'`. The order of
`Multiplicative Γ₀ᵒᵈ` is the reverse of the order of `Γ₀`. So the target `Monotone` statement
becomes `b ≤ a → f b ≤ f a` after unsealing, and it is not definitionally equal to
`a ≤ b → f a ≤ f b`. In Mathlib this field keeps `unsealing_structure`.
-/
expect_failure "Monotone f.toFun" in
def mapDirect (f : Γ₀ →+o Γ'₀) (ht : f ⊤ = ⊤) (v : AddValuation R Γ₀) :
    AddValuation R Γ'₀ := ofValuation' <|
  @Valuation.map R (Multiplicative Γ₀ᵒᵈ) (Multiplicative Γ'₀ᵒᵈ) _ _ _
    { toFun x :=
        Multiplicative.ofAdd (OrderDual.toDual (f (OrderDual.ofDual (Multiplicative.toAdd x))))
      map_mul' := convert% f.map_add
      map_one' := convert% f.map_zero
      map_zero' := convert% ht
      monotone' := convert% f.monotone' } v.toValuation'

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.IsEquiv
/-- Two additive valuations on `R` are defined to be equivalent if they induce the same
  preorder on `R`. -/
def IsEquiv (v₁ : AddValuation R Γ₀) (v₂ : AddValuation R Γ'₀) : Prop :=
  Valuation.IsEquiv v₁.toValuation' v₂.toValuation'

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_neg, map_sub
@[simp]
theorem map_neg (x : R) : v (-x) = v x :=
  convert% Valuation.map_neg v.toValuation' x

theorem map_sub (x y : R) : min (v x) (v y) ≤ v (x - y) :=
  convert% Valuation.map_sub v.toValuation' x y

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_le_sub
theorem map_le_sub {x y : R} {g : Γ₀} (hx : g ≤ v x) (hy : g ≤ v y) : g ≤ v (x - y) := by
  revert hx hy; exact convert% v.toValuation'.map_sub_le (x := x) (y := y) (g := .ofAdd (.toDual g))

variable {x y : R}

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_add_of_distinct_val
-- A hypothesis `≠` and an equation with `max` (source) and `min` (target).
theorem map_add_of_distinct_val (h : v x ≠ v y) : v (x + y) = @Min.min Γ₀ _ (v x) (v y) := by
  revert h; exact convert% v.toValuation'.map_add_of_distinct_val (x := x) (y := y)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_eq_of_lt_sub
-- The hypothesis `v x < v (y - x)` comes from `v (y - x) < v x` in the reversed order.
theorem map_eq_of_lt_sub (h : v x < v (y - x)) : v y = v x := by
  revert h; exact convert% v.toValuation'.map_eq_of_sub_lt (x := x) (y := y)

/-
Variants that Mathlib does not use. The Mathlib proofs give the implicit arguments of the
source lemma explicitly. In this file the solver also succeeds without them,
with `revert` and with the hypothesis passed directly.
-/
example {x y : R} {g : Γ₀} (hx : g ≤ v x) (hy : g ≤ v y) : g ≤ v (x + y) := by
  revert hx hy; exact convert% v.toValuation'.map_add_le

example (h : v x < v (y - x)) : v y = v x :=
  convert% v.toValuation'.map_eq_of_sub_lt h

end Monoid

section Group

variable [LinearOrderedAddCommGroupWithTop Γ₀] [Ring R] (v : AddValuation R Γ₀) {x y : R}

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.map_inv, map_div
-- The solver turns `⁻¹` and `/` of `Multiplicative Γ₀ᵒᵈ` into `-` and binary `-` of `Γ₀`.
@[simp]
theorem map_inv (v : AddValuation K Γ₀) {x : K} : v x⁻¹ = -(v x) :=
  convert% map_inv₀ v.toValuation' x

@[simp]
theorem map_div (v : AddValuation K Γ₀) {x y : K} : v (x / y) = v x - v y :=
  convert% map_div₀ v.toValuation' x y

end Group

end Basic

namespace IsEquiv

variable [LinearOrderedAddCommMonoidWithTop Γ₀] [LinearOrderedAddCommMonoidWithTop Γ'₀]
  [Ring R]
  {Γ''₀ : Type u₁} [LinearOrderedAddCommMonoidWithTop Γ''₀]
  {v : AddValuation R Γ₀} {v₁ : AddValuation R Γ₀}
  {v₂ : AddValuation R Γ'₀} {v₃ : AddValuation R Γ''₀}

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.IsEquiv.refl, symm, trans, comap
-- The elaborator unfolds `AddValuation.IsEquiv` to `Valuation.IsEquiv` of the projections;
-- no `convert%`.
theorem refl : v.IsEquiv v :=
  Valuation.IsEquiv.refl

theorem symm (h : v₁.IsEquiv v₂) : v₂.IsEquiv v₁ :=
  Valuation.IsEquiv.symm h

theorem trans (h₁₂ : v₁.IsEquiv v₂) (h₂₃ : v₂.IsEquiv v₃) : v₁.IsEquiv v₃ :=
  Valuation.IsEquiv.trans h₁₂ h₂₃

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.IsEquiv.of_eq
-- `congrArg` of the projection.
theorem of_eq {v' : AddValuation R Γ₀} (h : v = v') : v.IsEquiv v' :=
  Valuation.IsEquiv.of_eq (congrArg toValuation' h)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.IsEquiv.map
-- The unifier finds the order hom of `AddValuation.map`; the solver transports the
-- injectivity of `f` to it.
theorem map {v' : AddValuation R Γ₀} (f : Γ₀ →+o Γ'₀) (ht : f ⊤ = ⊤)
    (inf : Injective f) (h : v.IsEquiv v') : (v.map f ht).IsEquiv (v'.map f ht) := by
  refine Valuation.IsEquiv.map _ ?_ h; exact convert% inf

/-- `comap` preserves equivalence. -/
theorem comap {S : Type u₂} [Ring S] (f : S →+* R) (h : v₁.IsEquiv v₂) :
    (v₁.comap f).IsEquiv (v₂.comap f) :=
  Valuation.IsEquiv.comap f h

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.IsEquiv.val_eq, ne_top
-- `convert%` of an `Iff` whose premise is the `IsEquiv` hypothesis.
theorem val_eq (h : v₁.IsEquiv v₂) {r s : R} : v₁ r = v₁ s ↔ v₂ r = v₂ s :=
  convert% Valuation.IsEquiv.eq_iff h

theorem ne_top (h : v₁.IsEquiv v₂) {r : R} : v₁ r ≠ (⊤ : Γ₀) ↔ v₂ r ≠ (⊤ : Γ'₀) :=
  convert% (Valuation.IsEquiv.eq_zero h).ne

end IsEquiv

section Supp

variable [LinearOrderedAddCommMonoidWithTop Γ₀] [CommRing R] (v : AddValuation R Γ₀)

-- Mathlib/RingTheory/Valuation/Basic.lean: AddValuation.supp, mem_supp_iff, map_add_supp
/-- The support of an additive valuation `v : R → Γ₀` is the ideal of `R` where `v x = ⊤` -/
def supp : Ideal R :=
  Valuation.supp v.toValuation'

@[simp]
theorem mem_supp_iff (x : R) : x ∈ supp v ↔ v x = (⊤ : Γ₀) :=
  convert% Valuation.mem_supp_iff v.toValuation' x

theorem map_add_supp (a : R) {s : R} (h : s ∈ supp v) : v (a + s) = v a :=
  convert% Valuation.map_add_supp v.toValuation' a h

end Supp

end AddValuation

namespace Valuation

variable {Γ₀ : Type v} [Ring R] [LinearOrderedCommMonoidWithZero Γ₀]

-- Mathlib/RingTheory/Valuation/Basic.lean: Valuation.toAddValuation
/-- The `AddValuation` associated to a `Valuation`. -/
def toAddValuation : Valuation R Γ₀ ≃ AddValuation R (Additive Γ₀)ᵒᵈ :=
  .trans (congr
    { toFun := fun x => .ofAdd <| .toDual <| .toDual <| .ofMul x
      invFun := fun x => x.toAdd.ofDual.ofDual.toMul
      map_mul' := fun _x _y => rfl
      map_le_map_iff' := .rfl }) (AddValuation.ofValuation (R := R) (Γ₀ := (Additive Γ₀)ᵒᵈ))

-- Mathlib/RingTheory/Valuation/Basic.lean: Valuation.ofAddValuation
/-- The `Valuation` associated to a `AddValuation`.
-/
def ofAddValuation : AddValuation R (Additive Γ₀)ᵒᵈ ≃ Valuation R Γ₀ :=
  AddValuation.toValuation.trans <| congr
    { toFun := fun x => x.toAdd.ofDual.ofDual.toMul
      invFun := fun x => .ofAdd <| .toDual <| .toDual <| .ofMul x
      map_mul' := fun _x _y => rfl
      map_le_map_iff' := .rfl }

-- Mathlib/RingTheory/Valuation/Basic.lean: Valuation.ofAddValuation_symm_eq ... ofAddValuation_apply
@[simp]
theorem ofAddValuation_symm_eq : ofAddValuation.symm = toAddValuation (R := R) (Γ₀ := Γ₀) := rfl

@[simp]
theorem toAddValuation_symm_eq : toAddValuation.symm = ofAddValuation (R := R) (Γ₀ := Γ₀) := rfl

@[simp]
theorem ofAddValuation_toAddValuation (v : Valuation R Γ₀) :
    ofAddValuation (toAddValuation v) = v :=
  rfl

@[simp]
theorem toValuation_ofValuation (v : AddValuation R (Additive Γ₀)ᵒᵈ) :
    toAddValuation (ofAddValuation v) = v :=
  toAddValuation.apply_symm_apply v

-- `rfl` succeeds without unsealing, because the elaborator reduces the `FunLike` instance
-- that `via_inst` built.
@[simp]
theorem toAddValuation_apply (v : Valuation R Γ₀) (r : R) :
    toAddValuation v r = OrderDual.toDual (Additive.ofMul (v r)) :=
  rfl

@[simp]
theorem ofAddValuation_apply (v : AddValuation R (Additive Γ₀)ᵒᵈ) (r : R) :
    ofAddValuation v r = Additive.toMul (OrderDual.ofDual (v r)) :=
  rfl

end Valuation

/-! ## 11. Quotient (Mathlib/RingTheory/Valuation/Quotient.lean) -/

noncomputable section
namespace AddValuation

variable {R : Type u} {Γ₀ : Type v}
variable [CommRing R] [LinearOrderedAddCommMonoidWithTop Γ₀]
variable (v : AddValuation R Γ₀)

-- Mathlib/RingTheory/Valuation/Quotient.lean: AddValuation.onQuotVal
-- Data: the conversion `Multiplicative Γ₀ᵒᵈ → Γ₀` is explicit.
/-- If `hJ : J ⊆ supp v` then `onQuotVal hJ` is the induced function on `R / J` as a function.
Note: it's just the function; the valuation is `onQuot hJ`. -/
def onQuotVal {J : Ideal R} (hJ : J ≤ supp v) : R ⧸ J → Γ₀ :=
  fun q => OrderDual.ofDual (Multiplicative.toAdd (Valuation.onQuotVal v.toValuation' hJ q))

-- Mathlib/RingTheory/Valuation/Quotient.lean: AddValuation.onQuot
/-- The extension of valuation `v` on `R` to valuation on `R / J` if `J ⊆ supp v`. -/
def onQuot {J : Ideal R} (hJ : J ≤ supp v) : AddValuation (R ⧸ J) Γ₀ :=
  ofValuation' (Valuation.onQuot v.toValuation' hJ)

-- Mathlib/RingTheory/Valuation/Quotient.lean: AddValuation.onQuot_comap_eq, comap_onQuot_eq
-- Equalities of `AddValuation` values by `congrArg ofValuation'`.
@[simp]
theorem onQuot_comap_eq {J : Ideal R} (hJ : J ≤ supp v) :
    (v.onQuot hJ).comap (Ideal.Quotient.mk J) = v :=
  congrArg ofValuation' (Valuation.onQuot_comap_eq v.toValuation' hJ)

-- Mathlib/RingTheory/Valuation/Quotient.lean: AddValuation.comap_supp, self_le_supp_comap
-- No `convert%`: the statements agree with the source lemmas up to projection of constructor.
theorem comap_supp {S : Type u₁} [CommRing S] (f : S →+* R) :
    supp (v.comap f) = Ideal.comap f v.supp :=
  Valuation.comap_supp v.toValuation' f

theorem self_le_supp_comap (J : Ideal R) (v : AddValuation (R ⧸ J) Γ₀) :
    J ≤ (v.comap (Ideal.Quotient.mk J)).supp :=
  Valuation.self_le_supp_comap J v.toValuation'

@[simp]
theorem comap_onQuot_eq (J : Ideal R) (v : AddValuation (R ⧸ J) Γ₀) :
    (v.comap (Ideal.Quotient.mk J)).onQuot (v.self_le_supp_comap J) = v :=
  congrArg ofValuation' (Valuation.comap_onQuot_eq J v.toValuation')

end AddValuation
end

/-! ## 12. The old situation: `AddValuation` as a `def` synonym -/

section OldSynonym

variable (R) [Ring R] (Γ₀ : Type v) [LinearOrderedAddCommMonoidWithTop Γ₀]

-- Mathlib/RingTheory/Valuation/Basic.lean (before the migration): AddValuation
def AddValuationDef :=
  Valuation R (Multiplicative Γ₀ᵒᵈ)

end OldSynonym

section OldSynonym
variable {Γ₀ : Type v} [Ring R] [LinearOrderedAddCommMonoidWithTop Γ₀]

/-
The solver fails on `via_inst` for the `def` synonym. It must pass a value `v` of the
target type `AddValuationDef R Γ₀` to the `coe` of the source instance, and it does not unfold a
semireducible `def` for data, because data must be type-correct at instances transparency.
-/
expect_failure "definitionally equal at default transparency, but not at instances transparency" in
instance : FunLike (AddValuationDef R Γ₀) R Γ₀ :=
  via_inst (FunLike (Valuation R (Multiplicative Γ₀ᵒᵈ)) R (Multiplicative Γ₀ᵒᵈ))

-- The other codomain is not the reason. The solver succeeds with the same source and the
-- target domain `Valuation R (Multiplicative Γ₀ᵒᵈ)` and the target codomain `Γ₀`.
@[instance_reducible]
def funLikeCodomainOnly : FunLike (Valuation R (Multiplicative Γ₀ᵒᵈ)) R Γ₀ :=
  via_inst (FunLike (Valuation R (Multiplicative Γ₀ᵒᵈ)) R (Multiplicative Γ₀ᵒᵈ))

-- When the synonym unfolds at instances transparency, the solver succeeds with the
-- original target too.
attribute [local instance_reducible] AddValuationDef in
instance : FunLike (AddValuationDef R Γ₀) R Γ₀ :=
  via_inst (FunLike (Valuation R (Multiplicative Γ₀ᵒᵈ)) R (Multiplicative Γ₀ᵒᵈ))

end OldSynonym

end Mini
