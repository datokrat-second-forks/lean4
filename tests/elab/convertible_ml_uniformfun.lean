/-!
Mathlib-free copy of the migration of `UniformFun` (`α →ᵤ β`) and `UniformOnFun` (`α →ᵤ[𝔖] β`)
from `def` type synonyms to one-field structures. The file declares both with `structure +defeq`.
The solver unseals them when it compares two propositions, so it proves every law of the
transported instances.

The file mirrors these Mathlib files:
* `Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean`: the two structures, the
  `Nonempty` and `Subsingleton` instances (a `Prop` class with an inductive predicate and a `Prop`
  structure class), and the equivalences `ofFun`/`toFun`.
* `Mathlib/Topology/Algebra/UniformConvergence.lean`: `via_inst` for the operation classes
  (`One`, `Mul`, `Inv`, `Div`, `Pow` with an extra type argument), the bundled classes
  (`Monoid`, `CommMonoid`, `Group`, `CommGroup` with the data defaults `npow`, `div`, `zpow`),
  the actions (`MulAction`, `DistribMulAction`, `Module` with instance-implicit class arguments)
  and the `Prop` mixins `IsScalarTower`, `SMulCommClass`; the `rfl` lemmas `toFun_one`, ...
* `MathlibTest/UniformFun.lean`, `MathlibTest/UniformOnFun.lean`: the types are distinct, the
  transported operations reduce to constructor and projection, and the instance diamonds close
  with `with_reducible_and_instances rfl`.

In Mathlib, `@[to_additive]` generates the additive instances from the elaborated multiplicative
ones. Here the additive instances use `via_inst` directly, so that the file also exercises the
data defaults `nsmul`, `sub` and `zsmul`. `UniformOnFun` carries a phantom argument
`𝔖 : Set (Set α)`. No instance needs a field block.
-/

universe u v w

namespace Mini

/-! ## Hierarchy (shape of `Mathlib/Algebra/Group/Defs.lean` and `Mathlib/Algebra/Module`) -/

-- In this Mathlib, `Set` is a one-field structure.
structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

section Hierarchy
variable {G : Type u} {M : Type u}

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
class AddMonoid (M : Type u) extends AddSemigroup M, AddZeroClass M where
  protected nsmul : Nat → M → M := nsmulRec
  protected nsmul_zero : ∀ x, nsmul 0 x = 0 := by intros; rfl
  protected nsmul_succ : ∀ (n : Nat) (x), nsmul (n + 1) x = nsmul n x + x := by intros; rfl

instance Monoid.toNatPow [Monoid M] : Pow M Nat := ⟨fun x n => Monoid.npow n x⟩
instance AddMonoid.toNatSMul [AddMonoid M] : SMul Nat M := ⟨AddMonoid.nsmul⟩

class CommMonoid (M : Type u) extends Monoid M, CommSemigroup M
class AddCommMonoid (M : Type u) extends AddMonoid M, AddCommSemigroup M

def DivInvMonoid.div' [Monoid G] [Inv G] (a b : G) : G := a * b⁻¹
def SubNegMonoid.sub' [AddMonoid G] [Neg G] (a b : G) : G := a + -b

def zpowRec [One G] [Mul G] [Inv G] (npow : Nat → G → G := npowRec) : Int → G → G
  | Int.ofNat n, a => npow n a
  | Int.negSucc n, a => (npow n.succ a)⁻¹
def zsmulRec [Zero G] [Add G] [Neg G] (nsmul : Nat → G → G := nsmulRec) : Int → G → G
  | Int.ofNat n, a => nsmul n a
  | Int.negSucc n, a => -nsmul n.succ a

class DivInvMonoid (G : Type u) extends Monoid G, Inv G, Div G where
  protected div := DivInvMonoid.div'
  protected div_eq_mul_inv : ∀ a b : G, a / b = a * b⁻¹ := by intros; rfl
  protected zpow : Int → G → G := zpowRec npowRec
  protected zpow_zero' : ∀ a : G, zpow 0 a = 1 := by intros; rfl
  protected zpow_succ' (n : Nat) (a : G) : zpow n.succ a = zpow n a * a := by intros; rfl
  protected zpow_neg' (n : Nat) (a : G) : zpow (Int.negSucc n) a = (zpow n.succ a)⁻¹ := by
    intros; rfl
class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G where
  protected sub := SubNegMonoid.sub'
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl
  protected zsmul : Int → G → G := zsmulRec nsmulRec
  protected zsmul_zero' : ∀ a : G, zsmul 0 a = 0 := by intros; rfl
  protected zsmul_succ' (n : Nat) (a : G) : zsmul n.succ a = zsmul n a + a := by intros; rfl
  protected zsmul_neg' (n : Nat) (a : G) : zsmul (Int.negSucc n) a = -zsmul n.succ a := by
    intros; rfl

instance DivInvMonoid.Pow [DivInvMonoid G] : Pow G Int := ⟨fun x n => DivInvMonoid.zpow n x⟩
instance SubNegMonoid.SMulInt [SubNegMonoid G] : SMul Int G := ⟨SubNegMonoid.zsmul⟩

class Group (G : Type u) extends DivInvMonoid G where
  protected inv_mul_cancel : ∀ a : G, a⁻¹ * a = 1
class AddGroup (G : Type u) extends SubNegMonoid G where
  protected neg_add_cancel : ∀ a : G, -a + a = 0
class CommGroup (G : Type u) extends Group G, CommMonoid G
class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

class Semiring (R : Type u) extends AddCommMonoid R, Monoid R where
  protected left_distrib : ∀ a b c : R, a * (b + c) = a * b + a * c
  protected right_distrib : ∀ a b c : R, (a + b) * c = a * c + b * c
  protected zero_mul : ∀ a : R, 0 * a = 0
  protected mul_zero : ∀ a : R, a * 0 = 0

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

class IsScalarTower (M : Type u) (N : Type v) (α : Type w) [SMul M N] [SMul N α] [SMul M α] :
    Prop where
  smul_assoc : ∀ (x : M) (y : N) (z : α), (x • y) • z = x • y • z
class SMulCommClass (M : Type u) (N : Type v) (α : Type w) [SMul M α] [SMul N α] : Prop where
  smul_comm : ∀ (m : M) (n : N) (a : α), m • n • a = n • m • a

end Hierarchy

/-! ### Lemmas -/

section Lemmas
variable {G : Type u} {M : Type u}

theorem mul_assoc [Semigroup G] (a b c : G) : a * b * c = a * (b * c) := Semigroup.mul_assoc a b c
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem mul_comm [CommMagma G] (a b : G) : a * b = b * a := CommMagma.mul_comm a b
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
theorem add_left_comm [AddCommSemigroup G] (a b c : G) : a + (b + c) = b + (a + c) := by
  rw [← add_assoc, add_comm a b, add_assoc]
theorem one_mul [MulOneClass M] (a : M) : 1 * a = a := MulOneClass.one_mul a
theorem mul_one [MulOneClass M] (a : M) : a * 1 = a := MulOneClass.mul_one a
theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
theorem pow_zero [Monoid M] (a : M) : a ^ 0 = 1 := Monoid.npow_zero a
theorem pow_succ [Monoid M] (a : M) (n : Nat) : a ^ (n + 1) = a ^ n * a := Monoid.npow_succ n a
theorem zero_nsmul [AddMonoid M] (a : M) : (0 : Nat) • a = 0 := AddMonoid.nsmul_zero a
theorem succ_nsmul [AddMonoid M] (a : M) (n : Nat) : (n + 1) • a = n • a + a :=
  AddMonoid.nsmul_succ n a
theorem div_eq_mul_inv [DivInvMonoid G] (a b : G) : a / b = a * b⁻¹ :=
  DivInvMonoid.div_eq_mul_inv a b
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b :=
  SubNegMonoid.sub_eq_add_neg a b
theorem inv_mul_cancel [Group G] (a : G) : a⁻¹ * a = 1 := Group.inv_mul_cancel a
theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
theorem one_smul (M : Type u) {α : Type v} [Monoid M] [MulAction M α] (b : α) : (1 : M) • b = b :=
  MulAction.one_smul b
theorem smul_add {M : Type u} {A : Type v} [Monoid M] [AddMonoid A] [DistribMulAction M A]
    (a : M) (x y : A) : a • (x + y) = a • x + a • y := DistribMulAction.smul_add a x y
theorem smul_zero {M : Type u} {A : Type v} [Monoid M] [AddMonoid A] [DistribMulAction M A]
    (a : M) : a • (0 : A) = 0 := DistribMulAction.smul_zero a
theorem add_smul {R : Type u} {M : Type v} [Semiring R] [AddCommMonoid M] [Module R M]
    (r s : R) (x : M) : (r + s) • x = r • x + s • x := Module.add_smul r s x
theorem zero_smul (R : Type u) {M : Type v} [Semiring R] [AddCommMonoid M] [Module R M] (x : M) :
    (0 : R) • x = 0 := Module.zero_smul x

end Lemmas

/-! ### `Nat` as a semiring, and `AddCommMonoid.toNatModule`

`MathlibTest/UniformFun.lean` checks the diamond `AddCommGroup.toIntModule _ = instModuleUniformFun`.
The same diamond for `ℕ` needs only short proofs, so this file checks it with
`AddCommMonoid.toNatModule`. -/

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

theorem nsmul_zero (n : Nat) : n • (0 : M) = 0 := by
  induction n with
  | zero => exact zero_nsmul _
  | succ n ih => rw [succ_nsmul, ih, add_zero]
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

/-! ### Instances for (dependent) function types (shape of `Mathlib/Algebra/Group/Pi/Basic.lean`) -/

namespace Pi
variable {ι : Type u} {f : ι → Type v}

instance instOne [∀ i, One (f i)] : One (∀ i, f i) := ⟨fun _ => 1⟩
instance instZero [∀ i, Zero (f i)] : Zero (∀ i, f i) := ⟨fun _ => 0⟩
instance instMul [∀ i, Mul (f i)] : Mul (∀ i, f i) := ⟨fun x y i => x i * y i⟩
instance instAdd [∀ i, Add (f i)] : Add (∀ i, f i) := ⟨fun x y i => x i + y i⟩
instance instInv [∀ i, Inv (f i)] : Inv (∀ i, f i) := ⟨fun x i => (x i)⁻¹⟩
instance instNeg [∀ i, Neg (f i)] : Neg (∀ i, f i) := ⟨fun x i => -x i⟩
instance instDiv [∀ i, Div (f i)] : Div (∀ i, f i) := ⟨fun x y i => x i / y i⟩
instance instSub [∀ i, Sub (f i)] : Sub (∀ i, f i) := ⟨fun x y i => x i - y i⟩
instance instPow {α : Type w} [∀ i, Pow (f i) α] : Pow (∀ i, f i) α := ⟨fun x b i => x i ^ b⟩
instance instSMul {α : Type w} [∀ i, SMul α (f i)] : SMul α (∀ i, f i) := ⟨fun s x i => s • x i⟩

instance semigroup [∀ i, Semigroup (f i)] : Semigroup (∀ i, f i) where
  mul_assoc _ _ _ := funext fun _ => mul_assoc ..
instance addSemigroup [∀ i, AddSemigroup (f i)] : AddSemigroup (∀ i, f i) where
  add_assoc _ _ _ := funext fun _ => add_assoc ..
instance commSemigroup [∀ i, CommSemigroup (f i)] : CommSemigroup (∀ i, f i) where
  mul_comm _ _ := funext fun _ => mul_comm ..
instance addCommSemigroup [∀ i, AddCommSemigroup (f i)] : AddCommSemigroup (∀ i, f i) where
  add_comm _ _ := funext fun _ => add_comm ..
instance mulOneClass [∀ i, MulOneClass (f i)] : MulOneClass (∀ i, f i) where
  one_mul _ := funext fun _ => one_mul _
  mul_one _ := funext fun _ => mul_one _
instance addZeroClass [∀ i, AddZeroClass (f i)] : AddZeroClass (∀ i, f i) where
  zero_add _ := funext fun _ => zero_add _
  add_zero _ := funext fun _ => add_zero _

instance monoid [∀ i, Monoid (f i)] : Monoid (∀ i, f i) :=
  { semigroup, mulOneClass with
    npow n x i := x i ^ n
    npow_zero _ := funext fun _ => pow_zero _
    npow_succ _ _ := funext fun _ => pow_succ .. }
instance addMonoid [∀ i, AddMonoid (f i)] : AddMonoid (∀ i, f i) :=
  { addSemigroup, addZeroClass with
    nsmul n x i := n • x i
    nsmul_zero _ := funext fun _ => zero_nsmul _
    nsmul_succ _ _ := funext fun _ => succ_nsmul .. }
instance commMonoid [∀ i, CommMonoid (f i)] : CommMonoid (∀ i, f i) :=
  { monoid, commSemigroup with }
instance addCommMonoid [∀ i, AddCommMonoid (f i)] : AddCommMonoid (∀ i, f i) :=
  { addMonoid, addCommSemigroup with }

instance divInvMonoid [∀ i, DivInvMonoid (f i)] : DivInvMonoid (∀ i, f i) :=
  { monoid, instInv, instDiv with
    div_eq_mul_inv _ _ := funext fun _ => div_eq_mul_inv ..
    zpow z x i := x i ^ z
    zpow_zero' _ := funext fun _ => DivInvMonoid.zpow_zero' _
    zpow_succ' _ _ := funext fun _ => DivInvMonoid.zpow_succ' ..
    zpow_neg' _ _ := funext fun _ => DivInvMonoid.zpow_neg' .. }
instance subNegMonoid [∀ i, SubNegMonoid (f i)] : SubNegMonoid (∀ i, f i) :=
  { addMonoid, instNeg, instSub with
    sub_eq_add_neg _ _ := funext fun _ => sub_eq_add_neg ..
    zsmul z x i := z • x i
    zsmul_zero' _ := funext fun _ => SubNegMonoid.zsmul_zero' _
    zsmul_succ' _ _ := funext fun _ => SubNegMonoid.zsmul_succ' ..
    zsmul_neg' _ _ := funext fun _ => SubNegMonoid.zsmul_neg' .. }
instance group [∀ i, Group (f i)] : Group (∀ i, f i) where
  inv_mul_cancel _ := funext fun _ => inv_mul_cancel _
instance addGroup [∀ i, AddGroup (f i)] : AddGroup (∀ i, f i) where
  neg_add_cancel _ := funext fun _ => neg_add_cancel _
instance commGroup [∀ i, CommGroup (f i)] : CommGroup (∀ i, f i) :=
  { group, commMonoid with }
instance addCommGroup [∀ i, AddCommGroup (f i)] : AddCommGroup (∀ i, f i) :=
  { addGroup, addCommMonoid with }

instance mulAction {α : Type w} [Monoid α] [∀ i, MulAction α (f i)] : MulAction α (∀ i, f i) where
  one_smul _ := funext fun _ => one_smul α _
  mul_smul _ _ _ := funext fun _ => MulAction.mul_smul ..
instance distribMulAction {α : Type w} [Monoid α] [∀ i, AddMonoid (f i)]
    [∀ i, DistribMulAction α (f i)] : DistribMulAction α (∀ i, f i) where
  smul_zero _ := funext fun _ => smul_zero _
  smul_add _ _ _ := funext fun _ => smul_add ..
instance module {α : Type w} [Semiring α] [∀ i, AddCommMonoid (f i)] [∀ i, Module α (f i)] :
    Module α (∀ i, f i) where
  add_smul _ _ _ := funext fun _ => add_smul ..
  zero_smul _ := funext fun _ => zero_smul α _

instance isScalarTower {α : Type w} {β : Type w} [SMul α β] [∀ i, SMul β (f i)]
    [∀ i, SMul α (f i)] [∀ i, IsScalarTower α β (f i)] : IsScalarTower α β (∀ i, f i) where
  smul_assoc _ _ _ := funext fun _ => IsScalarTower.smul_assoc ..
instance smulCommClass {α : Type w} {β : Type w} [∀ i, SMul α (f i)] [∀ i, SMul β (f i)]
    [∀ i, SMulCommClass α β (f i)] : SMulCommClass α β (∀ i, f i) where
  smul_comm _ _ _ := funext fun _ => SMulCommClass.smul_comm ..

end Pi

/-! ### Equivalences -/

structure Equiv (α : Sort u) (β : Sort v) where
  toFun : α → β
  invFun : β → α
  left_inv : ∀ x, invFun (toFun x) = x
  right_inv : ∀ x, toFun (invFun x) = x

infixl:25 " ≃ " => Equiv

instance {α : Sort u} {β : Sort v} : CoeFun (α ≃ β) fun _ => α → β := ⟨Equiv.toFun⟩

/-! ## `Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean` -/

section TypeAlias

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformFun
structure +defeq UniformFun (α : Type u) (β : Type v) where
  ofFun' ::
  toFun' : α → β

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformOnFun
structure +defeq UniformOnFun (α : Type u) (β : Type v) (_ : Set (Set α)) where
  ofFun' ::
  toFun' : α → β

scoped notation:25 α " →ᵤ " β:0 => UniformFun α β
scoped notation:25 α " →ᵤ[" 𝔖 "] " β:0 => UniformOnFun α β 𝔖

variable {α : Type u} {β : Type v} {𝔖 : Set (Set α)}

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformFun.instNonempty
instance [Nonempty β] : Nonempty (α →ᵤ β) := via_inst (Nonempty <| α → β)

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformOnFun.instNonempty
instance [Nonempty β] : Nonempty (α →ᵤ[𝔖] β) := via_inst (Nonempty <| α → β)

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformFun.instSubsingleton
instance [Subsingleton β] : Subsingleton (α →ᵤ β) :=
  via_inst (Subsingleton <| α → β)

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformOnFun.instSubsingleton
instance [Subsingleton β] : Subsingleton (α →ᵤ[𝔖] β) :=
  via_inst (Subsingleton <| α → β)

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformFun.ofFun
def UniformFun.ofFun : (α → β) ≃ (α →ᵤ β) :=
  ⟨UniformFun.ofFun', UniformFun.toFun', fun _ => rfl, fun _ => rfl⟩

-- Mathlib/Topology/UniformSpace/UniformConvergenceTopology.lean: UniformOnFun.ofFun
def UniformOnFun.ofFun (𝔖) : (α → β) ≃ (α →ᵤ[𝔖] β) :=
  ⟨UniformOnFun.ofFun', UniformOnFun.toFun', fun _ => rfl, fun _ => rfl⟩

def UniformFun.toFun : (α →ᵤ β) ≃ (α → β) :=
  ⟨UniformFun.toFun', UniformFun.ofFun', fun _ => rfl, fun _ => rfl⟩

def UniformOnFun.toFun (𝔖) : (α →ᵤ[𝔖] β) ≃ (α → β) :=
  ⟨UniformOnFun.toFun', UniformOnFun.ofFun', fun _ => rfl, fun _ => rfl⟩

theorem UniformFun.toFun_ofFun (f : α → β) : toFun (ofFun f) = f := rfl
theorem UniformFun.ofFun_toFun (f : α →ᵤ β) : ofFun (toFun f) = f := rfl
theorem UniformOnFun.toFun_ofFun (f : α → β) : toFun 𝔖 (ofFun 𝔖 f) = f := rfl
theorem UniformOnFun.ofFun_toFun (f : α →ᵤ[𝔖] β) : ofFun 𝔖 (toFun 𝔖 f) = f := rfl

end TypeAlias

/-! The transported `Subsingleton` and `Nonempty` instances. -/

example {α β : Type} [Subsingleton β] (f g : α →ᵤ β) : f = g := Subsingleton.elim f g
example {α β : Type} {𝔖 : Set (Set α)} [Subsingleton β] (f g : α →ᵤ[𝔖] β) : f = g :=
  Subsingleton.elim f g
example : Nonempty (Nat →ᵤ Nat) := inferInstance
example (𝔖 : Set (Set Nat)) : Nonempty (Nat →ᵤ[𝔖] Nat) := inferInstance

/-! ## `Mathlib/Topology/Algebra/UniformConvergence.lean` -/

section AlgebraicInstances

section
open UniformFun (ofFun toFun)
variable {α : Type u} {β : Type v} {R : Type w} {𝔖 : Set (Set α)}

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instOne
instance [One β] : One (α →ᵤ β) := via_inst (One (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.toFun_one
theorem UniformFun.toFun_one [One β] : toFun (1 : α →ᵤ β) = 1 := rfl
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.ofFun_one
theorem UniformFun.ofFun_one [One β] : ofFun (1 : α → β) = 1 := rfl

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instOne
instance [One β] : One (α →ᵤ[𝔖] β) := via_inst (One (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instMul
instance [Mul β] : Mul (α →ᵤ β) := via_inst (Mul (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.toFun_mul
theorem UniformFun.toFun_mul [Mul β] (f g : α →ᵤ β) : toFun (f * g) = toFun f * toFun g := rfl
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.ofFun_mul
theorem UniformFun.ofFun_mul [Mul β] (f g : α → β) : ofFun (f * g) = ofFun f * ofFun g := rfl

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instMul
instance [Mul β] : Mul (α →ᵤ[𝔖] β) := via_inst (Mul (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.toFun_mul
theorem UniformOnFun.toFun_mul [Mul β] (f g : α →ᵤ[𝔖] β) :
    UniformOnFun.toFun 𝔖 (f * g) = UniformOnFun.toFun 𝔖 f * UniformOnFun.toFun 𝔖 g := rfl

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instInv
instance [Inv β] : Inv (α →ᵤ β) := via_inst (Inv (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instInv
instance [Inv β] : Inv (α →ᵤ[𝔖] β) := via_inst (Inv (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.toFun_inv
theorem UniformFun.toFun_inv [Inv β] (f : α →ᵤ β) : toFun (f⁻¹) = (toFun f)⁻¹ := rfl

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instDiv
instance [Div β] : Div (α →ᵤ β) := via_inst (Div (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instDiv
instance [Div β] : Div (α →ᵤ[𝔖] β) := via_inst (Div (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instPow
instance {M : Type w} [Pow β M] : Pow (α →ᵤ β) M := via_inst (Pow (α → β) M)
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instPow
instance {M : Type w} [Pow β M] : Pow (α →ᵤ[𝔖] β) M := via_inst (Pow (α → β) M)

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.toFun_pow
theorem UniformFun.toFun_pow {M : Type w} [Pow β M] (c : M) (f : α →ᵤ β) :
    toFun (f ^ c) = toFun f ^ c := rfl
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.ofFun_pow
theorem UniformOnFun.ofFun_pow {M : Type w} [Pow β M] (c : M) (f : α → β) :
    UniformOnFun.ofFun 𝔖 (f ^ c) = UniformOnFun.ofFun 𝔖 f ^ c := rfl

/- The additive operation classes. Mathlib generates them with `@[to_additive]` from the
multiplicative instances above. -/
instance [Zero β] : Zero (α →ᵤ β) := via_inst (Zero (α → β))
instance [Zero β] : Zero (α →ᵤ[𝔖] β) := via_inst (Zero (α → β))
instance [Add β] : Add (α →ᵤ β) := via_inst (Add (α → β))
instance [Add β] : Add (α →ᵤ[𝔖] β) := via_inst (Add (α → β))
instance [Neg β] : Neg (α →ᵤ β) := via_inst (Neg (α → β))
instance [Neg β] : Neg (α →ᵤ[𝔖] β) := via_inst (Neg (α → β))
instance [Sub β] : Sub (α →ᵤ β) := via_inst (Sub (α → β))
instance [Sub β] : Sub (α →ᵤ[𝔖] β) := via_inst (Sub (α → β))
instance {M : Type w} [SMul M β] : SMul M (α →ᵤ β) := via_inst (SMul M (α → β))
instance {M : Type w} [SMul M β] : SMul M (α →ᵤ[𝔖] β) := via_inst (SMul M (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instMonoid
instance [Monoid β] : Monoid (α →ᵤ β) := via_inst (Monoid (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instMonoid
instance [Monoid β] : Monoid (α →ᵤ[𝔖] β) := via_inst (Monoid (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instCommMonoid
instance [CommMonoid β] : CommMonoid (α →ᵤ β) := via_inst (CommMonoid (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instCommMonoid
instance [CommMonoid β] : CommMonoid (α →ᵤ[𝔖] β) := via_inst (CommMonoid (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instGroup
instance [Group β] : Group (α →ᵤ β) := via_inst (Group (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instGroup
instance [Group β] : Group (α →ᵤ[𝔖] β) := via_inst (Group (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instCommGroup
instance [CommGroup β] : CommGroup (α →ᵤ β) := via_inst (CommGroup (α → β))
-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instCommGroup
instance [CommGroup β] : CommGroup (α →ᵤ[𝔖] β) := via_inst (CommGroup (α → β))

-- Mathlib generates these with `@[to_additive]`.
instance [AddMonoid β] : AddMonoid (α →ᵤ β) := via_inst (AddMonoid (α → β))
instance [AddMonoid β] : AddMonoid (α →ᵤ[𝔖] β) := via_inst (AddMonoid (α → β))
instance [AddCommMonoid β] : AddCommMonoid (α →ᵤ β) := via_inst (AddCommMonoid (α → β))
instance [AddCommMonoid β] : AddCommMonoid (α →ᵤ[𝔖] β) := via_inst (AddCommMonoid (α → β))
instance [AddGroup β] : AddGroup (α →ᵤ β) := via_inst (AddGroup (α → β))
instance [AddGroup β] : AddGroup (α →ᵤ[𝔖] β) := via_inst (AddGroup (α → β))
instance [AddCommGroup β] : AddCommGroup (α →ᵤ β) := via_inst (AddCommGroup (α → β))
instance [AddCommGroup β] : AddCommGroup (α →ᵤ[𝔖] β) := via_inst (AddCommGroup (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instIsScalarTower
instance {M N : Type w} [SMul M N] [SMul M β] [SMul N β] [IsScalarTower M N β] :
    IsScalarTower M N (α →ᵤ β) :=
  via_inst (IsScalarTower M N (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instIsScalarTower
instance {M N : Type w} [SMul M N] [SMul M β] [SMul N β] [IsScalarTower M N β] :
    IsScalarTower M N (α →ᵤ[𝔖] β) :=
  via_inst (IsScalarTower M N (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instSMulCommClass
instance {M N : Type w} [SMul M β] [SMul N β] [SMulCommClass M N β] :
    SMulCommClass M N (α →ᵤ β) :=
  via_inst (SMulCommClass M N (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instSMulCommClass
instance {M N : Type w} [SMul M β] [SMul N β] [SMulCommClass M N β] :
    SMulCommClass M N (α →ᵤ[𝔖] β) :=
  via_inst (SMulCommClass M N (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instMulAction
instance {M : Type w} [Monoid M] [MulAction M β] : MulAction M (α →ᵤ β) :=
  via_inst (MulAction M (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instMulAction
instance {M : Type w} [Monoid M] [MulAction M β] : MulAction M (α →ᵤ[𝔖] β) :=
  via_inst (MulAction M (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instDistribMulAction
instance {M : Type w} [Monoid M] [AddMonoid β] [DistribMulAction M β] :
    DistribMulAction M (α →ᵤ β) :=
  via_inst (DistribMulAction M (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instDistribMulAction
instance {M : Type w} [Monoid M] [AddMonoid β] [DistribMulAction M β] :
    DistribMulAction M (α →ᵤ[𝔖] β) :=
  via_inst (DistribMulAction M (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformFun.instModule
instance [Semiring R] [AddCommMonoid β] [Module R β] : Module R (α →ᵤ β) :=
  via_inst (Module R (α → β))

-- Mathlib/Topology/Algebra/UniformConvergence.lean: UniformOnFun.instModule
instance [Semiring R] [AddCommMonoid β] [Module R β] : Module R (α →ᵤ[𝔖] β) :=
  via_inst (Module R (α → β))

end

end AlgebraicInstances

/-! ## `MathlibTest/UniformFun.lean` -/

namespace UniformFunTest
open UniformFun

variable {α β R : Type} {𝔖 : Set (Set α)}

/-! Crossing the seal needs the equivalences. -/

example (f : α → β) : α →ᵤ β := by
  fail_if_success exact f
  exact ofFun f
example (f : α →ᵤ β) : α → β := by
  fail_if_success exact f
  exact toFun f
example (f : α →ᵤ[𝔖] β) : α →ᵤ β := by
  fail_if_success exact f
  exact ofFun (UniformOnFun.toFun 𝔖 f)

example (f : α → β) : toFun (ofFun f) = f := rfl
example (f : α →ᵤ β) : ofFun (toFun f) = f := rfl

section Group

variable [Group β]

example (f g : α →ᵤ β) : f * g = ofFun' (f.toFun' * g.toFun') := by
  with_reducible_and_instances rfl
example : (1 : α →ᵤ β) = ofFun' 1 := by with_reducible_and_instances rfl
example (f : α →ᵤ β) : f⁻¹ = ofFun' f.toFun'⁻¹ := by with_reducible_and_instances rfl
example (f g : α →ᵤ β) : f / g = ofFun' (f.toFun' / g.toFun') := by
  with_reducible_and_instances rfl
example (n : Nat) (f : α →ᵤ β) : f ^ n = ofFun' (f.toFun' ^ n) := by
  with_reducible_and_instances rfl
example (n : Int) (f : α →ᵤ β) : f ^ n = ofFun' (f.toFun' ^ n) := by
  with_reducible_and_instances rfl

example : (Group.toDivInvMonoid.toMonoid : Monoid (α →ᵤ β)) = instMonoidUniformFun := by
  with_reducible_and_instances rfl
example : (Monoid.toMulOneClass.toMul : Mul (α →ᵤ β)) = instMulUniformFun := by
  with_reducible_and_instances rfl
example : (DivInvMonoid.toDiv : Div (α →ᵤ β)) = instDivUniformFun := by
  with_reducible_and_instances rfl

end Group

example [CommGroup β] : (CommGroup.toGroup : Group (α →ᵤ β)) = instGroupUniformFun := by
  with_reducible_and_instances rfl

section Module

variable [Semiring R] [AddCommMonoid β] [Module R β]

example (r : R) (f : α →ᵤ β) : r • f = ofFun' (r • f.toFun') := by
  with_reducible_and_instances rfl
example : (Module.toDistribMulAction : DistribMulAction R (α →ᵤ β)) =
    instDistribMulActionUniformFun := by
  with_reducible_and_instances rfl

end Module

-- `MathlibTest/UniformFun.lean` checks `AddCommGroup.toIntModule`; this is the `ℕ` version.
example [AddCommMonoid β] :
    (AddCommMonoid.toNatModule : Module Nat (α →ᵤ β)) = instModuleUniformFun := by
  with_reducible_and_instances rfl

end UniformFunTest

/-! ## `MathlibTest/UniformOnFun.lean` -/

namespace UniformOnFunTest
open UniformOnFun

variable {α β R : Type} {𝔖 𝔗 : Set (Set α)}

example (f : α → β) : α →ᵤ[𝔖] β := by
  fail_if_success exact f
  exact ofFun 𝔖 f
example (f : α →ᵤ[𝔗] β) : α →ᵤ[𝔖] β := by
  fail_if_success exact f
  exact ofFun 𝔖 (toFun 𝔗 f)

example (f : α → β) : toFun 𝔖 (ofFun 𝔖 f) = f := rfl
example (f : α →ᵤ[𝔖] β) : ofFun 𝔖 (toFun 𝔖 f) = f := rfl

section Group

variable [Group β]

example (f g : α →ᵤ[𝔖] β) : f * g = ofFun' (f.toFun' * g.toFun') := by
  with_reducible_and_instances rfl
example : (1 : α →ᵤ[𝔖] β) = ofFun' 1 := by with_reducible_and_instances rfl
example (f : α →ᵤ[𝔖] β) : f⁻¹ = ofFun' f.toFun'⁻¹ := by with_reducible_and_instances rfl
example (f g : α →ᵤ[𝔖] β) : f / g = ofFun' (f.toFun' / g.toFun') := by
  with_reducible_and_instances rfl
example (n : Nat) (f : α →ᵤ[𝔖] β) : f ^ n = ofFun' (f.toFun' ^ n) := by
  with_reducible_and_instances rfl

example : (Group.toDivInvMonoid.toMonoid : Monoid (α →ᵤ[𝔖] β)) = instMonoidUniformOnFun := by
  with_reducible_and_instances rfl
example : (Monoid.toMulOneClass.toMul : Mul (α →ᵤ[𝔖] β)) = instMulUniformOnFun := by
  with_reducible_and_instances rfl

end Group

example [CommGroup β] : (CommGroup.toGroup : Group (α →ᵤ[𝔖] β)) = instGroupUniformOnFun := by
  with_reducible_and_instances rfl

section Module

variable [Semiring R] [AddCommMonoid β] [Module R β]

example (r : R) (f : α →ᵤ[𝔖] β) : r • f = ofFun' (r • f.toFun') := by
  with_reducible_and_instances rfl
example : (Module.toDistribMulAction : DistribMulAction R (α →ᵤ[𝔖] β)) =
    instDistribMulActionUniformOnFun := by
  with_reducible_and_instances rfl

end Module

example [AddCommMonoid β] :
    (AddCommMonoid.toNatModule : Module Nat (α →ᵤ[𝔖] β)) = instModuleUniformOnFun := by
  with_reducible_and_instances rfl

end UniformOnFunTest

end Mini
