import Lean

/-!
Tests that `simp` instantiates a theorem with separate metavariables for the occurrences of a
parameter that an instance parameter fixes (`simp.splitInstMVars`). The unification of the theorem
then no longer depends on which spelling of a type `isDefEq` meets first, as long as the spellings
agree at `.implicit` transparency.
-/

class C (α : Type) where
  c : α

class D (α : Type) where
  d : α

/-- Unfolds at `.implicit` transparency, but not at `.instances`. -/
@[implicit_reducible] def S : Type := Nat

@[implicit_reducible] def T : Type := Nat

/-- Unfolds only at `.default` transparency. -/
def U : Type := Nat

instance instCS : C S := ⟨(1 : Nat)⟩
instance instDT : D T := ⟨(2 : Nat)⟩
instance instCU : C U := ⟨(3 : Nat)⟩

opaque f {α : Type} [C α] (a : α) : α := a
opaque f₂ {α : Type} [D α] (a : α) : α := a
opaque g {α : Type} (a b : α) : α := a
opaque k {α : Type} [C α] [D α] (a : α) : α := a

axiom g_f {α : Type} [C α] (a b : α) : g a (f b) = f b
axiom g_f_f₂ {α : Type} [C α] [D α] (a b : α) : g (f a) (f₂ b) = g (f₂ b) (f a)
axiom g_f_f₂_k {α : Type} [C α] [D α] (a b : α) : g (f a) (f₂ b) = k a

/-! One instance group. `isDefEq` first assigns `α := Nat` and then meets the instance `instCS`. -/

set_option trace.Meta.splitInstMVars true in
set_option pp.explicit true in
/--
trace: [Meta.splitInstMVars] ∀ {α : Type} [inst : C α] (a b : α), @Eq α (@g α a (@f α inst b)) (@f α inst b)
    ==>
    ∀ {α α_1 : Type} [inst : C α_1] (a b : α), @Eq α (@g α a (@f α_1 inst b)) (@f α_1 inst b)
---
trace: n m : Nat
h : @Eq Nat (@f S instCS n) m
⊢ @Eq Nat (@f S instCS n) m
-/
#guard_msgs in
example (n m : Nat) (h : @Eq Nat (@f S instCS n) m) : @Eq Nat (@g Nat n (@f S instCS n)) m := by
  simp only [g_f]
  trace_state
  exact h

/-- error: `simp` made no progress -/
#guard_msgs in
set_option simp.splitInstMVars false in
example (n m : Nat) (h : @Eq Nat (@f S instCS n) m) : @Eq Nat (@g Nat n (@f S instCS n)) m := by
  simp only [g_f]
  exact h

/-! Two instance groups with two spellings. Each instance keeps its spelling on the right side. -/

set_option trace.Meta.splitInstMVars true in
set_option pp.explicit true in
/--
trace: [Meta.splitInstMVars] ∀ {α : Type} [inst : C α] [inst_1 : D α] (a b : α),
      @Eq α (@g α (@f α inst a) (@f₂ α inst_1 b)) (@g α (@f₂ α inst_1 b) (@f α inst a))
    ==>
    ∀ {α α_1 α_2 : Type} [inst : C α_1] [inst_1 : D α_2] (a b : α),
      @Eq α (@g α (@f α_1 inst a) (@f₂ α_2 inst_1 b)) (@g α (@f₂ α_2 inst_1 b) (@f α_1 inst a))
---
trace: n m : Nat
h : @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m
⊢ @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m
-/
#guard_msgs in
example (n m : Nat) (h : @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m) :
    @Eq Nat (@g Nat (@f S instCS n) (@f₂ T instDT n)) m := by
  simp only [g_f_f₂]
  trace_state
  exact h

/-!
The right side uses both instances at one position, so they form one group. No spelling fits both
instances.
-/

set_option trace.Meta.splitInstMVars true in
set_option pp.explicit true in
/--
error: `simp` made no progress
---
trace: [Meta.splitInstMVars] ∀ {α : Type} [inst : C α] [inst_1 : D α] (a b : α),
      @Eq α (@g α (@f α inst a) (@f₂ α inst_1 b)) (@k α inst inst_1 a)
    ==>
    ∀ {α α_1 : Type} [inst : C α_1] [inst_1 : D α_1] (a b : α),
      @Eq α (@g α (@f α_1 inst a) (@f₂ α_1 inst_1 b)) (@k α_1 inst inst_1 a)
-/
#guard_msgs in
example (n m : Nat) : @Eq Nat (@g Nat (@f S instCS n) (@f₂ T instDT n)) m := by
  simp only [g_f_f₂_k]

/-! The spellings `U` and `Nat` agree only at `.default` transparency. -/

/--
error: `simp` made no progress

Note: The target expression is not type-correct under the `implicit` transparency level, which may have triggered the failure. This is usually caused by unfolding of semireducible definitions in prior tactic steps. Use `set_option linter.checkRespectTransparency.wellTyped true` to investigate the source of the issue.
Full error:
  Application type mismatch: The argument
    n
  has type
    Nat
  but is expected to have type
    U
  in the application
    f n
-/
#guard_msgs in
example (n m : Nat) (h : @Eq Nat (@f U instCU n) m) : @Eq Nat (@g Nat n (@f U instCU n)) m := by
  simp only [g_f]

/-! A theorem without instance parameters has no split telescope. -/

theorem g_self {α : Type} (a : α) : g a a = g a a := rfl

/-- info: false -/
#guard_msgs in
open Lean Meta in
run_meta do
  logInfo m!"{(← getSplitTelescope? (mkConst ``g_self) #[]).isSome}"

/-! `rw` instantiates its theorem in the same way (`rewrite.splitInstMVars`). -/

example (n m : Nat) (h : @Eq Nat (@f S instCS n) m) : @Eq Nat (@g Nat n (@f S instCS n)) m := by
  rw [g_f]
  exact h

set_option pp.explicit true in
/--
trace: n m : Nat
h : @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m
⊢ @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m
-/
#guard_msgs in
example (n m : Nat) (h : @Eq Nat (@g Nat (@f₂ T instDT n) (@f S instCS n)) m) :
    @Eq Nat (@g Nat (@f S instCS n) (@f₂ T instDT n)) m := by
  rw [g_f_f₂]
  trace_state
  exact h

/--
error: Tactic `rewrite` failed: Did not find an occurrence of the pattern
  g ?a (f ?b)
in the target expression
  g n (f n) = m

n m : Nat
h : f n = m
⊢ g n (f n) = m
-/
#guard_msgs in
set_option rewrite.splitInstMVars false in
example (n m : Nat) (h : @Eq Nat (@f S instCS n) m) : @Eq Nat (@g Nat n (@f S instCS n)) m := by
  rw [g_f]
  exact h

/-!
`rw` tests the spellings for each candidate occurrence. The first candidate `g n (h m)` fits the
pattern `g ?a (h ?b)` with separate metavariables for `a`, but `n` and `m` do not agree.
-/

class E {α : Type} (a : α) where
  e : α

opaque h {α : Type} (a : α) [E a] : α := a
axiom g_h {α : Type} (a : α) [E a] : g a (h a) = a

/--
trace: n m : Nat
inst✝¹ : E n
inst✝ : E m
⊢ g (g n (h m)) m = m
---
warning: declaration uses `sorry`
-/
#guard_msgs in
example (n m : Nat) [E n] [E m] : g (g n (h m)) (g m (h m)) = m := by
  rw [g_h]
  trace_state
  sorry
