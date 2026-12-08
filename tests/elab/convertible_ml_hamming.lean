import Lean

/-!
Mathlib-free copy of the migration of `Hamming` from a `def` type synonym of a dependent function
type to a one-field structure. The file declares `Hamming` with `structure +defeq`. The solver
unseals it when it compares two propositions, so it proves the laws of the algebraic instances and
of the topologies.

The file mirrors these Mathlib files:
* `Mathlib/InformationTheory/Hamming.lean`: the structure `Hamming β` over `∀ i, β i`, the 15
  instances by `via_inst` (operation classes, the additive tower, `SMulWithZero`, `Module` with
  instance-implicit class arguments, `Inhabited`, `Nontrivial`, `DecidableEq`, and `Fintype` with
  a field block), the equivalences `toHamming`/`ofHamming` with the injectivity lemmas, the `rfl`
  lemmas `toHamming_zero`, ..., and the hand-written metric instance whose proofs now pass
  `ofHamming x` explicitly.
* `Mathlib/Data/Multiset/MapFold.lean`: `Convertible (Multiset α) (Multiset β)`. With it the
  solver converts the data of `Fintype`, a structure over `Finset`, which is a structure over the
  quotient `Multiset` with the proof field `nodup`. The user proves `nodup` and `complete` with
  `Multiset.nodup_map_iff_of_injective` and `Multiset.mem_map`.
* `Mathlib/Topology/MetricSpace/Pseudo/Defs.lean`, `Mathlib/Topology/UniformSpace/Defs.lean`,
  `Mathlib/Topology/Defs/Basic.lean`: the shape of `PseudoMetricSpace extends Dist` with the
  default fields `toUniformSpace` and `toBornology`, of `UniformSpace extends TopologicalSpace`,
  and of `TopologicalSpace` with the field `isOpen_sUnion`.

`expect_failure` shows that the solver cannot transport `Fintype` without the `Multiset`
instance, and that with it the solver cannot prove `nodup`. The last section transports
topologies.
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

universe u v w

namespace Mini

/-! ## Sets (shape of `Mathlib/Data/Set/Defs.lean`, where `Set` is a one-field structure) -/

structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

namespace Set
variable {α : Type u}
instance : Membership α (Set α) := ⟨fun s a => s.Mem a⟩
theorem ext {s t : Set α} (h : ∀ a, a ∈ s ↔ a ∈ t) : s = t := by
  cases s; cases t; exact congrArg _ (funext fun a => propext (h a))
def univ : Set α := ⟨fun _ => True⟩
instance : Inter (Set α) := ⟨fun s t => ⟨fun a => a ∈ s ∧ a ∈ t⟩⟩
def sUnion (S : Set (Set α)) : Set α := ⟨fun a => ∃ t ∈ S, a ∈ t⟩
def preimage {β : Type v} (f : α → β) (s : Set β) : Set α := ⟨fun a => f a ∈ s⟩
end Set

/-! ## Algebraic hierarchy (shape of `Mathlib/Algebra/Group/Defs.lean`) -/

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
class SMulWithZero (R : Type u) (M : Type v) [Zero R] [Zero M] extends SMulZeroClass R M where
  zero_smul : ∀ m : M, (0 : R) • m = 0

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

class Nontrivial (α : Type u) : Prop where
  exists_pair_ne : ∃ x y : α, x ≠ y

end Hierarchy

section Lemmas
variable {G : Type u} {M : Type u}
theorem add_assoc [AddSemigroup G] (a b c : G) : a + b + c = a + (b + c) :=
  AddSemigroup.add_assoc a b c
theorem add_comm [AddCommMagma G] (a b : G) : a + b = b + a := AddCommMagma.add_comm a b
theorem zero_add [AddZeroClass M] (a : M) : 0 + a = a := AddZeroClass.zero_add a
theorem add_zero [AddZeroClass M] (a : M) : a + 0 = a := AddZeroClass.add_zero a
theorem zero_nsmul [AddMonoid M] (a : M) : (0 : Nat) • a = 0 := AddMonoid.nsmul_zero a
theorem succ_nsmul [AddMonoid M] (a : M) (n : Nat) : (n + 1) • a = n • a + a :=
  AddMonoid.nsmul_succ n a
theorem sub_eq_add_neg [SubNegMonoid G] (a b : G) : a - b = a + -b :=
  SubNegMonoid.sub_eq_add_neg a b
theorem neg_add_cancel [AddGroup G] (a : G) : -a + a = 0 := AddGroup.neg_add_cancel a
end Lemmas

/-! ### Instances for dependent function types (shape of `Mathlib/Algebra/Group/Pi/Basic.lean`) -/

namespace Pi
variable {ι : Type u} {f : ι → Type v}

instance instZero [∀ i, Zero (f i)] : Zero (∀ i, f i) := ⟨fun _ => 0⟩
instance instAdd [∀ i, Add (f i)] : Add (∀ i, f i) := ⟨fun x y i => x i + y i⟩
instance instNeg [∀ i, Neg (f i)] : Neg (∀ i, f i) := ⟨fun x i => -x i⟩
instance instSub [∀ i, Sub (f i)] : Sub (∀ i, f i) := ⟨fun x y i => x i - y i⟩
instance instSMul {α : Type w} [∀ i, SMul α (f i)] : SMul α (∀ i, f i) := ⟨fun s x i => s • x i⟩

instance smulWithZero (α : Type w) [Zero α] [∀ i, Zero (f i)] [∀ i, SMulWithZero α (f i)] :
    SMulWithZero α (∀ i, f i) where
  smul_zero _ := funext fun _ => SMulZeroClass.smul_zero _
  zero_smul _ := funext fun _ => SMulWithZero.zero_smul _

instance addSemigroup [∀ i, AddSemigroup (f i)] : AddSemigroup (∀ i, f i) where
  add_assoc _ _ _ := funext fun _ => add_assoc ..
instance addCommSemigroup [∀ i, AddCommSemigroup (f i)] : AddCommSemigroup (∀ i, f i) where
  add_comm _ _ := funext fun _ => add_comm ..
instance addZeroClass [∀ i, AddZeroClass (f i)] : AddZeroClass (∀ i, f i) where
  zero_add _ := funext fun _ => zero_add _
  add_zero _ := funext fun _ => add_zero _
instance addMonoid [∀ i, AddMonoid (f i)] : AddMonoid (∀ i, f i) :=
  { addSemigroup, addZeroClass with
    nsmul n x i := n • x i
    nsmul_zero _ := funext fun _ => zero_nsmul _
    nsmul_succ _ _ := funext fun _ => succ_nsmul .. }
instance addCommMonoid [∀ i, AddCommMonoid (f i)] : AddCommMonoid (∀ i, f i) :=
  { addMonoid, addCommSemigroup with }
instance subNegMonoid [∀ i, SubNegMonoid (f i)] : SubNegMonoid (∀ i, f i) :=
  { addMonoid, instNeg, instSub with
    sub_eq_add_neg _ _ := funext fun _ => sub_eq_add_neg ..
    zsmul z x i := z • x i
    zsmul_zero' _ := funext fun _ => SubNegMonoid.zsmul_zero' _
    zsmul_succ' _ _ := funext fun _ => SubNegMonoid.zsmul_succ' ..
    zsmul_neg' _ _ := funext fun _ => SubNegMonoid.zsmul_neg' .. }
instance addGroup [∀ i, AddGroup (f i)] : AddGroup (∀ i, f i) where
  neg_add_cancel _ := funext fun _ => neg_add_cancel _
instance addCommGroup [∀ i, AddCommGroup (f i)] : AddCommGroup (∀ i, f i) :=
  { addGroup, addCommMonoid with }

instance module (α : Type w) [Semiring α] [∀ i, AddCommMonoid (f i)] [∀ i, Module α (f i)] :
    Module α (∀ i, f i) where
  one_smul _ := funext fun _ => MulAction.one_smul _
  mul_smul _ _ _ := funext fun _ => MulAction.mul_smul ..
  smul_zero _ := funext fun _ => DistribMulAction.smul_zero _
  smul_add _ _ _ := funext fun _ => DistribMulAction.smul_add ..
  add_smul _ _ _ := funext fun _ => Module.add_smul ..
  zero_smul _ := funext fun _ => Module.zero_smul _

open Classical in
instance nontrivial_at [Inhabited ι] [∀ i, Nonempty (f i)] [Nontrivial (f default)] :
    Nontrivial (∀ i, f i) := by
  obtain ⟨x, y, h⟩ := Nontrivial.exists_pair_ne (α := f default)
  let ext (z : f default) : ∀ i, f i := fun i =>
    if hi : i = default then hi ▸ z else Classical.choice inferInstance
  refine ⟨ext x, ext y, fun e => h ?_⟩
  simpa [ext] using congrFun e default

end Pi

/-! ## Multisets, finite sets, `Fintype` (shape of `Mathlib/Data/Multiset/Defs.lean`,
`Mathlib/Data/Finset/Defs.lean`, `Mathlib/Data/Fintype/Defs.lean`) -/

def Multiset (α : Type u) : Type u := Quotient (List.isSetoid α)

namespace Multiset
variable {α : Type u} {β : Type v}

def ofList (l : List α) : Multiset α := Quotient.mk _ l

def map (f : α → β) (s : Multiset α) : Multiset β :=
  Quot.liftOn s (fun l => ofList (l.map f)) fun _ _ p => Quot.sound (p.map f)

def Mem (s : Multiset α) (a : α) : Prop :=
  Quot.liftOn s (fun l => a ∈ l) fun _ _ p => propext p.mem_iff

instance : Membership α (Multiset α) := ⟨Mem⟩

def Nodup (s : Multiset α) : Prop :=
  Quot.liftOn s List.Nodup fun _ _ p => propext p.nodup_iff

theorem mem_map {f : α → β} {b : β} {s : Multiset α} : b ∈ map f s ↔ ∃ a, a ∈ s ∧ f a = b :=
  Quot.inductionOn s fun _ => List.mem_map

theorem nodup_map_iff_of_injective {f : α → β} {s : Multiset α} (d : Function.Injective f) :
    Nodup (map f s) ↔ Nodup s :=
  Quot.inductionOn s fun l => by
    show List.Pairwise _ (l.map f) ↔ List.Pairwise _ l
    rw [List.pairwise_map]
    exact ⟨List.Pairwise.imp fun h e => h (congrArg f e), List.Pairwise.imp fun h e => h (d e)⟩

instance decidableForallMultiset {p : α → Prop} [DecidablePred p] (s : Multiset α) :
    Decidable (∀ a ∈ s, p a) :=
  Quotient.recOnSubsingleton s fun l => List.decidableBAll p l

def countP (p : α → Bool) (s : Multiset α) : Nat :=
  Quot.liftOn s (fun l => (l.filter p).length) fun _ _ e => (e.filter p).length_eq

end Multiset

structure Finset (α : Type u) where
  val : Multiset α
  nodup : Multiset.Nodup val

instance {α : Type u} : Membership α (Finset α) := ⟨fun s a => a ∈ s.val⟩

@[simp] theorem Finset.mem_mk {α : Type u} {a : α} {s : Multiset α} {nd : s.Nodup} :
    a ∈ Finset.mk s nd ↔ a ∈ s := Iff.rfl

class Fintype (α : Type u) where
  elems : Finset α
  complete : ∀ x : α, x ∈ elems

def Finset.univ {α : Type u} [Fintype α] : Finset α := Fintype.elems

instance Fintype.decidableForallFintype {α : Type u} {p : α → Prop} [DecidablePred p]
    [Fintype α] : Decidable (∀ a, p a) :=
  decidable_of_iff (∀ a ∈ (Finset.univ : Finset α).val, p a)
    ⟨fun h a => h a (Fintype.complete a), fun h a _ => h a⟩

instance Fintype.decidablePiFintype {ι : Type u} {β : ι → Type v} [∀ i, DecidableEq (β i)]
    [Fintype ι] : DecidableEq (∀ i, β i) := fun f g =>
  decidable_of_iff (∀ i, f i = g i) ⟨funext, fun h _ => h ▸ rfl⟩

instance : Fintype Unit := ⟨⟨Multiset.ofList [()], List.nodup_cons.2 ⟨by simp, List.nodup_nil⟩⟩,
  fun _ => List.mem_singleton.2 rfl⟩

/- In Mathlib this instance is `Pi.instFintype`, built from `Fintype.piFinset`. The construction
needs `Multiset.pi` and its lemmas. The solver only reads the type of the source instance, so the
stub leaves the value open. -/
instance Pi.instFintype {ι : Type u} {β : ι → Type v} [DecidableEq ι] [Fintype ι]
    [∀ i, Fintype (β i)] : Fintype (∀ i, β i) :=
  sorry

/-! ## Equivalences -/

structure Equiv (α : Sort u) (β : Sort v) where
  toFun : α → β
  invFun : β → α
  left_inv : ∀ x, invFun (toFun x) = x
  right_inv : ∀ x, toFun (invFun x) = x

infixl:25 " ≃ " => Equiv

namespace Equiv
variable {α : Sort u} {β : Sort v}
instance : CoeFun (α ≃ β) fun _ => α → β := ⟨Equiv.toFun⟩
-- Mathlib: `@[symm, implicit_reducible] protected def Equiv.symm`.
@[implicit_reducible] def symm (e : α ≃ β) : β ≃ α := ⟨e.invFun, e.toFun, e.right_inv, e.left_inv⟩
theorem injective (e : α ≃ β) : Function.Injective e := fun a b h => by
  rw [← e.left_inv a, ← e.left_inv b]
  exact congrArg e.invFun h
end Equiv

/-! ## `Mathlib/InformationTheory/Hamming.lean` -/

/-! ### before `Mathlib/Data/Multiset/MapFold.lean` declared `Convertible (Multiset α) (Multiset β)`

`Multiset` is a quotient, not a structure, so no structural rule applies to it. -/

section
variable {ι : Type u} {β : ι → Type v}

-- Hypothetical early state of `Mathlib/InformationTheory/Hamming.lean`: the `Fintype` instance
-- without a `Convertible` instance for `Multiset`.
structure +defeq Hamming₀ (β : ι → Type v) : Type (max u v) where
  toHamming' ::
  ofHamming' : ∀ i, β i

expect_failure "Multiset" in
instance [DecidableEq ι] [Fintype ι] [∀ i, Fintype (β i)] : Fintype (Hamming₀ β) :=
  via_inst (Fintype (∀ i, β i))

end

-- Mathlib/Data/Multiset/MapFold.lean: instConvertibleMultiset
instance {α β : Type u} [Convertible α β] : Convertible (Multiset α) (Multiset β) :=
  ⟨Multiset.map Convertible.convert⟩

/- With the `Multiset` instance, the solver converts `elems.val` with `Multiset.map toHamming'`.
Then it cannot prove the field `nodup` of `Finset`, `(s.map toHamming').Nodup`, from `s.Nodup`:
`Multiset.map` does not reduce on a variable `s`, so the two propositions are not definitionally
equal, also with `Hamming₀` unsealed. `nodup` is a field of the data field `elems`, so the user
gives `elems` (see `Hamming.instFintype` below). -/
expect_failure "elems.nodup" in
instance {ι : Type u} {β : ι → Type v} [DecidableEq ι] [Fintype ι] [∀ i, Fintype (β i)] :
    Fintype (Hamming₀ β) :=
  via_inst (Fintype (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming
structure +defeq Hamming {ι : Type u} (β : ι → Type v) : Type (max u v) where
  toHamming' ::
  ofHamming' : ∀ i, β i

namespace Hamming

variable {α : Type w} {ι : Type u} {β : ι → Type v}

/-! Instances inherited from normal Pi types. -/

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instInhabited
instance [∀ i, Inhabited (β i)] : Inhabited (Hamming β) :=
  via_inst (Inhabited (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instFintype
-- The user gives `elems` with the proof of `nodup` by `Multiset.nodup_map_iff_of_injective`, and
-- `complete` by `Multiset.mem_map`.
instance [DecidableEq ι] [Fintype ι] [∀ i, Fintype (β i)] : Fintype (Hamming β) :=
  via_inst (Fintype (∀ i, β i)) {
    elems := ⟨Multiset.map toHamming' Fintype.elems.val,
      (Multiset.nodup_map_iff_of_injective fun _ _ h => congrArg ofHamming' h).2
        Fintype.elems.nodup⟩
    complete x := Multiset.mem_map.2 ⟨x.ofHamming', Fintype.complete _, rfl⟩
  }

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instNontrivial
instance [Inhabited ι] [∀ i, Nonempty (β i)] [Nontrivial (β default)] : Nontrivial (Hamming β) :=
  via_inst (Nontrivial (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instDecidableEq
instance [Fintype ι] [∀ i, DecidableEq (β i)] : DecidableEq (Hamming β) :=
  via_inst (DecidableEq (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instZero
instance [∀ i, Zero (β i)] : Zero (Hamming β) :=
  via_inst (Zero (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instNeg
instance [∀ i, Neg (β i)] : Neg (Hamming β) :=
  via_inst (Neg (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instAdd
instance [∀ i, Add (β i)] : Add (Hamming β) :=
  via_inst (Add (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instSub
instance [∀ i, Sub (β i)] : Sub (Hamming β) :=
  via_inst (Sub (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instSMul
instance [∀ i, SMul α (β i)] : SMul α (Hamming β) :=
  via_inst (SMul α (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instSMulWithZero
instance [Zero α] [∀ i, Zero (β i)] [∀ i, SMulWithZero α (β i)] : SMulWithZero α (Hamming β) :=
  via_inst (SMulWithZero α (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instAddMonoid
instance [∀ i, AddMonoid (β i)] : AddMonoid (Hamming β) :=
  via_inst (AddMonoid (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instAddGroup
instance [∀ i, AddGroup (β i)] : AddGroup (Hamming β) :=
  via_inst (AddGroup (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instAddCommMonoid
instance [∀ i, AddCommMonoid (β i)] : AddCommMonoid (Hamming β) :=
  via_inst (AddCommMonoid (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instAddCommGroup
instance [∀ i, AddCommGroup (β i)] : AddCommGroup (Hamming β) :=
  via_inst (AddCommGroup (∀ i, β i))

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instModule
instance (α) [Semiring α] (β : ι → Type v) [∀ i, AddCommMonoid (β i)] [∀ i, Module α (β i)] :
    Module α (Hamming β) :=
  via_inst (Module α (∀ i, β i))

/-! API to/from the type synonym. -/

-- Mathlib/InformationTheory/Hamming.lean: Hamming.toHamming
def toHamming : (∀ i, β i) ≃ Hamming β :=
  ⟨toHamming', ofHamming', fun _ ↦ rfl, fun _ ↦ rfl⟩

-- Mathlib/InformationTheory/Hamming.lean: Hamming.ofHamming
def ofHamming : Hamming β ≃ ∀ i, β i :=
  toHamming.symm

theorem toHamming_ofHamming (x : Hamming β) : toHamming (ofHamming x) = x := rfl
theorem ofHamming_toHamming (x : ∀ i, β i) : ofHamming (toHamming x) = x := rfl

-- Mathlib/InformationTheory/Hamming.lean: Hamming.toHamming_inj
theorem toHamming_inj {x y : ∀ i, β i} : toHamming x = toHamming y ↔ x = y :=
  toHamming.injective.eq_iff

-- Mathlib/InformationTheory/Hamming.lean: Hamming.ofHamming_inj
theorem ofHamming_inj {x y : Hamming β} : ofHamming x = ofHamming y ↔ x = y :=
  ofHamming.injective.eq_iff

/-! The transported operations reduce to the operations on `∀ i, β i`. -/

-- Mathlib/InformationTheory/Hamming.lean: Hamming.toHamming_zero
theorem toHamming_zero [∀ i, Zero (β i)] : toHamming (0 : ∀ i, β i) = 0 := rfl
-- Mathlib/InformationTheory/Hamming.lean: Hamming.ofHamming_zero
theorem ofHamming_zero [∀ i, Zero (β i)] : ofHamming (0 : Hamming β) = 0 := rfl
-- Mathlib/InformationTheory/Hamming.lean: Hamming.toHamming_neg
theorem toHamming_neg [∀ i, Neg (β i)] {x : ∀ i, β i} : toHamming (-x) = -toHamming x := rfl
-- Mathlib/InformationTheory/Hamming.lean: Hamming.ofHamming_add
theorem ofHamming_add [∀ i, Add (β i)] {x y : Hamming β} :
    ofHamming (x + y) = ofHamming x + ofHamming y := rfl
-- Mathlib/InformationTheory/Hamming.lean: Hamming.toHamming_sub
theorem toHamming_sub [∀ i, Sub (β i)] {x y : ∀ i, β i} :
    toHamming (x - y) = toHamming x - toHamming y := rfl
-- Mathlib/InformationTheory/Hamming.lean: Hamming.ofHamming_smul
theorem ofHamming_smul [∀ i, SMul α (β i)] {r : α} {x : Hamming β} :
    ofHamming (r • x) = r • ofHamming x := rfl

/-! The transported `Fintype` is `Multiset.map toHamming'` over the elements of the Pi type, and
the transported `DecidableEq` decides through `ofHamming'`. -/

example [DecidableEq ι] [Fintype ι] [∀ i, Fintype (β i)] :
    (Fintype.elems : Finset (Hamming β)).val =
      Multiset.map toHamming' (Fintype.elems : Finset (∀ i, β i)).val := by
  with_reducible_and_instances rfl

example [Fintype ι] [∀ i, DecidableEq (β i)] (x y : Hamming β) :
    (inferInstance : Decidable (x = y)) =
      decidable_of_iff (x.ofHamming' = y.ofHamming') ofHamming_inj := by
  with_reducible_and_instances rfl

example : ¬ ((toHamming fun _ : Unit => (1 : Nat)) = toHamming fun _ => 2) := by decide

/-! The diamond between `AddCommGroup` and `AddCommMonoid` closes reducibly. -/

example [∀ i, AddCommGroup (β i)] :
    (AddCommGroup.toAddCommMonoid : AddCommMonoid (Hamming β)) = instAddCommMonoid := by
  with_reducible_and_instances rfl

end Hamming

/-! ## Metric structure (shape of the `Mathlib/Topology` classes)

`Hamming` has its own metric, so Mathlib writes the metric instances by hand. After the
migration, the proofs pass `ofHamming x` to the lemmas about `∀ i, β i`, because `x : Hamming β`
is no longer a function. -/

structure Filter (α : Type u) where
  sets : Set (Set α)
  univ_sets : Set.univ ∈ sets
  inter_sets {x y} : x ∈ sets → y ∈ sets → x ∩ y ∈ sets

class TopologicalSpace (X : Type u) where
  protected IsOpen : Set X → Prop
  protected isOpen_univ : IsOpen Set.univ
  protected isOpen_inter : ∀ s t, IsOpen s → IsOpen t → IsOpen (s ∩ t)
  protected isOpen_sUnion : ∀ s, (∀ t ∈ s, IsOpen t) → IsOpen (Set.sUnion s)

@[instance_reducible]
def TopologicalSpace.induced {X : Type u} {Y : Type v} (f : X → Y) (t : TopologicalSpace Y) :
    TopologicalSpace X where
  IsOpen s := ∃ s', t.IsOpen s' ∧ Set.preimage f s' = s
  isOpen_univ := ⟨Set.univ, t.isOpen_univ, rfl⟩
  isOpen_inter := by
    rintro s₁ s₂ ⟨s'₁, hs₁, rfl⟩ ⟨s'₂, hs₂, rfl⟩
    exact ⟨s'₁ ∩ s'₂, t.isOpen_inter _ _ hs₁ hs₂, rfl⟩
  isOpen_sUnion S h := by
    refine ⟨Set.sUnion ⟨fun u => t.IsOpen u ∧ Set.preimage f u ∈ S⟩, ?_, ?_⟩
    · exact t.isOpen_sUnion _ fun u hu => hu.1
    · refine Set.ext fun a => ⟨?_, ?_⟩
      · rintro ⟨u, ⟨_, hu⟩, ha⟩
        exact ⟨_, hu, ha⟩
      · rintro ⟨s, hs, ha⟩
        obtain ⟨u, hu, rfl⟩ := h s hs
        exact ⟨u, ⟨hu, hs⟩, ha⟩

/-- The uniformity is a filter on `α × α`; its topology is a field of the parent. -/
class UniformSpace (α : Type u) extends TopologicalSpace α where
  protected uniformity : Filter (α × α)
  protected refl : ∀ s ∈ uniformity.sets, ∀ a, (a, a) ∈ s
  protected isOpen_uniformity :
    ∀ s, IsOpen s ↔ ∀ x ∈ s, Set.ofPred (fun p : α × α => p.1 = x → p.2 ∈ s) ∈ uniformity.sets

structure Bornology (α : Type u) where
  cobounded : Filter α

class Dist (α : Type u) where
  dist : α → α → Nat

export Dist (dist)

@[instance_reducible]
def UniformSpace.ofDist {α : Type u} (d : α → α → Nat) (dist_self : ∀ x, d x x = 0) :
    UniformSpace α where
  IsOpen s := ∀ x ∈ s, ∀ y, d x y = 0 → y ∈ s
  isOpen_univ _ _ _ _ := trivial
  isOpen_inter _ _ hs ht x hx y hy := ⟨hs x hx.1 y hy, ht x hx.2 y hy⟩
  isOpen_sUnion _ h x := fun ⟨t, ht, hx⟩ y hy => ⟨t, ht, h t ht x hx y hy⟩
  uniformity :=
    { sets := ⟨fun s => ∀ a b, d a b = 0 → (a, b) ∈ s⟩
      univ_sets := fun _ _ _ => trivial
      inter_sets := fun hx hy a b h => ⟨hx a b h, hy a b h⟩ }
  refl _ hs a := hs a a (dist_self a)
  isOpen_uniformity _ := by
    constructor
    · intro h x hx a b hab (hax : a = x)
      subst hax
      exact h a hx b hab
    · intro h x hx y hy
      exact h x hx x y hy rfl

def Bornology.ofDist {α : Type u} (_d : α → α → Nat) : Bornology α :=
  ⟨{ sets := ⟨fun _ => True⟩, univ_sets := trivial, inter_sets := fun _ _ => trivial }⟩

class PseudoMetricSpace (α : Type u) extends Dist α where
  dist_self : ∀ x : α, dist x x = 0
  dist_comm : ∀ x y : α, dist x y = dist y x
  toUniformSpace : UniformSpace α := .ofDist dist dist_self
  uniformity_dist :
      toUniformSpace.uniformity.sets = ⟨fun s => ∀ a b, dist a b = 0 → (a, b) ∈ s⟩ := by
    intros; rfl
  toBornology : Bornology α := Bornology.ofDist dist

attribute [instance_reducible, instance] PseudoMetricSpace.toUniformSpace

/-! ### Hamming distance (shape of `hammingDist` in `Mathlib/InformationTheory/Hamming.lean`) -/

section HammingDist
variable {ι : Type u} {β : ι → Type v} [Fintype ι] [∀ i, DecidableEq (β i)]

def hammingDist (x y : ∀ i, β i) : Nat :=
  (Finset.univ : Finset ι).val.countP fun i => !decide (x i = y i)

theorem hammingDist_self (x : ∀ i, β i) : hammingDist x x = 0 := by
  unfold hammingDist
  induction (Finset.univ : Finset ι).val using Quot.inductionOn with
  | h l => simp [Multiset.countP, Quot.liftOn]

theorem hammingDist_comm (x y : ∀ i, β i) : hammingDist x y = hammingDist y x := by
  unfold hammingDist
  induction (Finset.univ : Finset ι).val using Quot.inductionOn with
  | h l => simp only [Multiset.countP, Quot.liftOn, @eq_comm _ (x _)]

end HammingDist

namespace Hamming
variable {ι : Type u} {β : ι → Type v} [Fintype ι] [∀ i, DecidableEq (β i)]

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instDist
instance : Dist (Hamming β) :=
  ⟨fun x y => hammingDist (ofHamming x) (ofHamming y)⟩

theorem dist_eq_hammingDist (x y : Hamming β) :
    dist x y = hammingDist (ofHamming x) (ofHamming y) :=
  rfl

-- Mathlib/InformationTheory/Hamming.lean: Hamming.instPseudoMetricSpace
instance : PseudoMetricSpace (Hamming β) where
  dist_self x := by
    rw [dist_eq_hammingDist]
    exact hammingDist_self (ofHamming x)
  dist_comm x y := by
    rw [dist_eq_hammingDist, dist_eq_hammingDist]
    exact hammingDist_comm (ofHamming x) (ofHamming y)

end Hamming

/-! ## Topologies on `Hamming`

The solver converts the open sets as preimages, `IsOpen s := IsOpen {a | s (toHamming' a)}`. The
field `isOpen_sUnion` then needs `⋃₀` of a family of preimages to be the preimage of `⋃₀`. With
`Hamming` unsealed, the two sides are definitionally equal, so the solver proves the field. For a
plain structure the user gives `isOpen_sUnion` in a field block (see `convertible_fields.lean`). -/

namespace Topologies

variable {ι : Type u} {β : ι → Type v}

instance [TopologicalSpace (∀ i, β i)] : TopologicalSpace (Hamming β) :=
  via_inst (TopologicalSpace (∀ i, β i))

-- The topology inside `UniformSpace`.
instance [UniformSpace (∀ i, β i)] : UniformSpace (Hamming β) :=
  via_inst (UniformSpace (∀ i, β i))

-- The topology inside the default field `toUniformSpace` of `PseudoMetricSpace`.
instance [PseudoMetricSpace (∀ i, β i)] : PseudoMetricSpace (Hamming β) :=
  via_inst (PseudoMetricSpace (∀ i, β i))

/- `Dist` has no proof field, so the solver transports it. -/
instance [Dist (∀ i, β i)] : Dist (Hamming β) := via_inst (Dist (∀ i, β i))

end Topologies

end Mini
