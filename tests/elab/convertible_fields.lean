/-!
The field block of `via_inst` and `newtype_inst`: `via_inst (C T) { f := v }` takes the value `v`
for the field `f` and transports only the other fields. The error messages of the solver show
this notation for the field that the solver cannot transport.
-/

class Top (α : Type) where
  IsOpen : (α → Prop) → Prop
  isOpen_sUnion : ∀ S : (α → Prop) → Prop, (∀ t, S t → IsOpen t) → IsOpen (fun a => ∃ t, S t ∧ t a)

structure W (α : Type) where
  val : α

theorem sUnion_eq {α} (S : (W α → Prop) → Prop) :
    (fun a => ∃ t : α → Prop, (S fun b => t b.val) ∧ t a) = (fun a => ∃ t, S t ∧ t { val := a }) := by
  funext a; apply propext; constructor
  · intro ⟨t, ht, ha⟩; exact ⟨fun b => t b.val, ht, ha⟩
  · intro ⟨u, hu, ha⟩; exact ⟨fun a => u ⟨a⟩, hu, ha⟩

/-! ## A proof field that the solver cannot prove -/

/--
error: Convertible: cannot convert in field `isOpen_sUnion`: the proof of
  ∀ (S : (α → Prop) → Prop), (∀ (t : α → Prop), S t → Top.IsOpen t) → Top.IsOpen fun a => ∃ t, S t ∧ t a
is not a proof of
  ∀ (S : (W α → Prop) → Prop),
    (∀ (t : W α → Prop), S t → Top.IsOpen fun a => t { val := a }) → Top.IsOpen fun a => ∃ t, S t ∧ t { val := a }
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Top α
to type
  Top (W α)

Hint: Give the field `isOpen_sUnion` yourself:
  via_inst (Top α) { isOpen_sUnion := _ }
-/
#guard_msgs in
@[instance_reducible] def missing {α} [Top α] : Top (W α) := via_inst (Top α)

@[instance_reducible] def given {α} [Top α] : Top (W α) := via_inst (Top α) {
  isOpen_sUnion S hS := by
    have key := Top.isOpen_sUnion (fun t => S fun b => t b.val) (fun t ht => hS _ ht)
    rwa [sUnion_eq] at key
}

-- The data is the transported data.
example {α} [Top α] (s : W α → Prop) :
    (given (α := α)).IsOpen s = Top.IsOpen (fun a : α => s ⟨a⟩) := rfl

-- One line, with the term of another instance.
@[instance_reducible] def oneLine {α} [Top α] : Top (W α) :=
  via_inst (Top α) { isOpen_sUnion := (given (α := α)).isOpen_sUnion }

-- The field abbreviation `{ x }` stands for `{ x := x }`.
@[instance_reducible] def abbrevField {α} [Top α] : Top (W α) :=
  let isOpen_sUnion := (given (α := α)).isOpen_sUnion
  via_inst (Top α) { isOpen_sUnion }

/-! ## A field of a parent class -/

class Top2 (α : Type) extends Top α where
  isOpen_univ : IsOpen (fun _ => True)

/--
error: Convertible: cannot convert in field `toTop.isOpen_sUnion`: the proof of
  ∀ (S : (α → Prop) → Prop), (∀ (t : α → Prop), S t → Top.IsOpen t) → Top.IsOpen fun a => ∃ t, S t ∧ t a
is not a proof of
  ∀ (S : (W α → Prop) → Prop),
    (∀ (t : W α → Prop), S t → Top.IsOpen fun a => t { val := a }) → Top.IsOpen fun a => ∃ t, S t ∧ t { val := a }
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Top2 α
to type
  Top2 (W α)

Hint: Give the field `isOpen_sUnion` yourself:
  via_inst (Top2 α) { isOpen_sUnion := _ }
-/
#guard_msgs in
@[instance_reducible] def parentMissing {α} [Top2 α] : Top2 (W α) := via_inst (Top2 α)

@[instance_reducible] def parentGiven {α} [Top2 α] : Top2 (W α) :=
  via_inst (Top2 α) { isOpen_sUnion := (given (α := α)).isOpen_sUnion }

-- The user can give the whole parent.
@[instance_reducible] def wholeParent {α} [Top2 α] : Top2 (W α) :=
  via_inst (Top2 α) { toTop := given }

/-! ## A data field

If the user gives a data field, the solver transports the later proof fields against that value.
-/

/--
error: Convertible: cannot convert in field `isOpen_sUnion`: the proof of
  ∀ (S : (Nat → Prop) → Prop), (∀ (t : Nat → Prop), S t → Top.IsOpen t) → Top.IsOpen fun a => ∃ t, S t ∧ t a
is not a proof of
  ∀ (S : (W Nat → Prop) → Prop), (∀ (t : W Nat → Prop), S t → True) → True
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Top Nat
to type
  Top (W Nat)

Hint: Give the field `isOpen_sUnion` yourself:
  via_inst (Top Nat) { isOpen_sUnion := _ }
-/
#guard_msgs in
@[instance_reducible] def dataOnly : Top (W Nat) :=
  have : Top Nat := ⟨fun s => ∀ n, s n → s (n + 1), fun _ h _ ⟨t, ht, hn⟩ => ⟨t, ht, h t ht _ hn⟩⟩
  via_inst (Top Nat) { IsOpen _ := True }

@[instance_reducible] def dataAndProof : Top (W Nat) :=
  have : Top Nat := ⟨fun s => ∀ n, s n → s (n + 1), fun _ h _ ⟨t, ht, hn⟩ => ⟨t, ht, h t ht _ hn⟩⟩
  via_inst (Top Nat) {
    IsOpen _ := True
    isOpen_sUnion _ _ := trivial
  }

example (s : W Nat → Prop) : dataAndProof.IsOpen s = True := rfl

/-! ## Data without a rule -/

inductive Bag (α : Type) where
  | nil
  | cons (a : α) (b : Bag α)

class HasBag (α : Type) where
  bag : Bag α
  size : Nat

instance : HasBag Nat := ⟨.cons 1 .nil, 1⟩

/--
error: Convertible: cannot convert in field `bag`: no rule converts a value of type
  Bag Nat
to type
  Bag (W Nat)

Hint: The solver does not convert `Bag` field by field. The possible causes: it is not a structure, it has a special run-time representation, its constructor is private, or it has the attribute `@[convertible_nominal]`. An instance of `Convertible` can say how a conversion of the arguments lifts to `Bag`.

The failure occurred while the solver converted a value of type
  HasBag Nat
to type
  HasBag (W Nat)

Hint: Give the field `bag` yourself:
  via_inst (HasBag Nat) { bag := _ }
-/
#guard_msgs in
@[instance_reducible] def bagMissing : HasBag (W Nat) := via_inst (HasBag Nat)

@[instance_reducible] def bagGiven : HasBag (W Nat) := via_inst (HasBag Nat) { bag := .cons ⟨1⟩ .nil }

example : bagGiven.size = 1 := rfl

/-! ## A proof inside data, under binders

The user cannot give a proof under the binders of `big` alone, so the hint names the field `big`.
-/

class Sel (α : Type) where
  IsOpen : (α → Prop) → Prop
  big : (S : (α → Prop) → Prop) → (∀ t, S t → IsOpen t) →
    { u : α → Prop // IsOpen (fun a => ∃ t, S t ∧ t a) ∧ ∀ a, u a }

/--
error: Convertible: cannot convert in field `big`: the proof of
  ∀ (t : W α → Prop), S t → Sel.IsOpen fun a => t { val := a }
is not a proof of
  ∀ (t : α → Prop), (S fun a => t a.val) → Sel.IsOpen t
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Sel α
to type
  Sel (W α)

Hint: Give the field `big` yourself:
  via_inst (Sel α) { big := _ }
-/
#guard_msgs in
@[instance_reducible] def selMissing {α} [Sel α] : Sel (W α) := via_inst (Sel α)

@[instance_reducible] def selGiven {α} [Sel α] : Sel (W α) := via_inst (Sel α) {
  big S hS :=
    let r := Sel.big (fun t => S fun b => t b.val) fun t ht => hS _ ht
    ⟨fun a => r.val a.val, by have h := r.property.1; rw [sUnion_eq] at h; exact h,
      fun a => r.property.2 a.val⟩
}

/-! ## A container of the carrier (P54)

The data is the list mapped by `W.mk`, and the proof of `nodup` is not definitional.
-/

class Enum (α : Type) where
  all : List α
  nodup : all.Pairwise (· ≠ ·)

instance : Enum Bool := ⟨[false, true], by decide⟩

@[instance_reducible] def enumW : Enum (W Bool) := via_inst (Enum Bool) {
  nodup := Enum.nodup.map _ fun _ _ h e => h (congrArg W.val e)
}

example : (enumW.all) = [⟨false⟩, ⟨true⟩] := rfl

/-! ## A class in `Prop`

The solver compares the two propositions as a whole first. If they are not definitionally equal,
it goes field by field, so that the error names the field and the user can give it.
-/

class Lawful (α : Type) [BEq α] : Prop where
  eq_of_beq : ∀ a b : α, (a == b) = true → a = b
  refl : ∀ a : α, (a == a) = true

instance : Lawful Nat := ⟨fun _ _ h => Nat.eq_of_beq_eq_true h, fun a => Nat.beq_refl a⟩

instance : BEq (W Nat) := via_inst (BEq Nat)

/--
error: Convertible: cannot convert in field `eq_of_beq`: the proof of
  ∀ (a b : Nat), (a == b) = true → a = b
is not a proof of
  ∀ (a b : W Nat), (a == b) = true → a = b
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Lawful Nat
to type
  Lawful (W Nat)

Hint: Give the field `eq_of_beq` yourself:
  via_inst (Lawful Nat) { eq_of_beq := _ }
-/
#guard_msgs in
theorem lawfulMissing : Lawful (W Nat) := via_inst (Lawful Nat)

theorem lawfulGiven : Lawful (W Nat) := via_inst (Lawful Nat) {
  eq_of_beq a b h := congrArg W.mk (Lawful.eq_of_beq a.val b.val h)
  refl a := Lawful.refl a.val
}

-- The instance arguments of a proposition need not agree: the fields state everything. Here the
-- equality of the target is the opposite of the equality of the source.
instance : BEq (W Bool) := ⟨fun a b => a.val != b.val⟩
instance : Lawful Bool := ⟨fun _ _ h => by simpa using h, fun a => by simp⟩

/--
error: Convertible: cannot convert in field `eq_of_beq`: the proof of
  ∀ (a b : Bool), (a == b) = true → a = b
is not a proof of
  ∀ (a b : W Bool), (a == b) = true → a = b
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Lawful Bool
to type
  Lawful (W Bool)

Hint: Give the field `eq_of_beq` yourself:
  via_inst (Lawful Bool) { eq_of_beq := _ }
-/
#guard_msgs in
theorem lawfulOpposite : Lawful (W Bool) := via_inst (Lawful Bool)

/-! ## `newtype_inst` -/

@[instance_reducible] def withNewtype {α} [Top α] : Top (W α) :=
  newtype_inst { isOpen_sUnion := (given (α := α)).isOpen_sUnion }

/--
error: Convertible: cannot convert in field `isOpen_sUnion`: the proof of
  ∀ (S : (α → Prop) → Prop), (∀ (t : α → Prop), S t → Top.IsOpen t) → Top.IsOpen fun a => ∃ t, S t ∧ t a
is not a proof of
  ∀ (S : (W α → Prop) → Prop),
    (∀ (t : W α → Prop), S t → Top.IsOpen fun a => t { val := a }) → Top.IsOpen fun a => ∃ t, S t ∧ t { val := a }
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  Top α
to type
  Top (W α)

Hint: Give the field `isOpen_sUnion` yourself:
  newtype_inst { isOpen_sUnion := _ }
-/
#guard_msgs in
@[instance_reducible] def newtypeMissing {α} [Top α] : Top (W α) := newtype_inst

/-! ## Binders -/

class Refl (α : Type) where
  refl : ∀ {a : α}, a = a

instance : Refl Nat := ⟨rfl⟩

-- An implicit binder, as in a structure instance.
@[instance_reducible] def implicitBinder : Refl (W Nat) := via_inst (Refl Nat) { refl {a} := rfl }

/-! ## Errors in the field block -/

/-- error: `foo` is not a field of the structure `Top` -/
#guard_msgs in
@[instance_reducible] def unknownField {α} [Top α] : Top (W α) :=
  via_inst (Top α) { foo := 1, isOpen_sUnion := (given (α := α)).isOpen_sUnion }

/-- error: the field `isOpen_sUnion` is given twice -/
#guard_msgs in
@[instance_reducible] def twice {α} [Top α] : Top (W α) :=
  via_inst (Top α) {
    isOpen_sUnion := (given (α := α)).isOpen_sUnion
    isOpen_sUnion := (given (α := α)).isOpen_sUnion }

/-- error: write the name of the field without a path or an index -/
#guard_msgs in
@[instance_reducible] def dotted {α} [Top2 α] : Top2 (W α) :=
  via_inst (Top2 α) { toTop.isOpen_sUnion := (given (α := α)).isOpen_sUnion }

-- A parent with an existing instance: the solver uses that instance, and a field inside the
-- parent is not used.
instance {α} [Top α] : Top (W α) := given

/--
error: the solver did not use the field `isOpen_sUnion`, because instance synthesis finds an existing instance for the parent class that contains it, and the solver uses that instance. Remove the field.
-/
#guard_msgs in
@[instance_reducible] def unused {α} [Top2 α] : Top2 (W α) :=
  via_inst (Top2 α) { isOpen_sUnion := (given (α := α)).isOpen_sUnion }

-- A type error in a given field is reported at the value.
/--
error: Type mismatch
  1
has type
  Nat
but is expected to have type
  Bag (W Nat)
-/
#guard_msgs in
@[instance_reducible] def wrongType : HasBag (W Nat) := via_inst (HasBag Nat) { bag := (1 : Nat) }

/-! ## Parsing -/

-- `where` after the block introduces local definitions of the declaration.
@[instance_reducible] def withWhere : HasBag (W Nat) := via_inst (HasBag Nat) { bag := helper } where
  helper : Bag (W Nat) := .nil

example : withWhere.bag = .nil := rfl

-- A structure instance on the next line is not part of `via_inst`.
structure P where
  x : Nat

example (s : P) : P :=
  have _h : HasBag (W Nat) := via_inst (HasBag Nat) { bag := .nil }
  { s with x := 1 }
