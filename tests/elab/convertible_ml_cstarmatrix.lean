import Lean

/-!
# `structure +defeq CStarMatrix`: the transport sites of the Mathlib migration

This file reproduces, without Mathlib, the uses of the `Convertible` solver in
`Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean` after the migration of `CStarMatrix` from
`def CStarMatrix m n A := Matrix m n A` to `structure +defeq`. The source instances come from
`Mathlib/LinearAlgebra/Matrix/Defs.lean`, `Matrix/Mul.lean`, `Matrix/Diagonal.lean`,
`Matrix/ConjTranspose.lean`, `Matrix/Basic.lean`, `Topology/Instances/Matrix.lean` and
`Topology/UniformSpace/Matrix.lean`, where `Matrix m n α` is a `def` for `m → n → α` and its
instances come from the `Pi` instances by `inferInstanceAs`.

Section 1 is a mini library with the shapes of the Mathlib classes: the current additive
hierarchy (`AddZero`, `NSMul`, `ZSMul`, `NPow` parents, `LeftDistribClass`/`RightDistribClass`
mixins), `Module` with instance-implicit `[Semiring R] [AddCommMonoid M]`, the star classes,
`Algebra` with a `RingHom` field, `Fintype`/`Finset` over the quotient `Multiset` (with Mathlib's
`Convertible (Multiset α) (Multiset β)` instance), the inductive
predicate `Finite`, `Set` as a one-field structure, `Filter`, `TopologicalSpace`, `UniformSpace`,
`Bornology` and the topological mixins.

Section 2 copies the sites. The patterns:
* `via_inst (C (Matrix m n A))` for data classes (`Inhabited`, `DecidableEq`, `Zero`, `Add`,
  `SMul R`, `One`, ...), for the additive and ring hierarchy, for `Module R`, `MulAction R`,
  `DistribMulAction R` (instance arguments of the class), for Prop mixins (`SMulCommClass`,
  `IsScalarTower`, `IsCentralScalar` with a `MulOpposite` instance argument, `Nontrivial`,
  `Subsingleton`, `Finite`), for `Fintype` (a `Finset` field with a `nodup` proof, given in a field block),
  for `Unique` (a structure with the attribute `class`), for `StarRing` and `Algebra R`, and for
  `TopologicalSpace`, `UniformSpace`, `CompleteSpace`, `T2Space`, `T3Space`,
  `IsTopologicalAddGroup`, `IsUniformAddGroup`, `ContinuousSMul R`.
* `via_inst` next to hand-written instances: `Mul` (via `HMul` and `ofMatrix`) and `Star` are
  hand-written, and the ring and star-ring instances must agree with them; `AddMonoid` and
  `AddGroup` override `nsmul`/`zsmul` after `via_inst`.
* `letI` of a local source instance (`Bornology (Matrix m n A)`), because the source
  `Bornology (m → n → A)` fails (see the `expect_failure` at the end).
* `rfl` lemmas about the transported data, `congrArg ofMatrix'` for `ext_iff`, the `Equiv`
  `ofMatrix` from constructor and projection.
* `unsealing_structure CStarMatrix => exact …` for proof fields and theorems that reuse
  `Matrix` lemmas (`star_involutive`, `star_add`, `star_smul`, `Matrix.mul_zero`,
  `Matrix.mul_add`, `Filter.comap_id`, `continuous_id`).

Section 3 checks that `convert%` can replace each of these `unsealing_structure` escapes, that
the instance diamonds agree at instances transparency, and records one solver failure.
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

/-! ## 1. Mini library

The classes copy the shape of the Mathlib classes: the same parents, the same instance-implicit
arguments, the data fields with their default values, and the proof fields (some simplified). -/

/-! ### Functions and equivalences -/

def Function.Involutive {α : Sort u} (f : α → α) : Prop := ∀ x, f (f x) = x

structure Equiv (α : Sort u) (β : Sort v) where
  toFun : α → β
  invFun : β → α
  left_inv : ∀ x, invFun (toFun x) = x
  right_inv : ∀ x, toFun (invFun x) = x

infixl:25 " ≃ " => Equiv

instance {α : Sort u} {β : Sort v} : CoeFun (α ≃ β) (fun _ => α → β) := ⟨Equiv.toFun⟩

-- Mathlib: `@[symm, implicit_reducible] protected def Equiv.symm`.
@[implicit_reducible] def Equiv.symm {α : Sort u} {β : Sort v} (e : α ≃ β) : β ≃ α :=
  ⟨e.invFun, e.toFun, e.right_inv, e.left_inv⟩

theorem Equiv.injective {α : Sort u} {β : Sort v} (e : α ≃ β) : Function.Injective e :=
  fun a b h => by rw [← e.left_inv a, ← e.left_inv b]; exact congrArg e.invFun h

/-! ### Additive and multiplicative structures -/

section Algebra
variable {α : Type u} {M : Type u} {G : Type u} {R : Type u}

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

class AddZero (M : Type u) extends Zero M, Add M
class MulOne (M : Type u) extends One M, Mul M

class MulOneClass (M : Type u) extends One M, Mul M, MulOne M where
  protected one_mul : ∀ a : M, 1 * a = a
  protected mul_one : ∀ a : M, a * 1 = a

class AddZeroClass (M : Type u) extends Zero M, Add M, AddZero M where
  protected zero_add : ∀ a : M, 0 + a = a
  protected add_zero : ∀ a : M, a + 0 = a

def npowRec [One M] [Mul M] : Nat → M → M
  | 0, _ => 1
  | n + 1, a => npowRec n a * a

def nsmulRec [Zero M] [Add M] : Nat → M → M
  | 0, _ => 0
  | n + 1, a => nsmulRec n a + a

/-- `NSMul` is an implementation detail of `AddMonoid` (Mathlib: `Mathlib/Algebra/Group/Monoid.lean`). -/
class NSMul (M : Type u) where
  protected nsmul : Nat → M → M

class NPow (M : Type u) where
  protected npow : Nat → M → M

instance NSMul.toSMul [NSMul M] : SMul Nat M := ⟨fun n x => NSMul.nsmul n x⟩
instance NSMul.ofSMul [SMul Nat M] : NSMul M := ⟨fun n x => n • x⟩
instance NPow.toPow [NPow M] : Pow M Nat := ⟨fun x n => NPow.npow n x⟩

class AddMonoid (M : Type u) extends Zero M, Add M, AddSemigroup M, AddZeroClass M, NSMul M where
  protected nsmul_zero (x : M) : (0 : Nat) • x = 0 := by intros; rfl
  protected nsmul_succ (n : Nat) (x : M) : (n + 1) • x = n • x + x := by intros; rfl

class Monoid (M : Type u) extends One M, Mul M, Semigroup M, MulOneClass M, NPow M where
  npow := npowRec
  protected npow_zero (x : M) : x ^ 0 = 1 := by intros; rfl
  protected npow_succ (n : Nat) (x : M) : x ^ (n + 1) = x ^ n * x := by intros; rfl

class CommMonoid (M : Type u) extends Monoid M, CommSemigroup M
class AddCommMonoid (M : Type u) extends AddMonoid M, AddCommSemigroup M

def zsmulRec [Zero G] [Add G] [Neg G] (nsmul : Nat → G → G := nsmulRec) : Int → G → G
  | Int.ofNat n, a => nsmul n a
  | Int.negSucc n, a => -nsmul n.succ a

def SubNegMonoid.sub' [AddMonoid G] [Neg G] (a b : G) : G := a + -b

class ZSMul (G : Type u) where
  protected zsmul : Int → G → G

instance ZSMul.toSMul [ZSMul M] : SMul Int M := ⟨fun n x => ZSMul.zsmul n x⟩
instance ZSMul.ofSMul [SMul Int M] : ZSMul M := ⟨fun n x => n • x⟩

class SubNegMonoid (G : Type u) extends AddMonoid G, Neg G, Sub G, ZSMul G where
  protected sub := SubNegMonoid.sub'
  protected sub_eq_add_neg : ∀ a b : G, a - b = a + -b := by intros; rfl
  protected zsmul_zero' (a : G) : (0 : Int) • a = 0 := by intros; rfl
  protected zsmul_succ' (n : Nat) (a : G) : (n.succ : Int) • a = (n : Int) • a + a := by
    intros; rfl
  protected zsmul_neg' (n : Nat) (a : G) : (Int.negSucc n) • a = -((n.succ : Int) • a) := by
    intros; rfl

class AddGroup (A : Type u) extends SubNegMonoid A where
  protected neg_add_cancel : ∀ a : A, -a + a = 0

class AddCommGroup (G : Type u) extends AddGroup G, AddCommMonoid G

def Nat.unaryCast [One R] [Zero R] [Add R] : Nat → R
  | 0 => 0
  | n + 1 => Nat.unaryCast n + 1

class AddMonoidWithOne (R : Type u) extends NatCast R, AddMonoid R, One R where
  natCast := Nat.unaryCast
  natCast_zero : natCast 0 = 0 := by intros; rfl
  natCast_succ : ∀ n, natCast (n + 1) = natCast n + 1 := by intros; rfl

class AddCommMonoidWithOne (R : Type u) extends AddMonoidWithOne R, AddCommMonoid R

def Int.castDef [NatCast R] [Neg R] : Int → R
  | (n : Nat) => n
  | Int.negSucc n => -(n + 1 : Nat)

class AddGroupWithOne (R : Type u) extends IntCast R, AddMonoidWithOne R, AddGroup R where
  intCast := Int.castDef
  intCast_ofNat : ∀ n : Nat, intCast (n : Int) = Nat.cast n := by intros; rfl
  intCast_negSucc : ∀ n : Nat, intCast (Int.negSucc n) = -Nat.cast (n + 1) := by intros; rfl

class AddCommGroupWithOne (R : Type u)
  extends AddCommGroup R, AddGroupWithOne R, AddCommMonoidWithOne R

class MulZeroClass (M₀ : Type u) extends Mul M₀, Zero M₀ where
  protected zero_mul : ∀ a : M₀, 0 * a = 0
  protected mul_zero : ∀ a : M₀, a * 0 = 0

class SemigroupWithZero (S₀ : Type u) extends Semigroup S₀, MulZeroClass S₀
class MulZeroOneClass (M₀ : Type u) extends MulOneClass M₀, MulZeroClass M₀
class MonoidWithZero (M₀ : Type u) extends Monoid M₀, MulZeroOneClass M₀, SemigroupWithZero M₀

class LeftDistribClass (R : Type u) [Mul R] [Add R] : Prop where
  protected left_distrib : ∀ a b c : R, a * (b + c) = a * b + a * c

class RightDistribClass (R : Type u) [Mul R] [Add R] : Prop where
  protected right_distrib : ∀ a b c : R, (a + b) * c = a * c + b * c

class Distrib (R : Type u) extends Mul R, Add R, LeftDistribClass R, RightDistribClass R

attribute [instance 100] Distrib.toLeftDistribClass Distrib.toRightDistribClass

class NonUnitalNonAssocSemiring (α : Type u) extends AddCommMonoid α, Distrib α, MulZeroClass α
class NonUnitalSemiring (α : Type u) extends NonUnitalNonAssocSemiring α, SemigroupWithZero α
class NonAssocSemiring (α : Type u) extends NonUnitalNonAssocSemiring α, MulZeroOneClass α,
    AddCommMonoidWithOne α
class Semiring (α : Type u) extends AddCommMonoid α, MonoidWithZero α, NonUnitalSemiring α,
  NonAssocSemiring α
class NonUnitalNonAssocRing (α : Type u) extends AddCommGroup α, NonUnitalNonAssocSemiring α
class NonUnitalRing (α : Type u) extends NonUnitalNonAssocRing α, NonUnitalSemiring α
class NonAssocRing (α : Type u) extends NonUnitalNonAssocRing α, NonAssocSemiring α,
    AddCommGroupWithOne α
class Ring (R : Type u) extends Semiring R, AddCommGroup R, AddGroupWithOne R
class CommSemiring (R : Type u) extends Semiring R, CommMonoid R

instance (priority := 100) Ring.toNonUnitalRing [Ring R] : NonUnitalRing R := { ‹Ring R› with }
instance (priority := 100) Ring.toNonAssocRing [Ring R] : NonAssocRing R := { ‹Ring R› with }

theorem mul_assoc [Semigroup G] (a b c : G) : a * b * c = a * (b * c) := Semigroup.mul_assoc a b c
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
theorem add_left_comm [AddCommSemigroup G] (a b c : G) : a + (b + c) = b + (a + c) := by
  rw [← add_assoc, add_comm a b, add_assoc]
@[simp] theorem one_mul [MulOneClass M] (a : M) : 1 * a = a := MulOneClass.one_mul a
@[simp] theorem mul_one [MulOneClass M] (a : M) : a * 1 = a := MulOneClass.mul_one a
@[simp] theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
@[simp] theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
@[simp] theorem zero_mul [MulZeroClass M] (a : M) : 0 * a = 0 := MulZeroClass.zero_mul a
@[simp] theorem mul_zero [MulZeroClass M] (a : M) : a * 0 = 0 := MulZeroClass.mul_zero a
theorem mul_add [Mul R] [Add R] [LeftDistribClass R] (a b c : R) : a * (b + c) = a * b + a * c :=
  LeftDistribClass.left_distrib a b c
theorem add_mul [Mul R] [Add R] [RightDistribClass R] (a b c : R) : (a + b) * c = a * c + b * c :=
  RightDistribClass.right_distrib a b c
theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b :=
  SubNegMonoid.sub_eq_add_neg a b

/-! ### `Unique`, `Nontrivial` -/

structure Unique (α : Sort u) extends Inhabited α where
  uniq : ∀ a : α, a = default
attribute [class] Unique

instance (priority := 100) Unique.instInhabited [Unique α] : Inhabited α := Unique.toInhabited ‹_›

class Nontrivial (α : Type u) : Prop where
  exists_pair_ne : ∃ x y : α, x ≠ y

/-! ### Actions -/

structure MulOpposite (α : Type u) : Type u where
  op' ::
  unop' : α
postfix:max "ᵐᵒᵖ" => MulOpposite
def MulOpposite.op {α : Type u} : α → αᵐᵒᵖ := MulOpposite.op'

class SMulCommClass (M : Type u) (N : Type v) (α : Type w) [SMul M α] [SMul N α] : Prop where
  smul_comm : ∀ (m : M) (n : N) (a : α), m • n • a = n • m • a

class IsScalarTower (M : Type u) (N : Type v) (α : Type w) [SMul M N] [SMul N α] [SMul M α] :
    Prop where
  smul_assoc : ∀ (x : M) (y : N) (z : α), (x • y) • z = x • y • z

class IsCentralScalar (M : Type u) (α : Type v) [SMul M α] [SMul Mᵐᵒᵖ α] : Prop where
  op_smul_eq_smul : ∀ (m : M) (a : α), MulOpposite.op m • a = m • a

class SemigroupAction (α : Type u) (β : Type v) [Semigroup α] extends SMul α β where
  mul_smul (x y : α) (b : β) : (x * y) • b = x • y • b

class MulAction (α : Type u) (β : Type v) [Monoid α] extends SemigroupAction α β where
  protected one_smul : ∀ b : β, (1 : α) • b = b

class DistribMulAction (M : Type u) (A : Type v) [Monoid M] [AddMonoid A] extends MulAction M A where
  smul_zero : ∀ a : M, a • (0 : A) = 0
  smul_add : ∀ (a : M) (x y : A), a • (x + y) = a • x + a • y

class Module (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M] extends
    DistribMulAction R M where
  protected add_smul : ∀ (r s : R) (x : M), (r + s) • x = r • x + s • x
  protected zero_smul : ∀ x : M, (0 : R) • x = 0

/-! ### Star structures -/

class Star (R : Type u) where
  star : R → R
export Star (star)

class InvolutiveStar (R : Type u) extends Star R where
  star_involutive : Function.Involutive star

class StarMul (R : Type u) [Mul R] extends InvolutiveStar R where
  star_mul : ∀ r s : R, star (r * s) = star s * star r

class StarAddMonoid (R : Type u) [AddMonoid R] extends InvolutiveStar R where
  star_add : ∀ r s : R, star (r + s) = star r + star s

class StarRing (R : Type u) [NonUnitalNonAssocSemiring R] extends StarMul R where
  star_add : ∀ r s : R, star (r + s) = star r + star s

instance (priority := 100) StarRing.toStarAddMonoid {R : Type u} [NonUnitalNonAssocSemiring R]
    [StarRing R] : StarAddMonoid R where
  star_add := StarRing.star_add

class StarModule (R : Type u) (A : Type v) [Star R] [Star A] [SMul R A] : Prop where
  star_smul : ∀ (r : R) (a : A), star (r • a) = star r • star a

@[simp] theorem star_star [InvolutiveStar R] (r : R) : star (star r) = r :=
  InvolutiveStar.star_involutive r
theorem star_involutive [InvolutiveStar R] : Function.Involutive (star : R → R) :=
  InvolutiveStar.star_involutive
theorem star_add [AddMonoid R] [StarAddMonoid R] (r s : R) : star (r + s) = star r + star s :=
  StarAddMonoid.star_add r s
theorem star_mul [Mul R] [StarMul R] (r s : R) : star (r * s) = star s * star r :=
  StarMul.star_mul r s
theorem star_smul {A : Type v} [Star R] [Star A] [SMul R A] [StarModule R A] (r : R) (a : A) :
    star (r • a) = star r • star a := StarModule.star_smul r a
theorem star_zero [AddMonoid R] [StarAddMonoid R] : star (0 : R) = 0 := by
  calc star (0 : R) = star 0 + star (star 0) := by rw [star_star, add_zero]
    _ = star (0 + star 0) := (star_add _ _).symm
    _ = 0 := by rw [zero_add, star_star]

/-! ### Ring homomorphisms and algebras -/

structure OneHom (M : Type u) (N : Type v) [One M] [One N] where
  protected toFun : M → N
  protected map_one' : toFun 1 = 1

structure MulHom (M : Type u) (N : Type v) [Mul M] [Mul N] where
  protected toFun : M → N
  protected map_mul' : ∀ x y, toFun (x * y) = toFun x * toFun y

structure MonoidHom (M : Type u) (N : Type v) [MulOneClass M] [MulOneClass N]
  extends OneHom M N, MulHom M N

structure ZeroHom (M : Type u) (N : Type v) [Zero M] [Zero N] where
  protected toFun : M → N
  protected map_zero' : toFun 0 = 0

structure AddHom (M : Type u) (N : Type v) [Add M] [Add N] where
  protected toFun : M → N
  protected map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y

structure AddMonoidHom (M : Type u) (N : Type v) [AddZeroClass M] [AddZeroClass N]
  extends ZeroHom M N, AddHom M N

structure RingHom (α : Type u) (β : Type v) [NonAssocSemiring α] [NonAssocSemiring β]
  extends MonoidHom α β, AddMonoidHom α β

infixr:25 " →+* " => RingHom

instance {α : Type u} {β : Type v} [NonAssocSemiring α] [NonAssocSemiring β] :
    CoeFun (α →+* β) (fun _ => α → β) := ⟨fun f => f.toFun⟩

class Algebra (R : Type u) (A : Type v) [CommSemiring R] [Semiring A] extends SMul R A where
  algebraMap : R →+* A
  commutes' : ∀ r x, algebraMap r * x = x * algebraMap r
  smul_def' : ∀ r x, r • x = algebraMap r * x

end Algebra

/-! ### `Multiset`, `Finset`, `Fintype`, `Finite`, sums

`Multiset` is a quotient, so the solver needs the `Convertible` instance below (Mathlib:
`Mathlib/Data/Multiset/MapFold.lean`). `Finset` is a structure with a `nodup` proof field. -/

def Multiset (α : Type u) : Type u := Quotient (List.isSetoid α)

namespace Multiset
variable {α : Type u} {β : Type v}

def ofList (l : List α) : Multiset α := Quot.mk _ l

def map (f : α → β) (s : Multiset α) : Multiset β :=
  Quot.liftOn s (fun l => ofList (l.map f)) (fun _ _ p => Quot.sound (p.map f))

protected def Mem (s : Multiset α) (a : α) : Prop :=
  Quot.liftOn s (fun l => a ∈ l) (fun _ _ p => propext p.mem_iff)

instance : Membership α (Multiset α) := ⟨Multiset.Mem⟩

def Nodup (s : Multiset α) : Prop :=
  Quot.liftOn s List.Nodup (fun _ _ p => propext p.nodup_iff)

theorem mem_map {f : α → β} {b : β} {s : Multiset α} : b ∈ map f s ↔ ∃ a, a ∈ s ∧ f a = b :=
  Quot.inductionOn s fun _ => List.mem_map

theorem nodup_map_iff_of_injective {f : α → β} {s : Multiset α} (hf : Function.Injective f) :
    Nodup (map f s) ↔ Nodup s :=
  Quot.inductionOn s fun l => by
    show List.Nodup (l.map f) ↔ List.Nodup l
    simp only [List.Nodup, List.pairwise_map]
    exact ⟨fun h => h.imp fun h e => h (congrArg f e), fun h => h.imp fun h e => h (hf e)⟩

def sum [AddCommMonoid α] (s : Multiset α) : α :=
  Quot.liftOn s (fun l => l.foldr (· + ·) 0)
    (fun _ _ p => p.foldr_eq' (fun x _ y _ z => add_left_comm y x z) 0)

end Multiset

instance {α : Type u} {β : Type v} [Convertible α β] : Convertible (Multiset α) (Multiset β) :=
  ⟨Multiset.map Convertible.convert⟩


structure Finset (α : Type u) where
  val : Multiset α
  nodup : Multiset.Nodup val

instance {α : Type u} : Membership α (Finset α) := ⟨fun s a => a ∈ s.val⟩

@[simp] theorem Finset.mem_val {α : Type u} {a : α} {s : Finset α} : a ∈ s.val ↔ a ∈ s := Iff.rfl
@[simp] theorem Finset.mem_mk {α : Type u} {a : α} {s : Multiset α} {nd : s.Nodup} :
    a ∈ Finset.mk s nd ↔ a ∈ s := Iff.rfl

class Fintype (α : Type u) where
  elems : Finset α
  complete : ∀ x : α, x ∈ elems

class inductive Finite (α : Sort u) : Prop
  | intro {n : Nat} : α ≃ Fin n → Finite α

def Finset.univ {α : Type u} [Fintype α] : Finset α := Fintype.elems

def Finset.sum {ι : Type u} {β : Type v} [AddCommMonoid β] (s : Finset ι) (f : ι → β) : β :=
  (s.val.map f).sum

/-- `∑ j, f j` is the sum over all elements of a `Fintype`. -/
macro "∑ " x:ident ", " b:term:67 : term => `(Finset.sum Finset.univ fun $x => $b)

section Sums
variable {ι : Type u} {κ : Type u₁} {β : Type v}

private def lsum [AddCommMonoid β] (l : List β) : β := l.foldr (· + ·) 0

theorem Multiset.sum_map_add [AddCommMonoid β] (s : Multiset ι) (f g : ι → β) :
    (s.map fun i => f i + g i).sum = (s.map f).sum + (s.map g).sum :=
  Quot.inductionOn s fun l => by
    show lsum _ = lsum _ + lsum _
    induction l with
    | nil => simp [lsum]
    | cons a l ih =>
      simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢
      rw [ih, add_assoc, add_assoc, add_left_comm (g a)]

theorem Multiset.sum_map_zero [AddCommMonoid β] (s : Multiset ι) :
    (s.map fun _ => (0 : β)).sum = 0 :=
  Quot.inductionOn s fun l => by
    show lsum _ = _
    induction l with
    | nil => rfl
    | cons a l ih => simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢; rw [ih, add_zero]

theorem Multiset.mul_sum [NonUnitalNonAssocSemiring β] (s : Multiset ι) (a : β) (f : ι → β) :
    a * (s.map f).sum = (s.map fun i => a * f i).sum :=
  Quot.inductionOn s fun l => by
    show a * lsum _ = lsum _
    induction l with
    | nil => simp [lsum]
    | cons b l ih =>
      simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢; rw [mul_add, ih]

theorem Multiset.sum_mul [NonUnitalNonAssocSemiring β] (s : Multiset ι) (a : β) (f : ι → β) :
    (s.map f).sum * a = (s.map fun i => f i * a).sum :=
  Quot.inductionOn s fun l => by
    show lsum _ * a = lsum _
    induction l with
    | nil => simp [lsum]
    | cons b l ih =>
      simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢; rw [add_mul, ih]

theorem Multiset.sum_comm [AddCommMonoid β] (s : Multiset ι) (t : Multiset κ) (f : ι → κ → β) :
    (s.map fun i => (t.map fun j => f i j).sum).sum =
      (t.map fun j => (s.map fun i => f i j).sum).sum :=
  Quot.inductionOn s fun l => by
    induction l with
    | nil => exact (Multiset.sum_map_zero t).symm
    | cons a l ih =>
      show (t.map (f a)).sum + _ = (t.map fun j => f a j + _).sum
      rw [Multiset.sum_map_add]
      exact congrArg _ ih

theorem Multiset.star_sum [AddCommMonoid β] [StarAddMonoid β] (s : Multiset ι) (f : ι → β) :
    star (s.map f).sum = (s.map fun i => star (f i)).sum :=
  Quot.inductionOn s fun l => by
    show star (lsum _) = lsum _
    induction l with
    | nil => exact star_zero
    | cons b l ih =>
      simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢; rw [star_add, ih]

private theorem lsum_ite_not_mem [AddCommMonoid β] [DecidableEq ι] (i : ι) (f : ι → β) :
    ∀ l : List ι, i ∉ l → lsum (l.map fun j => if i = j then f j else 0) = 0
  | [], _ => rfl
  | b :: l, h => by
    simp only [lsum, List.map_cons, List.foldr_cons, List.mem_cons, not_or] at h ⊢
    rw [ite_eq_right h.1]; exact (zero_add _).trans (lsum_ite_not_mem i f l h.2)

theorem Multiset.sum_ite_eq [AddCommMonoid β] [DecidableEq ι] (s : Multiset ι) (i : ι)
    (f : ι → β) (hs : s.Nodup) (hi : i ∈ s) :
    (s.map fun j => if i = j then f j else 0).sum = f i := by
  induction s using Quot.inductionOn with
  | h l =>
  show lsum _ = _
  change List.Nodup l at hs
  change i ∈ l at hi
  induction l with
  | nil => simp at hi
  | cons b l ih =>
    rw [List.nodup_cons] at hs
    simp only [lsum, List.map_cons, List.foldr_cons] at ih ⊢
    by_cases h : i = b
    · subst h; rw [ite_eq_left rfl]
      exact (congrArg _ (lsum_ite_not_mem i f l hs.1)).trans (add_zero _)
    · rw [ite_eq_right h, zero_add]
      exact ih hs.2 ((List.mem_cons.1 hi).resolve_left h)

theorem Finset.sum_ite_eq [Fintype ι] [AddCommMonoid β] [DecidableEq ι] (i : ι) (f : ι → β) :
    (∑ j, if i = j then f j else 0) = f i :=
  Multiset.sum_ite_eq _ i f Fintype.elems.nodup (Fintype.complete i)

theorem Finset.sum_ite_eq' [Fintype ι] [AddCommMonoid β] [DecidableEq ι] (i : ι) (f : ι → β) :
    (∑ j, if j = i then f j else 0) = f i := by
  rw [← Finset.sum_ite_eq i f]
  exact congrArg (fun g => Finset.sum Finset.univ g)
    (funext fun j => by by_cases h : i = j <;> simp [h, Ne.symm])

/-- Decidability of `∀ a, p a` over a `Fintype` (Mathlib: `Fintype.decidableForallFintype`). -/
instance Fintype.decidableForallFintype [Fintype ι] (p : ι → Prop) [DecidablePred p] :
    Decidable (∀ a, p a) :=
  have : ∀ s : Multiset ι, (∀ a, a ∈ s) → Decidable (∀ a, p a) := fun s =>
    Quot.recOnSubsingleton s fun l hl =>
      decidable_of_iff (∀ a ∈ l, p a) ⟨fun h a => h a (hl a), fun h a _ => h a⟩
  this Fintype.elems.val Fintype.complete

end Sums


/-! ### Instances for function types (Mathlib: `Pi.*`) -/

namespace Pi
variable {ι : Type u} {β : Type v} {R : Type w} {S : Type u₁}

instance instAdd [Add β] : Add (ι → β) := ⟨fun f g i => f i + g i⟩
instance instZero [Zero β] : Zero (ι → β) := ⟨fun _ => 0⟩
instance instNeg [Neg β] : Neg (ι → β) := ⟨fun f i => -f i⟩
instance instSub [Sub β] : Sub (ι → β) := ⟨fun f g i => f i - g i⟩
instance instSMul [SMul R β] : SMul R (ι → β) := ⟨fun r f i => r • f i⟩

instance addSemigroup [AddSemigroup β] : AddSemigroup (ι → β) where
  add_assoc _ _ _ := funext fun _ => add_assoc ..
instance addCommSemigroup [AddCommSemigroup β] : AddCommSemigroup (ι → β) where
  add_comm _ _ := funext fun _ => add_comm ..
instance addZeroClass [AddZeroClass β] : AddZeroClass (ι → β) where
  zero_add _ := funext fun _ => zero_add _
  add_zero _ := funext fun _ => add_zero _
instance addMonoid [AddMonoid β] : AddMonoid (ι → β) :=
  { addSemigroup, addZeroClass with
    nsmul := fun n x i => n • x i
    nsmul_zero := by intros; exact funext fun _ => AddMonoid.nsmul_zero _
    nsmul_succ := by intros; exact funext fun _ => AddMonoid.nsmul_succ .. }
instance addCommMonoid [AddCommMonoid β] : AddCommMonoid (ι → β) where
  add_comm _ _ := funext fun _ => add_comm ..
instance subNegMonoid [SubNegMonoid β] : SubNegMonoid (ι → β) where
  zsmul := fun z x i => z • x i
  sub_eq_add_neg := by intros; exact funext fun _ => sub_eq_add_neg ..
  zsmul_zero' := by intros; exact funext fun _ => SubNegMonoid.zsmul_zero' _
  zsmul_succ' := by intros; exact funext fun _ => SubNegMonoid.zsmul_succ' ..
  zsmul_neg' := by intros; exact funext fun _ => SubNegMonoid.zsmul_neg' ..
instance addGroup [AddGroup β] : AddGroup (ι → β) where
  neg_add_cancel _ := funext fun _ => neg_add_cancel _
instance addCommGroup [AddCommGroup β] : AddCommGroup (ι → β) where
  add_comm _ _ := funext fun _ => add_comm ..

instance unique [Unique β] : Unique (ι → β) where
  default := fun _ => default
  uniq f := funext fun i => Unique.uniq _ (f i)

theorem nontrivial [Nonempty ι] [Nontrivial β] : Nontrivial (ι → β) :=
  let ⟨x, y, h⟩ := Nontrivial.exists_pair_ne (α := β)
  let ⟨i⟩ := ‹Nonempty ι›
  ⟨⟨fun _ => x, fun _ => y, fun e => h (congrFun e i)⟩⟩

instance smulCommClass [SMul R β] [SMul S β] [SMulCommClass R S β] : SMulCommClass R S (ι → β) :=
  ⟨fun _ _ _ => funext fun _ => SMulCommClass.smul_comm ..⟩
instance isScalarTower [SMul R S] [SMul R β] [SMul S β] [IsScalarTower R S β] :
    IsScalarTower R S (ι → β) :=
  ⟨fun _ _ _ => funext fun _ => IsScalarTower.smul_assoc ..⟩
instance isCentralScalar [SMul R β] [SMul Rᵐᵒᵖ β] [IsCentralScalar R β] :
    IsCentralScalar R (ι → β) :=
  ⟨fun _ _ => funext fun _ => IsCentralScalar.op_smul_eq_smul ..⟩

instance mulAction [Monoid R] [MulAction R β] : MulAction R (ι → β) where
  mul_smul _ _ _ := funext fun _ => SemigroupAction.mul_smul ..
  one_smul _ := funext fun _ => MulAction.one_smul _
instance distribMulAction [Monoid R] [AddMonoid β] [DistribMulAction R β] :
    DistribMulAction R (ι → β) where
  smul_zero _ := funext fun _ => DistribMulAction.smul_zero _
  smul_add _ _ _ := funext fun _ => DistribMulAction.smul_add ..
instance module [Semiring R] [AddCommMonoid β] [Module R β] : Module R (ι → β) where
  add_smul _ _ _ := funext fun _ => Module.add_smul ..
  zero_smul _ := funext fun _ => Module.zero_smul _

instance decidableEq [Fintype ι] [DecidableEq β] : DecidableEq (ι → β) := fun f g =>
  decidable_of_iff (∀ i, f i = g i) ⟨funext, fun h _ => h ▸ rfl⟩

end Pi

/-! ### Matrices (Mathlib: `Mathlib/LinearAlgebra/Matrix/Defs.lean` and the files after it) -/

def Matrix (m : Type u) (n : Type u') (α : Type v) : Type max u u' v := m → n → α

namespace Matrix
universe u'' in
variable {l : Type u''} {m : Type u} {n : Type u'} {o : Type u₂} {α : Type v} {R : Type w}
  {S : Type u₁}

instance inhabited [Inhabited α] : Inhabited (Matrix m n α) :=
  inferInstanceAs <| Inhabited (m → n → α)
instance add [Add α] : Add (Matrix m n α) :=
  inferInstanceAs <| Add (m → n → α)
instance smul [SMul R α] : SMul R (Matrix m n α) where
  smul a b := fun i => a • b i
instance addSemigroup [AddSemigroup α] : AddSemigroup (Matrix m n α) :=
  inferInstanceAs <| AddSemigroup (m → n → α)
instance addCommSemigroup [AddCommSemigroup α] : AddCommSemigroup (Matrix m n α) :=
  inferInstanceAs <| AddCommSemigroup (m → n → α)
instance zero [Zero α] : Zero (Matrix m n α) :=
  inferInstanceAs <| Zero (m → n → α)
instance addZeroClass [AddZeroClass α] : AddZeroClass (Matrix m n α) :=
  inferInstanceAs <| AddZeroClass (m → n → α)
instance addMonoid [AddMonoid α] : AddMonoid (Matrix m n α) :=
  inferInstanceAs <| AddMonoid (m → n → α)
instance addCommMonoid [AddCommMonoid α] : AddCommMonoid (Matrix m n α) :=
  inferInstanceAs <| AddCommMonoid (m → n → α)
instance neg [Neg α] : Neg (Matrix m n α) :=
  inferInstanceAs <| Neg (m → n → α)
instance sub [Sub α] : Sub (Matrix m n α) :=
  inferInstanceAs <| Sub (m → n → α)
instance addGroup [AddGroup α] : AddGroup (Matrix m n α) :=
  inferInstanceAs <| AddGroup (m → n → α)
instance addCommGroup [AddCommGroup α] : AddCommGroup (Matrix m n α) :=
  inferInstanceAs <| AddCommGroup (m → n → α)
instance unique [Unique α] : Unique (Matrix m n α) :=
  inferInstanceAs <| Unique (m → n → α)
instance subsingleton [Subsingleton α] : Subsingleton (Matrix m n α) :=
  inferInstanceAs <| Subsingleton <| m → n → α
instance nonempty [Nonempty m] [Nonempty n] [Nontrivial α] : Nontrivial (Matrix m n α) :=
  have : Nontrivial (n → α) := Pi.nontrivial
  Pi.nontrivial
instance smulCommClass [SMul R α] [SMul S α] [SMulCommClass R S α] :
    SMulCommClass R S (Matrix m n α) :=
  Pi.smulCommClass
instance isScalarTower [SMul R S] [SMul R α] [SMul S α] [IsScalarTower R S α] :
    IsScalarTower R S (Matrix m n α) :=
  Pi.isScalarTower
instance isCentralScalar [SMul R α] [SMul Rᵐᵒᵖ α] [IsCentralScalar R α] :
    IsCentralScalar R (Matrix m n α) :=
  Pi.isCentralScalar
instance mulAction [Monoid R] [MulAction R α] : MulAction R (Matrix m n α) :=
  inferInstanceAs <| MulAction R (m → n → α)
instance distribMulAction [Monoid R] [AddMonoid α] [DistribMulAction R α] :
    DistribMulAction R (Matrix m n α) :=
  inferInstanceAs <| DistribMulAction R (m → n → α)
instance module [Semiring R] [AddCommMonoid α] [Module R α] : Module R (Matrix m n α) :=
  inferInstanceAs <| Module R (m → n → α)
instance decidableEq [DecidableEq α] [Fintype m] [Fintype n] : DecidableEq (Matrix m n α) :=
  inferInstanceAs <| DecidableEq (m → n → α)

/-! #### Multiplication, `1`, casts (Mathlib: `Matrix/Mul.lean`, `Matrix/Diagonal.lean`) -/

def dotProduct [Fintype m] [Mul α] [AddCommMonoid α] (v w : m → α) : α := ∑ i, v i * w i

instance instHMul [Fintype m] [Mul α] [AddCommMonoid α] :
    HMul (Matrix l m α) (Matrix m n α) (Matrix l n α) where
  hMul M N := fun i k => dotProduct (fun j => M i j) fun j => N j k

instance [Fintype n] [Mul α] [AddCommMonoid α] : Mul (Matrix n n α) where
  mul M N := M * N

theorem mul_apply [Fintype m] [Mul α] [AddCommMonoid α] {M : Matrix l m α} {N : Matrix m n α}
    {i k} : (M * N) i k = ∑ j, M i j * N j k := rfl

def diagonal [DecidableEq n] [Zero α] (d : n → α) : Matrix n n α := fun i j =>
  if i = j then d i else 0

instance one [DecidableEq n] [Zero α] [One α] : One (Matrix n n α) := ⟨diagonal fun _ => 1⟩

theorem one_apply [DecidableEq n] [Zero α] [One α] {i j : n} :
    (1 : Matrix n n α) i j = if i = j then 1 else 0 := rfl

instance instNatCast [DecidableEq n] [Zero α] [NatCast α] : NatCast (Matrix n n α) :=
  ⟨fun k => diagonal fun _ => k⟩
instance instIntCast [DecidableEq n] [Zero α] [IntCast α] : IntCast (Matrix n n α) :=
  ⟨fun k => diagonal fun _ => k⟩

theorem diagonal_add [DecidableEq n] [AddZeroClass α] (d₁ d₂ : n → α) :
    diagonal d₁ + diagonal d₂ = diagonal fun i => d₁ i + d₂ i :=
  funext fun i => funext fun j => by
    show (if i = j then d₁ i else 0) + (if i = j then d₂ i else 0) = if i = j then d₁ i + d₂ i else 0
    by_cases h : i = j <;> simp [h]

theorem diagonal_neg [DecidableEq n] [AddGroup α] (d : n → α) :
    -diagonal d = diagonal fun i => -d i :=
  funext fun i => funext fun j => by
    show -(if i = j then d i else 0) = if i = j then -d i else 0
    by_cases h : i = j
    · simp [h]
    · simp only [h, ite_false]
      have := neg_add_cancel (0 : α)
      rw [add_zero] at this
      exact this

instance instAddMonoidWithOne [DecidableEq n] [AddMonoidWithOne α] :
    AddMonoidWithOne (Matrix n n α) where
  natCast_zero := funext fun i => funext fun j => by
    have h0 : ((0 : Nat) : α) = 0 := AddMonoidWithOne.natCast_zero
    show (if i = j then ((0 : Nat) : α) else 0) = 0
    rw [h0]; split <;> rfl
  natCast_succ k := by
    show diagonal (fun _ => ((k + 1 : Nat) : α)) = diagonal (fun _ => (k : α)) + diagonal fun _ => 1
    rw [diagonal_add]
    exact congrArg diagonal (funext fun _ => AddMonoidWithOne.natCast_succ k)

instance instAddGroupWithOne [DecidableEq n] [AddGroupWithOne α] :
    AddGroupWithOne (Matrix n n α) := { addGroup, instAddMonoidWithOne with
  intCast_ofNat k := congrArg diagonal (funext fun _ => AddGroupWithOne.intCast_ofNat k)
  intCast_negSucc k := by
    show diagonal (fun _ => ((Int.negSucc k : Int) : α)) = -diagonal fun _ => ((k + 1 : Nat) : α)
    rw [diagonal_neg]
    exact congrArg diagonal (funext fun _ => AddGroupWithOne.intCast_negSucc k) }

instance instAddCommMonoidWithOne [DecidableEq n] [AddCommMonoidWithOne α] :
    AddCommMonoidWithOne (Matrix n n α) := { addCommMonoid, instAddMonoidWithOne with }

instance instAddCommGroupWithOne [DecidableEq n] [AddCommGroupWithOne α] :
    AddCommGroupWithOne (Matrix n n α) := { addCommGroup, instAddGroupWithOne with }

theorem _root_.Mini.Finset.sum_congr' {ι : Type u} {β : Type v} [AddCommMonoid β] {s : Finset ι}
    {f g : ι → β} (h : ∀ i, f i = g i) : s.sum f = s.sum g :=
  congrArg s.sum (funext h)

section Semiring
variable [Fintype n] [NonUnitalNonAssocSemiring α]

theorem mul_add' (L M N : Matrix n n α) : L * (M + N) = L * M + L * N :=
  funext fun i => funext fun k => by
    show ∑ j, L i j * (M j k + N j k) = (∑ j, L i j * M j k) + ∑ j, L i j * N j k
    exact (Finset.sum_congr' fun j => mul_add ..).trans (Multiset.sum_map_add ..)

theorem add_mul' (L M N : Matrix n n α) : (L + M) * N = L * N + M * N :=
  funext fun i => funext fun k => by
    show ∑ j, (L i j + M i j) * N j k = (∑ j, L i j * N j k) + ∑ j, M i j * N j k
    exact (Finset.sum_congr' fun j => add_mul ..).trans (Multiset.sum_map_add ..)

theorem zero_mul' (M : Matrix n n α) : 0 * M = 0 :=
  funext fun i => funext fun k => by
    show ∑ j, (0 : α) * M j k = 0
    exact (Finset.sum_congr' fun j => zero_mul _).trans (Multiset.sum_map_zero _)

theorem mul_zero' (M : Matrix n n α) : M * 0 = 0 :=
  funext fun i => funext fun k => by
    show ∑ j, M i j * (0 : α) = 0
    exact (Finset.sum_congr' fun j => mul_zero _).trans (Multiset.sum_map_zero _)

instance nonUnitalNonAssocSemiring : NonUnitalNonAssocSemiring (Matrix n n α) :=
  { Matrix.addCommMonoid with
    mul_zero := mul_zero'
    zero_mul := zero_mul'
    left_distrib := mul_add'
    right_distrib := add_mul' }

end Semiring

theorem mul_assoc' {α : Type v} [Fintype n] [NonUnitalSemiring α] (L M N : Matrix n n α) :
    L * M * N = L * (M * N) :=
  funext fun i => funext fun k => by
    show ∑ j, (∑ j', L i j' * M j' j) * N j k = ∑ j', L i j' * ∑ j, M j' j * N j k
    refine (Finset.sum_congr' fun j => (Multiset.sum_mul ..).trans
      (Finset.sum_congr' fun j' => mul_assoc ..)).trans ?_
    refine Eq.trans ?_ (Finset.sum_congr' fun j' => (Multiset.mul_sum ..).symm)
    exact Multiset.sum_comm ..

instance nonUnitalSemiring [Fintype n] [NonUnitalSemiring α] : NonUnitalSemiring (Matrix n n α) :=
  { nonUnitalNonAssocSemiring with mul_assoc := mul_assoc' }

theorem one_mul' [Fintype n] [DecidableEq n] [NonAssocSemiring α] (M : Matrix n n α) :
    1 * M = M :=
  funext fun i => funext fun k => by
    show (∑ j, (if i = j then (1 : α) else 0) * M j k) = M i k
    have : ∀ j, (if i = j then (1 : α) else 0) * M j k = if i = j then M j k else 0 := fun j => by
      by_cases h : i = j <;> simp [h]
    exact (Finset.sum_congr' this).trans (Finset.sum_ite_eq ..)

theorem mul_one' [Fintype n] [DecidableEq n] [NonAssocSemiring α] (M : Matrix n n α) :
    M * 1 = M :=
  funext fun i => funext fun k => by
    show (∑ j, M i j * if j = k then (1 : α) else 0) = M i k
    have : ∀ j, (M i j * if j = k then (1 : α) else 0) = if j = k then M i j else 0 := fun j => by
      by_cases h : j = k <;> simp [h]
    exact (Finset.sum_congr' this).trans (Finset.sum_ite_eq' ..)

instance nonAssocSemiring [Fintype n] [DecidableEq n] [NonAssocSemiring α] :
    NonAssocSemiring (Matrix n n α) :=
  { nonUnitalNonAssocSemiring, instAddCommMonoidWithOne with
    one_mul := one_mul'
    mul_one := mul_one' }

instance semiring [Fintype n] [DecidableEq n] [Semiring α] : Semiring (Matrix n n α) :=
  { nonUnitalSemiring, nonAssocSemiring with }

instance nonUnitalNonAssocRing [Fintype n] [NonUnitalNonAssocRing α] :
    NonUnitalNonAssocRing (Matrix n n α) :=
  { nonUnitalNonAssocSemiring, addCommGroup with }

instance nonUnitalRing [Fintype n] [NonUnitalRing α] : NonUnitalRing (Matrix n n α) :=
  { nonUnitalSemiring, addCommGroup with }

instance nonAssocRing [Fintype n] [DecidableEq n] [NonAssocRing α] : NonAssocRing (Matrix n n α) :=
  { nonAssocSemiring, instAddCommGroupWithOne with }

instance instRing [Fintype n] [DecidableEq n] [Ring α] : Ring (Matrix n n α) :=
  { semiring, instAddCommGroupWithOne with }

/-! #### Star structures (Mathlib: `Matrix/ConjTranspose.lean`) -/

def conjTranspose [Star α] (M : Matrix m n α) : Matrix n m α := fun i j => star (M j i)

instance [Star α] : Star (Matrix n n α) where star := conjTranspose

instance [InvolutiveStar α] : InvolutiveStar (Matrix n n α) where
  star_involutive _ := funext fun _ => funext fun _ => star_star _

instance [AddMonoid α] [StarAddMonoid α] : StarAddMonoid (Matrix n n α) where
  star_add _ _ := funext fun _ => funext fun _ => star_add ..

instance [Star R] [Star α] [SMul R α] [StarModule R α] : StarModule R (Matrix n n α) where
  star_smul _ _ := funext fun _ => funext fun _ => star_smul ..

instance [Fintype n] [NonUnitalNonAssocSemiring α] [StarRing α] : StarRing (Matrix n n α) where
  star_add _ _ := funext fun _ => funext fun _ => star_add ..
  star_mul M N := funext fun i => funext fun k => by
    show star (∑ j, M k j * N j i) = ∑ j, star (N j i) * star (M k j)
    exact (Multiset.star_sum ..).trans (Finset.sum_congr' fun j => star_mul ..)

/-! #### The algebra structure (Mathlib: `Matrix/Basic.lean`) -/

section Algebra
variable [Fintype n] [DecidableEq n] [CommSemiring R] [Semiring α] [Algebra R α]

theorem diagonal_mul (d : n → α) (M : Matrix n n α) (i k : n) :
    (diagonal d * M : Matrix n n α) i k = d i * M i k := by
  show (∑ j, (if i = j then d i else 0) * M j k) = d i * M i k
  have : ∀ j, (if i = j then d i else 0) * M j k = if i = j then d i * M j k else 0 := fun j => by
    by_cases h : i = j <;> simp [h]
  exact (Finset.sum_congr' this).trans (Finset.sum_ite_eq i (fun j => d i * M j k))

theorem mul_diagonal (d : n → α) (M : Matrix n n α) (i k : n) :
    (M * diagonal d : Matrix n n α) i k = M i k * d k := by
  show (∑ j, M i j * if j = k then d j else 0) = M i k * d k
  have : ∀ j, (M i j * if j = k then d j else 0) = if j = k then M i j * d j else 0 := fun j => by
    by_cases h : j = k <;> simp [h]
  exact (Finset.sum_congr' this).trans (Finset.sum_ite_eq' k (fun j => M i j * d j))

def algebraMapAux : R →+* Matrix n n α where
  toFun r := diagonal fun _ => Algebra.algebraMap (R := R) (A := α) r
  map_one' := congrArg diagonal (funext fun _ => (Algebra.algebraMap (A := α)).map_one')
  map_mul' a b := funext fun i => funext fun k => by
    rw [diagonal_mul]
    show (if i = k then _ else 0) = _ * (if i = k then _ else 0)
    by_cases h : i = k <;> simp [h, (Algebra.algebraMap (A := α)).map_mul']
  map_zero' := funext fun i => funext fun j => by
    show (if i = j then Algebra.algebraMap (A := α) 0 else 0) = 0
    rw [(Algebra.algebraMap (A := α)).map_zero']; split <;> rfl
  map_add' a b := by
    show diagonal _ = diagonal _ + diagonal _
    rw [diagonal_add]
    exact congrArg diagonal (funext fun _ => (Algebra.algebraMap (A := α)).map_add' a b)

instance instAlgebra : Algebra R (Matrix n n α) where
  smul r M := r • M
  algebraMap := algebraMapAux
  commutes' r M := funext fun i => funext fun k => by
    show (diagonal _ * M : Matrix n n α) i k = (M * diagonal _ : Matrix n n α) i k
    rw [diagonal_mul, mul_diagonal]
    exact Algebra.commutes' r (M i k)
  smul_def' r M := funext fun i => funext fun k => by
    show r • M i k = (diagonal _ * M : Matrix n n α) i k
    rw [diagonal_mul]
    exact Algebra.smul_def' r (M i k)

end Algebra

end Matrix

/-! ### Sets and filters

`Set` is a plain one-field structure, as in Mathlib (`Mathlib/Data/Set/Defs.lean`). -/

structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

namespace Set
variable {α : Type u} {β : Type v}

instance : Membership α (Set α) := ⟨Set.Mem⟩
instance : HasSubset (Set α) := ⟨fun s t => ∀ ⦃a⦄, a ∈ s → a ∈ t⟩
instance : Inter (Set α) := ⟨fun s t => ofPred fun a => a ∈ s ∧ a ∈ t⟩

def univ : Set α := ofPred fun _ => True
def compl (s : Set α) : Set α := ofPred fun a => a ∉ s
def sUnion (S : Set (Set α)) : Set α := ofPred fun a => ∃ t, t ∈ S ∧ a ∈ t
def preimage (f : α → β) (s : Set β) : Set α := ofPred fun a => f a ∈ s

theorem ext {s t : Set α} (h : ∀ a, a ∈ s ↔ a ∈ t) : s = t := by
  cases s; cases t; exact congrArg ofPred (funext fun a => propext (h a))

end Set

prefix:110 "⋃₀ " => Set.sUnion
infixl:80 " ⁻¹' " => Set.preimage

def Disjoint {α : Type u} (s t : Set α) : Prop := ∀ ⦃a⦄, a ∈ s → a ∈ t → False

def Pairwise {α : Type u} (r : α → α → Prop) : Prop := ∀ ⦃i j⦄, i ≠ j → r i j

structure Filter (α : Type u) where
  sets : Set (Set α)
  univ_sets : Set.univ ∈ sets
  sets_of_superset {x y} : x ∈ sets → x ⊆ y → y ∈ sets
  inter_sets {x y} : x ∈ sets → y ∈ sets → x ∩ y ∈ sets

namespace Filter
variable {α : Type u} {β : Type v}

instance : Membership (Set α) (Filter α) := ⟨fun f s => s ∈ f.sets⟩
instance : LE (Filter α) := ⟨fun f g => ∀ ⦃s⦄, s ∈ g → s ∈ f⟩

theorem ext {f g : Filter α} (h : ∀ s, s ∈ f ↔ s ∈ g) : f = g := by
  cases f; cases g
  have : _ = _ := Set.ext h
  subst this; rfl

def comap (m : α → β) (f : Filter β) : Filter α where
  sets := Set.ofPred fun s => ∃ t, t ∈ f ∧ m ⁻¹' t ⊆ s
  univ_sets := ⟨Set.univ, f.univ_sets, fun _ _ => trivial⟩
  sets_of_superset := fun ⟨t, ht, hts⟩ hst => ⟨t, ht, fun _ ha => hst (hts ha)⟩
  inter_sets := fun ⟨t, ht, hts⟩ ⟨t', ht', hts'⟩ =>
    ⟨t ∩ t', f.inter_sets ht ht', fun _ ha => ⟨hts ha.1, hts' ha.2⟩⟩

theorem comap_id {f : Filter α} : comap id f = f :=
  ext fun s => ⟨fun ⟨_, ht, hts⟩ => f.sets_of_superset ht hts, fun hs => ⟨s, hs, fun _ ha => ha⟩⟩

/-- The filter of sets with a finite complement. -/
def cofinite : Filter α where
  sets := Set.ofPred fun s => ∃ l : List α, ∀ a, a ∉ s → a ∈ l
  univ_sets := ⟨[], fun _ h => absurd trivial h⟩
  sets_of_superset := fun ⟨l, hl⟩ hst => ⟨l, fun a ha => hl a fun h => ha (hst h)⟩
  inter_sets := fun ⟨l, hl⟩ ⟨l', hl'⟩ => ⟨l ++ l', fun a ha => by
    refine List.mem_append.2 (Classical.byCases (p := a ∈ _) (fun h => .inr (hl' a fun h' => ?_))
      (fun h => .inl (hl a h)))
    exact ha ⟨h, h'⟩⟩

end Filter

/-! ### Topological spaces -/

class TopologicalSpace (X : Type u) where
  protected IsOpen : Set X → Prop
  protected isOpen_univ : IsOpen Set.univ
  protected isOpen_inter : ∀ s t, IsOpen s → IsOpen t → IsOpen (s ∩ t)
  protected isOpen_sUnion : ∀ s, (∀ t ∈ s, IsOpen t) → IsOpen (⋃₀ s)

section Topology
variable {X : Type u} {Y : Type v} {ι : Type w}

def IsOpen [TopologicalSpace X] (s : Set X) : Prop := TopologicalSpace.IsOpen s
def IsClosed [TopologicalSpace X] (s : Set X) : Prop := IsOpen s.compl

structure Continuous [TopologicalSpace X] [TopologicalSpace Y] (f : X → Y) : Prop where
  isOpen_preimage : ∀ s, IsOpen s → IsOpen (f ⁻¹' s)

theorem continuous_id [TopologicalSpace X] : Continuous (id : X → X) :=
  ⟨fun _ h => h⟩

/-- The neighborhood filter. -/
def nhds [TopologicalSpace X] (x : X) : Filter X where
  sets := Set.ofPred fun s => ∃ u, IsOpen u ∧ x ∈ u ∧ u ⊆ s
  univ_sets := ⟨Set.univ, TopologicalSpace.isOpen_univ, trivial, fun _ h => h⟩
  sets_of_superset := fun ⟨u, hu, hx, hus⟩ hst => ⟨u, hu, hx, fun _ h => hst (hus h)⟩
  inter_sets := fun ⟨u, hu, hx, hus⟩ ⟨v, hv, hx', hvs⟩ =>
    ⟨u ∩ v, TopologicalSpace.isOpen_inter _ _ hu hv, ⟨hx, hx'⟩,
      fun _ h => ⟨hus h.1, hvs h.2⟩⟩

scoped notation "𝓝" => nhds

instance instTopologicalSpaceProd [TopologicalSpace X] [TopologicalSpace Y] :
    TopologicalSpace (X × Y) where
  IsOpen s := ∀ p ∈ s, ∃ u v, IsOpen u ∧ IsOpen v ∧ p.1 ∈ u ∧ p.2 ∈ v ∧
    ∀ q : X × Y, q.1 ∈ u → q.2 ∈ v → q ∈ s
  isOpen_univ _ _ := ⟨Set.univ, Set.univ, TopologicalSpace.isOpen_univ,
    TopologicalSpace.isOpen_univ, trivial, trivial, fun _ _ _ => trivial⟩
  isOpen_inter s t hs ht p hp := by
    obtain ⟨u, v, hu, hv, h1, h2, h⟩ := hs p hp.1
    obtain ⟨u', v', hu', hv', h1', h2', h'⟩ := ht p hp.2
    exact ⟨u ∩ u', v ∩ v', TopologicalSpace.isOpen_inter _ _ hu hu',
      TopologicalSpace.isOpen_inter _ _ hv hv', ⟨h1, h1'⟩, ⟨h2, h2'⟩,
      fun q hq1 hq2 => ⟨h q hq1.1 hq2.1, h' q hq1.2 hq2.2⟩⟩
  isOpen_sUnion S hS p := fun ⟨t, ht, hp⟩ => by
    obtain ⟨u, v, hu, hv, h1, h2, h⟩ := hS t ht p hp
    exact ⟨u, v, hu, hv, h1, h2, fun q hq1 hq2 => ⟨t, ht, h q hq1 hq2⟩⟩

/-- A product topology on a function type (a box topology, which is the product topology for a
finite index type). -/
instance Pi.topologicalSpace {β : Type v} [TopologicalSpace β] : TopologicalSpace (ι → β) where
  IsOpen s := ∀ f ∈ s, ∃ u : ι → Set β, (∀ i, IsOpen (u i) ∧ f i ∈ u i) ∧
    ∀ g : ι → β, (∀ i, g i ∈ u i) → g ∈ s
  isOpen_univ _ _ := ⟨fun _ => Set.univ, fun _ => ⟨TopologicalSpace.isOpen_univ, trivial⟩,
    fun _ _ => trivial⟩
  isOpen_inter s t hs ht f hf := by
    obtain ⟨u, hu, h⟩ := hs f hf.1
    obtain ⟨u', hu', h'⟩ := ht f hf.2
    exact ⟨fun i => u i ∩ u' i, fun i => ⟨TopologicalSpace.isOpen_inter _ _ (hu i).1 (hu' i).1,
      ⟨(hu i).2, (hu' i).2⟩⟩, fun g hg => ⟨h g fun i => (hg i).1, h' g fun i => (hg i).2⟩⟩
  isOpen_sUnion S hS f := fun ⟨t, ht, hf⟩ => by
    obtain ⟨u, hu, h⟩ := hS t ht f hf
    exact ⟨u, hu, fun g hg => ⟨t, ht, h g hg⟩⟩

/-! ### Mixins over a topology -/

class T2Space (X : Type u) [TopologicalSpace X] : Prop where
  t2 : Pairwise fun x y : X => ∃ u v : Set X, IsOpen u ∧ IsOpen v ∧ x ∈ u ∧ y ∈ v ∧ Disjoint u v

def Inseparable [TopologicalSpace X] (x y : X) : Prop := 𝓝 x = 𝓝 y

class T0Space (X : Type u) [TopologicalSpace X] : Prop where
  t0 : ∀ ⦃x y : X⦄, Inseparable x y → x = y

class RegularSpace (X : Type u) [TopologicalSpace X] : Prop where
  regular : ∀ {s : Set X} {a}, IsClosed s → a ∉ s →
    ∃ u v : Set X, IsOpen u ∧ IsOpen v ∧ s ⊆ u ∧ a ∈ v ∧ Disjoint u v

class T3Space (X : Type u) [TopologicalSpace X] : Prop extends T0Space X, RegularSpace X

class ContinuousAdd (M : Type u) [TopologicalSpace M] [Add M] : Prop where
  continuous_add : Continuous fun p : M × M => p.1 + p.2

class ContinuousNeg (G : Type u) [TopologicalSpace G] [Neg G] : Prop where
  continuous_neg : Continuous fun a : G => -a

class IsTopologicalAddGroup (G : Type u) [TopologicalSpace G] [AddGroup G] : Prop
    extends ContinuousAdd G, ContinuousNeg G

class ContinuousSMul (M : Type u) (X : Type v) [SMul M X] [TopologicalSpace M] [TopologicalSpace X] :
    Prop where
  continuous_smul : Continuous fun p : M × X => p.1 • p.2

class ContinuousConstSMul (Γ : Type u) (T : Type v) [TopologicalSpace T] [SMul Γ T] : Prop where
  continuous_const_smul : ∀ γ : Γ, Continuous fun x : T => γ • x

end Topology

/-! ### Uniform spaces and bornologies -/

class UniformSpace (α : Type u) extends TopologicalSpace α where
  protected uniformity : Filter (α × α)
  protected refl : ∀ s ∈ uniformity, ∀ x, (x, x) ∈ s
  protected symm : ∀ s ∈ uniformity, Set.ofPred (fun p : α × α => (p.2, p.1) ∈ s) ∈ uniformity

section Uniform
variable {α : Type u} {β : Type v} {ι : Type w}

def uniformity (α : Type u) [UniformSpace α] : Filter (α × α) := UniformSpace.uniformity

scoped notation "𝓤" => uniformity

/-- The uniformity of the product (Mathlib: `instUniformSpaceProd`). -/
instance instUniformSpaceProd [UniformSpace α] [UniformSpace β] : UniformSpace (α × β) where
  uniformity := {
    sets := Set.ofPred fun s => ∃ u ∈ 𝓤 α, ∃ v ∈ 𝓤 β,
      ∀ p q : α × β, (p.1, q.1) ∈ u → (p.2, q.2) ∈ v → (p, q) ∈ s
    univ_sets := ⟨_, (𝓤 α).univ_sets, _, (𝓤 β).univ_sets, fun _ _ _ _ => trivial⟩
    sets_of_superset := fun ⟨u, hu, v, hv, h⟩ hst =>
      ⟨u, hu, v, hv, fun p q h1 h2 => hst (h p q h1 h2)⟩
    inter_sets := fun ⟨u, hu, v, hv, h⟩ ⟨u', hu', v', hv', h'⟩ =>
      ⟨u ∩ u', (𝓤 α).inter_sets hu hu', v ∩ v', (𝓤 β).inter_sets hv hv',
        fun p q h1 h2 => ⟨h p q h1.1 h2.1, h' p q h1.2 h2.2⟩⟩ }
  refl := fun _ ⟨u, hu, v, hv, h⟩ x =>
    h x x (UniformSpace.refl u hu x.1) (UniformSpace.refl v hv x.2)
  symm := fun _ ⟨u, hu, v, hv, h⟩ =>
    ⟨_, UniformSpace.symm u hu, _, UniformSpace.symm v hv, fun p q h1 h2 => h q p h1 h2⟩

/-- The uniformity of a function type, with the topology `Pi.topologicalSpace` (Mathlib:
`Pi.uniformSpace`, built with `UniformSpace.ofCoreEq` so that the topology is the Pi topology). -/
instance Pi.uniformSpace [UniformSpace β] : UniformSpace (ι → β) where
  toTopologicalSpace := Pi.topologicalSpace
  uniformity := {
    sets := Set.ofPred fun s => ∃ u : ι → Set (β × β), (∀ i, u i ∈ 𝓤 β) ∧
      ∀ f g : ι → β, (∀ i, (f i, g i) ∈ u i) → (f, g) ∈ s
    univ_sets := ⟨fun _ => Set.univ, fun _ => (𝓤 β).univ_sets, fun _ _ _ => trivial⟩
    sets_of_superset := fun ⟨u, hu, h⟩ hst => ⟨u, hu, fun f g hfg => hst (h f g hfg)⟩
    inter_sets := fun ⟨u, hu, h⟩ ⟨u', hu', h'⟩ =>
      ⟨fun i => u i ∩ u' i, fun i => (𝓤 β).inter_sets (hu i) (hu' i),
        fun f g hfg => ⟨h f g fun i => (hfg i).1, h' f g fun i => (hfg i).2⟩⟩ }
  refl := fun _ ⟨_, hu, h⟩ f => h f f fun i => UniformSpace.refl _ (hu i) (f i)
  symm := fun _ ⟨_, hu, h⟩ =>
    ⟨_, fun i => UniformSpace.symm _ (hu i), fun f g hfg => h g f hfg⟩

def UniformContinuous [UniformSpace α] [UniformSpace β] (f : α → β) : Prop :=
  ∀ s ∈ 𝓤 β, Set.ofPred (fun p : α × α => (f p.1, f p.2) ∈ s) ∈ 𝓤 α

structure IsUniformInducing [UniformSpace α] [UniformSpace β] (f : α → β) : Prop where
  comap_uniformity : Filter.comap (fun x : α × α => (f x.1, f x.2)) (𝓤 β) = 𝓤 α

def Cauchy [UniformSpace α] (f : Filter α) : Prop :=
  ∀ s ∈ 𝓤 α, ∃ t ∈ f, ∀ x y, x ∈ t → y ∈ t → (x, y) ∈ s

class CompleteSpace (α : Type u) [UniformSpace α] : Prop where
  complete : ∀ {f : Filter α}, Cauchy f → ∃ x, f ≤ 𝓝 x

class IsUniformAddGroup (α : Type u) [UniformSpace α] [AddGroup α] : Prop where
  uniformContinuous_sub : UniformContinuous fun p : α × α => p.1 - p.2

class Bornology (α : Type u) where
  cobounded (α) : Filter α
  le_cofinite (α) : cobounded ≤ Filter.cofinite

/-- The bornology of a function type (Mathlib: `Pi.instBornology`). -/
instance Pi.instBornology [Bornology β] : Bornology (ι → β) where
  cobounded := {
    sets := Set.ofPred fun s => ∃ u : ι → Set β, (∀ i, u i ∈ Bornology.cobounded β) ∧
      ∀ f : ι → β, (∃ i, f i ∈ u i) → f ∈ s
    univ_sets := ⟨fun _ => Set.univ, fun _ => (Bornology.cobounded β).univ_sets,
      fun _ _ => trivial⟩
    sets_of_superset := fun ⟨u, hu, h⟩ hst => ⟨u, hu, fun f hf => hst (h f hf)⟩
    inter_sets := fun ⟨u, hu, h⟩ ⟨u', hu', h'⟩ =>
      ⟨fun i => u i ∩ u' i, fun i => (Bornology.cobounded β).inter_sets (hu i) (hu' i),
        fun f ⟨i, hi⟩ => ⟨h f ⟨i, hi.1⟩, h' f ⟨i, hi.2⟩⟩⟩ }
  le_cofinite := fun s ⟨l, hl⟩ => by
    refine ⟨fun i => Set.ofPred fun y => ∀ g ∈ l, g i ≠ y, fun i => Bornology.le_cofinite β
      ⟨l.map (· i), fun y hy => ?_⟩, fun f ⟨i, hi⟩ => Classical.byContradiction fun hf =>
        hi f (hl f hf) rfl⟩
    exact Classical.byContradiction fun h' => hy fun g hg e =>
      h' (List.mem_map.2 ⟨g, hg, e⟩)

end Uniform

/-! ## 2. `CStarMatrix` and its transport sites

From here on, each declaration copies a site of `Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean`.
-/

open scoped Mini

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix
structure +defeq CStarMatrix (m : Type u) (n : Type v) (A : Type w) where
  /-- The raw constructor; the bundled equivalence `CStarMatrix.ofMatrix` should be preferred. -/
  ofMatrix' ::
  /-- The raw projection; `CStarMatrix.ofMatrix.symm` or function application should be
  preferred. -/
  toMatrix' : Matrix m n A

namespace CStarMatrix

variable {m : Type u} {n : Type v} {R : Type w} {S : Type u₁} {A : Type u₂} {B : Type u₃}

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instCoeFun
/-- A `CStarMatrix m n A` is applied to indices like a `Matrix m n A`. -/
instance instCoeFun : CoeFun (CStarMatrix m n A) (fun _ => m → n → A) := ⟨toMatrix'⟩

section basic

/-! ### Data from the constructor and the projection -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix
/-- The equivalence between `Matrix m n A` and `CStarMatrix m n A`. -/
-- Not in Mathlib: `@[implicit_reducible]`. The hand-written `HMul` goes through `ofMatrix`, and
-- the solver compares it with the transported multiplication at implicit transparency.
@[implicit_reducible]
def ofMatrix {m : Type u} {n : Type v} {A : Type u₂} : Matrix m n A ≃ CStarMatrix m n A where
  toFun := ofMatrix'
  invFun := toMatrix'
  left_inv _ := rfl
  right_inv _ := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix_apply
theorem ofMatrix_apply {M : Matrix m n A} {i : m} : (ofMatrix M) i = M i := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix_symm_apply
theorem ofMatrix_symm_apply {M : CStarMatrix m n A} {i : m} : (ofMatrix.symm M) i = M i := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ext_iff
theorem ext_iff {M N : CStarMatrix m n A} : (∀ i j, M i j = N i j) ↔ M = N :=
  ⟨fun h => congrArg ofMatrix' (funext fun i => funext <| h i), fun h => by simp [h]⟩

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ext
@[ext]
theorem ext {M₁ M₂ : CStarMatrix m n A} (h : ∀ i j, M₁ i j = M₂ i j) : M₁ = M₂ := ext_iff.mp h

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.transpose
def transpose (M : CStarMatrix m n A) : CStarMatrix n m A :=
  ofMatrix fun x y => M y x

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.conjTranspose
def conjTranspose [Star A] (M : CStarMatrix m n A) : CStarMatrix n m A :=
  ofMatrix fun x y => star (M y x)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.conjTranspose_apply
theorem conjTranspose_apply [Star A] (M : CStarMatrix m n A) (i j) :
    conjTranspose M i j = star (M j i) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.conjTranspose_conjTranspose
@[simp]
theorem conjTranspose_conjTranspose [InvolutiveStar A] (M : CStarMatrix m n A) :
    M.conjTranspose.conjTranspose = M := by
  ext; simp [conjTranspose_apply]

/-! ### Star, with a hand-written `Star` and `unsealing_structure` for the proof field -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStar
-- Mathlib writes `star M := M.conjTranspose`. That instance agrees with the transported `Star`
-- only at default transparency, so `via_inst` for `InvolutiveStar` and `StarRing` would reject it.
-- Here the `Star` instance is transported too, and `star_eq_conjTranspose` still holds by `rfl`.
instance instStar [Star A] : Star (CStarMatrix n n A) := via_inst (Star (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.star_eq_conjTranspose
theorem star_eq_conjTranspose [Star A] {M : CStarMatrix n n A} : star M = M.conjTranspose := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instInvolutiveStar
instance instInvolutiveStar [InvolutiveStar A] : InvolutiveStar (CStarMatrix n n A) where
  star_involutive := by unsealing_structure CStarMatrix => exact star_involutive (R := Matrix n n A)

/-! ### `via_inst (C (Matrix m n A))` for data classes, mixins and the algebraic hierarchy -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instInhabited
instance instInhabited [Inhabited A] : Inhabited (CStarMatrix m n A) :=
  via_inst (Inhabited (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instDecidableEq
instance instDecidableEq [DecidableEq A] [Fintype m] [Fintype n] :
    DecidableEq (CStarMatrix m n A) :=
  via_inst (DecidableEq (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: anonymous instance `Fintype (CStarMatrix m n α)`
-- `Fintype` holds a `Finset`, a structure over the quotient `Multiset` with a `nodup` field.
-- The mini library does not construct `Fintype (m → n → α)`, so the source instance is an
-- instance argument here (Mathlib: `Pi.instFintype`). The solver converts the `Finset` with
-- `Multiset.map ofMatrix'`, but it cannot prove the `nodup` field for the mapped multiset, because
-- `Multiset.map ofMatrix' s` is not definitionally equal to `s`. So the instance gives `elems`,
-- and then `complete`, by hand.
instance instFintype {n m} [Fintype m] [DecidableEq m] [Fintype n] [DecidableEq n] (α) [Fintype α]
    [Fintype (Matrix m n α)] : Fintype (CStarMatrix m n α) :=
  via_inst (Fintype (Matrix m n α)) {
    elems := ⟨(Fintype.elems (α := Matrix m n α)).val.map ofMatrix',
      (Multiset.nodup_map_iff_of_injective fun _ _ h => congrArg toMatrix' h).2 Fintype.elems.nodup⟩
    complete x := Multiset.mem_map.2 ⟨x.toMatrix', Fintype.complete _, rfl⟩
  }

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: anonymous instance `Finite (CStarMatrix m n α)`
-- `Finite` is an inductive predicate. The solver unseals `CStarMatrix` and uses the source proof
-- as it is. The source instance is an instance argument (Mathlib: `Pi.finite`).
instance instFinite {n m} [Finite m] [Finite n] (α) [Finite α] [Finite (Matrix m n α)] :
    Finite (CStarMatrix m n α) :=
  via_inst (Finite (Matrix m n α))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAdd
instance instAdd [Add A] : Add (CStarMatrix m n A) :=
  via_inst (Add (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddSemigroup
instance instAddSemigroup [AddSemigroup A] : AddSemigroup (CStarMatrix m n A) :=
  via_inst (AddSemigroup (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddCommSemigroup
instance instAddCommSemigroup [AddCommSemigroup A] : AddCommSemigroup (CStarMatrix m n A) :=
  via_inst (AddCommSemigroup (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instZero
instance instZero [Zero A] : Zero (CStarMatrix m n A) :=
  via_inst (Zero (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddZeroClass
instance instAddZeroClass [AddZeroClass A] : AddZeroClass (CStarMatrix m n A) :=
  via_inst (AddZeroClass (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instSMul
instance instSMul [SMul R A] : SMul R (CStarMatrix m n A) :=
  via_inst (SMul R (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddMonoid
-- Mathlib writes `where nsmul := …; __ : AddMonoid (CStarMatrix m n A) := via_inst …`. This
-- toolchain without Mathlib rejects the `__` field, so the structure instance below expresses the
-- same thing.
instance instAddMonoid [AddMonoid A] : AddMonoid (CStarMatrix m n A) :=
  { (via_inst (AddMonoid (Matrix m n A)) : AddMonoid (CStarMatrix m n A)) with
    nsmul := letI := instSMul (R := Nat) (A := A) (m := m) (n := n); (· • · ) }

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddCommMonoid
instance instAddCommMonoid [AddCommMonoid A] : AddCommMonoid (CStarMatrix m n A) :=
  via_inst (AddCommMonoid (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNeg
instance instNeg [Neg A] : Neg (CStarMatrix m n A) :=
  via_inst (Neg (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instSub
instance instSub [Sub A] : Sub (CStarMatrix m n A) :=
  via_inst (Sub (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddGroup
instance instAddGroup [AddGroup A] : AddGroup (CStarMatrix m n A) :=
  { (via_inst (AddGroup (Matrix m n A)) : AddGroup (CStarMatrix m n A)) with
    zsmul := letI := instSMul (R := Int) (A := A) (m := m) (n := n); (· • · ) }

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddCommGroup
instance instAddCommGroup [AddCommGroup A] : AddCommGroup (CStarMatrix m n A) :=
  via_inst (AddCommGroup (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instUnique
instance instUnique [Unique A] : Unique (CStarMatrix m n A) :=
  via_inst (Unique (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instSubsingleton
instance instSubsingleton [Subsingleton A] : Subsingleton (CStarMatrix m n A) :=
  via_inst (Subsingleton (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNontrivial
instance instNontrivial [Nonempty m] [Nonempty n] [Nontrivial A] : Nontrivial (CStarMatrix m n A) :=
  via_inst (Nontrivial (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instSMulCommClass
instance instSMulCommClass [SMul R A] [SMul S A] [SMulCommClass R S A] :
    SMulCommClass R S (CStarMatrix m n A) :=
  via_inst (SMulCommClass R S (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instIsScalarTower
instance instIsScalarTower [SMul R S] [SMul R A] [SMul S A] [IsScalarTower R S A] :
    IsScalarTower R S (CStarMatrix m n A) :=
  via_inst (IsScalarTower R S (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instIsCentralScalar
instance instIsCentralScalar [SMul R A] [SMul Rᵐᵒᵖ A] [IsCentralScalar R A] :
    IsCentralScalar R (CStarMatrix m n A) :=
  via_inst (IsCentralScalar R (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instMulAction
instance instMulAction [Monoid R] [MulAction R A] : MulAction R (CStarMatrix m n A) :=
  via_inst (MulAction R (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instDistribMulAction
instance instDistribMulAction [Monoid R] [AddMonoid A] [DistribMulAction R A] :
    DistribMulAction R (CStarMatrix m n A) :=
  via_inst (DistribMulAction R (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instModule
instance instModule [Semiring R] [AddCommMonoid A] [Module R A] : Module R (CStarMatrix m n A) :=
  via_inst (Module R (Matrix m n A))

/-! ### The transported data reduces as Mathlib expects (`rfl` lemmas) -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.zero_apply
theorem zero_apply [Zero A] (i : m) (j : n) : (0 : CStarMatrix m n A) i j = 0 := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.add_apply
theorem add_apply [Add A] (M N : CStarMatrix m n A) (i : m) (j : n) :
    (M + N) i j = (M i j) + (N i j) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.smul_apply
theorem smul_apply [SMul R A] (r : R) (M : CStarMatrix m n A) (i : m) (j : n) :
    (r • M) i j = r • (M i j) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.sub_apply
theorem sub_apply [Sub A] (M N : CStarMatrix m n A) (i : m) (j : n) :
    (M - N) i j = (M i j) - (N i j) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.neg_apply
theorem neg_apply [Neg A] (M : CStarMatrix m n A) (i : m) (j : n) :
    (-M) i j = -(M i j) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.of_add_of
theorem of_add_of [Add A] (f g : Matrix m n A) :
    ofMatrix f + ofMatrix g = ofMatrix (f + g) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.smul_of
theorem smul_of [SMul R A] (r : R) (f : Matrix m n A) :
    r • ofMatrix f = ofMatrix (r • f) := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix_symm_add
theorem ofMatrix_symm_add [Add A] (M N : CStarMatrix m n A) :
    ofMatrix.symm (M + N) = ofMatrix.symm M + ofMatrix.symm N := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix_symm_smul
theorem ofMatrix_symm_smul [SMul R A] (r : R) (M : CStarMatrix m n A) :
    ofMatrix.symm (r • M) = r • ofMatrix.symm M := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.star_apply
theorem star_apply [Star A] {f : CStarMatrix n n A} {i j : n} :
    (star f) i j = star (f j i) := by
  rw [star_eq_conjTranspose, conjTranspose_apply]

/-! ### Proof fields by `unsealing_structure` (StarAddMonoid, StarModule) -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStarAddMonoid
instance instStarAddMonoid [AddMonoid A] [StarAddMonoid A] : StarAddMonoid (CStarMatrix n n A) where
  star_add := by unsealing_structure CStarMatrix => exact star_add (R := Matrix n n A)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStarModule
instance instStarModule [Star R] [Star A] [SMul R A] [StarModule R A] :
    StarModule R (CStarMatrix n n A) where
  star_smul r a := by unsealing_structure CStarMatrix => exact star_smul r (ofMatrix.symm a)

end basic

/-! ### `1`, casts, multiplication and the ring hierarchy -/

section decidable

variable [DecidableEq n]

section zero_one

variable [Zero A] [One A]

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instOne
instance instOne : One (CStarMatrix n n A) := via_inst (One (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.one_apply
theorem one_apply {i j} : (1 : CStarMatrix n n A) i j = if i = j then 1 else 0 := rfl

end zero_one

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddMonoidWithOne
instance instAddMonoidWithOne [AddMonoidWithOne A] : AddMonoidWithOne (CStarMatrix n n A) :=
  via_inst (AddMonoidWithOne (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddGroupWithOne
instance instAddGroupWithOne [AddGroupWithOne A] : AddGroupWithOne (CStarMatrix n n A) :=
  via_inst (AddGroupWithOne (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddCommMonoidWithOne
instance instAddCommMonoidWithOne [AddCommMonoidWithOne A] :
    AddCommMonoidWithOne (CStarMatrix n n A) :=
  via_inst (AddCommMonoidWithOne (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAddCommGroupWithOne
instance instAddCommGroupWithOne [AddCommGroupWithOne A] :
    AddCommGroupWithOne (CStarMatrix n n A) :=
  via_inst (AddCommGroupWithOne (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: anonymous instance `HMul (CStarMatrix l m A) …`
-- We want to be lower priority than `instHMul`, but without this we can't have operands with
-- implicit dimensions.
@[default_instance 100]
instance instHMul {l : Type u₁} [Fintype m] [Mul A] [AddCommMonoid A] :
    HMul (CStarMatrix l m A) (CStarMatrix m n A) (CStarMatrix l n A) where
  hMul M N := ofMatrix (ofMatrix.symm M * ofMatrix.symm N)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: anonymous instance `Mul (CStarMatrix n n A)`
instance instMul [Fintype n] [Mul A] [AddCommMonoid A] : Mul (CStarMatrix n n A) where
  mul M N := M * N

end decidable

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.mul_apply
theorem mul_apply {l : Type u₁} [Fintype m] [Mul A] [AddCommMonoid A] {M : CStarMatrix l m A}
    {N : CStarMatrix m n A} {i k} : (M * N) i k = ∑ j, M i j * N j k := rfl

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrix_symm_mul
theorem ofMatrix_symm_mul {l : Type u₁} [Fintype m] [Mul A] [AddCommMonoid A]
    (M : CStarMatrix l m A) (N : CStarMatrix m n A) :
    ofMatrix.symm (M * N) = ofMatrix.symm M * ofMatrix.symm N := rfl

/-! #### Matrix lemmas reused through `unsealing_structure` -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.mul_zero
protected theorem mul_zero [Fintype n] [NonUnitalNonAssocSemiring A]
    (M : CStarMatrix n n A) : M * (0 : CStarMatrix n n A) = 0 := by
  unsealing_structure CStarMatrix => exact Matrix.mul_zero' _

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.mul_add
protected theorem mul_add [Fintype n] [NonUnitalNonAssocSemiring A]
    (L : CStarMatrix n n A) (M N : CStarMatrix n n A) :
    L * (M + N) = L * M + L * N := by unsealing_structure CStarMatrix => exact Matrix.mul_add' _ _ _

/-! #### `via_inst` for the ring classes over `Matrix n n A`

The `Mul` instance of `CStarMatrix` above is hand-written. The solver must produce a ring
structure whose multiplication agrees with it. -/

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonUnitalNonAssocSemiring
instance instNonUnitalNonAssocSemiring [Fintype n] [NonUnitalNonAssocSemiring A] :
    NonUnitalNonAssocSemiring (CStarMatrix n n A) :=
  via_inst (NonUnitalNonAssocSemiring (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonUnitalNonAssocRing
instance instNonUnitalNonAssocRing [Fintype n] [NonUnitalNonAssocRing A] :
    NonUnitalNonAssocRing (CStarMatrix n n A) :=
  via_inst (NonUnitalNonAssocRing (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonUnitalSemiring
instance instNonUnitalSemiring [Fintype n] [NonUnitalSemiring A] :
    NonUnitalSemiring (CStarMatrix n n A) :=
  via_inst (NonUnitalSemiring (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonAssocSemiring
instance instNonAssocSemiring [Fintype n] [DecidableEq n] [NonAssocSemiring A] :
    NonAssocSemiring (CStarMatrix n n A) :=
  via_inst (NonAssocSemiring (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonUnitalRing
instance instNonUnitalRing [Fintype n] [NonUnitalRing A] :
    NonUnitalRing (CStarMatrix n n A) :=
  via_inst (NonUnitalRing (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instNonAssocRing
instance instNonAssocRing [Fintype n] [DecidableEq n] [NonAssocRing A] :
    NonAssocRing (CStarMatrix n n A) :=
  via_inst (NonAssocRing (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instSemiring
instance instSemiring [Fintype n] [DecidableEq n] [Semiring A] :
    Semiring (CStarMatrix n n A) :=
  via_inst (Semiring (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instRing
instance instRing [Fintype n] [DecidableEq n] [Ring A] : Ring (CStarMatrix n n A) :=
  via_inst (Ring (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStarRing
instance instStarRing [Fintype n] [NonUnitalSemiring A] [StarRing A] :
    StarRing (CStarMatrix n n A) := via_inst (StarRing (Matrix n n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instAlgebra
instance instAlgebra [Fintype n] [DecidableEq n] [CommSemiring R] [Semiring A] [Algebra R A] :
    Algebra R (CStarMatrix n n A) := via_inst (Algebra R (Matrix n n A))

end CStarMatrix

/-! ### Topology (Mathlib: sections `TopologyAux` and `NonUnital`)

Mathlib proves the Pi instances of the mixins `CompleteSpace`, `T2Space`, `T3Space`,
`IsTopologicalAddGroup`, `IsUniformAddGroup` and `ContinuousSMul`. Their proofs do not matter for
the transport, so the test takes the `Matrix` instances as hypotheses. Their instance arguments
are the real `Matrix` instances. -/

section NonUnital

open CStarMatrix

variable {A : Type u₂} {m : Type u} {n : Type v}

-- Mathlib/Topology/Instances/Matrix.lean: Matrix.topologicalSpace (the source instance)
instance Matrix.topologicalSpace {R : Type w} [TopologicalSpace R] :
    TopologicalSpace (Matrix m n R) :=
  inferInstanceAs <| TopologicalSpace (m → n → R)

-- Mathlib/Topology/UniformSpace/Matrix.lean: Matrix.instUniformSpace (the source instance)
instance Matrix.instUniformSpace {R : Type w} [UniformSpace R] : UniformSpace (Matrix m n R) :=
  inferInstanceAs <| UniformSpace (m → n → R)

section uniform
variable [UniformSpace A]

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instTopologicalSpace
instance instTopologicalSpace : TopologicalSpace (CStarMatrix m n A) :=
  via_inst (TopologicalSpace (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instUniformSpace
instance instUniformSpace : UniformSpace (CStarMatrix m n A) :=
  via_inst (UniformSpace (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.isUniformInducing_ofMatrix_symm
theorem isUniformInducing_ofMatrix_symm :
    IsUniformInducing (ofMatrix.symm : CStarMatrix m n A → Matrix m n A) where
  comap_uniformity := by unsealing_structure CStarMatrix => exact Filter.comap_id

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrixL (field continuous_toFun)
theorem continuous_ofMatrix : Continuous (ofMatrix : Matrix m n A → CStarMatrix m n A) := by
  unsealing_structure CStarMatrix => exact continuous_id

section mixins
variable [AddCommGroup A] [CompleteSpace (Matrix m n A)] [T2Space (Matrix m n A)]
  [T3Space (Matrix m n A)] [IsTopologicalAddGroup (Matrix m n A)]
  [IsUniformAddGroup (Matrix m n A)]
-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instCompleteSpace
instance instCompleteSpace : CompleteSpace (CStarMatrix m n A) :=
  via_inst (CompleteSpace (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instT2Space
instance instT2Space : T2Space (CStarMatrix m n A) := via_inst (T2Space (Matrix m n A))
-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instT3Space
instance instT3Space : T3Space (CStarMatrix m n A) := via_inst (T3Space (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instIsTopologicalAddGroup
instance instIsTopologicalAddGroup : IsTopologicalAddGroup (CStarMatrix m n A) :=
  via_inst (IsTopologicalAddGroup (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instIsUniformAddGroup
instance instIsUniformAddGroup : IsUniformAddGroup (CStarMatrix m n A) :=
  via_inst (IsUniformAddGroup (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instContinuousSMul
instance instContinuousSMul {R : Type w} [SMul R A] [TopologicalSpace R]
    [ContinuousSMul R (Matrix m n A)] : ContinuousSMul R (CStarMatrix m n A) :=
  via_inst (ContinuousSMul R (Matrix m n A))

end mixins

end uniform

section bornology
variable [Bornology A]

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instBornology
-- TODO: we are missing `Bornology (Matrix m n A)`
instance instBornology : Bornology (CStarMatrix m n A) :=
  letI : Bornology (Matrix m n A) := inferInstanceAs (Bornology (m → n → A))
  via_inst (Bornology (Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.cobounded_eq_comap
theorem cobounded_eq_comap :
    Bornology.cobounded (CStarMatrix m n A) =
      Filter.comap ofMatrix.symm (Bornology.cobounded (m → n → A)) := by
  unsealing_structure CStarMatrix => exact Filter.comap_id.symm


end bornology

end NonUnital


/-! ## 3. Alternatives to the escapes, diamonds, and the limits of the solver -/

/-! ### `convert%` in place of each `unsealing_structure` escape

Mathlib uses `unsealing_structure CStarMatrix => exact …` at these sites. The solver closes the
same goals directly. -/

namespace CStarMatrix
variable {m : Type u} {n : Type v} {R : Type w} {A : Type u₂}

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instInvolutiveStar
example [InvolutiveStar A] : InvolutiveStar (CStarMatrix n n A) :=
  via_inst (InvolutiveStar (Matrix n n A))
example [InvolutiveStar A] : Function.Involutive (star : CStarMatrix n n A → CStarMatrix n n A) :=
  convert% star_involutive (R := Matrix n n A)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStarAddMonoid
example [AddMonoid A] [StarAddMonoid A] : StarAddMonoid (CStarMatrix n n A) :=
  via_inst (StarAddMonoid (Matrix n n A))
example [AddMonoid A] [StarAddMonoid A] :
    ∀ r s : CStarMatrix n n A, star (r + s) = star r + star s :=
  convert% star_add (R := Matrix n n A)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instStarModule
example [Star R] [Star A] [SMul R A] [StarModule R A] : StarModule R (CStarMatrix n n A) :=
  via_inst (StarModule R (Matrix n n A))
example [Star R] [Star A] [SMul R A] [StarModule R A] (r : R) (a : CStarMatrix n n A) :
    star (r • a) = star r • star a :=
  convert% star_smul r (ofMatrix.symm a)

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.mul_zero
example [Fintype n] [NonUnitalNonAssocSemiring A] (M : CStarMatrix n n A) :
    M * (0 : CStarMatrix n n A) = 0 :=
  convert% Matrix.mul_zero' M.toMatrix'

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.mul_add
example [Fintype n] [NonUnitalNonAssocSemiring A] (L M N : CStarMatrix n n A) :
    L * (M + N) = L * M + L * N :=
  convert% Matrix.mul_add' L.toMatrix' M.toMatrix' N.toMatrix'

end CStarMatrix

section
open CStarMatrix
variable {A : Type u₂} {m : Type u} {n : Type v}

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.isUniformInducing_ofMatrix_symm
-- (an equation of filters on `CStarMatrix m n A × CStarMatrix m n A`)
example [UniformSpace A] : IsUniformInducing (ofMatrix.symm : CStarMatrix m n A → Matrix m n A) :=
  ⟨convert% (Filter.comap_id (f := 𝓤 (Matrix m n A)))⟩
-- (the whole structure `IsUniformInducing id ⟹ IsUniformInducing ofMatrix.symm`)
example [UniformSpace A] : IsUniformInducing (ofMatrix.symm : CStarMatrix m n A → Matrix m n A) :=
  convert% (⟨Filter.comap_id⟩ : IsUniformInducing (id : Matrix m n A → Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.ofMatrixL (field continuous_toFun)
example [UniformSpace A] : Continuous (ofMatrix : Matrix m n A → CStarMatrix m n A) :=
  convert% (continuous_id (X := Matrix m n A))

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.cobounded_eq_comap
example [Bornology A] : Bornology.cobounded (CStarMatrix m n A) =
    Filter.comap ofMatrix.symm (Bornology.cobounded (m → n → A)) :=
  convert% (Filter.comap_id (f := Bornology.cobounded (m → n → A))).symm

end

/-! ### Diamonds

The transported instances agree at instances transparency with the hand-written ones and with
each other. -/

namespace CStarMatrix
variable {m : Type u} {n : Type v} {R : Type w} {A : Type u₂}

-- the ring structure uses the hand-written `Mul`
example [Fintype n] [DecidableEq n] [Semiring A] :
    (instSemiring : Semiring (CStarMatrix n n A)).toMul = instMul := by
  with_reducible_and_instances rfl
-- the star ring uses the hand-written `Star`
example [Fintype n] [NonUnitalSemiring A] [StarRing A] :
    (instStarRing : StarRing (CStarMatrix n n A)).toStar = instStar := by
  with_reducible_and_instances rfl
-- the `nsmul` and `zsmul` overrides agree with the transported fields
example [AddCommMonoid A] :
    (instAddCommMonoid : AddCommMonoid (CStarMatrix m n A)).toAddMonoid = instAddMonoid := by
  with_reducible_and_instances rfl
example [AddCommGroup A] :
    (instAddCommGroup : AddCommGroup (CStarMatrix m n A)).toAddGroup = instAddGroup := by
  with_reducible_and_instances rfl
example [DecidableEq n] [Ring A] [Fintype n] :
    (instRing : Ring (CStarMatrix n n A)).toAddGroupWithOne = instAddGroupWithOne := by
  with_reducible_and_instances rfl
example [Fintype n] [DecidableEq n] [CommSemiring R] [Semiring A] [Algebra R A] :
    (instAlgebra : Algebra R (CStarMatrix n n A)).toSMul = instSMul := by
  with_reducible_and_instances rfl
example [Semiring R] [AddCommMonoid A] [Module R A] :
    (instModule : Module R (CStarMatrix m n A)).toSMul = instSMul := by
  with_reducible_and_instances rfl
example [UniformSpace A] :
    (instUniformSpace : UniformSpace (CStarMatrix m n A)).toTopologicalSpace =
      instTopologicalSpace := by
  with_reducible_and_instances rfl

end CStarMatrix

/-! ### What the solver cannot do -/

section
open CStarMatrix
variable {A : Type u₂} {m : Type u} {n : Type v}

-- Mathlib/Analysis/CStarAlgebra/CStarMatrix.lean: CStarMatrix.instBornology
-- The field type of `CStarMatrix` is `Matrix m n A`, a `def`. The solver does not
-- unfold a `def` for data, so the source `Bornology (m → n → A)` fails. Mathlib declares a local
-- `Bornology (Matrix m n A)` with `letI` (see `instBornology` above).
expect_failure "no rule converts a value of type" in
instance [Bornology A] : Bornology (CStarMatrix m n A) :=
  via_inst (Bornology (m → n → A))

end

end Mini
