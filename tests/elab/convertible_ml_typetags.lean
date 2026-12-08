import Lean

/-!
Mathlib-free reproduction of the `Convertible` transport sites of the Mathlib migration that turned
`Additive` and `Multiplicative` into `structure +defeq`.

The file carries a small copy of the Mathlib classes that occur at these sites. The copies keep the
shape that matters for the solver: the `extends` structure, data fields with default values,
instance-implicit class parameters, `Prop` mixins and inductive predicates.

Mirrored Mathlib files:
* `Mathlib/Algebra/Group/TypeTags/Basic.lean`, `TypeTags/Finite.lean`,
  `Algebra/Group/Equiv/TypeTags.lean`, `Algebra/Order/Monoid/Unbundled/TypeTags.lean`,
  `Algebra/Order/SuccPred/TypeTags.lean`, `MathlibTest/TypeTags.lean`
* `Topology/Constructions.lean`, `Topology/Bases.lean`, `Topology/Connected/TotallyDisconnected.lean`,
  `Topology/UniformSpace/Basic.lean`, `Topology/EMetricSpace/Defs.lean`,
  `Topology/MetricSpace/{Pseudo/Defs,Defs,ProperSpace}.lean`, `Topology/Bornology/Constructions.lean`,
  `Analysis/Normed/Group/Constructions.lean`, `MeasureTheory/Constructions/BorelSpace/Basic.lean`
* `GroupTheory/FreeGroup/IsFreeGroup.lean`, `Algebra/Group/Subgroup/Lattice.lean`,
  `GroupTheory/PGroup.lean`, `Algebra/AffineMonoid/UniqueSums.lean`,
  `Algebra/MonoidAlgebra/Basic.lean` (the defeq abuse `Multiplicative (Additive G) = G`)
* `Algebra/Order/Monoid/LocallyFiniteOrder.lean`, `Algebra/Group/AddChar.lean`,
  `Topology/Algebra/Monoid.lean` (hand-written instances)

Where Mathlib has a hand-written instance or proof, or an escape hatch (`unsealing_structure`),
the file also contains the direct solver attempt: as an `example` when the solver succeeds, and
under `expect_failure` when it fails.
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
variable {α : Type u} {β : Type v}

/-! ## 1. Sets, equivalences, finiteness -/

/-- As in Mathlib, `Set` is a one-field structure (not a `def`), so the solver converts it
field by field. -/
structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

namespace Set
instance : Membership α (Set α) := ⟨Set.Mem⟩
def univ : Set α := ⟨fun _ => True⟩
def preimage (f : α → β) (s : Set β) : Set α := ⟨fun a => f a ∈ s⟩
infixl:80 " ⁻¹' " => preimage
instance : HasSubset (Set α) := ⟨fun s t => ∀ a, a ∈ s → a ∈ t⟩
instance : Inter (Set α) := ⟨fun s t => ⟨fun a => a ∈ s ∧ a ∈ t⟩⟩
instance : Union (Set α) := ⟨fun s t => ⟨fun a => a ∈ s ∨ a ∈ t⟩⟩
def compl (s : Set α) : Set α := ⟨fun a => ¬ a ∈ s⟩
postfix:1024 "ᶜ" => compl
def sUnion (S : Set (Set α)) : Set α := ⟨fun a => ∃ t, t ∈ S ∧ a ∈ t⟩
prefix:110 "⋃₀ " => sUnion
def iUnion {ι : Sort w} (s : ι → Set α) : Set α := ⟨fun a => ∃ i, a ∈ s i⟩
def Nonempty (s : Set α) : Prop := ∃ a, a ∈ s
def Subsingleton (s : Set α) : Prop := ∀ a, a ∈ s → ∀ b, b ∈ s → a = b
abbrev Elem (s : Set α) : Type u := {a // a ∈ s}
instance : CoeSort (Set α) (Type u) := ⟨Elem⟩
theorem ext {s t : Set α} (h : ∀ a, a ∈ s ↔ a ∈ t) : s = t := by
  cases s; cases t; exact congrArg Set.ofPred (funext fun a => propext (h a))
end Set

structure Equiv (α : Sort u) (β : Sort v) where
  toFun : α → β
  invFun : β → α
  left_inv : Function.LeftInverse invFun toFun
  right_inv : Function.RightInverse invFun toFun
infixl:25 " ≃ " => Equiv

namespace Equiv
instance : CoeFun (α ≃ β) (fun _ => α → β) := ⟨Equiv.toFun⟩
-- Mathlib: `@[symm, implicit_reducible] protected def Equiv.symm`.
@[implicit_reducible] def symm (e : α ≃ β) : β ≃ α := ⟨e.invFun, e.toFun, e.right_inv, e.left_inv⟩
theorem injective (e : α ≃ β) : Function.Injective e := fun a b h => by
  have := congrArg e.invFun h
  rwa [e.left_inv a, e.left_inv b] at this
theorem forall_congr_right {e : α ≃ β} {p : β → Prop} : (∀ a, p (e a)) ↔ ∀ b, p b :=
  ⟨fun h b => e.right_inv b ▸ h (e.symm b), fun h a => h (e a)⟩
end Equiv

/-- `Finite` is an inductive predicate, not a structure. -/
class inductive Finite (α : Sort u) : Prop
  | intro {n : Nat} : α ≃ Fin n → Finite α

class Infinite (α : Sort u) : Prop where
  not_finite : ¬Finite α

class Countable (α : Sort u) : Prop where
  exists_injective_nat' : ∃ f : α → Nat, Function.Injective f

def Set.Finite (s : Set α) : Prop := Mini.Finite s
def Set.Countable (s : Set α) : Prop := Mini.Countable s

/-! ## 2. `Additive` and `Multiplicative` -/

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive
structure +defeq Additive (α : Type u) where
  ofMul' ::
  toMul' : α

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative
structure +defeq Multiplicative (α : Type u) where
  ofAdd' ::
  toAdd' : α

namespace Additive
@[implicit_reducible]
def ofMul : α ≃ Additive α := ⟨ofMul', toMul', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible]
def toMul : Additive α ≃ α := ofMul.symm
@[ext] theorem ext {a b : Additive α} (hab : toMul a = toMul b) : a = b := toMul.injective hab
protected theorem «forall» {p : Additive α → Prop} : (∀ a, p a) ↔ ∀ a, p (ofMul a) :=
  ofMul.forall_congr_right.symm
end Additive

namespace Multiplicative
@[implicit_reducible]
def ofAdd : α ≃ Multiplicative α := ⟨ofAdd', toAdd', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible]
def toAdd : Multiplicative α ≃ α := ofAdd.symm
@[ext] theorem ext {a b : Multiplicative α} (hab : toAdd a = toAdd b) : a = b :=
  toAdd.injective hab
end Multiplicative

open Additive (ofMul toMul)
open Multiplicative (ofAdd toAdd)

/-! ### Crossing the seal needs the conversions (`MathlibTest/TypeTags.lean`) -/

example (x : α) : Additive α := by
  fail_if_success exact x
  exact ofMul x
example (x : Multiplicative (Additive α)) : α := by
  fail_if_success exact x
  exact toMul (toAdd x)
example (x : α) : toMul (ofMul x) = x := rfl
example (x : Additive α) : ofMul (toMul x) = x := rfl
example (x : α) : toAdd (ofAdd x) = x := rfl
example (x : Multiplicative α) : ofAdd (toAdd x) = x := rfl

/-! ### `DecidableEq`: the class is a function type, not a structure -/

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: instDecidableEqMultiplicative
instance [DecidableEq α] : DecidableEq (Multiplicative α) := via_inst (DecidableEq α)
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: instDecidableEqAdditive
instance [DecidableEq α] : DecidableEq (Additive α) := via_inst (DecidableEq α)

example : (ofMul 3 : Additive Nat) ≠ ofMul 4 := by decide
example : (ofAdd 3 : Multiplicative Nat) = ofAdd 3 := by decide

/-! ### `Finite` (an inductive predicate) and `Infinite`

`Finite` is an inductive predicate, not a structure. The solver unseals `Additive` and
`Multiplicative` and uses the source proof as it is. -/

-- Mathlib/Algebra/Group/TypeTags/Finite.lean: instFiniteAdditive
instance [Finite α] : Finite (Additive α) := via_inst (Finite α)
-- Mathlib/Algebra/Group/TypeTags/Finite.lean: instFiniteMultiplicative
instance [Finite α] : Finite (Multiplicative α) := via_inst (Finite α)
-- Mathlib/Algebra/Group/TypeTags/Finite.lean: instInfiniteAdditive
instance [Infinite α] : Infinite (Additive α) := via_inst (Infinite α)

/-! ## 3. Algebra

The algebra on `Additive α` comes from a different class on `α` (`AddMonoid (Additive α)` from
`Monoid α`), so the solver does not apply, and the Mathlib authors write these instances by
hand. After the
migration, each proof field crosses the seal with `Additive.ext` instead of reusing the lemma
of `α` (defeq abuse). The instances are needed by the later sections. -/

class Semigroup (G : Type u) extends Mul G where
  protected mul_assoc : ∀ a b c : G, a * b * c = a * (b * c)
class AddSemigroup (G : Type u) extends Add G where
  protected add_assoc : ∀ a b c : G, a + b + c = a + (b + c)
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
class AddMonoid (M : Type u) extends AddSemigroup M, AddZeroClass M where
  protected nsmul : Nat → M → M := nsmulRec
  protected nsmul_zero : ∀ x, nsmul 0 x = 0 := by intros; rfl
  protected nsmul_succ : ∀ (n : Nat) (x), nsmul (n + 1) x = nsmul n x + x := by intros; rfl

instance Monoid.toNatPow [Monoid M] : Pow M Nat := ⟨fun x n => Monoid.npow n x⟩
instance AddMonoid.toNatSMul [AddMonoid M] : SMul Nat M := ⟨AddMonoid.nsmul⟩

class CommMonoid (M : Type u) extends Monoid M where
  protected mul_comm : ∀ a b : M, a * b = b * a
class AddCommMonoid (M : Type u) extends AddMonoid M where
  protected add_comm : ∀ a b : M, a + b = b + a

def zpowRec [One G] [Mul G] [Inv G] (npow : Nat → G → G := npowRec) : Int → G → G
  | Int.ofNat n, a => npow n a
  | Int.negSucc n, a => (npow (n + 1) a)⁻¹
def zsmulRec [Zero G] [Add G] [Neg G] (nsmul : Nat → G → G := nsmulRec) : Int → G → G
  | Int.ofNat n, a => nsmul n a
  | Int.negSucc n, a => -(nsmul (n + 1) a)

class DivInvMonoid (G : Type u) extends Monoid G, Inv G, Div G where
  div a b := a * b⁻¹
  protected div_eq_mul_inv : ∀ a b : G, a / b = a * b⁻¹ := by intros; rfl
  protected zpow : Int → G → G := zpowRec npowRec
  protected zpow_zero' : ∀ a : G, zpow 0 a = 1 := by intros; rfl
  protected zpow_succ' : ∀ (n : Nat) (a : G), zpow (n + 1 : Nat) a = zpow n a * a := by
    intros; rfl
  protected zpow_neg' : ∀ (n : Nat) (a : G), zpow (Int.negSucc n) a = (zpow (n + 1 : Nat) a)⁻¹ := by
    intros; rfl
class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G where
  sub a b := a + -b
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl
  protected zsmul : Int → G → G := zsmulRec nsmulRec
  protected zsmul_zero' : ∀ a : G, zsmul 0 a = 0 := by intros; rfl
  protected zsmul_succ' : ∀ (n : Nat) (a : G), zsmul (n + 1 : Nat) a = zsmul n a + a := by
    intros; rfl
  protected zsmul_neg' : ∀ (n : Nat) (a : G), zsmul (Int.negSucc n) a = -zsmul (n + 1 : Nat) a := by
    intros; rfl

class Group (G : Type u) extends DivInvMonoid G where
  protected inv_mul_cancel : ∀ a : G, a⁻¹ * a = 1
class AddGroup (G : Type u) extends SubNegMonoid G where
  protected neg_add_cancel : ∀ a : G, -a + a = 0
class CommGroup (G : Type u) extends Group G, CommMonoid G
class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

theorem mul_assoc [Semigroup G] (a b c : G) : a * b * c = a * (b * c) := Semigroup.mul_assoc a b c
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c

section TypeTagsAlgebra
open Additive Multiplicative

instance Additive.add [Mul α] : Add (Additive α) := ⟨fun x y => ofMul (toMul x * toMul y)⟩
instance Multiplicative.mul [Add α] : Mul (Multiplicative α) := ⟨fun x y => ofAdd (toAdd x + toAdd y)⟩
instance [One α] : Zero (Additive α) := ⟨ofMul 1⟩
instance [Zero α] : One (Multiplicative α) := ⟨ofAdd 0⟩
instance Additive.neg [Inv α] : Neg (Additive α) := ⟨fun x => ofMul (toMul x)⁻¹⟩
instance Multiplicative.inv [Neg α] : Inv (Multiplicative α) := ⟨fun x => ofAdd (-toAdd x)⟩
instance Additive.sub [Div α] : Sub (Additive α) := ⟨fun x y => ofMul (toMul x / toMul y)⟩
instance Multiplicative.div [Sub α] : Div (Multiplicative α) :=
  ⟨fun x y => ofAdd (toAdd x - toAdd y)⟩

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addSemigroup
instance Additive.addSemigroup [Semigroup α] : AddSemigroup (Additive α) :=
  { Additive.add with add_assoc a b c := Additive.ext (mul_assoc (toMul a) (toMul b) (toMul c)) }
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative.semigroup
instance Multiplicative.semigroup [AddSemigroup α] : Semigroup (Multiplicative α) :=
  { Multiplicative.mul with
    mul_assoc a b c := Multiplicative.ext (add_assoc (toAdd a) (toAdd b) (toAdd c)) }

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addZeroClass
instance Additive.addZeroClass [MulOneClass α] : AddZeroClass (Additive α) where
  zero_add a := Additive.ext (MulOneClass.one_mul (toMul a))
  add_zero a := Additive.ext (MulOneClass.mul_one (toMul a))
instance Multiplicative.mulOneClass [AddZeroClass α] : MulOneClass (Multiplicative α) where
  one_mul a := Multiplicative.ext (AddZeroClass.zero_add (toAdd a))
  mul_one a := Multiplicative.ext (AddZeroClass.add_zero (toAdd a))

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addMonoid
instance Additive.addMonoid [h : Monoid α] : AddMonoid (Additive α) where
  nsmul n a := ofMul (toMul a ^ n)
  nsmul_zero a := Additive.ext (h.npow_zero (toMul a))
  nsmul_succ n a := Additive.ext (h.npow_succ n (toMul a))
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative.monoid
instance Multiplicative.monoid [h : AddMonoid α] : Monoid (Multiplicative α) where
  npow n a := ofAdd (n • toAdd a)
  npow_zero a := Multiplicative.ext (h.nsmul_zero (toAdd a))
  npow_succ n a := Multiplicative.ext (h.nsmul_succ n (toAdd a))

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.subNegMonoid
instance Additive.subNegMonoid [h : DivInvMonoid α] : SubNegMonoid (Additive α) where
  sub_eq_add_neg a b := Additive.ext (h.div_eq_mul_inv (toMul a) (toMul b))
  zsmul n a := ofMul (h.zpow n (toMul a))
  zsmul_zero' a := Additive.ext (h.zpow_zero' (toMul a))
  zsmul_succ' n a := Additive.ext (h.zpow_succ' n (toMul a))
  zsmul_neg' n a := Additive.ext (h.zpow_neg' n (toMul a))
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative.divInvMonoid
instance Multiplicative.divInvMonoid [h : SubNegMonoid α] : DivInvMonoid (Multiplicative α) where
  div_eq_mul_inv a b := Multiplicative.ext (h.sub_eq_add_neg (toAdd a) (toAdd b))
  zpow n a := ofAdd (h.zsmul n (toAdd a))
  zpow_zero' a := Multiplicative.ext (h.zsmul_zero' (toAdd a))
  zpow_succ' n a := Multiplicative.ext (h.zsmul_succ' n (toAdd a))
  zpow_neg' n a := Multiplicative.ext (h.zsmul_neg' n (toAdd a))

-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addGroup
instance Additive.addGroup [Group α] : AddGroup (Additive α) :=
  { Additive.subNegMonoid with neg_add_cancel a := Additive.ext (Group.inv_mul_cancel (toMul a)) }
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Multiplicative.group
instance Multiplicative.group [AddGroup α] : Group (Multiplicative α) :=
  { Multiplicative.divInvMonoid with
    inv_mul_cancel a := Multiplicative.ext (AddGroup.neg_add_cancel (toAdd a)) }
instance Additive.addCommMonoid [CommMonoid α] : AddCommMonoid (Additive α) :=
  { Additive.addMonoid with add_comm a b := Additive.ext (CommMonoid.mul_comm (toMul a) (toMul b)) }
instance Multiplicative.commMonoid [AddCommMonoid α] : CommMonoid (Multiplicative α) :=
  { Multiplicative.monoid with
    mul_comm a b := Multiplicative.ext (AddCommMonoid.add_comm (toAdd a) (toAdd b)) }

/-! The operations reduce to the ones of `α` (`MathlibTest/TypeTags.lean`). -/

example [Mul α] (x y : α) : ofMul x + ofMul y = ofMul (x * y) := rfl
example [One α] : (0 : Additive α) = ofMul 1 := rfl
example [Monoid α] (n : Nat) (x : α) : n • ofMul x = ofMul (x ^ n) := rfl
example [AddMonoid α] (n : Nat) (x : α) : ofAdd x ^ n = ofAdd (n • x) := rfl

end TypeTagsAlgebra

/-! ## 4. Order -/

class Top (α : Type u) where top : α
class Bot (α : Type u) where bot : α
notation "⊤" => Top.top
notation "⊥" => Bot.bot

class Preorder (α : Type u) extends LE α, LT α where
  protected le_refl : ∀ a : α, a ≤ a
  protected le_trans : ∀ a b c : α, a ≤ b → b ≤ c → a ≤ c
  lt := fun a b => a ≤ b ∧ ¬b ≤ a
  protected lt_iff_le_not_ge : ∀ a b : α, a < b ↔ a ≤ b ∧ ¬b ≤ a := by intros; rfl

class PartialOrder (α : Type u) extends Preorder α where
  protected le_antisymm : ∀ a b : α, a ≤ b → b ≤ a → a = b

@[instance_reducible]
def decidableEqOfDecidableLE [PartialOrder α] [DecidableLE α] : DecidableEq α := fun a b =>
  if hab : a ≤ b then
    if hba : b ≤ a then isTrue (PartialOrder.le_antisymm a b hab hba)
    else isFalse fun h => hba (h ▸ Preorder.le_refl a)
  else isFalse fun h => hab (h ▸ Preorder.le_refl a)

@[instance_reducible]
def decidableLTOfDecidableLE [Preorder α] [DecidableLE α] : DecidableLT α := fun a b =>
  decidable_of_iff (a ≤ b ∧ ¬b ≤ a) (Preorder.lt_iff_le_not_ge a b).symm

class LinearOrder (α : Type u) extends PartialOrder α, Min α, Max α, Ord α where
  protected le_total (a b : α) : a ≤ b ∨ b ≤ a
  toDecidableLE : DecidableLE α
  toDecidableEq : DecidableEq α := @decidableEqOfDecidableLE _ _ toDecidableLE
  toDecidableLT : DecidableLT α := @decidableLTOfDecidableLE _ _ toDecidableLE
  min := fun a b => if a ≤ b then a else b
  max := fun a b => if a ≤ b then b else a
  protected min_def : ∀ a b, min a b = if a ≤ b then a else b := by intros; rfl
  protected max_def : ∀ a b, max a b = if a ≤ b then b else a := by intros; rfl
  compare a b := compareOfLessAndEq a b
  compare_eq_compareOfLessAndEq : ∀ a b, compare a b = compareOfLessAndEq a b := by intros; rfl

class OrderTop (α : Type u) [LE α] extends Top α where
  le_top : ∀ a : α, a ≤ ⊤
class OrderBot (α : Type u) [LE α] extends Bot α where
  bot_le : ∀ a : α, ⊥ ≤ a
class BoundedOrder (α : Type u) [LE α] extends OrderTop α, OrderBot α

def IsMax [LE α] (a : α) : Prop := ∀ ⦃b⦄, a ≤ b → b ≤ a
def IsMin [LE α] (a : α) : Prop := ∀ ⦃b⦄, b ≤ a → a ≤ b

class SuccOrder (α : Type u) [Preorder α] where
  succ : α → α
  le_succ : ∀ a, a ≤ succ a
  max_of_succ_le {a} : succ a ≤ a → IsMax a
  succ_le_of_lt {a b} : a < b → succ a ≤ b
class PredOrder (α : Type u) [Preorder α] where
  pred : α → α
  pred_le : ∀ a, pred a ≤ a
  min_of_le_pred {a} : a ≤ pred a → IsMin a
  le_pred_of_lt {a b} : a < b → a ≤ pred b

notation:max f "^[" n "]" => Nat.iterate f n

class IsSuccArchimedean (α : Type u) [Preorder α] [SuccOrder α] : Prop where
  exists_succ_iterate_of_le {a b : α} (h : a ≤ b) : ∃ n, (SuccOrder.succ)^[n] a = b
class IsPredArchimedean (α : Type u) [Preorder α] [PredOrder α] : Prop where
  exists_pred_iterate_of_le {a b : α} (h : a ≤ b) : ∃ n, (PredOrder.pred)^[n] b = a

section TypeTagsOrder
variable {X : Type u}

/-! ### Order classes by `via_inst` (`Algebra/Order/Monoid/Unbundled/TypeTags.lean`) -/

-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: instLEMultiplicative
instance [LE α] : LE (Multiplicative α) := via_inst (LE α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: instLEAdditive
instance [LE α] : LE (Additive α) := via_inst (LE α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: instLTAdditive
instance [LT α] : LT (Additive α) := via_inst (LT α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Additive.preorder
instance Additive.preorder [Preorder α] : Preorder (Additive α) := via_inst (Preorder α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Multiplicative.preorder
instance Multiplicative.preorder [Preorder α] : Preorder (Multiplicative α) := via_inst (Preorder α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Multiplicative.partialOrder
instance Multiplicative.partialOrder [PartialOrder α] : PartialOrder (Multiplicative α) :=
  via_inst (PartialOrder α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Multiplicative.linearOrder
instance Multiplicative.linearOrder [LinearOrder α] : LinearOrder (Multiplicative α) :=
  via_inst (LinearOrder α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Additive.linearOrder
instance Additive.linearOrder [LinearOrder α] : LinearOrder (Additive α) :=
  via_inst (LinearOrder α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Additive.orderBot
instance Additive.orderBot [LE α] [OrderBot α] : OrderBot (Additive α) := via_inst (OrderBot α)
-- Mathlib/Algebra/Order/Monoid/Unbundled/TypeTags.lean: Multiplicative.boundedOrder
instance Multiplicative.boundedOrder [LE α] [BoundedOrder α] : BoundedOrder (Multiplicative α) :=
  via_inst (BoundedOrder α)

/-! ### Successor orders (`Algebra/Order/SuccPred/TypeTags.lean`)

`IsSuccArchimedean` mentions `succ^[n]`. The solver proves it by unsealing, without induction on
`n`. -/

-- Mathlib/Algebra/Order/SuccPred/TypeTags.lean: instSuccOrderMultiplicative
instance [Preorder X] [SuccOrder X] : SuccOrder (Multiplicative X) := via_inst (SuccOrder X)
-- Mathlib/Algebra/Order/SuccPred/TypeTags.lean: instSuccOrderAdditive
instance [Preorder X] [SuccOrder X] : SuccOrder (Additive X) := via_inst (SuccOrder X)
-- Mathlib/Algebra/Order/SuccPred/TypeTags.lean: instPredOrderAdditive
instance [Preorder X] [PredOrder X] : PredOrder (Additive X) := via_inst (PredOrder X)
-- Mathlib/Algebra/Order/SuccPred/TypeTags.lean: instIsSuccArchimedeanMultiplicative
instance [Preorder X] [SuccOrder X] [IsSuccArchimedean X] :
    IsSuccArchimedean (Multiplicative X) := via_inst (IsSuccArchimedean X)
-- Mathlib/Algebra/Order/SuccPred/TypeTags.lean: instIsPredArchimedeanAdditive
instance [Preorder X] [PredOrder X] [IsPredArchimedean X] :
    IsPredArchimedean (Additive X) := via_inst (IsPredArchimedean X)

/-! ### The transported order reduces to the one of `α` (`MathlibTest/TypeTags.lean`) -/

example [LE α] (x y : Additive α) : x ≤ y ↔ toMul x ≤ toMul y := Iff.rfl
example [LT α] (x y : Additive α) : x < y ↔ toMul x < toMul y := Iff.rfl
example [LinearOrder α] (x y : Additive α) : min x y = ofMul (min (toMul x) (toMul y)) := rfl
example [LinearOrder α] (x y : Multiplicative α) : max x y = ofAdd (max (toAdd x) (toAdd y)) := rfl

/-! Diamonds: the `LE` inside the transported `LinearOrder` is the transported `LE`.

`MathlibTest/TypeTags.lean` states this with `inferInstanceAs (LE α)` on the right-hand side.
That form fails, here and in Mathlib (checked with `lake env lean MathlibTest/TypeTags.lean`;
all four `inferInstanceAs` diamond examples there fail): `inferInstanceAs` wraps the instance
in an auxiliary definition `_example._aux_1`, and `rfl` at instances transparency does not
unfold it. The comparison with the instance itself succeeds. -/

-- MathlibTest/TypeTags.lean: Diamonds (last example)
expect_failure "is not definitionally equal to the right-hand side" in
example [LinearOrder α] :
    (LinearOrder.toPartialOrder.toPreorder.toLE : LE (Additive α)) = inferInstanceAs (LE α) := by
  with_reducible_and_instances rfl
example [LinearOrder α] :
    (LinearOrder.toPartialOrder.toPreorder.toLE : LE (Additive α)) = (inferInstance : LE (Additive α)) := by
  with_reducible_and_instances rfl

end TypeTagsOrder

/-! ## 5. Filters and topology -/

/-- Stand-ins: `ℝ` is `Int` and `ℝ≥0∞` is `Nat`. -/
local notation "ℝ" => Int
local notation "ℝ≥0∞" => Nat

abbrev setOf (p : α → Prop) : Set α := Set.ofPred p

/-- Simplification: Mathlib defines `Set.Finite s` as `Finite ↥s`. -/
def Set.FiniteL (s : Set α) : Prop := ∃ l : List α, ∀ a, a ∈ s → a ∈ l

structure Filter (α : Type u) where
  sets : Set (Set α)
  univ_sets : Set.univ ∈ sets
  sets_of_superset {x y} : x ∈ sets → x ⊆ y → y ∈ sets
  inter_sets {x y} : x ∈ sets → y ∈ sets → x ∩ y ∈ sets

namespace Filter
instance : Membership (Set α) (Filter α) := ⟨fun f s => s ∈ f.sets⟩
instance : LE (Filter α) := ⟨fun f g => ∀ s, s ∈ g → s ∈ f⟩
def Tendsto (f : α → β) (F : Filter α) (G : Filter β) : Prop := ∀ s, s ∈ G → f ⁻¹' s ∈ F
def cofinite : Filter α where
  sets := setOf fun s => sᶜ.FiniteL
  univ_sets := ⟨[], fun _ h => absurd trivial h⟩
  sets_of_superset := fun ⟨l, hl⟩ hxy => ⟨l, fun a ha => hl a fun h => ha (hxy a h)⟩
  inter_sets := fun ⟨l₁, h₁⟩ ⟨l₂, h₂⟩ => ⟨l₁ ++ l₂, fun a ha => by
    refine List.mem_append.2 (Classical.byCases (p := a ∈ _) (fun hx => .inr (h₂ a fun hy => ha ⟨hx, hy⟩))
      (fun hx => .inl (h₁ a hx)))⟩
/-- The uniformity filter of a distance function. -/
def uniformityOfDist (dist : α → α → ℝ) : Filter (α × α) where
  sets := setOf fun s => ∃ ε > 0, ∀ a b, dist a b < ε → (a, b) ∈ s
  univ_sets := ⟨1, by decide, fun _ _ _ => trivial⟩
  sets_of_superset := fun ⟨ε, hε, h⟩ hxy => ⟨ε, hε, fun a b hab => hxy _ (h a b hab)⟩
  inter_sets := fun ⟨ε₁, h₁, k₁⟩ ⟨ε₂, h₂, k₂⟩ =>
    ⟨min ε₁ ε₂, by omega, fun a b hab => ⟨k₁ a b (by omega), k₂ a b (by omega)⟩⟩
end Filter

class TopologicalSpace (X : Type u) where
  protected IsOpen : Set X → Prop
  protected isOpen_univ : IsOpen Set.univ
  protected isOpen_inter : ∀ s t, IsOpen s → IsOpen t → IsOpen (s ∩ t)
  protected isOpen_sUnion : ∀ s, (∀ t, t ∈ s → IsOpen t) → IsOpen (⋃₀ s)

def IsOpen [TopologicalSpace α] (s : Set α) : Prop := TopologicalSpace.IsOpen s

class IsClosed [TopologicalSpace α] (s : Set α) : Prop where
  isOpen_compl : IsOpen sᶜ

theorem TopologicalSpace.ext {t t' : TopologicalSpace α}
    (h : ∀ s, @IsOpen _ t s ↔ @IsOpen _ t' s) : t = t' := by
  have : t.IsOpen = t'.IsOpen := funext fun s => propext (h s)
  cases t; cases t'; cases this; rfl

/-- `⊥` is the discrete topology. -/
instance : Bot (TopologicalSpace α) :=
  ⟨{ IsOpen := fun _ => True, isOpen_univ := trivial, isOpen_inter := fun _ _ _ _ => trivial,
     isOpen_sUnion := fun _ _ => trivial }⟩

class DiscreteTopology (α : Type u) [t : TopologicalSpace α] : Prop where
  eq_bot : t = ⊥

inductive GenerateOpen (g : Set (Set α)) : Set α → Prop
  | basic : ∀ s, s ∈ g → GenerateOpen g s
  | univ : GenerateOpen g Set.univ
  | inter : ∀ s t, GenerateOpen g s → GenerateOpen g t → GenerateOpen g (s ∩ t)
  | sUnion : ∀ S : Set (Set α), (∀ s, s ∈ S → GenerateOpen g s) → GenerateOpen g (⋃₀ S)

@[instance_reducible]
def TopologicalSpace.generateFrom (g : Set (Set α)) : TopologicalSpace α where
  IsOpen := GenerateOpen g
  isOpen_univ := .univ
  isOpen_inter := .inter
  isOpen_sUnion := .sUnion

class SecondCountableTopology (α : Type u) [t : TopologicalSpace α] : Prop where
  is_open_generated_countable : ∃ b : Set (Set α), b.Countable ∧ t = TopologicalSpace.generateFrom b

def closure [TopologicalSpace α] (s : Set α) : Set α :=
  setOf fun a => ∀ t, IsClosed t → s ⊆ t → a ∈ t
def Dense [TopologicalSpace α] (s : Set α) : Prop := ∀ a, a ∈ closure s

class SeparableSpace (α : Type u) [TopologicalSpace α] : Prop where
  exists_countable_dense : ∃ s : Set α, s.Countable ∧ Dense s

def IsPreconnected [TopologicalSpace α] (s : Set α) : Prop :=
  ∀ u v : Set α, IsOpen u → IsOpen v → s ⊆ u ∪ v → (s ∩ u).Nonempty → (s ∩ v).Nonempty →
    (s ∩ (u ∩ v)).Nonempty
def IsTotallyDisconnected [TopologicalSpace α] (s : Set α) : Prop :=
  ∀ t, t ⊆ s → IsPreconnected t → t.Subsingleton

class TotallyDisconnectedSpace (α : Type u) [TopologicalSpace α] : Prop where
  isTotallyDisconnected_univ : IsTotallyDisconnected (Set.univ : Set α)

/-- Simplification of Mathlib's filter-based definition: every open cover has a finite subcover. -/
def IsCompact [TopologicalSpace α] (s : Set α) : Prop :=
  ∀ (ι : Type) (U : ι → Set α), (∀ i, IsOpen (U i)) → s ⊆ Set.iUnion U →
    ∃ l : List ι, s ⊆ Set.iUnion fun (i : {i // i ∈ l}) => U i.1

@[instance_reducible]
def TopologicalSpace.induced (f : α → β) (t : TopologicalSpace β) : TopologicalSpace α where
  IsOpen s := ∃ s', IsOpen s' ∧ f ⁻¹' s' = s
  isOpen_univ := ⟨Set.univ, t.isOpen_univ, rfl⟩
  isOpen_inter := fun _ _ ⟨s', hs', hs⟩ ⟨t', ht', ht⟩ =>
    ⟨s' ∩ t', t.isOpen_inter _ _ hs' ht', by subst hs ht; rfl⟩
  isOpen_sUnion := fun S hS => by
    refine ⟨⋃₀ (setOf fun s' => IsOpen s' ∧ f ⁻¹' s' ∈ S), t.isOpen_sUnion _ fun _ h => h.1, ?_⟩
    refine Set.ext fun a => ⟨fun ⟨s', ⟨_, hs'⟩, ha⟩ => ⟨_, hs', ha⟩, fun ⟨s, hs, ha⟩ => ?_⟩
    obtain ⟨s', hs', rfl⟩ := hS s hs
    exact ⟨s', ⟨hs', hs⟩, ha⟩

structure Topology.IsInducing [tα : TopologicalSpace α] [tβ : TopologicalSpace β] (f : α → β) :
    Prop where
  eq_induced : tα = tβ.induced f

theorem Topology.IsInducing.id [t : TopologicalSpace α] : Topology.IsInducing (id : α → α) :=
  ⟨TopologicalSpace.ext fun s => ⟨fun h => ⟨s, h, rfl⟩, fun ⟨_, h, e⟩ => e ▸ h⟩⟩

/-! ### Uniform spaces, bornologies, metric spaces -/

class UniformSpace (α : Type u) extends TopologicalSpace α where
  protected uniformity : Filter (α × α)
  protected symm : Filter.Tendsto Prod.swap uniformity uniformity
  /-- Stand-in for Mathlib's `nhds_eq_comap_uniformity`: a proof field that relates the parent
  topology to the uniformity. -/
  protected isOpen_uniformity :
    ∀ s : Set α, IsOpen s ↔ ∀ x, x ∈ s → (setOf fun p : α × α => p.1 = x → p.2 ∈ s) ∈ uniformity

def uniformity (α : Type u) [UniformSpace α] : Filter (α × α) := UniformSpace.uniformity
local notation "𝓤" => uniformity

@[instance_reducible]
def UniformSpace.ofDist (dist : α → α → ℝ) (_dist_self : ∀ x : α, dist x x = 0)
    (dist_comm : ∀ x y : α, dist x y = dist y x)
    (_dist_triangle : ∀ x y z : α, dist x z ≤ dist x y + dist y z) : UniformSpace α where
  IsOpen s := ∀ x, x ∈ s → ∃ ε > 0, ∀ y, dist x y < ε → y ∈ s
  isOpen_univ := fun _ _ => ⟨1, by decide, fun _ _ => trivial⟩
  isOpen_inter := fun _ _ hs ht x ⟨hxs, hxt⟩ =>
    let ⟨ε₁, h₁, k₁⟩ := hs x hxs
    let ⟨ε₂, h₂, k₂⟩ := ht x hxt
    ⟨min ε₁ ε₂, by omega, fun y hy => ⟨k₁ y (by omega), k₂ y (by omega)⟩⟩
  isOpen_sUnion := fun _ h x ⟨t, ht, hxt⟩ =>
    let ⟨ε, hε, k⟩ := h t ht x hxt
    ⟨ε, hε, fun y hy => ⟨t, ht, k y hy⟩⟩
  uniformity := Filter.uniformityOfDist dist
  symm := fun _ ⟨ε, hε, k⟩ => ⟨ε, hε, fun a b hab => k b a (by rw [dist_comm]; exact hab)⟩
  isOpen_uniformity := fun _ =>
    ⟨fun h x hx => let ⟨ε, hε, k⟩ := h x hx; ⟨ε, hε, fun _ b hab e => k b (e ▸ hab)⟩,
     fun h x hx => let ⟨ε, hε, k⟩ := h x hx; ⟨ε, hε, fun y hy => k x y hy rfl⟩⟩

class Bornology (α : Type u) where
  cobounded (α) : Filter α
  le_cofinite (α) : cobounded ≤ Filter.cofinite

def Bornology.IsBounded [Bornology α] (s : Set α) : Prop := sᶜ ∈ Bornology.cobounded α

class BoundedSpace (α : Type u) [Bornology α] : Prop where
  bounded_univ : Bornology.IsBounded (Set.univ : Set α)

/-- Simplification: the cobounded filter of a distance is the cofinite filter. -/
@[instance_reducible]
def Bornology.ofDist (_dist : α → α → ℝ) (_dist_comm : ∀ x y : α, _dist x y = _dist y x)
    (_dist_triangle : ∀ x y z : α, _dist x z ≤ _dist x y + _dist y z) : Bornology α :=
  ⟨Filter.cofinite, fun _ h => h⟩

class EDist (α : Type u) where
  edist : α → α → ℝ≥0∞
export EDist (edist)

@[instance_reducible]
def uniformSpaceOfEDist (edist : α → α → ℝ≥0∞) (edist_self : ∀ x : α, edist x x = 0)
    (edist_comm : ∀ x y : α, edist x y = edist y x)
    (edist_triangle : ∀ x y z : α, edist x z ≤ edist x y + edist y z) : UniformSpace α :=
  .ofDist (fun x y => (edist x y : Int)) (fun x => by simp [edist_self])
    (fun x y => by rw [edist_comm]) (fun x y z => by have := edist_triangle x y z; omega)

class PseudoEMetricSpace (α : Type u) : Type u extends EDist α where
  edist_self : ∀ x : α, edist x x = 0
  edist_comm : ∀ x y : α, edist x y = edist y x
  edist_triangle : ∀ x y z : α, edist x z ≤ edist x y + edist y z
  toUniformSpace : UniformSpace α := uniformSpaceOfEDist edist edist_self edist_comm edist_triangle
  uniformity_edist : 𝓤 α = Filter.uniformityOfDist (fun x y => (edist x y : Int)) := by rfl

attribute [instance_reducible, instance] PseudoEMetricSpace.toUniformSpace

class EMetricSpace (α : Type u) : Type u extends PseudoEMetricSpace α where
  eq_of_edist_eq_zero : ∀ {x y : α}, edist x y = 0 → x = y

class Dist (α : Type u) where
  dist : α → α → ℝ
export Dist (dist)

class PseudoMetricSpace (α : Type u) : Type u extends Dist α where
  dist_self : ∀ x : α, dist x x = 0
  dist_comm : ∀ x y : α, dist x y = dist y x
  dist_triangle : ∀ x y z : α, dist x z ≤ dist x y + dist y z
  edist : α → α → ℝ≥0∞ := fun x y => (dist x y).toNat
  edist_dist : ∀ x y : α, edist x y = (dist x y).toNat := by intros; rfl
  toUniformSpace : UniformSpace α := .ofDist dist dist_self dist_comm dist_triangle
  uniformity_dist : 𝓤 α = Filter.uniformityOfDist dist := by intros; rfl
  toBornology : Bornology α := Bornology.ofDist dist dist_comm dist_triangle
  cobounded_sets : (Bornology.cobounded α).sets = setOf fun s => sᶜ.FiniteL := by intros; rfl

attribute [instance_reducible, instance] PseudoMetricSpace.toUniformSpace
attribute [instance_reducible, instance] PseudoMetricSpace.toBornology

class MetricSpace (α : Type u) : Type u extends PseudoMetricSpace α where
  eq_of_dist_eq_zero : ∀ {x y : α}, dist x y = 0 → x = y

def Metric.closedBall [PseudoMetricSpace α] (x : α) (r : ℝ) : Set α :=
  setOf fun y => dist y x ≤ r

class ProperSpace (α : Type u) [PseudoMetricSpace α] : Prop where
  isCompact_closedBall : ∀ x : α, ∀ r, IsCompact (Metric.closedBall x r)

class Norm (E : Type u) where
  norm : E → ℝ
notation "‖" e "‖" => Norm.norm e

class SeminormedGroup (E : Type u) extends Norm E, Group E, PseudoMetricSpace E where
  dist_eq : ∀ x y : E, dist x y = ‖x⁻¹ * y‖
class SeminormedAddGroup (E : Type u) extends Norm E, AddGroup E, PseudoMetricSpace E where
  dist_eq : ∀ x y : E, dist x y = ‖-x + y‖

section TypeTagsTopology
variable {X : Type u} {E : Type u}

/-! ### Topology (`Topology/Constructions.lean`)

The field `isOpen_sUnion` mentions `⋃₀` of a set of `Additive X`. The solver proves it by
unsealing `Additive`. -/

-- Mathlib/Topology/Constructions.lean: instTopologicalSpaceAdditive
instance instTopologicalSpaceAdditive [TopologicalSpace X] : TopologicalSpace (Additive X) :=
  via_inst (TopologicalSpace X)
-- Mathlib/Topology/Constructions.lean: instTopologicalSpaceMultiplicative
instance instTopologicalSpaceMultiplicative [TopologicalSpace X] :
    TopologicalSpace (Multiplicative X) :=
  via_inst (TopologicalSpace X)

/-! `DiscreteTopology` states an equality of structure values, `t = ⊥`. -/

-- Mathlib/Topology/Constructions.lean: instDiscreteTopologyAdditive
instance [TopologicalSpace X] [DiscreteTopology X] : DiscreteTopology (Additive X) :=
  via_inst (DiscreteTopology X)
-- Mathlib/Topology/Constructions.lean: instDiscreteTopologyMultiplicative
instance [TopologicalSpace X] [DiscreteTopology X] : DiscreteTopology (Multiplicative X) :=
  via_inst (DiscreteTopology X)

/-! The transported topology is coinduced by `ofMul`, so the preimage lemmas hold by `Iff.rfl`. -/

-- Mathlib/Topology/Constructions.lean: Additive.isOpen_preimage_ofMul
@[simp] theorem Additive.isOpen_preimage_ofMul [TopologicalSpace X] {s : Set (Additive X)} :
    IsOpen (ofMul ⁻¹' s) ↔ IsOpen s := Iff.rfl
-- Mathlib/Topology/Constructions.lean: Additive.isClosed_preimage_ofMul
@[simp] theorem Additive.isClosed_preimage_ofMul [TopologicalSpace X] {s : Set (Additive X)} :
    IsClosed (ofMul ⁻¹' s) ↔ IsClosed s := ⟨fun h ↦ ⟨h.isOpen_compl⟩, fun h ↦ ⟨h.isOpen_compl⟩⟩
-- MathlibTest/TypeTags.lean
example [TopologicalSpace X] (s : Set (Multiplicative X)) : IsOpen (ofAdd ⁻¹' s) ↔ IsOpen s :=
  Iff.rfl

/-! ### `‹C α›` sites that became `newtype_inst` (`Topology/Bases.lean`,
`Topology/Connected/TotallyDisconnected.lean`) -/

-- Mathlib/Topology/Bases.lean: instSeparableSpaceAdditive
instance [TopologicalSpace X] [SeparableSpace X] : SeparableSpace (Additive X) := newtype_inst
-- Mathlib/Topology/Bases.lean: instSeparableSpaceMultiplicative
instance [TopologicalSpace X] [SeparableSpace X] : SeparableSpace (Multiplicative X) := newtype_inst
-- Mathlib/Topology/Bases.lean: instSecondCountableTopologyAdditive
instance [TopologicalSpace X] [SecondCountableTopology X] : SecondCountableTopology (Additive X) :=
  newtype_inst
-- Mathlib/Topology/Connected/TotallyDisconnected.lean: instTotallyDisconnectedSpaceAdditive
instance [TopologicalSpace X] [TotallyDisconnectedSpace X] :
    TotallyDisconnectedSpace (Additive X) :=
  newtype_inst

/-! ### Uniform space, bornology, (e)metric spaces, norm -/

-- Mathlib/Topology/UniformSpace/Basic.lean: instUniformSpaceAdditive
instance instUniformSpaceAdditive [UniformSpace X] : UniformSpace (Additive X) :=
  via_inst (UniformSpace X)

/-! The field `Bornology.le_cofinite` compares `Filter.cofinite (Additive α)` with
`Filter.cofinite α`. The solver proves it by unsealing `Additive`. -/

-- Mathlib/Topology/Bornology/Constructions.lean: instBornologyAdditive
instance instBornologyAdditive [Bornology X] : Bornology (Additive X) := via_inst (Bornology X)
-- Mathlib/Topology/Bornology/Constructions.lean: instBornologyMultiplicative
instance [Bornology X] : Bornology (Multiplicative X) := via_inst (Bornology X)
-- Mathlib/Topology/Bornology/Constructions.lean: instBoundedSpaceAdditive
instance [Bornology X] [BoundedSpace X] : BoundedSpace (Additive X) := via_inst (BoundedSpace X)

-- Mathlib/Topology/EMetricSpace/Defs.lean: instEDistAdditive
instance [EDist X] : EDist (Additive X) := via_inst (EDist X)
-- Mathlib/Topology/EMetricSpace/Defs.lean: instPseudoEMetricSpaceAdditive
instance instPseudoEMetricSpaceAdditive [PseudoEMetricSpace X] : PseudoEMetricSpace (Additive X) :=
  via_inst (PseudoEMetricSpace X)
-- Mathlib/Topology/EMetricSpace/Defs.lean: instEMetricSpaceMultiplicative
instance [EMetricSpace X] : EMetricSpace (Multiplicative X) := via_inst (EMetricSpace X)

-- Mathlib/Topology/MetricSpace/Defs.lean: instDistAdditive
instance [Dist X] : Dist (Additive X) := via_inst (Dist X)
-- Mathlib/Topology/MetricSpace/Pseudo/Defs.lean: instPseudoMetricSpaceAdditive
instance instPseudoMetricSpaceAdditive [PseudoMetricSpace X] : PseudoMetricSpace (Additive X) :=
  via_inst (PseudoMetricSpace X)
-- Mathlib/Topology/MetricSpace/Pseudo/Defs.lean: instPseudoMetricSpaceMultiplicative
instance instPseudoMetricSpaceMultiplicative [PseudoMetricSpace X] :
    PseudoMetricSpace (Multiplicative X) :=
  via_inst (PseudoMetricSpace X)
-- Mathlib/Topology/MetricSpace/Defs.lean: instMetricSpaceAdditive
instance [MetricSpace X] : MetricSpace (Additive X) := via_inst (MetricSpace X)

/-! `ProperSpace` has an instance argument (`PseudoMetricSpace`); `IsCompact` uses the topology of
the transported `PseudoMetricSpace`. -/

-- Mathlib/Topology/MetricSpace/ProperSpace.lean: instProperSpaceAdditive
instance [PseudoMetricSpace X] [ProperSpace X] : ProperSpace (Additive X) :=
  via_inst (ProperSpace X)
-- Mathlib/Topology/MetricSpace/ProperSpace.lean: instProperSpaceMultiplicative
instance [PseudoMetricSpace X] [ProperSpace X] : ProperSpace (Multiplicative X) :=
  via_inst (ProperSpace X)

-- Mathlib/Analysis/Normed/Group/Constructions.lean: Additive.toNorm
instance Additive.toNorm [Norm E] : Norm (Additive E) := via_inst (Norm E)
-- Mathlib/Analysis/Normed/Group/Constructions.lean: Multiplicative.toNorm
instance Multiplicative.toNorm [Norm E] : Norm (Multiplicative E) := via_inst (Norm E)

example [Norm E] (x : E) : ‖ofMul x‖ = ‖x‖ := rfl
example [Dist X] (a b : X) : dist (ofMul a) (ofMul b) = dist a b := rfl
example [EDist X] (a b : Additive X) : edist (toMul a) (toMul b) = edist a b := rfl

/-! A hand-written instance on top of the transported parents: `Norm`, `AddGroup` and
`PseudoMetricSpace` of `Additive E` are found by instance synthesis, and `dist_eq` holds by
unfolding the transported `dist` and `‖·‖`. -/

-- Mathlib/Analysis/Normed/Group/Constructions.lean: Additive.seminormedAddGroup
instance Additive.seminormedAddGroup [SeminormedGroup E] : SeminormedAddGroup (Additive E) where
  dist_eq x y := SeminormedGroup.dist_eq (toMul x) (toMul y)
-- Mathlib/Analysis/Normed/Group/Constructions.lean: Multiplicative.seminormedGroup
instance Multiplicative.seminormedGroup [SeminormedAddGroup E] :
    SeminormedGroup (Multiplicative E) where
  dist_eq x y := SeminormedAddGroup.dist_eq (toAdd x) (toAdd y)

/-! Diamonds (`MathlibTest/TypeTags.lean`, with the instance itself on the right-hand side; see
section 4 for the `inferInstanceAs` form). -/

example [SeminormedGroup E] :
    (SeminormedAddGroup.toPseudoMetricSpace : PseudoMetricSpace (Additive E)) =
      instPseudoMetricSpaceAdditive := by
  with_reducible_and_instances rfl
example [SeminormedAddGroup E] :
    (SeminormedGroup.toPseudoMetricSpace : PseudoMetricSpace (Multiplicative E)) =
      instPseudoMetricSpaceMultiplicative := by
  with_reducible_and_instances rfl
example [PseudoMetricSpace X] :
    (PseudoMetricSpace.toUniformSpace.toTopologicalSpace : TopologicalSpace (Additive X)) =
      instTopologicalSpaceAdditive := by
  with_reducible_and_instances rfl
example [UniformSpace X] :
    (UniformSpace.toTopologicalSpace : TopologicalSpace (Additive X)) =
      instTopologicalSpaceAdditive := by
  with_reducible_and_instances rfl
example [PseudoMetricSpace X] :
    (PseudoMetricSpace.toBornology : Bornology (Additive X)) = instBornologyAdditive := by
  with_reducible_and_instances rfl

/-! ### `BorelSpace (Additive α)`: an `unsealing_structure` escape

`MeasureTheory/Constructions/BorelSpace/Basic.lean` passes the argument
`IsInducing ⇑(MeasurableEquiv.additive (α := α)).symm` (that function is `⇑Additive.ofMul.symm`).
Before the migration the argument was `Topology.IsInducing.id`. -/

-- Mathlib/MeasureTheory/Constructions/BorelSpace/Basic.lean: instBorelSpaceAdditive
example [TopologicalSpace X] : Topology.IsInducing ⇑(Additive.ofMul (α := X)).symm := by
  unsealing_structure Additive => exact Topology.IsInducing.id
-- Mathlib/MeasureTheory/Constructions/BorelSpace/Basic.lean: instBorelSpaceMultiplicative
example [TopologicalSpace X] : Topology.IsInducing ⇑(Multiplicative.ofAdd (α := X)).symm := by
  unsealing_structure Multiplicative => exact Topology.IsInducing.id

end TypeTagsTopology

/-! ## 6. The defeq abuse `Multiplicative (Additive G) = G`

Before the migration, `Multiplicative (Additive G)` unfolded to `G`, and the elaborator accepted
a value of `C (Multiplicative (Additive G))` as a value of `C G`. In the migration, the author
either wrapped the value in `convert%` (IsFreeGroup, PGroup, UniqueSums) or composed it with the
explicit isomorphism `MulEquiv.multiplicativeAdditive` (Finiteness,
`MonoidAlgebra.comapDomAlgAut`). -/

/-! ### Equivalences and homomorphisms (`Algebra/Group/Equiv/TypeTags.lean`) -/

structure MulEquiv (M : Type u) (N : Type v) [Mul M] [Mul N] extends M ≃ N where
  map_mul' : ∀ x y, toFun (x * y) = toFun x * toFun y
infixl:25 " ≃* " => MulEquiv
structure AddEquiv (M : Type u) (N : Type v) [Add M] [Add N] extends M ≃ N where
  map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y
infixl:25 " ≃+ " => AddEquiv

instance [Mul M] [Mul N] : CoeFun (M ≃* N) (fun _ => M → N) := ⟨fun f => f.toFun⟩
instance [Add M] [Add N] : CoeFun (M ≃+ N) (fun _ => M → N) := ⟨fun f => f.toFun⟩

def MulEquiv.symm [Mul M] [Mul N] (f : M ≃* N) : N ≃* M :=
  ⟨f.toEquiv.symm, fun x y => f.injective (by
    show f.toFun (f.invFun (x * y)) = f.toFun (f.invFun x * f.invFun y)
    rw [f.map_mul', f.right_inv, f.right_inv, f.right_inv])⟩
def MulEquiv.trans {M N P : Type u} [Mul M] [Mul N] [Mul P] (f : M ≃* N) (g : N ≃* P) : M ≃* P :=
  ⟨⟨fun x => g.toFun (f.toFun x), fun x => f.invFun (g.invFun x),
    fun x => by simp only; rw [g.left_inv (f.toFun x), f.left_inv x],
    fun x => by simp only; rw [f.right_inv (g.invFun x), g.right_inv x]⟩,
   fun x y => by simp only; rw [f.map_mul', g.map_mul']⟩

-- Mathlib/Algebra/Group/Equiv/TypeTags.lean: AddEquiv.toMultiplicative
def AddEquiv.toMultiplicative {G H : Type u} [Add G] [Add H] (f : G ≃+ H) :
    Multiplicative G ≃* Multiplicative H :=
  { toFun x := ofAdd (f (toAdd x))
    invFun x := ofAdd (f.invFun (toAdd x))
    left_inv x := congrArg ofAdd (f.left_inv (toAdd x))
    right_inv x := congrArg ofAdd (f.right_inv (toAdd x))
    map_mul' x y := congrArg ofAdd (f.map_add' (toAdd x) (toAdd y)) }
-- Mathlib/Algebra/Group/Equiv/TypeTags.lean: MulEquiv.toAdditive
def MulEquiv.toAdditive {G H : Type u} [Mul G] [Mul H] (f : G ≃* H) : Additive G ≃+ Additive H :=
  { toFun x := ofMul (f (toMul x))
    invFun x := ofMul (f.invFun (toMul x))
    left_inv x := congrArg ofMul (f.left_inv (toMul x))
    right_inv x := congrArg ofMul (f.right_inv (toMul x))
    map_add' x y := congrArg ofMul (f.map_mul' (toMul x) (toMul y)) }

/-! Before the migration, the elaborator accepted `left_inv := f.left_inv` (defeq abuse). The direct solver
attempt on that field: -/

-- Mathlib/Algebra/Group/Equiv/TypeTags.lean: AddEquiv.toMultiplicative (solver attempt)
example {G H : Type u} [Add G] [Add H] (f : G ≃+ H) :
    Function.LeftInverse (fun x : Multiplicative H => ofAdd (f.invFun (toAdd x)))
      (fun x : Multiplicative G => ofAdd (f (toAdd x))) :=
  convert% f.left_inv

-- Mathlib/Algebra/Group/Equiv/TypeTags.lean: MulEquiv.multiplicativeAdditive
def MulEquiv.multiplicativeAdditive (H : Type u) [Mul H] : Multiplicative (Additive H) ≃* H :=
  ⟨⟨fun x => toMul (toAdd x), fun x => ofAdd (ofMul x), fun _ => rfl, fun _ => rfl⟩,
   fun _ _ => rfl⟩

/-! ### Free groups (`GroupTheory/FreeGroup/IsFreeGroup.lean`)

The free group is a stub: only the shape of `FreeGroupBasis` and `IsFreeGroup` matters. -/

structure FreeGroup (ι : Type u) where
  toWord : List (ι × Bool)
structure FreeAddGroup (ι : Type u) where
  toWord : List (ι × Bool)
instance : Mul (FreeGroup ι) := ⟨fun a b => ⟨a.toWord ++ b.toWord⟩⟩
instance : Add (FreeAddGroup ι) := ⟨fun a b => ⟨a.toWord ++ b.toWord⟩⟩

def FreeGroup.freeGroupEquivMultiplicative {ι : Type u} : FreeGroup ι ≃* Multiplicative (FreeAddGroup ι) :=
  ⟨⟨fun a => ofAdd ⟨a.toWord⟩, fun a => ⟨(toAdd a).toWord⟩, fun _ => rfl, fun _ => rfl⟩,
   fun _ _ => rfl⟩
def FreeAddGroup.freeAddGroupEquivAdditive {ι : Type u} : FreeAddGroup ι ≃+ Additive (FreeGroup ι) :=
  ⟨⟨fun a => ofMul ⟨a.toWord⟩, fun a => ⟨(toMul a).toWord⟩, fun _ => rfl, fun _ => rfl⟩,
   fun _ _ => rfl⟩

def AddEquiv.symm {M N : Type u} [Add M] [Add N] (f : M ≃+ N) : N ≃+ M :=
  ⟨f.toEquiv.symm, fun x y => f.injective (by
    show f.toFun (f.invFun (x + y)) = f.toFun (f.invFun x + f.invFun y)
    rw [f.map_add', f.right_inv, f.right_inv, f.right_inv])⟩
def AddEquiv.trans {M N P : Type u} [Add M] [Add N] [Add P] (f : M ≃+ N) (g : N ≃+ P) : M ≃+ P :=
  ⟨⟨fun x => g.toFun (f.toFun x), fun x => f.invFun (g.invFun x),
    fun x => by simp only; rw [g.left_inv (f.toFun x), f.left_inv x],
    fun x => by simp only; rw [f.right_inv (g.invFun x), g.right_inv x]⟩,
   fun x y => by simp only; rw [f.map_add', g.map_add']⟩

structure FreeGroupBasis (ι : Type u) (G : Type u) [Group G] where
  ofRepr ::
  repr : G ≃* FreeGroup ι
structure FreeAddGroupBasis (ι : Type u) (G : Type u) [AddGroup G] where
  ofRepr ::
  repr : G ≃+ FreeAddGroup ι

class IsFreeGroup (G : Type u) [Group G] : Prop where
  nonempty_basis : ∃ (ι : Type u), Nonempty (FreeGroupBasis ι G)
class IsFreeAddGroup (G : Type u) [AddGroup G] : Prop where
  nonempty_basis : ∃ (ι : Type u), Nonempty (FreeAddGroupBasis ι G)

theorem FreeGroupBasis.isFreeGroup {ι G : Type u} [Group G] (b : FreeGroupBasis ι G) :
    IsFreeGroup G := ⟨⟨ι, ⟨b⟩⟩⟩
theorem FreeAddGroupBasis.isFreeAddGroup {ι G : Type u} [AddGroup G] (b : FreeAddGroupBasis ι G) :
    IsFreeAddGroup G := ⟨⟨ι, ⟨b⟩⟩⟩

noncomputable def IsFreeGroup.Generators (G : Type u) [Group G] [h : IsFreeGroup G] : Type u :=
  Classical.choose h.nonempty_basis
noncomputable def IsFreeGroup.basis {G : Type u} [Group G] (h : IsFreeGroup G) :
    FreeGroupBasis (IsFreeGroup.Generators G) G :=
  Classical.choice (Classical.choose_spec h.nonempty_basis)
noncomputable def IsFreeAddGroup.Generators (G : Type u) [AddGroup G] [h : IsFreeAddGroup G] :
    Type u :=
  Classical.choose h.nonempty_basis
noncomputable def IsFreeAddGroup.basis {G : Type u} [AddGroup G] (h : IsFreeAddGroup G) :
    FreeAddGroupBasis (IsFreeAddGroup.Generators G) G :=
  Classical.choice (Classical.choose_spec h.nonempty_basis)

def FreeAddGroupBasis.freeGroupBasis {ι G : Type u} [AddGroup G] (b : FreeAddGroupBasis ι G) :
    FreeGroupBasis ι (Multiplicative G) :=
  .ofRepr <| b.repr.toMultiplicative.trans FreeGroup.freeGroupEquivMultiplicative.symm
def FreeGroupBasis.freeAddGroupBasis {ι G : Type u} [Group G] (b : FreeGroupBasis ι G) :
    FreeAddGroupBasis ι (Additive G) :=
  .ofRepr <| b.repr.toAdditive.trans FreeAddGroup.freeAddGroupEquivAdditive.symm

section IsFreeGroupSites
variable {G : Type u}

/-! `convert%` turns `IsFreeGroup (Multiplicative (Additive G))` into `IsFreeGroup G`. The solver
checks that the converted `Group` instance argument agrees with the `Group G` instance. -/

-- Mathlib/GroupTheory/FreeGroup/IsFreeGroup.lean: isFreeAddGroup_additive_iff
theorem isFreeAddGroup_additive_iff [Group G] :
    IsFreeAddGroup (Additive G) ↔ IsFreeGroup G :=
  ⟨fun h ↦ convert% h.basis.freeGroupBasis.isFreeGroup,
    fun h ↦ h.basis.freeAddGroupBasis.isFreeAddGroup⟩

-- Mathlib/GroupTheory/FreeGroup/IsFreeGroup.lean: isFreeGroup_multiplicative_iff
theorem isFreeGroup_multiplicative_iff [AddGroup G] :
    IsFreeGroup (Multiplicative G) ↔ IsFreeAddGroup G :=
  ⟨fun h ↦ convert% h.basis.freeAddGroupBasis.isFreeAddGroup,
    fun h ↦ h.basis.freeGroupBasis.isFreeGroup⟩

/-! ### Subgroups: the conversion also goes through `Subtype` and the membership predicate -/

structure Subgroup (G : Type u) [Group G] where
  carrier : Set G
  one_mem' : (1 : G) ∈ carrier
  mul_mem' {a b : G} : a ∈ carrier → b ∈ carrier → a * b ∈ carrier
  inv_mem' {a : G} : a ∈ carrier → a⁻¹ ∈ carrier
structure AddSubgroup (G : Type u) [AddGroup G] where
  carrier : Set G
  zero_mem' : (0 : G) ∈ carrier
  add_mem' {a b : G} : a ∈ carrier → b ∈ carrier → a + b ∈ carrier
  neg_mem' {a : G} : a ∈ carrier → -a ∈ carrier

instance [Group G] : Membership G (Subgroup G) := ⟨fun H a => a ∈ H.carrier⟩
instance [AddGroup G] : Membership G (AddSubgroup G) := ⟨fun H a => a ∈ H.carrier⟩
instance [Group G] : CoeSort (Subgroup G) (Type u) := ⟨fun H => {a // a ∈ H}⟩
instance [AddGroup G] : CoeSort (AddSubgroup G) (Type u) := ⟨fun H => {a // a ∈ H}⟩

theorem Subgroup.pow_mem [Group G] (H : Subgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Nat, Monoid.npow n a ∈ H
  | 0 => by rw [Monoid.npow_zero]; exact H.one_mem'
  | n + 1 => by rw [Monoid.npow_succ]; exact H.mul_mem' (pow_mem H ha n) ha
theorem Subgroup.zpow_natCast_mem [Group G] (H : Subgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Nat, DivInvMonoid.zpow (n : Int) a ∈ H
  | 0 => by rw [show ((0 : Nat) : Int) = 0 from rfl, DivInvMonoid.zpow_zero']; exact H.one_mem'
  | n + 1 => by rw [DivInvMonoid.zpow_succ']; exact H.mul_mem' (zpow_natCast_mem H ha n) ha
theorem Subgroup.zpow_mem [Group G] (H : Subgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Int, DivInvMonoid.zpow n a ∈ H
  | Int.ofNat n => H.zpow_natCast_mem ha n
  | Int.negSucc n => by
    rw [DivInvMonoid.zpow_neg']; exact H.inv_mem' (H.zpow_natCast_mem ha (n + 1))
theorem AddSubgroup.nsmul_mem [AddGroup G] (H : AddSubgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Nat, AddMonoid.nsmul n a ∈ H
  | 0 => by rw [AddMonoid.nsmul_zero]; exact H.zero_mem'
  | n + 1 => by rw [AddMonoid.nsmul_succ]; exact H.add_mem' (nsmul_mem H ha n) ha
theorem AddSubgroup.zsmul_natCast_mem [AddGroup G] (H : AddSubgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Nat, SubNegMonoid.zsmul (n : Int) a ∈ H
  | 0 => by rw [show ((0 : Nat) : Int) = 0 from rfl, SubNegMonoid.zsmul_zero']; exact H.zero_mem'
  | n + 1 => by rw [SubNegMonoid.zsmul_succ']; exact H.add_mem' (zsmul_natCast_mem H ha n) ha
theorem AddSubgroup.zsmul_mem [AddGroup G] (H : AddSubgroup G) {a : G} (ha : a ∈ H) :
    ∀ n : Int, SubNegMonoid.zsmul n a ∈ H
  | Int.ofNat n => H.zsmul_natCast_mem ha n
  | Int.negSucc n => by
    rw [SubNegMonoid.zsmul_neg']; exact H.neg_mem' (H.zsmul_natCast_mem ha (n + 1))

/-- As in Mathlib (`Function.Injective.group`), `npow` and `zpow` are the ones of `G`. -/
instance Subgroup.toGroup [Group G] (H : Subgroup G) : Group H where
  mul a b := ⟨a.1 * b.1, H.mul_mem' a.2 b.2⟩
  one := ⟨1, H.one_mem'⟩
  inv a := ⟨a.1⁻¹, H.inv_mem' a.2⟩
  div a b := ⟨a.1 / b.1, by rw [DivInvMonoid.div_eq_mul_inv]; exact H.mul_mem' a.2 (H.inv_mem' b.2)⟩
  npow n a := ⟨Monoid.npow n a.1, H.pow_mem a.2 n⟩
  zpow n a := ⟨DivInvMonoid.zpow n a.1, H.zpow_mem a.2 n⟩
  mul_assoc a b c := Subtype.ext (mul_assoc a.1 b.1 c.1)
  one_mul a := Subtype.ext (MulOneClass.one_mul a.1)
  mul_one a := Subtype.ext (MulOneClass.mul_one a.1)
  npow_zero a := Subtype.ext (Monoid.npow_zero a.1)
  npow_succ n a := Subtype.ext (Monoid.npow_succ n a.1)
  div_eq_mul_inv a b := Subtype.ext (DivInvMonoid.div_eq_mul_inv a.1 b.1)
  zpow_zero' a := Subtype.ext (DivInvMonoid.zpow_zero' a.1)
  zpow_succ' n a := Subtype.ext (DivInvMonoid.zpow_succ' n a.1)
  zpow_neg' n a := Subtype.ext (DivInvMonoid.zpow_neg' n a.1)
  inv_mul_cancel a := Subtype.ext (Group.inv_mul_cancel a.1)
instance AddSubgroup.toAddGroup [AddGroup G] (H : AddSubgroup G) : AddGroup H where
  add a b := ⟨a.1 + b.1, H.add_mem' a.2 b.2⟩
  zero := ⟨0, H.zero_mem'⟩
  neg a := ⟨-a.1, H.neg_mem' a.2⟩
  sub a b := ⟨a.1 - b.1, by
    rw [SubNegMonoid.sub_eq_add_neg]; exact H.add_mem' a.2 (H.neg_mem' b.2)⟩
  nsmul n a := ⟨AddMonoid.nsmul n a.1, H.nsmul_mem a.2 n⟩
  zsmul n a := ⟨SubNegMonoid.zsmul n a.1, H.zsmul_mem a.2 n⟩
  add_assoc a b c := Subtype.ext (add_assoc a.1 b.1 c.1)
  zero_add a := Subtype.ext (AddZeroClass.zero_add a.1)
  add_zero a := Subtype.ext (AddZeroClass.add_zero a.1)
  nsmul_zero a := Subtype.ext (AddMonoid.nsmul_zero a.1)
  nsmul_succ n a := Subtype.ext (AddMonoid.nsmul_succ n a.1)
  sub_eq_add_neg a b := Subtype.ext (SubNegMonoid.sub_eq_add_neg a.1 b.1)
  zsmul_zero' a := Subtype.ext (SubNegMonoid.zsmul_zero' a.1)
  zsmul_succ' n a := Subtype.ext (SubNegMonoid.zsmul_succ' n a.1)
  zsmul_neg' n a := Subtype.ext (SubNegMonoid.zsmul_neg' n a.1)
  neg_add_cancel a := Subtype.ext (AddGroup.neg_add_cancel a.1)

-- Mathlib/Algebra/Group/Subgroup/Lattice.lean: Subgroup.toAddSubgroup (the carrier is
-- `Additive.toMul ⁻¹' S`, as in `Submonoid.toAddSubmonoid`)
def Subgroup.toAddSubgroup [Group G] (H : Subgroup G) : AddSubgroup (Additive G) where
  carrier := toMul ⁻¹' H.carrier
  zero_mem' := H.one_mem'
  add_mem' ha hb := H.mul_mem' ha hb
  neg_mem' ha := H.inv_mem' ha
def AddSubgroup.toSubgroup [AddGroup G] (H : AddSubgroup G) : Subgroup (Multiplicative G) where
  carrier := toAdd ⁻¹' H.carrier
  one_mem' := H.zero_mem'
  mul_mem' ha hb := H.add_mem' ha hb
  inv_mem' ha := H.neg_mem' ha

-- Mathlib/GroupTheory/FreeGroup/IsFreeGroup.lean: Subgroup.isFreeAddGroup_toAddSubgroup_iff
theorem Subgroup.isFreeAddGroup_toAddSubgroup_iff [Group G] {H : Subgroup G} :
    IsFreeAddGroup H.toAddSubgroup ↔ IsFreeGroup H :=
  ⟨fun h ↦ convert% h.basis.freeGroupBasis.isFreeGroup,
    fun h ↦ convert% h.basis.freeAddGroupBasis.isFreeAddGroup⟩

-- Mathlib/GroupTheory/FreeGroup/IsFreeGroup.lean: AddSubgroup.isFreeGroup_toSubgroup_iff
theorem AddSubgroup.isFreeGroup_toSubgroup_iff [AddGroup G] {H : AddSubgroup G} :
    IsFreeGroup H.toSubgroup ↔ IsFreeAddGroup H :=
  ⟨fun h ↦ convert% h.basis.freeAddGroupBasis.isFreeAddGroup,
    fun h ↦ convert% h.basis.freeGroupBasis.isFreeGroup⟩

end IsFreeGroupSites

/-! ### p-groups (`GroupTheory/PGroup.lean`): `g ^ p ^ k = 1` against `p ^ k • g = 0` -/

def IsPGroup (p : Nat) (G : Type u) [Group G] : Prop := ∀ g : G, ∃ k : Nat, g ^ p ^ k = 1
def IsAddPGroup (p : Nat) (G : Type u) [AddGroup G] : Prop := ∀ g : G, ∃ k : Nat, (p ^ k) • g = 0

/-- Stand-in for `[Module (ZMod n) G]`. -/
class CharNSMul (n : Nat) (G : Type u) [AddGroup G] : Prop where
  char_nsmul_eq_zero : ∀ x : G, n • x = 0

section PGroup
variable (n : Nat) (G : Type u) [AddGroup G] [CharNSMul n G]

theorem ZModModule.isAddPGroup : IsAddPGroup n G :=
  fun x => ⟨1, by rw [Nat.pow_one]; exact CharNSMul.char_nsmul_eq_zero x⟩

-- Mathlib/GroupTheory/PGroup.lean: ZModModule.isPGroup_multiplicative
theorem ZModModule.isPGroup_multiplicative : IsPGroup n (Multiplicative G) :=
  convert% ZModModule.isAddPGroup n G

end PGroup

/-! ### Unique products (`Algebra/AffineMonoid/UniqueSums.lean`): a class over `Finset` -/

/-- As in Mathlib, `Finset` is a structure with a proof field (`nodup`); `val` is a `List` here
instead of a `Multiset`. -/
structure Finset (α : Type u) where
  val : List α
  nodup : val.Nodup

instance : Membership α (Finset α) := ⟨fun s a => a ∈ s.val⟩
def Finset.card (s : Finset α) : Nat := s.val.length
def Finset.product (s : Finset α) (t : Finset β) : Finset (α × β) :=
  ⟨s.val.flatMap fun a => t.val.map (a, ·), by
    rw [List.Nodup, List.pairwise_flatMap]
    refine ⟨fun a _ => ?_, s.nodup.imp fun h x hx y hy e => ?_⟩
    · rw [List.pairwise_map]; exact t.nodup.imp fun h e => h (congrArg Prod.snd e)
    · simp only [List.mem_map] at hx hy
      obtain ⟨_, _, rfl⟩ := hx
      obtain ⟨_, _, rfl⟩ := hy
      exact h (congrArg Prod.fst e)⟩
infixr:82 " ×ˢ " => Finset.product

def UniqueMul [Mul G] (A B : Finset G) (a0 b0 : G) : Prop :=
  ∀ ⦃a b⦄, a ∈ A → b ∈ B → a * b = a0 * b0 → a = a0 ∧ b = b0
def UniqueAdd [Add G] (A B : Finset G) (a0 b0 : G) : Prop :=
  ∀ ⦃a b⦄, a ∈ A → b ∈ B → a + b = a0 + b0 → a = a0 ∧ b = b0

class TwoUniqueProds (G : Type u) [Mul G] : Prop where
  uniqueMul_of_one_lt_card : ∀ {A B : Finset G}, 1 < A.card * B.card →
    ∃ p1 ∈ A ×ˢ B, ∃ p2 ∈ A ×ˢ B, p1 ≠ p2 ∧ UniqueMul A B p1.1 p1.2 ∧ UniqueMul A B p2.1 p2.2
class TwoUniqueSums (G : Type u) [Add G] : Prop where
  uniqueAdd_of_one_lt_card : ∀ {A B : Finset G}, 1 < A.card * B.card →
    ∃ p1 ∈ A ×ˢ B, ∃ p2 ∈ A ×ˢ B, p1 ≠ p2 ∧ UniqueAdd A B p1.1 p1.2 ∧ UniqueAdd A B p2.1 p2.2

section UniqueSums
variable {M : Type u}

/-- In Mathlib this instance has a hand-written proof (`Algebra/Group/UniqueProds/Basic.lean`, with
`Finset.map toAdd.toEmbedding`). The solver also proves it from the additive statement. -/
instance Multiplicative.instTwoUniqueProds [Add M] [TwoUniqueSums M] :
    TwoUniqueProds (Multiplicative M) :=
  ⟨convert% @TwoUniqueSums.uniqueAdd_of_one_lt_card M _ _⟩

-- Mathlib/Algebra/AffineMonoid/UniqueSums.lean: AffineMonoid.to_twoUniqueProds
-- (`[TwoUniqueSums (Additive M)]` stands for the instance `AffineAddMonoid.to_twoUniqueSums`)
theorem AffineMonoid.to_twoUniqueProds [Mul M] [h : TwoUniqueSums (Additive M)] :
    TwoUniqueProds M :=
  haveI : TwoUniqueSums (Additive M) := h
  convert% (inferInstance : TwoUniqueProds (Multiplicative (Additive M)))

end UniqueSums

/-! ### The explicit isomorphism instead of the defeq abuse
(`Algebra/MonoidAlgebra/Basic.lean: MonoidAlgebra.comapDomAlgAut`, `GroupTheory/Finiteness.lean`) -/

structure MonoidHom (M : Type u) (N : Type v) [MulOneClass M] [MulOneClass N] where
  toFun : M → N
  map_one' : toFun 1 = 1
  map_mul' : ∀ x y, toFun (x * y) = toFun x * toFun y
infixr:25 " →* " => MonoidHom
structure AddMonoidHom (M : Type u) (N : Type v) [AddZeroClass M] [AddZeroClass N] where
  toFun : M → N
  map_zero' : toFun 0 = 0
  map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y
infixr:25 " →+ " => AddMonoidHom

def MonoidHom.comp {M N P : Type u} [MulOneClass M] [MulOneClass N] [MulOneClass P] (g : N →* P)
    (f : M →* N) : M →* P :=
  ⟨fun x => g.toFun (f.toFun x), by simp only [f.map_one', g.map_one'],
   fun x y => by simp only [f.map_mul', g.map_mul']⟩
def MulEquiv.toMonoidHom {M N : Type u} [MulOneClass M] [MulOneClass N] (f : M ≃* N) : M →* N :=
  ⟨f.toFun, by
    have h := f.map_mul' 1 (f.invFun 1)
    rw [MulOneClass.one_mul, f.right_inv] at h
    exact (MulOneClass.mul_one (f.toFun 1)).symm.trans h.symm |>.symm ▸ rfl, f.map_mul'⟩

-- Mathlib/Algebra/Group/TypeTags/Hom.lean: AddMonoidHom.toMultiplicative
def AddMonoidHom.toMultiplicative {M N : Type u} [AddZeroClass M] [AddZeroClass N] (f : M →+ N) :
    Multiplicative M →* Multiplicative N :=
  ⟨fun a => ofAdd (f.toFun (toAdd a)), congrArg ofAdd f.map_zero',
   fun a b => congrArg ofAdd (f.map_add' (toAdd a) (toAdd b))⟩

section ComapDomAlgAut
variable {A X : Type u} [AddZeroClass A] [MulOneClass X]

-- Mathlib/Algebra/MonoidAlgebra/Basic.lean: MonoidAlgebra.comapDomAlgAut (the shape of the fix)
def comapDomAlgAut (f : A →+ Additive X) : Multiplicative A →* X :=
  (MulEquiv.multiplicativeAdditive X).toMonoidHom.comp (AddMonoidHom.toMultiplicative f)

/-- The direct solver attempt (not in Mathlib): convert the codomain
`Multiplicative (Additive X)` to `X`. -/
example (f : A →+ Additive X) : Multiplicative A →* X :=
  convert% AddMonoidHom.toMultiplicative f

end ComapDomAlgAut

/-! ## 7. Hand-written instances and proofs, and the direct solver attempts

After the migration, these Mathlib sites are hand-written. Each site is followed by the direct
solver
attempt (not in Mathlib). -/

/-! ### `LocallyFiniteOrder` (`Algebra/Order/Monoid/LocallyFiniteOrder.lean`)

Before the migration: `have : LocallyFiniteOrder (Additive G) := ‹LocallyFiniteOrder G›`.
After: `(Additive.ofMulOrderIso G).symm.locallyFiniteOrder`. The solver fails on the `Finset`
data (see the `expect_failure` below). -/

class LocallyFiniteOrder (α : Type u) [Preorder α] where
  finsetIcc : α → α → Finset α
  finsetIco : α → α → Finset α
  finset_mem_Icc : ∀ a b x : α, x ∈ finsetIcc a b ↔ a ≤ x ∧ x ≤ b
  finset_mem_Ico : ∀ a b x : α, x ∈ finsetIco a b ↔ a ≤ x ∧ x < b

structure OrderIso (α : Type u) (β : Type v) [LE α] [LE β] extends α ≃ β where
  map_rel_iff' : ∀ {a b : α}, toFun a ≤ toFun b ↔ a ≤ b
infixl:25 " ≃o " => OrderIso

def Finset.map (f : α → β) (hf : Function.Injective f) (s : Finset α) : Finset β :=
  ⟨s.val.map f, by
    rw [List.Nodup, List.pairwise_map]; exact s.nodup.imp fun h e => h (hf e)⟩

theorem Finset.mem_map {f : α → β} {hf : Function.Injective f} {s : Finset α} {b : β} :
    b ∈ s.map f hf ↔ ∃ a, a ∈ s ∧ f a = b :=
  List.mem_map

def OrderIso.symm [LE α] [LE β] (e : α ≃o β) : β ≃o α :=
  ⟨e.toEquiv.symm, fun {a b} => by
    rw [← e.map_rel_iff']
    show e.toFun (e.invFun a) ≤ e.toFun (e.invFun b) ↔ a ≤ b
    rw [e.right_inv, e.right_inv]⟩

@[instance_reducible]
def OrderIso.locallyFiniteOrder [Preorder α] [Preorder β] [LocallyFiniteOrder β] (f : α ≃o β) :
    LocallyFiniteOrder α where
  finsetIcc a b := (LocallyFiniteOrder.finsetIcc (f.toFun a) (f.toFun b)).map f.invFun
    f.toEquiv.symm.injective
  finsetIco a b := (LocallyFiniteOrder.finsetIco (f.toFun a) (f.toFun b)).map f.invFun
    f.toEquiv.symm.injective
  finset_mem_Icc a b x := by
    refine Finset.mem_map.trans ?_
    constructor
    · rintro ⟨y, hy, rfl⟩
      rw [LocallyFiniteOrder.finset_mem_Icc] at hy
      rw [← f.map_rel_iff', ← f.map_rel_iff']
      show f.toFun a ≤ f.toFun (f.invFun y) ∧ f.toFun (f.invFun y) ≤ f.toFun b
      rw [f.right_inv]; exact hy
    · rintro ⟨h₁, h₂⟩
      refine ⟨f.toFun x, ?_, f.left_inv x⟩
      rw [LocallyFiniteOrder.finset_mem_Icc]; exact ⟨f.map_rel_iff'.2 h₁, f.map_rel_iff'.2 h₂⟩
  finset_mem_Ico a b x := by
    refine Finset.mem_map.trans ?_
    have lt_iff : ∀ {a b : α}, f.toFun a < f.toFun b ↔ a < b := fun {a b} => by
      rw [Preorder.lt_iff_le_not_ge, Preorder.lt_iff_le_not_ge, f.map_rel_iff', f.map_rel_iff']
    constructor
    · rintro ⟨y, hy, rfl⟩
      rw [LocallyFiniteOrder.finset_mem_Ico] at hy
      rw [← f.map_rel_iff', ← lt_iff]
      show f.toFun a ≤ f.toFun (f.invFun y) ∧ f.toFun (f.invFun y) < f.toFun b
      rw [f.right_inv]; exact hy
    · rintro ⟨h₁, h₂⟩
      refine ⟨f.toFun x, ?_, f.left_inv x⟩
      rw [LocallyFiniteOrder.finset_mem_Ico]; exact ⟨f.map_rel_iff'.2 h₁, lt_iff.2 h₂⟩

-- Mathlib/Algebra/Order/Hom/TypeTags.lean: Additive.ofMulOrderIso
def Additive.ofMulOrderIso (M : Type u) [LE M] : M ≃o Additive M where
  toEquiv := ofMul
  map_rel_iff' := .rfl

-- Mathlib/Algebra/Order/Monoid/LocallyFiniteOrder.lean: LocallyFiniteOrder.orderMonoidEquiv
example {G : Type u} [Preorder G] [LocallyFiniteOrder G] : LocallyFiniteOrder (Additive G) :=
  have : LocallyFiniteOrder (Additive G) := (Additive.ofMulOrderIso G).symm.locallyFiniteOrder
  this

/-! The solver fails on the `Finset` data. It converts `finsetIcc` with `List.map ofMul'`, but
the `nodup` proof of the mapped list is not definitionally equal to the `nodup` proof of the
source list. If a user gives `finsetIcc` and `finsetIco` by hand, the membership fields need hand
proofs too. So Mathlib transfers the instance along an order isomorphism (above). -/
-- Mathlib/Algebra/Order/Monoid/LocallyFiniteOrder.lean: LocallyFiniteOrder.orderMonoidEquiv
-- (solver attempt)
expect_failure "cannot convert in field `finsetIcc.nodup`" in
example {G : Type u} [Preorder G] [LocallyFiniteOrder G] : LocallyFiniteOrder (Additive G) :=
  have : LocallyFiniteOrder (Additive G) := via_inst (LocallyFiniteOrder G)
  this

/-! ### `AddChar` (`Algebra/Group/AddChar.lean`)

Before the migration: `instance instAddCommMonoid : AddCommMonoid (AddChar A M) :=
inferInstanceAs (AddCommMonoid (Additive (AddChar A M)))`, which used `Additive X = X`. After:
a hand-written structure whose fields are the multiplicative ones, so that `ψ + χ = ψ * χ`
holds by `rfl`. -/

structure AddChar (A : Type u) [AddMonoid A] (M : Type v) [Monoid M] where
  toFun : A → M
  map_zero_eq_one' : toFun 0 = 1
  map_add_eq_mul' : ∀ a b : A, toFun (a + b) = toFun a * toFun b

section AddCharSites
variable {A : Type u} {M : Type v} [AddMonoid A] [CommMonoid M]

theorem AddChar.ext {ψ χ : AddChar A M} (h : ∀ a, ψ.toFun a = χ.toFun a) : ψ = χ := by
  cases ψ; cases χ; cases funext h; rfl

theorem mul_mul_mul_comm' (a b c d : M) : a * b * (c * d) = a * c * (b * d) := by
  rw [mul_assoc, ← mul_assoc b, CommMonoid.mul_comm b c, mul_assoc c, ← mul_assoc]

instance AddChar.instCommMonoid : CommMonoid (AddChar A M) where
  mul ψ χ := ⟨fun a => ψ.toFun a * χ.toFun a, by rw [ψ.map_zero_eq_one', χ.map_zero_eq_one',
    MulOneClass.one_mul], fun a b => by
      rw [ψ.map_add_eq_mul', χ.map_add_eq_mul', mul_mul_mul_comm']⟩
  one := ⟨fun _ => 1, rfl, fun _ _ => (MulOneClass.one_mul 1).symm⟩
  mul_assoc _ _ _ := AddChar.ext fun _ => mul_assoc _ _ _
  one_mul _ := AddChar.ext fun _ => MulOneClass.one_mul _
  mul_one _ := AddChar.ext fun _ => MulOneClass.mul_one _
  mul_comm _ _ := AddChar.ext fun _ => CommMonoid.mul_comm _ _

-- Mathlib/Algebra/Group/AddChar.lean: AddChar.instAddCommMonoid
instance AddChar.instAddCommMonoid : AddCommMonoid (AddChar A M) where
  add ψ χ := ψ * χ
  add_assoc := mul_assoc
  zero := 1
  zero_add := MulOneClass.one_mul
  add_zero := MulOneClass.mul_one
  add_comm := CommMonoid.mul_comm
  nsmul n ψ := ψ ^ n
  nsmul_zero := Monoid.npow_zero
  nsmul_succ n ψ := Monoid.npow_succ n ψ

example (ψ χ : AddChar A M) : ψ + χ = ψ * χ := rfl

/-- The direct solver attempt: the source is `Additive (AddChar A M)`, a synonym of the target
type. The solver converts `Additive X` to `X` with the projection. -/
-- Mathlib/Algebra/Group/AddChar.lean: AddChar.instAddCommMonoid (solver attempt)
@[instance_reducible]
def AddChar.instAddCommMonoid' : AddCommMonoid (AddChar A M) :=
  via_inst (AddCommMonoid (Additive (AddChar A M)))

example (ψ χ : AddChar A M) : AddChar.instAddCommMonoid'.add ψ χ = ψ * χ := rfl

end AddCharSites

/-! ### Field proofs of the algebra instances (`Algebra/Group/TypeTags/Basic.lean`)

Before the migration: `add_assoc := @mul_assoc α _`. After: `Additive.ext (mul_assoc …)`. -/

/-! In the `{ Additive.add with … }` form of Mathlib, `convert%` fails: when the field is
elaborated, its expected type contains the metavariable for the `Add` parent, and `convert%`
throws instead of postponing. The same proof is accepted in the `where` form. -/
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addSemigroup (solver attempt)
expect_failure "contains metavariables" in
example [Semigroup α] : AddSemigroup (Additive α) :=
  { Additive.add with add_assoc := convert% @mul_assoc α _ }
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addSemigroup (solver attempt, `where`)
example [Semigroup α] : AddSemigroup (Additive α) where
  add_assoc := convert% @mul_assoc α _
-- Mathlib/Algebra/Group/TypeTags/Basic.lean: Additive.addMonoid (solver attempt)
example [h : Monoid α] : AddMonoid (Additive α) where
  nsmul n a := ofMul (toMul a ^ n)
  nsmul_zero := convert% h.npow_zero
  nsmul_succ := convert% h.npow_succ

/-! ### `ContinuousAdd (Additive M)` (`Topology/Algebra/Monoid.lean`)

Before the migration: `continuous_add := @continuous_mul M _ _ _`. After: a composition with
`continuous_ofMul` and `continuous_toMul`. -/

section ContinuousMulSites
variable {M : Type u}

instance instTopologicalSpaceProd [TopologicalSpace α] [TopologicalSpace β] :
    TopologicalSpace (α × β) where
  IsOpen s := ∀ p, p ∈ s → ∃ u v, IsOpen u ∧ IsOpen v ∧ p.1 ∈ u ∧ p.2 ∈ v ∧
    ∀ q : α × β, q.1 ∈ u → q.2 ∈ v → q ∈ s
  isOpen_univ := fun _ _ => ⟨Set.univ, Set.univ, TopologicalSpace.isOpen_univ,
    TopologicalSpace.isOpen_univ, trivial, trivial, fun _ _ _ => trivial⟩
  isOpen_inter := fun _ _ hs ht p ⟨hps, hpt⟩ =>
    let ⟨u, v, hu, hv, hu1, hv1, k⟩ := hs p hps
    let ⟨u', v', hu', hv', hu1', hv1', k'⟩ := ht p hpt
    ⟨u ∩ u', v ∩ v', TopologicalSpace.isOpen_inter _ _ hu hu',
      TopologicalSpace.isOpen_inter _ _ hv hv', ⟨hu1, hu1'⟩, ⟨hv1, hv1'⟩,
      fun q h1 h2 => ⟨k q h1.1 h2.1, k' q h1.2 h2.2⟩⟩
  isOpen_sUnion := fun _ h p ⟨t, ht, hp⟩ =>
    let ⟨u, v, hu, hv, h1, h2, k⟩ := h t ht p hp
    ⟨u, v, hu, hv, h1, h2, fun q a b => ⟨t, ht, k q a b⟩⟩

structure Continuous [TopologicalSpace α] [TopologicalSpace β] (f : α → β) : Prop where
  isOpen_preimage : ∀ s, IsOpen s → IsOpen (f ⁻¹' s)

theorem Continuous.comp {γ : Type w} [TopologicalSpace α] [TopologicalSpace β]
    [TopologicalSpace γ] {g : β → γ} {f : α → β} (hg : Continuous g) (hf : Continuous f) :
    Continuous (g ∘ f) :=
  ⟨fun s hs => hf.isOpen_preimage _ (hg.isOpen_preimage s hs)⟩

theorem Continuous.prodMap {γ : Type w} {δ : Type w} [TopologicalSpace α] [TopologicalSpace β]
    [TopologicalSpace γ] [TopologicalSpace δ] {f : α → γ} {g : β → δ} (hf : Continuous f)
    (hg : Continuous g) : Continuous (Prod.map f g) :=
  ⟨fun _ hs _ hp =>
    let ⟨u, v, hu, hv, h1, h2, k⟩ := hs _ hp
    ⟨f ⁻¹' u, g ⁻¹' v, hf.isOpen_preimage u hu, hg.isOpen_preimage v hv, h1, h2,
      fun q a b => k (Prod.map f g q) a b⟩⟩

-- Mathlib/Topology/Constructions.lean: continuous_ofMul
theorem continuous_ofMul [TopologicalSpace M] : Continuous (ofMul : M → Additive M) :=
  ⟨fun _ hs => hs⟩
-- Mathlib/Topology/Constructions.lean: continuous_toMul
theorem continuous_toMul [TopologicalSpace M] : Continuous (toMul : Additive M → M) :=
  ⟨fun _ hs => hs⟩

class ContinuousMul (M : Type u) [TopologicalSpace M] [Mul M] : Prop where
  continuous_mul : Continuous fun p : M × M => p.1 * p.2
class ContinuousAdd (M : Type u) [TopologicalSpace M] [Add M] : Prop where
  continuous_add : Continuous fun p : M × M => p.1 + p.2

-- Mathlib/Topology/Algebra/Monoid.lean: instContinuousAddAdditive
instance [TopologicalSpace M] [Mul M] [ContinuousMul M] : ContinuousAdd (Additive M) where
  continuous_add :=
    continuous_ofMul.comp <| ContinuousMul.continuous_mul.comp <|
      continuous_toMul.prodMap continuous_toMul

-- Mathlib/Topology/Algebra/Monoid.lean: instContinuousAddAdditive (solver attempt)
example [TopologicalSpace M] [Mul M] [ContinuousMul M] : ContinuousAdd (Additive M) where
  continuous_add := convert% (ContinuousMul.continuous_mul (M := M))

end ContinuousMulSites

/-! ### `BorelSpace (Additive α)`: the direct solver attempt on the `unsealing_structure` site
of section 5 -/

-- Mathlib/MeasureTheory/Constructions/BorelSpace/Basic.lean: instBorelSpaceAdditive
-- (solver attempt)
example {X : Type u} [TopologicalSpace X] : Topology.IsInducing ⇑(Additive.ofMul (α := X)).symm :=
  convert% (Topology.IsInducing.id (α := X))

end Mini
