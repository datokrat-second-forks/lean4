/-!
`+defeq` solver test: a law with a `match` on a class operation, converted to a `structure +defeq`.
The converted `next?` maps its result with `Option.map MyFin.mk`, so the law of the source is not
definitionally the law of the target, also with `MyFin` unsealed. The user gives the proof.
-/
class Next (α : Type) where
  next? : α → Option α
  rank : α → Nat
export Next (next? rank)
class NextMatch (α : Type) [Next α] : Prop where
  m : ∀ a : α, (match next? a with | some b => rank b | none => rank a + 1) = rank a + 1
instance : Next (Fin n) := ⟨fun i => if h : i.val + 1 < n then some ⟨i.val + 1, h⟩ else none, Fin.val⟩
instance : NextMatch (Fin n) := ⟨by
  intro a; simp only [next?, rank]; split <;> rename_i h <;> split at h <;> simp_all; subst h; rfl⟩
structure +defeq MyFin (n : Nat) where
  toFin : Fin n
instance : Next (MyFin n) := newtype_inst
instance : NextMatch (MyFin n) := newtype_inst {
  m a := by
    have h := NextMatch.m a.toFin
    rw [show next? a = Option.map MyFin.mk (next? a.toFin) from rfl]
    cases e : next? a.toFin <;> simp only [e, Option.map] at h ⊢ <;> exact h
}
