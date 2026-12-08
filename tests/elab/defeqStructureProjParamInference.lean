import Lean
/-!
Tests that `isDefEq` infers a parameter of a `+defeq` structure from an application of its
projection to its constructor, the way it does for a real single-field structure.

`D.val_mk _ : D.val (D.mk ?n x) = x` must unify with `D.val (n := n) (D.mk n x) = x`. `isDefEq`
compares the arguments of the two `D.val` applications first, which assigns `?n := n`. If `whnfCore`
reduced `D.val (D.mk ?n x)` to `x` beforehand, the parameter `?n` would disappear from the term and
stay unassigned.
-/

structure Box (n : Nat) where
  mk (n) ::
  val : Nat

structure +defeq D (n : Nat) where
  mk (n) ::
  val : Nat

theorem Box.val_mk (n x : Nat) : (Box.mk n x).val = x := rfl
theorem D.val_mk (n x : Nat) : (D.mk n x).val = x := rfl

example (n : Nat) : Function.Surjective (Box.val (n := n)) :=
  fun x => ⟨Box.mk n x, Box.val_mk _ _⟩

example (n : Nat) : Function.Surjective (D.val (n := n)) :=
  fun x => ⟨D.mk n x, D.val_mk _ _⟩

-- The parameter is also inferred when the expected type comes from a definition to unfold.
def RightInv (f : α → β) (g : β → α) : Prop := ∀ x, f (g x) = x

example (n : Nat) : RightInv (Box.val (n := n)) (Box.mk n) := Box.val_mk _
example (n : Nat) : RightInv (D.val (n := n)) (D.mk n) := D.val_mk _

-- An instance parameter that occurs only in the redex, as in Mathlib's `WithVal`.
class Tag (α : Type) where
  tag : Nat

structure +defeq W (α : Type) [Tag α] where
  mk ::
  val : Nat

theorem W.val_mk {α} [Tag α] (x : Nat) : (W.mk (α := α) x).val = x := rfl

instance : Tag Bool := ⟨0⟩

example : RightInv (W.val (α := Bool)) W.mk := W.val_mk

-- `whnfCore` leaves the redex alone for both kinds of structure. `whnfR` reduces both.
open Lean Meta in
/--
info: { val := 2 }.val
---
info: { val := 2 }.val
---
info: 2
---
info: 2
-/
#guard_msgs in
run_meta do
  let box ← mkAppM ``Box.val #[← mkAppM ``Box.mk #[mkNatLit 1, mkNatLit 2]]
  let d ← mkAppM ``D.val #[← mkAppM ``D.mk #[mkNatLit 1, mkNatLit 2]]
  logInfo (← whnfCore box)
  logInfo (← whnfCore d)
  logInfo (← whnfR box)
  logInfo (← whnfR d)
