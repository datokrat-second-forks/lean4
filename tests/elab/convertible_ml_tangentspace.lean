import Lean

/-!
# `structure +defeq TangentSpace`: the transport sites of the Mathlib migration

This file reproduces, without Mathlib, the uses of the `Convertible` solver for `TangentSpace`
after its migration from `def TangentSpace I x := E` to `structure +defeq`. The sites are in
`Mathlib/Geometry/Manifold/IsManifold/Basic.lean`, `Geometry/Manifold/IsManifold/ExtChartAt.lean`
and `Geometry/Manifold/Riemannian/Basic.lean`. The other files of the migration under
`Geometry/Manifold/` only use `ofModel`, `toModel` and `tangentSpaceCastModel`; the pattern
`ofModel v.toModel` of `TangentSpace.cast` stands for them.

Section 1 is a mini library with the shapes of the Mathlib classes: the current additive
hierarchy (`AddZero`, `NSMul`, `ZSMul` parents), `Module` with instance-implicit
`[Semiring R] [AddCommMonoid M]`, `Set` as a one-field structure, `Filter`, `TopologicalSpace`,
`UniformSpace`, `Bornology`, `PseudoMetricSpace` with the data fields `edist`, `toUniformSpace`,
`toBornology` that have default values (and the proof fields `edist_dist`, `uniformity_dist`,
`cobounded_sets` that have default proofs), `MetricSpace`, `SeminormedAddCommGroup` and
`NormedAddCommGroup` (`extends Norm E, AddCommGroup E, MetricSpace E` with a default `dist`),
`NormedField`, `NontriviallyNormedField`, `NormedSpace 𝕜 E`, `Seminorm` and `IsNormableSpace`
(an existential over a structure), `Module.Finite` (an equation of `Submodule`s),
`FiniteDimensional` (an `abbrev`), `Path` and `PathConnectedSpace`. `Int` stands in for `ℝ`.
`ModelWithCorners` and `ChartedSpace` are simplified; they are only parameters of `TangentSpace`.

Section 2 copies the sites:
* `newtype_inst` for `TopologicalSpace` (the solver proves `isOpen_sUnion` by unsealing),
  `AddCommGroup`, `Module 𝕜` with the section variable `𝕜` as class argument,
  `IsTopologicalAddGroup`, `ContinuousSMul 𝕜`, `ContinuousConstSMul 𝕜`, `IsNormableSpace 𝕜` and
  `PathConnectedSpace`. Their instance arguments on the side of `E` come from the normed
  structure, on the side of `TangentSpace I x` from the transported instances.
* `via_inst (T2Space E)` and `via_inst (FiniteDimensional 𝕜 E)`.
* `tangentSpaceCastModel` and `TangentSpace.cast` from constructor and projection, with
  `continuous_toFun := ⟨fun _ h ↦ h⟩` (the transported topology unfolds to the topology of `E`)
  and the `rfl`/`subst` lemmas about `cast`.
* the hand-written `NormedAddCommGroup` and `NormedSpace` on `TangentSpace 𝓘(𝕜, E) x` of
  `Riemannian/Basic.lean` (simplified).

Section 3 shows that the solver builds both normed structures directly, that `via_inst` for the
`NormedSpace` fails on top of the hand-written `NormedAddCommGroup`, and records the failure of
`deriving_newtype` for `Module 𝕜`.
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

end Algebra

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

/-! ### Mixins over a topology -/

class T2Space (X : Type u) [TopologicalSpace X] : Prop where
  t2 : Pairwise fun x y : X => ∃ u v : Set X, IsOpen u ∧ IsOpen v ∧ x ∈ u ∧ y ∈ v ∧ Disjoint u v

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

class Bornology (α : Type u) where
  cobounded (α) : Filter α
  le_cofinite (α) : cobounded ≤ Filter.cofinite

end Uniform

/-! ### Fields -/

section Fields
variable {α : Type u}

class CommRing (α : Type u) extends Ring α, CommMonoid α

instance (priority := 100) CommRing.toCommSemiring [s : CommRing α] : CommSemiring α :=
  { s with }

class DivisionRing (K : Type u) extends Ring K, Inv K, Nontrivial K where
  protected mul_inv_cancel : ∀ (a : K), a ≠ 0 → a * a⁻¹ = 1
  protected inv_zero : (0 : K)⁻¹ = 0

class Field (K : Type u) extends CommRing K, DivisionRing K

end Fields

/-! ### Distances, norms and metric spaces

`Int` stands in for `ℝ` and `Option Int` for `ℝ≥0∞`: the solver never looks at the values of a
distance or a norm. -/

notation "ℝ" => Int

class Dist (α : Type u) where
  dist : α → α → ℝ
export Dist (dist)

class Norm (E : Type u) where
  norm : E → ℝ
export Norm (norm)

notation "‖" e "‖" => norm e

section Metric
variable {α : Type u}

/-- The uniform structure of a distance (Mathlib: `UniformSpace.ofDist`). -/
@[instance_reducible]
def UniformSpace.ofDist (dist : α → α → ℝ) (dist_self : ∀ x : α, dist x x = 0)
    (dist_comm : ∀ x y : α, dist x y = dist y x)
    (_dist_triangle : ∀ x y z : α, dist x z ≤ dist x y + dist y z) : UniformSpace α where
  IsOpen s := ∀ x ∈ s, ∃ ε, 0 < ε ∧ ∀ y, dist x y < ε → y ∈ s
  isOpen_univ _ _ := ⟨1, by decide, fun _ _ => trivial⟩
  isOpen_inter s t hs ht x hx := by
    obtain ⟨ε, hε, h⟩ := hs x hx.1
    obtain ⟨ε', hε', h'⟩ := ht x hx.2
    exact ⟨min ε ε', Int.lt_min.2 ⟨hε, hε'⟩, fun y hy =>
      ⟨h y (Int.lt_of_lt_of_le hy (Int.min_le_left _ _)),
        h' y (Int.lt_of_lt_of_le hy (Int.min_le_right _ _))⟩⟩
  isOpen_sUnion S hS x := fun ⟨t, ht, hx⟩ => by
    obtain ⟨ε, hε, h⟩ := hS t ht x hx
    exact ⟨ε, hε, fun y hy => ⟨t, ht, h y hy⟩⟩
  uniformity := {
    sets := Set.ofPred fun s => ∃ ε, 0 < ε ∧ ∀ x y, dist x y < ε → (x, y) ∈ s
    univ_sets := ⟨1, by decide, fun _ _ _ => trivial⟩
    sets_of_superset := fun ⟨ε, hε, h⟩ hst => ⟨ε, hε, fun x y hxy => hst (h x y hxy)⟩
    inter_sets := fun ⟨ε, hε, h⟩ ⟨ε', hε', h'⟩ =>
      ⟨min ε ε', Int.lt_min.2 ⟨hε, hε'⟩, fun x y hxy =>
        ⟨h x y (Int.lt_of_lt_of_le hxy (Int.min_le_left _ _)),
          h' x y (Int.lt_of_lt_of_le hxy (Int.min_le_right _ _))⟩⟩ }
  refl := fun _ ⟨_, hε, h⟩ x => h x x (by rw [dist_self]; exact hε)
  symm := fun _ ⟨ε, hε, h⟩ => ⟨ε, hε, fun x y hxy => h y x (by rw [dist_comm]; exact hxy)⟩

private theorem le_foldr_max {β : Type v} (f : β → ℝ) :
    ∀ (l : List β) (a : β), a ∈ l → f a ≤ (l.map f).foldr max 0
  | [], _, h => absurd h List.not_mem_nil
  | b :: l, a, h => by
    simp only [List.map_cons, List.foldr_cons]
    rcases List.mem_cons.1 h with rfl | h
    · exact Int.le_max_left _ _
    · exact Int.le_trans (le_foldr_max f l a h) (Int.le_max_right _ _)

/-- The bornology of a distance (Mathlib: `Bornology.ofDist`). -/
abbrev Bornology.ofDist (dist : α → α → ℝ) (dist_comm : ∀ x y : α, dist x y = dist y x)
    (dist_triangle : ∀ x y z : α, dist x z ≤ dist x y + dist y z) : Bornology α where
  cobounded := {
    sets := Set.ofPred fun s => ∃ C, ∀ x y, x ∉ s → y ∉ s → dist x y ≤ C
    univ_sets := ⟨0, fun _ _ h => absurd trivial h⟩
    sets_of_superset := fun ⟨C, h⟩ hst =>
      ⟨C, fun x y hx hy => h x y (fun h' => hx (hst h')) (fun h' => hy (hst h'))⟩
    inter_sets := fun {s t} ⟨C, h⟩ ⟨C', h'⟩ => by
      by_cases hst : ∃ a b, a ∉ s ∧ b ∉ t
      · obtain ⟨a, b, ha, hb⟩ := hst
        have haa := dist_triangle a a a
        have hbb := dist_triangle b b b
        have hab := dist_triangle a b a
        have hab' := dist_comm a b
        have hC := h a a ha ha
        have hC' := h' b b hb hb
        have hK : ∀ z, z ∉ s ∩ t →
            dist z a ≤ C + dist a b + C' ∧ dist a z ≤ C + dist a b + C' := by
          intro z hz
          by_cases hzs : z ∈ s
          · have hzt : z ∉ t := fun hzt => hz ⟨hzs, hzt⟩
            have := h' z b hzt hb; have := h' b z hb hzt
            have := dist_triangle z b a; have := dist_triangle a b z
            omega
          · have := h z a hzs ha; have := h a z ha hzs
            omega
        refine ⟨2 * (C + dist a b + C'), fun x y hx hy => ?_⟩
        have := hK x hx; have := hK y hy; have := dist_triangle x a y
        omega
      · refine ⟨max C C', fun x y hx hy => ?_⟩
        by_cases hs : ∃ a, a ∉ s
        · obtain ⟨a, ha⟩ := hs
          have ht : ∀ b, b ∈ t := fun b => Classical.byContradiction fun hb => hst ⟨a, b, ha, hb⟩
          exact Int.le_trans (h x y (fun hxs => hx ⟨hxs, ht x⟩) (fun hys => hy ⟨hys, ht y⟩))
            (Int.le_max_left _ _)
        · have hs' : ∀ a, a ∈ s := fun a => Classical.byContradiction fun ha => hs ⟨a, ha⟩
          exact Int.le_trans (h' x y (fun hxt => hx ⟨hs' x, hxt⟩) (fun hyt => hy ⟨hs' y, hyt⟩))
            (Int.le_max_right _ _) }
  le_cofinite := fun s ⟨l, hl⟩ =>
    ⟨(l.map fun a => (l.map fun b => dist a b).foldr max 0).foldr max 0, fun x y hx hy =>
      Int.le_trans (le_foldr_max (dist x) l y (hl y hy))
        (le_foldr_max (fun a => (l.map fun b => dist a b).foldr max 0) l x (hl x hx))⟩

class PseudoMetricSpace (α : Type u) : Type u extends Dist α where
  dist_self : ∀ x : α, dist x x = 0
  dist_comm : ∀ x y : α, dist x y = dist y x
  dist_triangle : ∀ x y z : α, dist x z ≤ dist x y + dist y z
  edist : α → α → Option ℝ := fun x y => some (dist x y)
  edist_dist : ∀ x y : α, edist x y = some (dist x y) := by intros; rfl
  toUniformSpace : UniformSpace α := .ofDist dist dist_self dist_comm dist_triangle
  uniformity_dist : 𝓤 α = (UniformSpace.ofDist dist dist_self dist_comm dist_triangle).uniformity :=
    by intros; rfl
  toBornology : Bornology α := Bornology.ofDist dist dist_comm dist_triangle
  cobounded_sets : (Bornology.cobounded α).sets =
    Set.ofPred (fun s => ∃ C, ∀ x y, x ∉ s → y ∉ s → dist x y ≤ C) := by intros; rfl

attribute [instance_reducible, instance]
  PseudoMetricSpace.toUniformSpace PseudoMetricSpace.toBornology

class MetricSpace (α : Type u) : Type u extends PseudoMetricSpace α where
  eq_of_dist_eq_zero : ∀ {x y : α}, dist x y = 0 → x = y

end Metric

/-! ### Normed groups, fields and spaces -/

class SeminormedAddCommGroup (E : Type u) extends Norm E, AddCommGroup E,
  PseudoMetricSpace E where
  dist := fun x y => ‖-x + y‖
  dist_eq : ∀ x y, dist x y = ‖-x + y‖ := by intros; rfl

attribute [instance 10] SeminormedAddCommGroup.toAddCommGroup

class NormedAddCommGroup (E : Type u) extends Norm E, AddCommGroup E, MetricSpace E where
  dist := fun x y => ‖-x + y‖
  dist_eq : ∀ x y, dist x y = ‖-x + y‖ := by intros; rfl

attribute [instance 10] NormedAddCommGroup.toAddCommGroup

instance (priority := 100) NormedAddCommGroup.toSeminormedAddCommGroup {E : Type u}
    [β : NormedAddCommGroup E] : SeminormedAddCommGroup E :=
  { β with }

class NormedField (α : Type u) extends Norm α, Field α, MetricSpace α where
  dist_eq : ∀ x y, dist x y = norm (-x + y)
  protected norm_mul : ∀ a b, norm (a * b) = norm a * norm b

class NontriviallyNormedField (α : Type u) extends NormedField α where
  non_trivial : ∃ x : α, 1 < ‖x‖

class NormedSpace (𝕜 : Type u) (E : Type v) [NormedField 𝕜] [SeminormedAddCommGroup E]
    extends Module 𝕜 E where
  protected norm_smul_le : ∀ (a : 𝕜) (b : E), ‖a • b‖ ≤ ‖a‖ * ‖b‖

/-! ### Seminorms and normable spaces -/

structure AddGroupSeminorm (G : Type u) [AddGroup G] where
  protected toFun : G → ℝ
  protected map_zero' : toFun 0 = 0
  protected add_le' : ∀ r s, toFun (r + s) ≤ toFun r + toFun s
  protected neg' : ∀ r, toFun (-r) = toFun r

structure Seminorm (𝕜 : Type u) (E : Type v) [NormedField 𝕜] [AddGroup E] [SMul 𝕜 E] extends
    AddGroupSeminorm E where
  smul' : ∀ (a : 𝕜) (x : E), toFun (a • x) = ‖a‖ * toFun x

section Normable
variable {𝕜 : Type u} {E : Type v} {ι : Type w} [NormedField 𝕜] [AddCommGroup E] [Module 𝕜 E]

/-- (Mathlib: the topology is `p.moduleFilterBasis.topology`.) -/
structure WithSeminorms (p : ι → Seminorm 𝕜 E) [topology : TopologicalSpace E] : Prop where
  topology_eq_withSeminorms : ∀ s : Set E, IsOpen s ↔
    ∀ x ∈ s, ∃ i r, 0 < r ∧ ∀ y, (p i).toFun (-x + y) < r → y ∈ s

variable (𝕜 E) in
class IsNormableSpace [topology : TopologicalSpace E] where
  withSeminorms' : ∃ (p : Seminorm 𝕜 E), WithSeminorms (fun (_ : Unit) ↦ p)

end Normable

/-! ### Finite dimension -/

structure Submodule (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M] [Module R M] where
  carrier : Set M
  zero_mem' : (0 : M) ∈ carrier
  add_mem' : ∀ {a b}, a ∈ carrier → b ∈ carrier → a + b ∈ carrier
  smul_mem' : ∀ (c : R) {x}, x ∈ carrier → c • x ∈ carrier

namespace Submodule
variable {R : Type u} {M : Type v} [Semiring R] [AddCommMonoid M] [Module R M]

def top : Submodule R M := ⟨Set.univ, trivial, fun _ _ => trivial, fun _ _ _ => trivial⟩

/-- The smallest submodule that contains the elements of `s`. -/
def span (R : Type u) [Semiring R] [Module R M] (s : List M) : Submodule R M where
  carrier := Set.ofPred fun x => ∀ N : Submodule R M, (∀ a ∈ s, a ∈ N.carrier) → x ∈ N.carrier
  zero_mem' N _ := N.zero_mem'
  add_mem' ha hb N h := N.add_mem' (ha N h) (hb N h)
  smul_mem' c _ hx N h := N.smul_mem' c (hx N h)

/-- (Mathlib: `∃ S : Finset M, span R ↑S = N`.) -/
def FG (N : Submodule R M) : Prop := ∃ S : List M, span R S = N

end Submodule

protected class Module.Finite (R : Type u) (M : Type v) [Semiring R] [AddCommMonoid M]
    [Module R M] : Prop where
  of_fg_top ::
    fg_top : (Submodule.top : Submodule R M).FG

abbrev FiniteDimensional (K : Type u) (V : Type v) [DivisionRing K] [AddCommGroup V]
    [Module K V] :=
  Module.Finite K V

/-! ### Paths -/

abbrev unitInterval := {t : ℝ // 0 ≤ t ∧ t ≤ 1}

instance : TopologicalSpace unitInterval where
  IsOpen _ := True
  isOpen_univ := trivial
  isOpen_inter _ _ _ _ := trivial
  isOpen_sUnion _ _ := trivial

structure ContinuousMap (X : Type u) (Y : Type v) [TopologicalSpace X] [TopologicalSpace Y] where
  protected toFun : X → Y
  protected continuous_toFun : Continuous toFun

structure Path {X : Type u} [TopologicalSpace X] (x y : X) extends
    ContinuousMap unitInterval X where
  source' : toFun ⟨0, by decide⟩ = x
  target' : toFun ⟨1, by decide⟩ = y

def Joined {X : Type u} [TopologicalSpace X] (x y : X) : Prop := Nonempty (Path x y)

class PathConnectedSpace (X : Type u) [TopologicalSpace X] : Prop where
  nonempty : Nonempty X
  joined : ∀ x y : X, Joined x y

/-! ### Continuous linear equivalences -/

structure ContinuousLinearEquiv (R : Type u) (M : Type v) (M₂ : Type w) [Semiring R]
    [AddCommMonoid M] [AddCommMonoid M₂] [Module R M] [Module R M₂] [TopologicalSpace M]
    [TopologicalSpace M₂] extends M ≃ M₂ where
  map_add' : ∀ x y, toFun (x + y) = toFun x + toFun y
  map_smul' : ∀ (c : R) x, toFun (c • x) = c • toFun x
  continuous_toFun : Continuous toFun
  continuous_invFun : Continuous invFun

notation:50 M " ≃L[" R "] " M₂ => ContinuousLinearEquiv R M M₂

instance {R : Type u} {M : Type v} {M₂ : Type w} [Semiring R] [AddCommMonoid M] [AddCommMonoid M₂]
    [Module R M] [Module R M₂] [TopologicalSpace M] [TopologicalSpace M₂] :
    CoeFun (M ≃L[R] M₂) (fun _ => M → M₂) := ⟨fun e => e.toFun⟩

/-! ### Models with corners and charted spaces (simplified) -/

structure ModelWithCorners (𝕜 : Type u) [NontriviallyNormedField 𝕜] (E : Type v)
    [NormedAddCommGroup E] [NormedSpace 𝕜 E] (H : Type w) [TopologicalSpace H] where
  toFun : H → E
  invFun : E → H
  left_inv' : ∀ x, invFun (toFun x) = x

def modelWithCornersSelf (𝕜 : Type u) [NontriviallyNormedField 𝕜] (E : Type v)
    [NormedAddCommGroup E] [NormedSpace 𝕜 E] : ModelWithCorners 𝕜 E E :=
  ⟨id, id, fun _ => rfl⟩

notation "𝓘(" 𝕜 ", " E ")" => modelWithCornersSelf 𝕜 E

class ChartedSpace (H : Type u) [TopologicalSpace H] (M : Type v) [TopologicalSpace M] where
  chartAt : M → M → H

instance chartedSpaceSelf (H : Type u) [TopologicalSpace H] : ChartedSpace H H := ⟨fun _ => id⟩

/-! ## 2. `TangentSpace` and its transport sites -/

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace
/-- The tangent space at a point of the manifold `M`, a `newtype` over the model vector space `E`.
Its elements are identified with those of `E` through the preferred chart at the point, see
`tangentSpaceCastModel`. -/
structure +defeq TangentSpace {𝕜 : Type u₁} [NontriviallyNormedField 𝕜]
    {E : Type u} [NormedAddCommGroup E] [NormedSpace 𝕜 E]
    {H : Type u₂} [TopologicalSpace H] (I : ModelWithCorners 𝕜 E H)
    {M : Type u₃} [TopologicalSpace M] [ChartedSpace H M] (_x : M) where
  /-- Reads a vector of the model space as a tangent vector. Prefer `tangentSpaceCastModel`. -/
  ofModel ::
  /-- Reads a tangent vector as a vector of the model space. Prefer `tangentSpaceCastModel`. -/
  toModel : E

section TangentSpaceInstances

variable {𝕜 : Type u₁} [NontriviallyNormedField 𝕜]
  {E : Type u} [NormedAddCommGroup E] [NormedSpace 𝕜 E]
  {H : Type u₂} [TopologicalSpace H] (I : ModelWithCorners 𝕜 E H)
  {M : Type u₃} [TopologicalSpace M] [ChartedSpace H M] {x : M}

/-! Mathlib derives the topological mixins of `E` (`IsTopologicalAddGroup E`, `ContinuousSMul 𝕜 E`,
`T2Space E`, ...) from the normed structure. The mini library does not prove them, so each site
takes the mixin of `E` as a hypothesis with `variable … in`. Its instance arguments are the
instances of the normed structure of `E`. -/

/-! ### `newtype_inst` with the class argument `Module 𝕜` and the topology -/

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `TopologicalSpace (TangentSpace I x)`
-- The field `isOpen_sUnion` is about the preimage of `⋃₀`. The solver proves it by unsealing
-- `TangentSpace`.
instance instTopologicalSpace : TopologicalSpace (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `AddCommGroup (TangentSpace I x)`
instance instAddCommGroup : AddCommGroup (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `IsTopologicalAddGroup (TangentSpace I x)`
variable [IsTopologicalAddGroup E] in
instance instIsTopologicalAddGroup : IsTopologicalAddGroup (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `Module 𝕜 (TangentSpace I x)`
-- `deriving_newtype instance Module 𝕜 for TangentSpace` cannot name the section
-- variable `𝕜` (see the `expect_failure` at the end).
instance instModule : Module 𝕜 (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `ContinuousSMul 𝕜 (TangentSpace I x)`
variable [ContinuousSMul 𝕜 E] in
instance instContinuousSMul : ContinuousSMul 𝕜 (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `ContinuousConstSMul 𝕜 (TangentSpace I x)`
-- the following instance derives from the previous one, but through an instance with priority 100
-- which takes a long time to be found. We register a shortcut instance instead
variable [ContinuousConstSMul 𝕜 E] in
instance instContinuousConstSMul : ContinuousConstSMul 𝕜 (TangentSpace I x) := newtype_inst
-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `IsNormableSpace 𝕜 (TangentSpace I x)`
variable [IsNormableSpace 𝕜 E] in
instance instIsNormableSpace : IsNormableSpace 𝕜 (TangentSpace I x) := newtype_inst

/-! ### The identification with the model space, from the constructor and the projection -/

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: tangentSpaceCastModel
-- `continuous_toFun := ⟨fun _ h ↦ h⟩`: the transported topology unfolds to the topology of `E`.
def tangentSpaceCastModel (x : M) : TangentSpace I x ≃L[𝕜] E where
  toFun := TangentSpace.toModel
  invFun := TangentSpace.ofModel
  left_inv _ := rfl
  right_inv _ := rfl
  map_add' _ _ := rfl
  map_smul' _ _ := rfl
  continuous_toFun := ⟨fun _ h ↦ h⟩
  continuous_invFun := ⟨fun _ h ↦ h⟩

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: NormedSpace.fromTangentSpace
def NormedSpace.fromTangentSpace (v : E) : TangentSpace 𝓘(𝕜, E) v ≃L[𝕜] E :=
  tangentSpaceCastModel 𝓘(𝕜, E) v

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace.cast
/-- The tangent spaces at equal points are equivalent. -/
def TangentSpace.cast {x y : M} (_h : x = y) : TangentSpace I x ≃L[𝕜] TangentSpace I y where
  toFun v := ofModel v.toModel
  invFun v := ofModel v.toModel
  left_inv _ := rfl
  right_inv _ := rfl
  map_add' _ _ := rfl
  map_smul' _ _ := rfl
  continuous_toFun := ⟨fun _ h ↦ h⟩
  continuous_invFun := ⟨fun _ h ↦ h⟩

namespace TangentSpace

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace.cast_rfl
theorem cast_rfl (v : TangentSpace I x) : TangentSpace.cast I rfl v = v :=
  rfl

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace.cast_cast
theorem cast_cast {x y z : M} (h : x = y) (h' : y = z) (v : TangentSpace I x) :
    TangentSpace.cast I h' (TangentSpace.cast I h v) = TangentSpace.cast I (h.trans h') v :=
  rfl

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace.cast_heq
theorem cast_heq {y : M} (h : x = y) (v : TangentSpace I x) : HEq (TangentSpace.cast I h v) v := by
  subst h
  rfl

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: TangentSpace.cast_apply_section
theorem cast_apply_section {y : M} (h : x = y) (V : (z : M) → TangentSpace I z) :
    TangentSpace.cast I h (V x) = V y := by
  subst h
  rfl

end TangentSpace

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `Inhabited (TangentSpace I x)`
instance : Inhabited (TangentSpace I x) := ⟨0⟩

/-! ### `via_inst (C E)` with an existing transported instance argument -/

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `T2Space (TangentSpace I x)`
variable [T2Space E] in
instance : T2Space (TangentSpace I x) := via_inst (T2Space E)

-- Mathlib/Geometry/Manifold/IsManifold/ExtChartAt.lean: anonymous instance `FiniteDimensional 𝕜 (TangentSpace I x)`
-- (`Module.Finite` holds a `Submodule` equation; three instance arguments, of which `Module 𝕜`
-- and `AddCommGroup` come from the transported instances)
instance {M : Type u₃} [TopologicalSpace M] [ChartedSpace H M] {x : M} [FiniteDimensional 𝕜 E] :
    FiniteDimensional 𝕜 (TangentSpace I x) :=
  via_inst (FiniteDimensional 𝕜 E)

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `PathConnectedSpace (TangentSpace I x)`
-- (Mathlib: in `section Real` with `[NormedSpace ℝ E]`; the mini library has no real numbers.)
variable [PathConnectedSpace E] in
instance : PathConnectedSpace (TangentSpace I x) := newtype_inst

end TangentSpaceInstances

/-! ### Hand-written normed structures on the tangent spaces of a vector space

Mathlib/Geometry/Manifold/Riemannian/Basic.lean writes these two instances by hand. Mathlib builds
the metric with `IsEmbedding.comapMetricSpace` of `NormedSpace.fromTangentSpace x`; the mini
version below writes the distance directly. -/

section Riemannian

variable {𝕜 : Type u₁} [NontriviallyNormedField 𝕜]
  {E : Type u} [NormedAddCommGroup E] [NormedSpace 𝕜 E]

/-- `TangentSpace% x` in Mathlib. -/
local notation "TangentSpace% " x => TangentSpace 𝓘(𝕜, E) x

-- Mathlib/Geometry/Manifold/Riemannian/Basic.lean: normedAddCommGroupTangentSpaceVectorSpace
@[instance_reducible]
def normedAddCommGroupTangentSpaceVectorSpace (x : E) :
    NormedAddCommGroup (TangentSpace% x) :=
  { (inferInstance : AddCommGroup (TangentSpace% x)) with
    norm v := ‖NormedSpace.fromTangentSpace x v‖
    dist v w := dist (NormedSpace.fromTangentSpace x v) (NormedSpace.fromTangentSpace x w)
    dist_self _ := PseudoMetricSpace.dist_self _
    dist_comm _ _ := PseudoMetricSpace.dist_comm _ _
    dist_triangle _ _ _ := PseudoMetricSpace.dist_triangle _ _ _
    eq_of_dist_eq_zero h := congrArg TangentSpace.ofModel (MetricSpace.eq_of_dist_eq_zero h)
    dist_eq v w := NormedAddCommGroup.dist_eq v.toModel w.toModel }

attribute [local instance] normedAddCommGroupTangentSpaceVectorSpace

-- Mathlib/Geometry/Manifold/Riemannian/Basic.lean: normedSpaceTangentSpaceVectorSpace
@[instance_reducible]
def normedSpaceTangentSpaceVectorSpace (x : E) :
    NormedSpace 𝕜 (TangentSpace% x) :=
  -- Not `inferInstanceAs`: a `NormedSpace` congruence would fail at the unchanged scalars `ℝ`,
  -- because transporting a `NormedField` along the identity is not definitionally the identity.
  { (inferInstance : Module 𝕜 (TangentSpace% x)) with
    norm_smul_le c v := NormedSpace.norm_smul_le c (NormedSpace.fromTangentSpace x v) }

end Riemannian

/-! ## 3. Direct solver attempts, diamonds, and the limits of the solver -/

section Direct

variable {𝕜 : Type u₁} [NontriviallyNormedField 𝕜]
  {E : Type u} [NormedAddCommGroup E] [NormedSpace 𝕜 E]

local notation "TangentSpace% " x => TangentSpace 𝓘(𝕜, E) x

/-! ### The normed structures of `Riemannian/Basic.lean` by the solver

Mathlib writes `normedAddCommGroupTangentSpaceVectorSpace` by hand. The solver builds the
`NormedAddCommGroup` from `E` directly: it reuses the transported `AddCommGroup` and
`TopologicalSpace` instances, and the fields `toUniformSpace`, `toBornology`, `edist` of
`PseudoMetricSpace` and the field `dist` of `NormedAddCommGroup` have default values. -/

-- Mathlib/Geometry/Manifold/Riemannian/Basic.lean: normedAddCommGroupTangentSpaceVectorSpace
@[instance_reducible]
def normedAddCommGroupTangentSpaceVectorSpace' (x : E) :
    NormedAddCommGroup (TangentSpace% x) :=
  via_inst (NormedAddCommGroup E)

example (x : E) : NormedAddCommGroup (TangentSpace% x) := newtype_inst

-- the transported metric uses the existing topology and the existing group structure
example (x : E) :
    (normedAddCommGroupTangentSpaceVectorSpace' x).toMetricSpace.toPseudoMetricSpace.toUniformSpace.toTopologicalSpace =
      instTopologicalSpace 𝓘(𝕜, E) := by
  with_reducible_and_instances rfl
example (x : E) :
    (normedAddCommGroupTangentSpaceVectorSpace' x).toAddCommGroup = instAddCommGroup 𝓘(𝕜, E) := by
  with_reducible_and_instances rfl

-- Mathlib/Geometry/Manifold/Riemannian/Basic.lean: normedSpaceTangentSpaceVectorSpace
-- On top of the transported `NormedAddCommGroup`, the solver also builds the `NormedSpace`.
section
attribute [local instance] normedAddCommGroupTangentSpaceVectorSpace'
@[instance_reducible]
def normedSpaceTangentSpaceVectorSpace' (x : E) : NormedSpace 𝕜 (TangentSpace% x) :=
  via_inst (NormedSpace 𝕜 E)
end

-- Mathlib/Geometry/Manifold/Riemannian/Basic.lean: normedSpaceTangentSpaceVectorSpace
-- On top of the hand-written `NormedAddCommGroup` (the Mathlib situation), `via_inst` fails: the
-- instance argument `SeminormedAddCommGroup (TangentSpace% x)` is not the converted instance of
-- `E`, because its norm is `‖NormedSpace.fromTangentSpace x v‖`, written by hand. Mathlib writes
-- the `NormedSpace` by hand too.
section
attribute [local instance] normedAddCommGroupTangentSpaceVectorSpace
expect_failure "is not the converted instance argument" in
@[instance_reducible]
def normedSpaceTangentSpaceVectorSpace'' (x : E) : NormedSpace 𝕜 (TangentSpace% x) :=
  via_inst (NormedSpace 𝕜 E)
end

end Direct

/-! ### What the solver cannot do -/

section Limits

variable {𝕜 : Type u₁} [NontriviallyNormedField 𝕜]
  {E : Type u} [NormedAddCommGroup E] [NormedSpace 𝕜 E]
  {H : Type u₂} [TopologicalSpace H] (I : ModelWithCorners 𝕜 E H)
  {M : Type u₃} [TopologicalSpace M] [ChartedSpace H M] {x : M}

-- Mathlib/Geometry/Manifold/IsManifold/Basic.lean: anonymous instance `Module 𝕜 (TangentSpace I x)`
-- `deriving_newtype` applies `TangentSpace` to fresh parameters `p1 p2 …`, but the
-- class `Module 𝕜` refers to the section variable `𝕜`, not to the parameter `p1` of
-- `TangentSpace`. So the command looks for `Module 𝕜 p3` and fails. Mathlib writes
-- `instance : Module 𝕜 (TangentSpace I x) := newtype_inst` instead (see above).
expect_failure "failed to synthesize the source instance" in
deriving_newtype instance (Module 𝕜) for TangentSpace

end Limits

end Mini
