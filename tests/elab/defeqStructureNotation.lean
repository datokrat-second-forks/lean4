/-!
Tests that the constructor of a `+defeq` structure has the notation of a structure constructor:
`⟨v⟩` and `{ val := v }` elaborate to `N.mk v`, and `N.mk v` is pretty printed as `{ val := v }`, or
as `⟨v⟩` with `@[pp_using_anonymous_constructor]`. Each `+defeq` example is next to the same
example for a real structure.
-/

structure Box (α : Type) where
  val : α

structure +defeq N (α : Type) where
  val : α

/-! Anonymous constructor notation -/

example : Box Nat := ⟨3⟩
example : N Nat := ⟨3⟩
example : (⟨3⟩ : N Nat).val = 3 := rfl

-- Through a definition that unfolds to the structure.
abbrev NNat := N Nat
example : NNat := ⟨3⟩

-- Extra arguments go to the field, as for the last field of a structure.
structure Point where
  x : Nat
  y : Nat

example : Box Point := ⟨1, 2⟩
example : N Point := ⟨1, 2⟩
example : (⟨1, 2⟩ : N Point).val = ⟨1, 2⟩ := rfl

/-! Structure instance notation -/

example : Box Nat := { val := 3 }
example : N Nat := { val := 3 }
example : ({ val := 3 } : N Nat).val = 3 := rfl
example := { val := 3 : N Nat }

def nWhere : N Nat where
  val := 3
example : nWhere.val = 3 := rfl

-- Field abbreviation and binders.
example (val : Nat) : N Nat := { val }
example : N (Nat → Nat) := { val x := x + 1 }

-- Numeric field index.
example : N Nat := { 1 := 3 }

-- Sources.
example (b : Box Nat) : Box Nat := { b with val := 4 }
example (n : N Nat) : N Nat := { n with val := 4 }
example (n : N Nat) : ({ n with } : N Nat) = n := rfl
example (n : N Nat) : N Nat := { n with }

-- Nested fields go to the field type.
example (b : Box Point) : Box Point := { b with val.x := 4 }
example (n : N Point) : N Point := { n with val.x := 4 }
example (n : N Point) : ({ n with val.x := 4 } : N Point).val = { n.val with x := 4 } := rfl
example : N Point := { val.x := 1, val.y := 2 }

-- The constructor with parameters, including an instance parameter.
class Tag (α : Type) where
  tag : Nat

instance : Tag Bool := ⟨0⟩

structure +defeq W (α : Type) [Tag α] where
  val : Nat

example : W Bool := ⟨3⟩
example : W Bool := { val := 3 }

-- `struct_inst_default%` uses `Inhabited` for the field.
example : (struct_inst_default% : N Nat).val = 0 := rfl

-- Inside `unsealing_structure`, where `N` unfolds, the notation still builds `N.mk`.
example : N Nat := by
  unsealing_structure N =>
    exact ⟨3⟩
example : N Nat := by
  unsealing_structure N =>
    exact { val := 3 }

/-! Errors -/

-- The messages are the same as for `Box`.
/--
error: `foo` is not a field of structure `N`
---
error: Fields missing: `val`

Hint: Add missing fields:
  ⏎
  ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲v̲a̲l̲ ̲:̲=̲ ̲_̲
-/
#guard_msgs in
example : N Nat := { foo := 3 }

/--
error: invalid field index, structure `N` has only 1 fields
---
error: Fields missing: `val`

Hint: Add missing fields:
  ⏎
  ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲ ̲v̲a̲l̲ ̲:̲=̲ ̲_̲
-/
#guard_msgs in
example : N Nat := { 2 := 3 }

/-- error: field `val` has already been specified -/
#guard_msgs in
example : N Nat := { val := 3, val := 4 }

/-! Pretty printing -/

/-- info: { val := 3 } : Box Nat -/
#guard_msgs in
#check (⟨3⟩ : Box Nat)

/-- info: { val := 3 } : N Nat -/
#guard_msgs in
#check (⟨3⟩ : N Nat)

/-- info: { val := 3 }.val : Nat -/
#guard_msgs in
#check (⟨3⟩ : N Nat).val

/-- info: fun n => { val := n.val + 1 } : N Nat → N Nat -/
#guard_msgs in
#check fun (n : N Nat) => (⟨n.val + 1⟩ : N Nat)

/-- info: { val := 3 } : W Bool -/
#guard_msgs in
#check (⟨3⟩ : W Bool)

set_option pp.structureInstanceTypes true in
/-- info: { val := 3 : N Nat } : N Nat -/
#guard_msgs in
#check (⟨3⟩ : N Nat)

set_option pp.structureInstances false in
/-- info: N.mk 3 : N Nat -/
#guard_msgs in
#check (⟨3⟩ : N Nat)

-- `pp.explicit` shows the parameters, so it uses application notation.
set_option pp.explicit true in
/-- info: @N.mk Nat (@OfNat.ofNat Nat (nat_lit 3) (instOfNatNat (nat_lit 3))) : N Nat -/
#guard_msgs in
#check (⟨3⟩ : N Nat)

@[pp_using_anonymous_constructor]
structure +defeq A (α : Type) where
  val : α

/-- info: ⟨3⟩ : A Nat -/
#guard_msgs in
#check (⟨3⟩ : A Nat)

-- An unapplied or partially applied constructor keeps application notation.
/-- info: N.mk : Nat → N Nat -/
#guard_msgs in
#check (N.mk : Nat → N Nat)

-- A `+defeq` structure has no pattern matching, so the notation is not available in patterns.
/--
error: Invalid `⟨...⟩` notation in pattern: `N` is a `+defeq` structure, which has no pattern matching
-/
#guard_msgs in
example (n : N Nat) : Nat := match n with | ⟨x⟩ => x

/--
error: invalid {...} notation in pattern, `N` is a `+defeq` structure, which has no pattern matching
-/
#guard_msgs in
example (n : N Nat) : Nat := match n with | { val := x } => x
