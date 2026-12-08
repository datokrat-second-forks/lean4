/-!
Mathlib-free copy of the migration of `DirectSum` from a `def` type synonym of `DFinsupp` to a
one-field structure. The file declares `DirectSum` with `structure +defeq`. The solver unseals it
when it compares two propositions, so it proves every law of the transported instances.

The file mirrors these Mathlib files:
* `Mathlib/Algebra/DirectSum/Basic.lean`: the structure `DirectSum ι β` with the
  instance-implicit parameter `[∀ i, AddCommMonoid (β i)]`, `deriving_newtype instance
  AddCommMonoid, Inhabited for DirectSum`, `DFunLike` by `newtype_inst` (a class with `outParam`
  arguments and the proof field `coe_injective'`), and `via_inst` for `SMul R` with `Module`
  arguments, `DecidableEq`, `AddCommGroup` and the two `Unique` instances (a class that extends
  `Inhabited`), with the `rfl` lemmas `sub_apply`, `toDFinsupp_add`, ...
* `Mathlib/Algebra/DirectSum/Module.lean`: `via_inst` for `Module`, `SMulCommClass`,
  `IsScalarTower` and `IsCentralScalar` (a mixin that mentions `Rᵐᵒᵖ`).
* `MathlibTest/DirectSum.lean`: the transported operations reduce to constructor and projection,
  and the `nsmul` and `AddCommGroup` diamonds close with `with_reducible_and_instances rfl`.

`DFinsupp` is a stub with the field shape of Mathlib (`toFun` and a truncated support). Mathlib
truncates a `Multiset` of indices; the stub truncates a `List`, because the solver never looks
inside `DFinsupp`. No instance needs a field block.
-/

universe u v w u₁

namespace Mini

/-! ## Hierarchy (shape of `Mathlib/Algebra/Group/Defs.lean` and `Mathlib/Algebra/Module`) -/

section Hierarchy
variable {G : Type u} {M : Type u}

class Semigroup (G : Type u) extends Mul G where
  protected mul_assoc : ∀ a b c : G, a * b * c = a * (b * c)
class AddSemigroup (G : Type u) extends Add G where
  protected add_assoc : ∀ a b c : G, a + b + c = a + (b + c)
class AddCommMagma (G : Type u) extends Add G where
  protected add_comm : ∀ a b : G, a + b = b + a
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
class AddMonoid (M : Type u) extends AddSemigroup M, AddZeroClass M where
  protected nsmul : Nat → M → M := nsmulRec
  protected nsmul_zero : ∀ x, nsmul 0 x = 0 := by intros; rfl
  protected nsmul_succ : ∀ (n : Nat) (x), nsmul (n + 1) x = nsmul n x + x := by intros; rfl

instance AddMonoid.toNatSMul [AddMonoid M] : SMul Nat M := ⟨AddMonoid.nsmul⟩

class AddCommMonoid (M : Type u) extends AddMonoid M, AddCommSemigroup M

def SubNegMonoid.sub' [AddMonoid G] [Neg G] (a b : G) : G := a + -b
def zsmulRec [Zero G] [Add G] [Neg G] (nsmul : Nat → G → G := nsmulRec) : Int → G → G
  | Int.ofNat n, a => nsmul n a
  | Int.negSucc n, a => -nsmul n.succ a

class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G where
  protected sub := SubNegMonoid.sub'
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl
  protected zsmul : Int → G → G := zsmulRec nsmulRec
  protected zsmul_zero' : ∀ a : G, zsmul 0 a = 0 := by intros; rfl
  protected zsmul_succ' (n : Nat) (a : G) : zsmul n.succ a = zsmul n a + a := by intros; rfl
  protected zsmul_neg' (n : Nat) (a : G) : zsmul (Int.negSucc n) a = -zsmul n.succ a := by
    intros; rfl

instance SubNegMonoid.SMulInt [SubNegMonoid G] : SMul Int G := ⟨SubNegMonoid.zsmul⟩

class AddGroup (G : Type u) extends SubNegMonoid G where
  protected neg_add_cancel : ∀ a : G, -a + a = 0
class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

class Semiring (R : Type u) extends AddCommMonoid R, Monoid R where
  protected left_distrib : ∀ a b c : R, a * (b + c) = a * b + a * c
  protected right_distrib : ∀ a b c : R, (a + b) * c = a * c + b * c
  protected zero_mul : ∀ a : R, 0 * a = 0
  protected mul_zero : ∀ a : R, a * 0 = 0

class SMulZeroClass (M : Type u) (A : Type v) [Zero A] extends SMul M A where
  smul_zero : ∀ a : M, a • (0 : A) = 0
class MulAction (M : Type u) (α : Type v) [Monoid M] extends SMul M α where
  protected one_smul : ∀ b : α, (1 : M) • b = b
  mul_smul : ∀ (x y : M) (b : α), (x * y) • b = x • y • b
class DistribMulAction (M : Type u) (A : Type v) [Monoid M] [AddMonoid A]
    extends MulAction M A where
  smul_zero : ∀ a : M, a • (0 : A) = 0
  smul_add : ∀ (a : M) (x y : A), a • (x + y) = a • x + a • y
class Module (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M]
    extends DistribMulAction R M where
  protected add_smul : ∀ (r s : R) (x : M), (r + s) • x = r • x + s • x
  protected zero_smul : ∀ x : M, (0 : R) • x = 0

instance (priority := 100) DistribMulAction.toSMulZeroClass {M : Type u} {A : Type v} [Monoid M]
    [AddMonoid A] [DistribMulAction M A] : SMulZeroClass M A :=
  { ‹DistribMulAction M A› with }

class IsScalarTower (M : Type u) (N : Type v) (α : Type w) [SMul M N] [SMul N α] [SMul M α] :
    Prop where
  smul_assoc : ∀ (x : M) (y : N) (z : α), (x • y) • z = x • y • z
class SMulCommClass (M : Type u) (N : Type v) (α : Type w) [SMul M α] [SMul N α] : Prop where
  smul_comm : ∀ (m : M) (n : N) (a : α), m • n • a = n • m • a

structure +defeq MulOpposite (α : Type u) : Type u where
  op' ::
  unop' : α

postfix:max "ᵐᵒᵖ" => MulOpposite

class IsCentralScalar (M : Type u) (α : Type v) [SMul M α] [SMul Mᵐᵒᵖ α] : Prop where
  op_smul_eq_smul : ∀ (m : M) (a : α), MulOpposite.op' m • a = m • a

class Unique (α : Sort u) extends Inhabited α where
  uniq : ∀ a : α, a = default

class IsEmpty (α : Sort u) : Prop where
  protected false : α → False

class DFunLike (F : Sort u) (α : outParam (Sort v)) (β : outParam (α → Sort w)) where
  coe : F → ∀ a : α, β a
  coe_injective' : Function.Injective coe

instance (priority := 100) DFunLike.hasCoeToFun {F : Sort u} {α : Sort v} {β : α → Sort w}
    [DFunLike F α β] : CoeFun F (fun _ ↦ ∀ a : α, β a) where
  coe := @DFunLike.coe _ _ β _

end Hierarchy

section Lemmas
variable {G : Type u} {M : Type u}
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
theorem add_left_comm [AddCommSemigroup G] (a b c : G) : a + (b + c) = b + (a + c) := by
  rw [← add_assoc, add_comm a b, add_assoc]
theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
theorem zero_nsmul [AddMonoid M] (a : M) : (0 : Nat) • a = 0 := AddMonoid.nsmul_zero a
theorem succ_nsmul [AddMonoid M] (a : M) (n : Nat) : (n + 1) • a = n • a + a :=
  AddMonoid.nsmul_succ n a
theorem nsmul_zero [AddMonoid M] (n : Nat) : n • (0 : M) = 0 := by
  induction n with
  | zero => exact zero_nsmul _
  | succ n ih => rw [succ_nsmul, ih, add_zero]
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b :=
  SubNegMonoid.sub_eq_add_neg a b
theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
theorem neg_zero [AddGroup G] : -(0 : G) = 0 := by
  rw [← add_zero (-0 : G), neg_add_cancel]
theorem sub_zero [AddGroup G] (a : G) : a - 0 = a := by
  rw [sub_eq_add_neg, neg_zero, add_zero]
theorem zsmul_zero [AddGroup G] (n : Int) : n • (0 : G) = 0 := by
  have h : ∀ m : Nat, SubNegMonoid.zsmul (m : Int) (0 : G) = 0 := fun m => by
    induction m with
    | zero => exact SubNegMonoid.zsmul_zero' _
    | succ m ih => exact (SubNegMonoid.zsmul_succ' m 0).trans (by rw [ih, add_zero])
  cases n with
  | ofNat n => exact h n
  | negSucc n =>
    show SubNegMonoid.zsmul (Int.negSucc n) (0 : G) = 0
    rw [SubNegMonoid.zsmul_neg', h, neg_zero]
theorem smul_zero {M : Type u} {A : Type v} [Zero A] [SMulZeroClass M A] (a : M) :
    a • (0 : A) = 0 := SMulZeroClass.smul_zero a
end Lemmas

/-! ### `Nat` as a semiring, and `AddCommMonoid.toNatModule` (for the `nsmul` diamond) -/

instance : Semiring Nat where
  mul_assoc := Nat.mul_assoc
  add_assoc := Nat.add_assoc
  add_comm := Nat.add_comm
  one_mul := Nat.one_mul
  mul_one := Nat.mul_one
  zero_add := Nat.zero_add
  add_zero := Nat.add_zero
  npow n x := x ^ n
  npow_zero := Nat.pow_zero
  npow_succ _ _ := Nat.pow_succ ..
  nsmul n x := n * x
  nsmul_zero := Nat.zero_mul
  nsmul_succ := Nat.succ_mul
  left_distrib := Nat.left_distrib
  right_distrib := Nat.right_distrib
  zero_mul := Nat.zero_mul
  mul_zero := Nat.mul_zero

section NatModule
variable {M : Type u} [AddCommMonoid M]

theorem nsmul_add (n : Nat) (a b : M) : n • (a + b) = n • a + n • b := by
  induction n with
  | zero => simp only [zero_nsmul, add_zero]
  | succ n ih =>
    rw [succ_nsmul, succ_nsmul, succ_nsmul, ih, add_assoc, add_assoc, add_left_comm (n • b)]
theorem add_nsmul (m n : Nat) (a : M) : (m + n) • a = m • a + n • a := by
  induction n with
  | zero => rw [Nat.add_zero, zero_nsmul, add_zero]
  | succ n ih => rw [← Nat.add_assoc, succ_nsmul, succ_nsmul, ih, add_assoc]
theorem mul_nsmul (m n : Nat) (a : M) : (m * n) • a = m • n • a := by
  induction m with
  | zero => rw [Nat.zero_mul, zero_nsmul, zero_nsmul]
  | succ m ih => rw [Nat.succ_mul, add_nsmul, ih, succ_nsmul]

instance AddCommMonoid.toNatModule : Module Nat M where
  one_smul a := by rw [show (1 : Nat) = 0 + 1 from rfl, succ_nsmul, zero_nsmul, zero_add]
  mul_smul := mul_nsmul
  smul_zero := nsmul_zero
  smul_add := nsmul_add
  add_smul := add_nsmul
  zero_smul := zero_nsmul

end NatModule

/- Mathlib reverses the multiplication of `Rᵐᵒᵖ`. Here only the type `Module Rᵐᵒᵖ M` matters, so
the stub takes the semiring of `R` as it is. The stub `MulOpposite` is a `structure +defeq`, so the
solver proves the semiring laws. -/
instance {R : Type u} [Semiring R] : Semiring Rᵐᵒᵖ := newtype_inst

/-! ## `DFinsupp` stub (field shape of `Mathlib/Data/DFinsupp/Defs.lean`) -/

structure DFinsupp {ι : Type u} (β : ι → Type v) [∀ i, Zero (β i)] : Type max u v where mk' ::
  toFun : ∀ i, β i
  support' : Squash { s : List ι // ∀ i, i ∈ s ∨ toFun i = 0 }

syntax "Π₀ " ident ", " term : term
syntax "Π₀ " "(" ident " : " term ")" ", " term : term
macro_rules
  | `(Π₀ $i:ident, $b) => `(DFinsupp fun $i => $b)
  | `(Π₀ ($i:ident : $t), $b) => `(DFinsupp fun ($i : $t) => $b)

namespace DFinsupp
variable {ι : Type u} {β : ι → Type v}

section Zero
variable [∀ i, Zero (β i)]

instance instDFunLike : DFunLike (Π₀ i, β i) ι β :=
  ⟨fun f => f.toFun, fun ⟨f₁, s₁⟩ ⟨f₂, s₂⟩ h => by
    change f₁ = f₂ at h
    subst h
    exact congrArg _ (Subsingleton.elim s₁ s₂)⟩

theorem ext {f g : Π₀ i, β i} (h : ∀ i, f i = g i) : f = g :=
  DFunLike.coe_injective' (funext h)

instance : Zero (Π₀ i, β i) := ⟨⟨fun _ => 0, Squash.mk ⟨[], fun _ => Or.inr rfl⟩⟩⟩

instance : Inhabited (Π₀ i, β i) := ⟨0⟩

def mapRange {β₂ : ι → Type w} [∀ i, Zero (β₂ i)] (f : ∀ i, β i → β₂ i) (hf : ∀ i, f i 0 = 0)
    (x : Π₀ i, β i) : Π₀ i, β₂ i :=
  ⟨fun i => f i (x i), Squash.lift x.support' fun s => Squash.mk
    ⟨s.val, fun i => (s.property i).imp_right fun h : x.toFun i = 0 => by
      show f i (x.toFun i) = 0
      rw [h, hf]⟩⟩

def zipWith {β₁ : ι → Type w} {β₂ : ι → Type u₁} [∀ i, Zero (β₁ i)] [∀ i, Zero (β₂ i)]
    (f : ∀ i, β₁ i → β₂ i → β i) (hf : ∀ i, f i 0 0 = 0) (x : Π₀ i, β₁ i) (y : Π₀ i, β₂ i) :
    Π₀ i, β i :=
  ⟨fun i => f i (x i) (y i), Squash.lift x.support' fun xs => Squash.lift y.support' fun ys =>
    Squash.mk ⟨xs.val ++ ys.val, fun i => by
      rcases xs.property i with h1 | h1
      · exact Or.inl (List.mem_append_left _ h1)
      rcases ys.property i with h2 | h2
      · exact Or.inl (List.mem_append_right _ h2)
      · right
        show f i (x.toFun i) (y.toFun i) = 0
        rw [h1, h2, hf]⟩⟩

instance [DecidableEq ι] [∀ i, DecidableEq (β i)] : DecidableEq (Π₀ i, β i) := fun f g =>
  Quot.recOnSubsingleton (motive := fun _ => Decidable (f = g)) f.support' fun sf =>
  Quot.recOnSubsingleton (motive := fun _ => Decidable (f = g)) g.support' fun sg =>
    decidable_of_iff (∀ i ∈ sf.val ++ sg.val, f i = g i)
      ⟨fun h => ext fun i => by
        by_cases hi : i ∈ sf.val ++ sg.val
        · exact h i hi
        · have hf := (sf.property i).resolve_left fun h' => hi (List.mem_append_left _ h')
          have hg := (sg.property i).resolve_left fun h' => hi (List.mem_append_right _ h')
          exact hf.trans hg.symm,
       fun h _ _ => h ▸ rfl⟩

instance unique [∀ i, Subsingleton (β i)] : Unique (Π₀ i, β i) where
  uniq _ := ext fun _ => Subsingleton.elim _ _

instance uniqueOfIsEmpty [IsEmpty ι] : Unique (Π₀ i, β i) where
  uniq _ := ext fun i => (IsEmpty.false i).elim

instance {γ : Type w} [∀ i, SMulZeroClass γ (β i)] : SMulZeroClass γ (Π₀ i, β i) where
  smul c v := v.mapRange (fun _ => (c • ·)) fun _ => smul_zero _
  smul_zero _ := ext fun _ => smul_zero _

end Zero

instance [∀ i, AddZeroClass (β i)] : Add (Π₀ i, β i) :=
  ⟨zipWith (fun _ => (· + ·)) fun _ => add_zero 0⟩

instance hasNatScalar [∀ i, AddMonoid (β i)] : SMul Nat (Π₀ i, β i) :=
  ⟨fun c v => v.mapRange (fun _ => (c • ·)) fun _ => nsmul_zero _⟩

instance addMonoid [∀ i, AddMonoid (β i)] : AddMonoid (Π₀ i, β i) where
  add_assoc _ _ _ := ext fun _ => add_assoc ..
  zero_add _ := ext fun _ => zero_add _
  add_zero _ := ext fun _ => add_zero _
  nsmul n v := n • v
  nsmul_zero _ := ext fun _ => zero_nsmul _
  nsmul_succ _ _ := ext fun _ => succ_nsmul ..

instance addCommMonoid [∀ i, AddCommMonoid (β i)] : AddCommMonoid (Π₀ i, β i) where
  add_comm _ _ := ext fun _ => add_comm ..

instance [∀ i, AddGroup (β i)] : Neg (Π₀ i, β i) :=
  ⟨fun f => f.mapRange (fun _ => Neg.neg) fun _ => neg_zero⟩

instance [∀ i, AddGroup (β i)] : Sub (Π₀ i, β i) :=
  ⟨zipWith (fun _ => Sub.sub) fun _ => sub_zero 0⟩

instance hasIntScalar [∀ i, AddGroup (β i)] : SMul Int (Π₀ i, β i) :=
  ⟨fun c v => v.mapRange (fun _ => (c • ·)) fun _ => zsmul_zero _⟩

instance addGroup [∀ i, AddGroup (β i)] : AddGroup (Π₀ i, β i) :=
  { addMonoid with
    sub_eq_add_neg _ _ := ext fun _ => sub_eq_add_neg ..
    zsmul n v := n • v
    zsmul_zero' _ := ext fun _ => SubNegMonoid.zsmul_zero' _
    zsmul_succ' _ _ := ext fun _ => SubNegMonoid.zsmul_succ' ..
    zsmul_neg' _ _ := ext fun _ => SubNegMonoid.zsmul_neg' ..
    neg_add_cancel _ := ext fun _ => neg_add_cancel _ }

instance addCommGroup [∀ i, AddCommGroup (β i)] : AddCommGroup (Π₀ i, β i) :=
  { addGroup, addCommMonoid with }

instance distribMulAction {γ : Type w} [Monoid γ] [∀ i, AddMonoid (β i)]
    [∀ i, DistribMulAction γ (β i)] : DistribMulAction γ (Π₀ i, β i) where
  one_smul _ := ext fun _ => MulAction.one_smul _
  mul_smul _ _ _ := ext fun _ => MulAction.mul_smul ..
  smul_zero _ := ext fun _ => DistribMulAction.smul_zero _
  smul_add _ _ _ := ext fun _ => DistribMulAction.smul_add ..

instance module {γ : Type w} [Semiring γ] [∀ i, AddCommMonoid (β i)] [∀ i, Module γ (β i)] :
    Module γ (Π₀ i, β i) :=
  { (inferInstance : DistribMulAction γ (Π₀ i, β i)) with
    add_smul _ _ _ := ext fun _ => Module.add_smul ..
    zero_smul _ := ext fun _ => Module.zero_smul _ }

instance smulCommClass {γ : Type w} {δ : Type u₁} [∀ i, Zero (β i)] [∀ i, SMulZeroClass γ (β i)]
    [∀ i, SMulZeroClass δ (β i)] [∀ i, SMulCommClass γ δ (β i)] :
    SMulCommClass γ δ (Π₀ i, β i) where
  smul_comm _ _ _ := ext fun _ => SMulCommClass.smul_comm ..

instance isScalarTower {γ : Type w} {δ : Type u₁} [∀ i, Zero (β i)] [SMul γ δ]
    [∀ i, SMulZeroClass γ (β i)] [∀ i, SMulZeroClass δ (β i)] [∀ i, IsScalarTower γ δ (β i)] :
    IsScalarTower γ δ (Π₀ i, β i) where
  smul_assoc _ _ _ := ext fun _ => IsScalarTower.smul_assoc ..

instance isCentralScalar {γ : Type w} [∀ i, Zero (β i)] [∀ i, SMulZeroClass γ (β i)]
    [∀ i, SMulZeroClass γᵐᵒᵖ (β i)] [∀ i, IsCentralScalar γ (β i)] :
    IsCentralScalar γ (Π₀ i, β i) where
  op_smul_eq_smul _ _ := ext fun _ => IsCentralScalar.op_smul_eq_smul ..

end DFinsupp

/-! ## `Mathlib/Algebra/DirectSum/Basic.lean` -/

section
variable (ι : Type v) (β : ι → Type w)

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum
structure +defeq DirectSum [∀ i, AddCommMonoid (β i)] where
  ofDFinsupp ::
  toDFinsupp : Π₀ i, β i

-- Mathlib/Algebra/DirectSum/Basic.lean: (deriving_newtype)
deriving_newtype instance AddCommMonoid, Inhabited for DirectSum

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.instDFunLike
instance [∀ i, AddCommMonoid (β i)] : DFunLike (DirectSum ι β) ι β := newtype_inst

end

syntax "⨁ " ident ", " term : term
macro_rules
  | `(⨁ $i:ident, $b) => `(DirectSum _ fun $i => $b)

namespace DirectSum

variable {ι : Type v} {β : ι → Type w}

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.instSMulOfModule
-- This instance exists to avoid nsmul and zsmul diamonds.
instance {R : Type u} [Semiring R] [∀ i, AddCommMonoid (β i)] [∀ i, Module R (β i)] :
    SMul R (⨁ i, β i) := via_inst (SMul R (Π₀ (i : ι), β i))

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.instDecidableEq
instance [DecidableEq ι] [∀ i, AddCommMonoid (β i)] [∀ i, DecidableEq (β i)] :
    DecidableEq (DirectSum ι β) :=
  via_inst (DecidableEq (Π₀ i, β i))

section AddCommGroup

variable [∀ i, AddCommGroup (β i)]

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.instAddCommGroup
instance : AddCommGroup (DirectSum ι β) :=
  via_inst (AddCommGroup (Π₀ i, β i))

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.sub_apply
theorem sub_apply (g₁ g₂ : ⨁ i, β i) (i : ι) : (g₁ - g₂) i = g₁ i - g₂ i :=
  rfl

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.toDFinsupp_neg
theorem toDFinsupp_neg (x : ⨁ i, β i) : (-x).toDFinsupp = -x.toDFinsupp := rfl
-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.ofDFinsupp_sub
theorem ofDFinsupp_sub (f g : Π₀ i, β i) :
    (ofDFinsupp (f - g) : ⨁ i, β i) = ofDFinsupp f - ofDFinsupp g := rfl

end AddCommGroup

variable [∀ i, AddCommMonoid (β i)]

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.ext
theorem ext {x y : DirectSum ι β} (w : ∀ i, x i = y i) : x = y :=
  DFunLike.coe_injective' (funext w)

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.toDFinsupp_apply
theorem toDFinsupp_apply (x : ⨁ i, β i) (i : ι) : x.toDFinsupp i = x i := rfl
-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.toDFinsupp_zero
theorem toDFinsupp_zero : (0 : ⨁ i, β i).toDFinsupp = 0 := rfl
-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.ofDFinsupp_add
theorem ofDFinsupp_add (f g : Π₀ i, β i) :
    (ofDFinsupp (f + g) : ⨁ i, β i) = ofDFinsupp f + ofDFinsupp g := rfl
-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.toDFinsupp_smul
theorem toDFinsupp_smul {R : Type u} [Semiring R] [∀ i, Module R (β i)] (r : R)
    (x : ⨁ i, β i) : (r • x).toDFinsupp = r • x.toDFinsupp := rfl

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.unique
instance unique [∀ i, Subsingleton (β i)] : Unique (⨁ i, β i) :=
  via_inst (Unique (Π₀ i, β i))

-- Mathlib/Algebra/DirectSum/Basic.lean: DirectSum.uniqueOfIsEmpty
/-- A direct sum over an empty type is trivial. -/
instance uniqueOfIsEmpty [IsEmpty ι] : Unique (⨁ i, β i) :=
  via_inst (Unique (Π₀ i, β i))

end DirectSum

/-! ## `Mathlib/Algebra/DirectSum/Module.lean` -/

namespace DirectSum

variable {R : Type u} [Semiring R] {ι : Type v}
variable {M : ι → Type w} [∀ i, AddCommMonoid (M i)] [∀ i, Module R (M i)]

-- Mathlib/Algebra/DirectSum/Module.lean: DirectSum.instModule
instance : Module R (⨁ i, M i) :=
  via_inst (Module R (Π₀ i, M i))

-- Mathlib/Algebra/DirectSum/Module.lean: DirectSum.instSMulCommClass
instance {S : Type u₁} [Semiring S] [∀ i, Module S (M i)] [∀ i, SMulCommClass R S (M i)] :
    SMulCommClass R S (⨁ i, M i) :=
  via_inst (SMulCommClass R S (Π₀ i, M i))

-- Mathlib/Algebra/DirectSum/Module.lean: DirectSum.instIsScalarTower
instance {S : Type u₁} [Semiring S] [SMul R S] [∀ i, Module S (M i)]
    [∀ i, IsScalarTower R S (M i)] :
    IsScalarTower R S (⨁ i, M i) :=
  via_inst (IsScalarTower R S (Π₀ i, M i))

-- Mathlib/Algebra/DirectSum/Module.lean: DirectSum.instIsCentralScalar
instance [∀ i, Module Rᵐᵒᵖ (M i)] [∀ i, IsCentralScalar R (M i)] : IsCentralScalar R (⨁ i, M i) :=
  via_inst (IsCentralScalar R (Π₀ i, M i))

-- Mathlib/Algebra/DirectSum/Module.lean: DirectSum.smul_apply
theorem smul_apply (b : R) (v : ⨁ i, M i) (i : ι) : (b • v) i = b • v i := rfl

end DirectSum

/-! The transported instances in use. -/

example {ι : Type} {β : ι → Type} [∀ i, AddCommMonoid (β i)] [∀ i, Subsingleton (β i)]
    (x : ⨁ i, β i) : x = default := Unique.uniq x
example {ι : Type} {β : ι → Type} [∀ i, AddCommMonoid (β i)] [IsEmpty ι] (x y : ⨁ i, β i) :
    x = y := (Unique.uniq x).trans (Unique.uniq y).symm
example : (0 : DirectSum Unit fun _ => Nat) ≠
    DirectSum.ofDFinsupp ⟨fun _ => 1, Squash.mk ⟨[()], by simp⟩⟩ :=
  fun h => by cases congrArg (fun x : DirectSum Unit (fun _ => Nat) => x ()) h

/-! ## `MathlibTest/DirectSum.lean` -/

namespace DirectSumTest
open DirectSum

variable {ι R : Type} {β : ι → Type}

section AddCommMonoid

variable [∀ i, AddCommMonoid (β i)]

example (x y : ⨁ i, β i) : x + y = ofDFinsupp (x.toDFinsupp + y.toDFinsupp) := by
  with_reducible_and_instances rfl
example : (0 : ⨁ i, β i) = ofDFinsupp 0 := by with_reducible_and_instances rfl
example (n : Nat) (x : ⨁ i, β i) : n • x = ofDFinsupp (n • x.toDFinsupp) := by
  with_reducible_and_instances rfl
example (x : ⨁ i, β i) (i : ι) : x i = x.toDFinsupp i := by with_reducible_and_instances rfl

example : (AddMonoid.toNatSMul : SMul Nat (⨁ i, β i)) = DirectSum.instSMulOfModule := by
  with_reducible_and_instances rfl

variable [Semiring R] [∀ i, Module R (β i)]

example (r : R) (x : ⨁ i, β i) : r • x = ofDFinsupp (r • x.toDFinsupp) := by
  with_reducible_and_instances rfl
example : (Module.toDistribMulAction.toMulAction.toSMul : SMul R (⨁ i, β i)) =
    DirectSum.instSMulOfModule := by
  with_reducible_and_instances rfl

end AddCommMonoid

section AddCommGroup

variable [∀ i, AddCommGroup (β i)]

example (x y : ⨁ i, β i) : x - y = ofDFinsupp (x.toDFinsupp - y.toDFinsupp) := by
  with_reducible_and_instances rfl
example (x : ⨁ i, β i) : -x = ofDFinsupp (-x.toDFinsupp) := by with_reducible_and_instances rfl

/- `MathlibTest/DirectSum.lean` writes `instAddCommMonoidDirectSum ι β`. That does not elaborate:
the instance from `deriving_newtype` takes `ι` and `β` as implicit arguments, and it takes the
structure parameter `[∀ i, AddCommMonoid (β i)]` as a plain implicit argument `{p3}`. The Mathlib
build does not compile `MathlibTest`, so nobody saw this. -/
example : (AddCommGroup.toAddCommMonoid : AddCommMonoid (⨁ i, β i)) =
    @instAddCommMonoidDirectSum ι β _ := by
  with_reducible_and_instances rfl

end AddCommGroup

end DirectSumTest

end Mini
