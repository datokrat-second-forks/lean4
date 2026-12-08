import Lean

/-!
Mathlib-free copy of the downstream proofs after the `OrderDual` migration to
`structure +defeq OrderDual α where toDual' :: ofDual' : α`. The definitions and the
instances are in `convertible_ml_orderdual.lean`. This file repeats the small part of them that the
proofs need.

Mathlib has 82 declaration-level `unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in` after
the migration. They keep the green proofs that use `αᵒᵈ` and `α` interchangeably. This file
covers each kind once. For each kind it has the Mathlib escape (`unseal … in`), the same proof
without the escape, the direct `convert%` attempt, and, where one exists, a form that compiles
without unsealing (`convert%` on a reverted goal, or explicit `toDual`/`ofDual`).

* P1 codomain dual `foo (β := βᵒᵈ) hf r` (`Analysis/Convex/Basic.lean`,
  `Order/Interval/Finset/Basic.lean`, `Topology/Semicontinuity/Basic.lean`,
  `MeasureTheory/Function/LocallyIntegrable.lean`);
* P2 domain dual `foo (α := αᵒᵈ) …` with filters and neighbourhoods (`Topology/Order/IsLUB.lean`,
  `Topology/Order/Basic.lean`, `Topology/Order/LeftRightNhds.lean`, `Dynamics/PeriodicPts/Lemmas.lean`);
* P3 a `dual` lemma followed by a lemma about the dual (`Topology/Order/LeftRightLim.lean`,
  `CategoryTheory/ObjectProperty/Orthogonal.lean`, `Order/Atoms.lean` Pi instances);
* P4 proofs by `id`, `And.symm`, `rfl` and the double dual (`Analysis/Convex/Quasiconvex.lean`,
  `Order/TransfiniteIteration.lean`, `Topology/EMetricSpace/BoundedVariation.lean`,
  `Order/Atoms.lean`);
* P5 dual instances `C α ⟹ C' αᵒᵈ` (`Topology/Order/LiminfLimsup.lean`,
  `Topology/Order/Lattice.lean`);
* P6 data that uses `αᵒᵈ = α` (`Order/Sum/Order.lean`, `RingTheory/Spectrum/Prime/Topology.lean`).
-/

set_option linter.unusedVariables false

open Lean Elab Command in
/--
`expect_failure "text" in cmd` elaborates `cmd` and requires an error that contains `text`.
It reports each error as an information message and then restores the environment.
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
variable {α : Type u} {β : Type v} {γ : Type w}

/-! ## 1. Mini hierarchy (a subset of `convertible_ml_orderdual.lean`) -/

structure Set (α : Type u) where
  ofPred ::
  protected Mem : α → Prop

namespace Set
instance : Membership α (Set α) := ⟨fun s a => s.Mem a⟩
def preimage (f : α → β) (s : Set β) : Set α := ofPred fun a => f a ∈ s
infixl:80 " ⁻¹' " => preimage
def univ : Set α := ofPred fun _ => True
protected def inter (s t : Set α) : Set α := ofPred fun a => a ∈ s ∧ a ∈ t
instance : Inter (Set α) := ⟨Set.inter⟩
def sUnion (S : Set (Set α)) : Set α := ofPred fun a => ∃ t, t ∈ S ∧ a ∈ t
prefix:110 "⋃₀ " => sUnion
protected def Subset (s t : Set α) : Prop := ∀ ⦃a⦄, a ∈ s → a ∈ t
instance : LE (Set α) := ⟨Set.Subset⟩
def image (f : α → β) (s : Set α) : Set β := ofPred fun b => ∃ a, a ∈ s ∧ f a = b
def Iic [LE α] (a : α) : Set α := ofPred fun x => x ≤ a
def Ici [LE α] (a : α) : Set α := ofPred fun x => a ≤ x
def Iio [LT α] (a : α) : Set α := ofPred fun x => x < a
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
end Equiv

class Preorder (α : Type u) extends LE α, LT α where
  le_refl : ∀ a : α, a ≤ a
  le_trans : ∀ a b c : α, a ≤ b → b ≤ c → a ≤ c
  lt := fun a b => a ≤ b ∧ ¬b ≤ a
  lt_iff_le_not_ge : ∀ a b : α, a < b ↔ a ≤ b ∧ ¬b ≤ a := by intros; rfl

class PartialOrder (α : Type u) extends Preorder α where
  le_antisymm : ∀ a b : α, a ≤ b → b ≤ a → a = b

theorem le_refl [Preorder α] (a : α) : a ≤ a := Preorder.le_refl a
theorem le_trans [Preorder α] {a b c : α} : a ≤ b → b ≤ c → a ≤ c := Preorder.le_trans a b c
theorem le_antisymm [PartialOrder α] {a b : α} : a ≤ b → b ≤ a → a = b :=
  PartialOrder.le_antisymm a b

instance : Preorder Nat where
  le_refl := Nat.le_refl
  le_trans _ _ _ := Nat.le_trans
  lt_iff_le_not_ge _ _ := Nat.lt_iff_le_and_not_ge

def Monotone [Preorder α] [Preorder β] (f : α → β) : Prop := ∀ ⦃a b⦄, a ≤ b → f a ≤ f b
def Antitone [Preorder α] [Preorder β] (f : α → β) : Prop := ∀ ⦃a b⦄, a ≤ b → f b ≤ f a
def MonotoneOn [Preorder α] [Preorder β] (f : α → β) (s : Set α) : Prop :=
  ∀ ⦃a⦄, a ∈ s → ∀ ⦃b⦄, b ∈ s → a ≤ b → f a ≤ f b
def AntitoneOn [Preorder α] [Preorder β] (f : α → β) (s : Set α) : Prop :=
  ∀ ⦃a⦄, a ∈ s → ∀ ⦃b⦄, b ∈ s → a ≤ b → f b ≤ f a
def upperBounds [LE α] (s : Set α) : Set α := Set.ofPred fun x => ∀ ⦃a⦄, a ∈ s → a ≤ x
def lowerBounds [LE α] (s : Set α) : Set α := Set.ofPred fun x => ∀ ⦃a⦄, a ∈ s → x ≤ a

/-- Topology, reduced to the open sets. -/
class TopologicalSpace (X : Type u) where
  protected IsOpen : Set X → Prop
  protected isOpen_univ : IsOpen Set.univ
  protected isOpen_inter : ∀ s t, IsOpen s → IsOpen t → IsOpen (s ∩ t)
  protected isOpen_sUnion : ∀ s : Set (Set X), (∀ t, t ∈ s → IsOpen t) → IsOpen (⋃₀ s)

def IsOpen [TopologicalSpace X] (s : Set X) : Prop := TopologicalSpace.IsOpen s

/-- The filter structure, reduced to the sets and one law. -/
structure Filter (α : Type u) where
  sets : Set (Set α)
  univ_sets : Set.univ ∈ sets

def Filter.principal (s : Set α) : Filter α := ⟨Set.ofPred fun t => s ≤ t, fun _ _ => trivial⟩
def Filter.atTop [Preorder α] : Filter α :=
  ⟨Set.ofPred fun s => (∀ x, x ∈ s) ∨ ∃ a, ∀ b, a ≤ b → b ∈ s, .inl fun _ => trivial⟩
def Filter.atBot [Preorder α] : Filter α :=
  ⟨Set.ofPred fun s => (∀ x, x ∈ s) ∨ ∃ a, ∀ b, b ≤ a → b ∈ s, .inl fun _ => trivial⟩
def Filter.Tendsto (f : α → β) (l₁ : Filter α) (l₂ : Filter β) : Prop :=
  ∀ s, s ∈ l₂.sets → f ⁻¹' s ∈ l₁.sets
def nhds [TopologicalSpace X] (x : X) : Filter X :=
  ⟨Set.ofPred fun s => ∃ t, IsOpen t ∧ x ∈ t ∧ t ≤ s,
    ⟨Set.univ, TopologicalSpace.isOpen_univ, trivial, fun _ _ => trivial⟩⟩
/-- The punctured left neighbourhoods `𝓝[<] x`. -/
def nhdsLT [TopologicalSpace X] [Preorder X] (x : X) : Filter X :=
  ⟨Set.ofPred fun s => ∃ t, IsOpen t ∧ x ∈ t ∧ ∀ y, y ∈ t → y < x → y ∈ s,
    ⟨Set.univ, TopologicalSpace.isOpen_univ, trivial, fun _ _ _ => trivial⟩⟩
open Filter (Tendsto atTop atBot principal)

/-- A mixin whose instance for `αᵒᵈ` is a dual instance written by hand. -/
class ClosedIicTopology (α : Type u) [TopologicalSpace α] [Preorder α] : Prop where
  isOpen_Iio' : ∀ a : α, IsOpen (Set.Iio a) → IsOpen (Set.Iio a)

/-! ## 2. `OrderDual` (`Mathlib/Order/OrderDual.lean`, `Topology/Constructions.lean`) -/

structure +defeq OrderDual (α : Type u) where
  toDual' ::
  ofDual' : α

notation:max α "ᵒᵈ" => OrderDual α

namespace OrderDual
@[implicit_reducible] def toDual : α ≃ αᵒᵈ := ⟨toDual', ofDual', fun _ => rfl, fun _ => rfl⟩
@[implicit_reducible] def ofDual : αᵒᵈ ≃ α := toDual.symm
instance (α : Type u) [h : LE α] : LE αᵒᵈ := ⟨fun a b => h.le b.ofDual' a.ofDual'⟩
instance (α : Type u) [h : LT α] : LT αᵒᵈ := ⟨fun a b => h.lt b.ofDual' a.ofDual'⟩
instance (α : Type u) [h : Min α] : Max αᵒᵈ := ⟨fun a b => toDual' (h.min a.ofDual' b.ofDual')⟩
instance (α : Type u) [h : Max α] : Min αᵒᵈ := ⟨fun a b => toDual' (h.max a.ofDual' b.ofDual')⟩
instance (α : Type u) [Preorder α] : Preorder αᵒᵈ where
  le_refl _ := le_refl (α := α) _
  le_trans _ _ _ hab hbc := le_trans (α := α) hbc hab
  lt_iff_le_not_ge _ _ := Preorder.lt_iff_le_not_ge (α := α) _ _
instance (α : Type u) [PartialOrder α] : PartialOrder αᵒᵈ where
  le_antisymm a b hab hba := congrArg toDual' (@le_antisymm α _ a.ofDual' b.ofDual' hba hab)
theorem toDual_le_toDual [LE α] {a b : α} : toDual a ≤ toDual b ↔ b ≤ a := .rfl
theorem toDual_lt_toDual [LT α] {a b : α} : toDual a < toDual b ↔ b < a := .rfl
@[elab_as_elim, cases_eliminator, induction_eliminator]
protected def rec {motive : αᵒᵈ → Sort w} (toDual : ∀ a : α, motive (toDual a)) :
    ∀ a : αᵒᵈ, motive a := fun a => toDual (ofDual a)
instance instTopologicalSpace [TopologicalSpace X] : TopologicalSpace Xᵒᵈ :=
  via_inst (TopologicalSpace X)
-- Mathlib/Topology/Order/OrderClosed.lean: `ClosedIciTopology αᵒᵈ` from `ClosedIicTopology α`
-- (with `to_dual` the other direction); a dual instance written by hand.
instance [TopologicalSpace X] [Preorder X] [ClosedIicTopology X] : ClosedIicTopology Xᵒᵈ :=
  ⟨fun _ h => h⟩
end OrderDual
open OrderDual

theorem Monotone.dual_right [Preorder α] [Preorder β] {f : α → β} (hf : Monotone f) :
    Antitone (toDual ∘ f) := fun _ _ h => hf h
theorem Antitone.dual_right [Preorder α] [Preorder β] {f : α → β} (hf : Antitone f) :
    Monotone (toDual ∘ f) := fun _ _ h => hf h

/-! ## 3. Downstream proofs -/

/-! ### P1. Codomain dual: `foo (β := βᵒᵈ) hf r`

The green proof instantiates a lemma about `f : α → βᵒᵈ` with `f : α → β` and passes `r : β` at
type `βᵒᵈ`. The elaborator rejects the arguments, not the solver: `convert%` elaborates its
argument first, so the direct `convert%` attempt fails in the same way. With the dual function and
the dual value named (`toDual ∘ f`, `toDual r`) the proof compiles without unsealing, because the
elaborator reduces `ofDual' (toDual' x)` to `x`. -/

def ConvexLike [Preorder α] (s : Set α) : Prop :=
  ∀ ⦃a⦄, a ∈ s → ∀ ⦃b⦄, b ∈ s → ∀ c, a ≤ c → c ≤ b → c ∈ s

theorem MonotoneOn.convex_ge [Preorder α] [Preorder β] {f : α → β} {s : Set α}
    (hf : MonotoneOn f s) (hs : ConvexLike s) (r : β) :
    ConvexLike (Set.ofPred fun x => x ∈ s ∧ r ≤ f x) :=
  fun _ ha _ hb c hac hcb => ⟨hs ha.1 hb.1 c hac hcb, le_trans ha.2 (hf ha.1 (hs ha.1 hb.1 c hac hcb) hac)⟩

-- Mathlib/Analysis/Convex/Basic.lean: AntitoneOn.convex_le
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem AntitoneOn.convex_le [Preorder α] [Preorder β] {f : α → β} {s : Set α}
    (hf : AntitoneOn f s) (hs : ConvexLike s) (r : β) :
    ConvexLike (Set.ofPred fun x => x ∈ s ∧ f x ≤ r) :=
  MonotoneOn.convex_ge (β := βᵒᵈ) hf hs r

expect_failure "Application type mismatch" in
theorem AntitoneOn.convex_le' [Preorder α] [Preorder β] {f : α → β} {s : Set α}
    (hf : AntitoneOn f s) (hs : ConvexLike s) (r : β) :
    ConvexLike (Set.ofPred fun x => x ∈ s ∧ f x ≤ r) :=
  MonotoneOn.convex_ge (β := βᵒᵈ) hf hs r

expect_failure "Application type mismatch" in
theorem AntitoneOn.convex_le' [Preorder α] [Preorder β] {f : α → β} {s : Set α}
    (hf : AntitoneOn f s) (hs : ConvexLike s) (r : β) :
    ConvexLike (Set.ofPred fun x => x ∈ s ∧ f x ≤ r) :=
  convert% MonotoneOn.convex_ge (β := βᵒᵈ) hf hs r

example [Preorder α] [Preorder β] {f : α → β} {s : Set α}
    (hf : AntitoneOn f s) (hs : ConvexLike s) (r : β) :
    ConvexLike (Set.ofPred fun x => x ∈ s ∧ f x ≤ r) :=
  MonotoneOn.convex_ge (f := toDual ∘ f) hf hs (toDual r)

-- Mathlib/Order/Interval/Finset/Basic.lean: antitone_iff_forall_covBy (an `Iff` with `f`
-- explicit)
theorem monotone_iff_forall_le [Preorder α] [Preorder β] (f : α → β) :
    Monotone f ↔ ∀ a b : α, a ≤ b → f a ≤ f b := Iff.rfl

unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem antitone_iff_forall_le [Preorder α] [Preorder β] (f : α → β) :
    Antitone f ↔ ∀ a b : α, a ≤ b → f b ≤ f a :=
  monotone_iff_forall_le (β := βᵒᵈ) f

expect_failure "Application type mismatch" in
theorem antitone_iff_forall_le' [Preorder α] [Preorder β] (f : α → β) :
    Antitone f ↔ ∀ a b : α, a ≤ b → f b ≤ f a :=
  convert% monotone_iff_forall_le (β := βᵒᵈ) f

example [Preorder α] [Preorder β] (f : α → β) : Antitone f ↔ ∀ a b : α, a ≤ b → f b ≤ f a :=
  monotone_iff_forall_le (toDual ∘ f)

/-! ### P2. Domain dual: `foo (α := αᵒᵈ) …` with filters and neighbourhoods

The statement contains type-level constructions (`atTop`, `principal`, `nhds`, set intervals)
at `αᵒᵈ`, and the target contains the corresponding constructions at `α`. They agree only after
unsealing. The solver unseals `OrderDual` for a proof obligation, so `convert%` proves
the dual lemma from the lemma, once its arguments are the dual values (`toDual x`) and its
hypotheses are reverted. -/

theorem exists_seq_monotone_tendsto [Preorder α] (x : α) :
    ∃ u : Nat → α, Monotone u ∧ (∀ n, u n ≤ x) ∧ Tendsto u atTop (principal (Set.Iic x)) :=
  ⟨fun _ => x, fun _ _ _ => le_refl x, fun _ => le_refl x,
    fun _ hs => .inl fun _ => hs (le_refl x)⟩

-- Mathlib/Topology/Order/IsLUB.lean: IsGLB.exists_seq_antitone_tendsto,
-- exists_seq_strictAnti_tendsto
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem exists_seq_antitone_tendsto [Preorder α] (x : α) :
    ∃ u : Nat → α, Antitone u ∧ (∀ n, x ≤ u n) ∧ Tendsto u atTop (principal (Set.Ici x)) :=
  exists_seq_monotone_tendsto (α := αᵒᵈ) x

expect_failure "Type mismatch" in
theorem exists_seq_antitone_tendsto' [Preorder α] (x : α) :
    ∃ u : Nat → α, Antitone u ∧ (∀ n, x ≤ u n) ∧ Tendsto u atTop (principal (Set.Ici x)) :=
  exists_seq_monotone_tendsto (α := αᵒᵈ) (toDual x)

-- The solver converts the witness with `Exists` and unseals for the predicate.
example [Preorder α] (x : α) :
    ∃ u : Nat → α, Antitone u ∧ (∀ n, x ≤ u n) ∧ Tendsto u atTop (principal (Set.Ici x)) :=
  convert% exists_seq_monotone_tendsto (toDual x)

theorem IsLUB.mem_upperBounds_of_tendsto [Preorder α] [Preorder γ] [TopologicalSpace γ]
    [ClosedIicTopology γ] {f : α → γ} {s : Set α} {a : α} {b : γ} (hf : MonotoneOn f s)
    (ha : a ∈ upperBounds s) (hb : Tendsto f (principal s) (nhds b)) (h : ∀ x, x ∈ s → f x ≤ b) :
    b ∈ upperBounds (Set.image f s) :=
  fun _ ⟨x, hx, e⟩ => e ▸ h x hx

-- Mathlib/Topology/Order/IsLUB.lean: IsLUB.mem_lowerBounds_of_tendsto. The hypothesis `hb`
-- mentions `nhds b` with the topology of `γ`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem IsLUB.mem_lowerBounds_of_tendsto [Preorder α] [Preorder γ] [TopologicalSpace γ]
    [ClosedIicTopology γ] {f : α → γ} {s : Set α} {a : α} {b : γ} (hf : AntitoneOn f s)
    (ha : a ∈ upperBounds s) (hb : Tendsto f (principal s) (nhds b)) (h : ∀ x, x ∈ s → b ≤ f x) :
    b ∈ lowerBounds (Set.image f s) :=
  IsLUB.mem_upperBounds_of_tendsto (γ := γᵒᵈ) hf ha hb h

-- The solver closes the reverted form: `convert%` on a function of the hypotheses.
example [Preorder α] [Preorder γ] [TopologicalSpace γ] [ClosedIicTopology γ] {f : α → γ}
    {s : Set α} {a : α} {b : γ} (hf : AntitoneOn f s) (ha : a ∈ upperBounds s)
    (hb : Tendsto f (principal s) (nhds b)) (h : ∀ x, x ∈ s → b ≤ f x) :
    b ∈ lowerBounds (Set.image f s) := by
  revert hf hb h
  exact convert% fun (hf : MonotoneOn (toDual ∘ f) s)
    (hb : Tendsto (toDual ∘ f) (principal s) (nhds (toDual b))) (h : ∀ x, x ∈ s → toDual (f x) ≤ toDual b) =>
    IsLUB.mem_upperBounds_of_tendsto hf ha hb h

/-! ### P3. A `dual` lemma followed by a lemma about the dual

`hf.dual_right : Monotone (toDual ∘ f)` is the input of a lemma about `βᵒᵈ`; its result mentions
a construction at `βᵒᵈ` (`leftLim (toDual ∘ f) a`, `nhds`), and the target mentions the same
construction at `β`. The solver unseals and compares, and `convert%` accepts the
equations between values of `βᵒᵈ` and of `β` by unsealing too. -/

noncomputable def leftLim [Preorder α] [TopologicalSpace α] [TopologicalSpace β] (f : α → β) (a : α) : β :=
  open Classical in if h : ∃ y, Tendsto f (nhdsLT a) (nhds y) then Classical.choose h else f a

theorem Monotone.tendsto_leftLim [Preorder α] [TopologicalSpace α] [Preorder β] [TopologicalSpace β] {f : α → β}
    (hf : Monotone f) {a : α} (h : ∃ y, Tendsto f (nhdsLT a) (nhds y)) :
    Tendsto f (nhdsLT a) (nhds (leftLim f a)) := by
  unfold leftLim
  split
  · exact Classical.choose_spec ‹_›
  · contradiction

theorem Monotone.leftLim_eq_self [Preorder α] [TopologicalSpace α] [Preorder β] [TopologicalSpace β] {f : α → β}
    (hf : Monotone f) {a : α} (h : ¬∃ y, Tendsto f (nhdsLT a) (nhds y)) : leftLim f a = f a := by
  unfold leftLim
  split
  · contradiction
  · rfl

section
variable [Preorder α] [TopologicalSpace α] [Preorder β] [TopologicalSpace β] {f : α → β} {a : α}

-- Mathlib/Topology/Order/LeftRightLim.lean: Antitone.tendsto_leftLim
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem Antitone.tendsto_leftLim (hf : Antitone f) (h : ∃ y, Tendsto f (nhdsLT a) (nhds y)) :
    Tendsto f (nhdsLT a) (nhds (leftLim f a)) :=
  hf.dual_right.tendsto_leftLim h

expect_failure "Application type mismatch" in
theorem Antitone.tendsto_leftLim' (hf : Antitone f) (h : ∃ y, Tendsto f (nhdsLT a) (nhds y)) :
    Tendsto f (nhdsLT a) (nhds (leftLim f a)) :=
  convert% hf.dual_right.tendsto_leftLim h

example (hf : Antitone f) (h : ∃ y, Tendsto f (nhdsLT a) (nhds y)) :
    Tendsto f (nhdsLT a) (nhds (leftLim f a)) := by
  revert h
  exact convert% fun (h : ∃ y, Tendsto (toDual ∘ f) (nhdsLT a) (nhds y)) =>
    hf.dual_right.tendsto_leftLim h

-- Mathlib/Topology/Order/LeftRightLim.lean: the equations (`leftLim_eq_rightLim` …). The source
-- is an equation in `βᵒᵈ`, the target an equation in `β`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem Antitone.leftLim_eq_self (hf : Antitone f) (h : ¬∃ y, Tendsto f (nhdsLT a) (nhds y)) :
    leftLim f a = f a :=
  hf.dual_right.leftLim_eq_self h

example (hf : Antitone f) (h : ¬∃ y, Tendsto f (nhdsLT a) (nhds y)) : leftLim f a = f a := by
  revert h
  exact convert% fun (h : ¬∃ y, Tendsto (toDual ∘ f) (nhdsLT a) (nhds y)) =>
    hf.dual_right.leftLim_eq_self h
end

def GaloisConnection [Preorder α] [Preorder β] (l : α → β) (u : β → α) : Prop :=
  ∀ a b, l a ≤ b ↔ a ≤ u b

theorem GaloisConnection.le_u_l [Preorder α] [Preorder β] {l : α → β} {u : β → α}
    (gc : GaloisConnection l u) (a : α) : a ≤ u (l a) := (gc a (l a)).1 (le_refl _)

theorem GaloisConnection.monotone_l [Preorder α] [Preorder β] {l : α → β} {u : β → α}
    (gc : GaloisConnection l u) : Monotone l :=
  fun a b h => (gc a (l b)).2 (le_trans h (gc.le_u_l b))

theorem GaloisConnection.dual [Preorder α] [Preorder β] {l : α → β} {u : β → α}
    (gc : GaloisConnection l u) : GaloisConnection (toDual ∘ u ∘ ofDual) (toDual ∘ l ∘ ofDual) :=
  fun a b => (gc b.ofDual' a.ofDual').symm

section
-- Mathlib/CategoryTheory/ObjectProperty/Orthogonal.lean: `rightOrthogonal`, `leftOrthogonal`
-- and their Galois connection into the dual order.
variable [PartialOrder α] (r l : α → α) (gc : GaloisConnection (toDual ∘ r) (l ∘ ofDual)) (P : α)
include gc

-- Mathlib/CategoryTheory/ObjectProperty/Orthogonal.lean: le_rightOrthogonal_leftOrthogonal.
-- `gc.dual` lives on `αᵒᵈᵒᵈ`, and `P : α` is its argument.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem le_r_l : P ≤ r (l P) := gc.dual.le_u_l P

expect_failure "Application type mismatch" in
theorem le_r_l' : P ≤ r (l P) := convert% gc.dual.le_u_l P

example : P ≤ r (l P) := convert% gc.dual.le_u_l (toDual (toDual P))

-- Mathlib/CategoryTheory/ObjectProperty/Orthogonal.lean: antitone_leftOrthogonal
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem antitone_l : Antitone l := gc.dual.monotone_l

expect_failure "Type mismatch" in
theorem antitone_l' : Antitone l := gc.dual.monotone_l

example : Antitone l := convert% gc.dual.monotone_l
end

class HasBigger (α : Type u) [LE α] : Prop where
  exists_ge : ∀ a : α, ∃ b, a ≤ b
class HasSmaller (α : Type u) [LE α] : Prop where
  exists_le : ∀ a : α, ∃ b, b ≤ a

-- Mathlib/Order/Atoms.lean: isCoatomic_dual_iff_isAtomic (`by apply` across the dual)
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem hasBigger_dual_iff [LE α] : HasBigger αᵒᵈ ↔ HasSmaller α :=
  ⟨fun h => ⟨fun b => by apply h.exists_ge⟩, fun h => ⟨fun b => by apply h.exists_le⟩⟩

expect_failure "Application type mismatch" in
theorem hasBigger_dual_iff' [LE α] : HasBigger αᵒᵈ ↔ HasSmaller α :=
  ⟨fun h => ⟨fun b => h.exists_ge b⟩, fun h => ⟨fun b => h.exists_le b⟩⟩

-- The two classes are different structures. The two propositions are not definitionally equal,
-- so the solver cannot convert the whole class. `convert%` on each field succeeds (see below).
expect_failure "is not a proof of" in
theorem hasBigger_dual_iff'' [LE α] : HasBigger αᵒᵈ ↔ HasSmaller α :=
  ⟨fun h => convert% h, fun h => convert% h⟩

example [LE α] : HasBigger αᵒᵈ ↔ HasSmaller α :=
  ⟨fun h => ⟨convert% h.exists_ge⟩, fun h => ⟨convert% h.exists_le⟩⟩

instance [LE α] [HasSmaller α] : HasBigger αᵒᵈ := hasBigger_dual_iff.2 ‹_›

instance Pi.instLE {ι : Type v} {π : ι → Type u} [∀ i, LE (π i)] : LE (∀ i, π i) :=
  ⟨fun f g => ∀ i, f i ≤ g i⟩

instance Pi.hasBigger {ι : Type v} {π : ι → Type u} [∀ i, LE (π i)] [∀ i, HasBigger (π i)] :
    HasBigger (∀ i, π i) :=
  ⟨fun f => ⟨fun i => Classical.choose (HasBigger.exists_ge (f i)),
    fun i => Classical.choose_spec (HasBigger.exists_ge (f i))⟩⟩

-- Mathlib/Order/Atoms.lean: Pi.isCoatomic. `(∀ i, π i)ᵒᵈ` is not `∀ i, (π i)ᵒᵈ`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
instance Pi.hasSmaller {ι : Type v} {π : ι → Type u} [∀ i, LE (π i)] [∀ i, HasSmaller (π i)] :
    HasSmaller (∀ i, π i) :=
  hasBigger_dual_iff.1 <| show HasBigger (∀ i, (π i)ᵒᵈ) from inferInstance

expect_failure "Type mismatch" in
instance {ι : Type v} {π : ι → Type u} [∀ i, LE (π i)] [∀ i, HasSmaller (π i)] :
    HasSmaller (∀ i, π i) :=
  hasBigger_dual_iff.1 <| show HasBigger (∀ i, (π i)ᵒᵈ) from inferInstance

example {ι : Type v} {π : ι → Type u} [∀ i, LE (π i)] [∀ i, HasSmaller (π i)] :
    HasSmaller (∀ i, π i) :=
  hasBigger_dual_iff.1 <| convert% (inferInstance : HasBigger (∀ i, (π i)ᵒᵈ))

/-! ### P4. Proofs by `id`, `And.symm`, `rfl`, and the double dual

The two statements agree by unfolding `OrderDual`. `convert%` proves each of them from the
undualized proof. A statement that compares a value of `α` with a value of `αᵒᵈ` does
not elaborate without unsealing; restated with `toDual`, `convert%` proves it. -/

def QuasiconvexOn [Preorder α] [Preorder β] (s : Set α) (f : α → β) : Prop :=
  ∀ r, ConvexLike (Set.ofPred fun x => x ∈ s ∧ f x ≤ r)
def QuasiconcaveOn [Preorder α] [Preorder β] (s : Set α) (f : α → β) : Prop :=
  ∀ r, ConvexLike (Set.ofPred fun x => x ∈ s ∧ r ≤ f x)
def QuasilinearOn [Preorder α] [Preorder β] (s : Set α) (f : α → β) : Prop :=
  QuasiconvexOn s f ∧ QuasiconcaveOn s f

section
variable [Preorder α] [Preorder β] {s : Set α} {f : α → β}

-- Mathlib/Analysis/Convex/Quasiconvex.lean: QuasiconvexOn.dual, QuasilinearOn.dual
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem QuasiconvexOn.dual : QuasiconvexOn s f → QuasiconcaveOn s (toDual ∘ f) := id

unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem QuasilinearOn.dual : QuasilinearOn s f → QuasilinearOn s (toDual ∘ f) := And.symm

expect_failure "Type mismatch" in
theorem QuasiconvexOn.dual' : QuasiconvexOn s f → QuasiconcaveOn s (toDual ∘ f) := id

example : QuasiconvexOn s f → QuasiconcaveOn s (toDual ∘ f) := fun h => convert% h
example : QuasilinearOn s f → QuasilinearOn s (toDual ∘ f) := fun h => convert% And.symm h
end

def supIter [Max α] (φ : α → α) (n : Nat) (a : α) : α := Nat.rec a (fun _ x => max a (φ x)) n
def infIter [Min α] (φ : α → α) (n : Nat) (a : α) : α := Nat.rec a (fun _ x => min a (φ x)) n

-- Mathlib/Order/TransfiniteIteration.lean: supTransfiniteIterate_dual. The left side has type
-- `α`, the right side type `αᵒᵈ`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem supIter_dual [Max α] (φ : α → α) (n : Nat) (a : α) :
    supIter φ n a = infIter (toDual ∘ φ ∘ ofDual) n (toDual a) :=
  (rfl)

expect_failure "Type mismatch" in
theorem supIter_dual' [Max α] (φ : α → α) (n : Nat) (a : α) :
    supIter φ n a = infIter (toDual ∘ φ ∘ ofDual) n (toDual a) :=
  (rfl)

example [Max α] (φ : α → α) (n : Nat) (a : α) :
    toDual (supIter φ n a) = infIter (toDual ∘ φ ∘ ofDual) n (toDual a) :=
  convert% (rfl : supIter φ n a = supIter φ n a)

def BoundedOn [Preorder α] (f : α → Nat) (s : Set α) : Prop :=
  ∃ C, ∀ a b, a ∈ s → b ∈ s → a ≤ b → f a + f b ≤ C

theorem BoundedOn.ofDual [Preorder α] {f : α → Nat} {s : Set α} (h : BoundedOn f s) :
    BoundedOn (f ∘ ofDual) (ofDual ⁻¹' s) :=
  let ⟨C, hC⟩ := h
  ⟨C, fun a b ha hb hab => by
    show f (OrderDual.ofDual a) + f (OrderDual.ofDual b) ≤ C
    rw [Nat.add_comm]; exact hC _ _ hb ha hab⟩

-- Mathlib/Topology/EMetricSpace/BoundedVariation.lean: boundedVariation_ofDual. The second
-- direction applies the lemma on `αᵒᵈ`; the elaborator accepts it only when `αᵒᵈᵒᵈ` unfolds to `α`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem boundedOn_ofDual [Preorder α] {f : α → Nat} {s : Set α} :
    BoundedOn (f ∘ ofDual) (ofDual ⁻¹' s) ↔ BoundedOn f s :=
  ⟨fun h => h.ofDual, fun h => h.ofDual⟩

expect_failure "Type mismatch" in
theorem boundedOn_ofDual' [Preorder α] {f : α → Nat} {s : Set α} :
    BoundedOn (f ∘ ofDual) (ofDual ⁻¹' s) ↔ BoundedOn f s :=
  ⟨fun h => h.ofDual, fun h => h.ofDual⟩

example [Preorder α] {f : α → Nat} {s : Set α} :
    BoundedOn (f ∘ ofDual) (ofDual ⁻¹' s) ↔ BoundedOn f s :=
  ⟨fun h => convert% h.ofDual, fun h => h.ofDual⟩

/-! ### P5. Dual instances `C α ⟹ C' αᵒᵈ`

The class changes (`BoundedLENhdsClass` to `BoundedGENhdsClass`), so `via_inst` does not apply.
The field of the target is the field of the source after unsealing; `convert%` proves it. -/

def Filter.IsBounded (r : α → α → Prop) (f : Filter α) : Prop :=
  ∃ b, Set.ofPred (fun x => r x b) ∈ f.sets

class BoundedLENhdsClass (α : Type u) [Preorder α] [TopologicalSpace α] : Prop where
  isBounded_le_nhds (a : α) : (nhds a).IsBounded (· ≤ ·)
class BoundedGENhdsClass (α : Type u) [Preorder α] [TopologicalSpace α] : Prop where
  isBounded_ge_nhds (a : α) : (nhds a).IsBounded (· ≥ ·)

theorem isBounded_le_nhds [Preorder α] [TopologicalSpace α] [BoundedLENhdsClass α] (a : α) :
    (nhds a).IsBounded (· ≤ ·) := BoundedLENhdsClass.isBounded_le_nhds a

-- Mathlib/Topology/Order/LiminfLimsup.lean: instance `BoundedGENhdsClass αᵒᵈ` (similarly
-- Mathlib/Topology/Order/Lattice.lean: OrderDual.continuousSup)
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
instance [Preorder α] [TopologicalSpace α] [BoundedLENhdsClass α] : BoundedGENhdsClass αᵒᵈ :=
  ⟨@isBounded_le_nhds α _ _ _⟩

expect_failure "Application type mismatch" in
instance [Preorder α] [TopologicalSpace α] [BoundedLENhdsClass α] : BoundedGENhdsClass αᵒᵈ :=
  ⟨@isBounded_le_nhds α _ _ _⟩

-- The solver does not convert one class into another class: the two propositions are not
-- definitionally equal.
expect_failure "is not a proof of" in
instance [Preorder α] [TopologicalSpace α] [BoundedLENhdsClass α] : BoundedGENhdsClass αᵒᵈ :=
  via_inst (BoundedLENhdsClass α)

example [Preorder α] [TopologicalSpace α] [BoundedLENhdsClass α] : BoundedGENhdsClass αᵒᵈ :=
  ⟨convert% @isBounded_le_nhds α _ _ _⟩

/-! ### P6. Data that uses `αᵒᵈ = α`

`Equiv.refl _` at type `(α ⊕ β)ᵒᵈ ≃ αᵒᵈ ⊕ βᵒᵈ` needs unsealing, and so do its `rfl` lemmas.
`convert%` converts the two functions of `Equiv.refl _` with `Sum.map toDual' toDual'` and
`Sum.map ofDual' ofDual'`. It cannot convert the proofs `left_inv` and `right_inv`, because
`Sum.map ofDual' ofDual' ∘ Sum.map toDual' toDual'` is the identity only after a case split. So the
test converts the two functions and proves the two laws by hand. The `rfl` lemmas then need no
unsealing. The order isomorphism as a whole cannot come from the solver, because the order on
`(α ⊕ β)ᵒᵈ` is not the converted order on `α ⊕ β`. -/

instance Sum.instLE [LE α] [LE β] : LE (α ⊕ β) :=
  ⟨fun x y => match x, y with
    | .inl a, .inl b => a ≤ b
    | .inr a, .inr b => a ≤ b
    | _, _ => False⟩

structure OrderIso (α : Type u) (β : Type v) [LE α] [LE β] extends α ≃ β where
  map_rel_iff' : ∀ {a b : α}, toFun a ≤ toFun b ↔ a ≤ b

infixl:25 " ≃o " => OrderIso

instance [LE α] [LE β] : CoeFun (α ≃o β) (fun _ => α → β) := ⟨fun e => e.toFun⟩

def OrderIso.refl (α : Type u) [LE α] : α ≃o α := ⟨Equiv.refl α, Iff.rfl⟩

section
open _root_.Sum
variable {a : α} {b : β}

-- Mathlib/Order/Sum/Order.lean: sumDualDistrib and its `rfl` lemmas
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
def sumDualDistrib (α : Type u) (β : Type v) [LE α] [LE β] : (α ⊕ β)ᵒᵈ ≃o αᵒᵈ ⊕ βᵒᵈ :=
  { Equiv.refl _ with
    map_rel_iff' := by
      intro a b
      cases a with | toDual a => cases b with | toDual b =>
      cases a <;> cases b <;> exact Iff.rfl }

unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
theorem sumDualDistrib_inl [LE α] [LE β] : sumDualDistrib α β (toDual (inl a)) = inl (toDual a) :=
  rfl

-- The equivalence alone, without unsealing.
expect_failure "Type mismatch" in
def sumDualEquiv' (α : Type u) (β : Type v) : (α ⊕ β)ᵒᵈ ≃ αᵒᵈ ⊕ βᵒᵈ := Equiv.refl _

-- The order on `(α ⊕ β)ᵒᵈ` is reversed, so it is not the converted order of `α ⊕ β`.
expect_failure "is not the converted instance argument" in
def sumDualDistrib'' (α : Type u) (β : Type v) [LE α] [LE β] : (α ⊕ β)ᵒᵈ ≃o αᵒᵈ ⊕ βᵒᵈ :=
  convert% OrderIso.refl (α ⊕ β)

-- The solver converts the functions, but it cannot prove `left_inv` without a case split.
expect_failure "cannot convert in field `left_inv`" in
def sumDualEquiv'' (α : Type u) (β : Type v) : (α ⊕ β)ᵒᵈ ≃ αᵒᵈ ⊕ βᵒᵈ :=
  convert% Equiv.refl (α ⊕ β)

def sumDualDistrib₂ (α : Type u) (β : Type v) [LE α] [LE β] : (α ⊕ β)ᵒᵈ ≃o αᵒᵈ ⊕ βᵒᵈ :=
  { toFun := convert% (Equiv.refl (α ⊕ β)).toFun
    invFun := convert% (Equiv.refl (α ⊕ β)).invFun
    left_inv := by intro x; cases x with | toDual x => cases x <;> rfl
    right_inv := by intro x; cases x <;> rfl
    map_rel_iff' := by
      intro a b
      cases a with | toDual a => cases b with | toDual b =>
      cases a <;> cases b <;> exact Iff.rfl }

theorem sumDualDistrib₂_inl [LE α] [LE β] :
    sumDualDistrib₂ α β (toDual (inl a)) = inl (toDual a) := rfl
theorem sumDualDistrib₂_symm_inr [LE α] [LE β] :
    (sumDualDistrib₂ α β).invFun (inr (toDual b)) = toDual (inr b) := rfl
end

-- Mathlib/RingTheory/Spectrum/Prime/Topology.lean: minimalPrimes.equivIrreducibleComponents
-- uses `(↥{x | p x})ᵒᵈ` as `↥{x : αᵒᵈ | p (ofDual x)}`.
unseal OrderDual OrderDual.toDual' OrderDual.ofDual' in
def subtypeDualEquiv (p : α → Prop) : {x : α // p x}ᵒᵈ ≃ {x : αᵒᵈ // p (ofDual x)} :=
  Equiv.refl _

def subtypeDualEquiv₂ (p : α → Prop) : {x : α // p x}ᵒᵈ ≃ {x : αᵒᵈ // p (ofDual x)} :=
  convert% Equiv.refl {x : α // p x}

example (p : α → Prop) (x : α) (h : p x) :
    subtypeDualEquiv₂ p (toDual ⟨x, h⟩) = ⟨toDual x, h⟩ := rfl

end Mini
