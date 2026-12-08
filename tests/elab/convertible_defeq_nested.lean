/-! `+defeq` solver test: nested instance fields, instance binders and parents with `structure +defeq`. -/
set_option pp.proofs false

structure +defeq Foo where
  val : Int

/-! T1: a field that holds an instance, but is not a parent. -/
class Bundle (α : Type) where
  inh : Inhabited α
  ord : Ord α
  trans : @Std.TransOrd α ord
instance : Bundle Int := ⟨inferInstance, inferInstance, inferInstance⟩
-- (a) no instance for `Foo` exists
instance bundleA : Bundle Foo := newtype_inst
#print bundleA
-- (b) compatible instances exist
deriving_newtype instance Inhabited, Ord for Foo
instance bundleB : Bundle Foo := newtype_inst
#print bundleB

/-! T2: the type of a field has an instance binder for the wrapper type. The solver does not build
an instance of the field type from that binder. -/
class Fold (α : Type) where
  fold : [Mul α] → List α → α → α
  pow : [Monoid : Mul α] → [One : OfNat α 1] → α → Nat → α
instance : Fold Int := ⟨fun xs x => xs.foldl (· * ·) x, fun x n => n.fold (fun _ _ acc => acc * x) 1⟩
-- The solver would build a `Mul Int` from the local instance `[Mul Foo]`. Instance synthesis
-- in that context finds `Int.instMul` instead, so the solver rejects the conversion.
/--
error: Convertible: cannot convert in field `fold`: the solver would build the instance
  { mul := fun a a_1 => ({ val := a } * { val := a_1 }).val }
of
  Mul Int
but instance synthesis in this context gives the instance
  Int.instMul
and the two are not definitionally equal at implicit transparency.

The failure occurred while the solver converted a value of type
  Fold Int
to type
  Fold Foo

Hint: Give the field `fold` yourself:
  newtype_inst { fold := _ }
-/
#guard_msgs in
instance foldFoo : Fold Foo := newtype_inst

/-! T2': the binder has a class with a parent, and an instance for the field type exists. -/
class Semi (α : Type) extends Mul α where
  assoc : ∀ a b c : α, a * b * c = a * (b * c)
instance : Semi Int := ⟨Int.mul_assoc⟩
class Fold2 (α : Type) where
  fold : [Semi α] → List α → α → α
instance : Fold2 Int := ⟨fun xs x => xs.foldl (· * ·) x⟩
/--
error: Convertible: cannot convert in field `fold`: the solver would build the instance
  { mul := fun a a_1 => ({ val := a } * { val := a_1 }).val, assoc := ⋯ }
of
  Semi Int
but instance synthesis in this context gives the instance
  instSemiInt
and the two are not definitionally equal at implicit transparency.

The failure occurred while the solver converted a value of type
  Fold2 Int
to type
  Fold2 Foo

Hint: Give the field `fold` yourself:
  newtype_inst { fold := _ }
-/
#guard_msgs in
instance fold2Foo : Fold2 Foo := newtype_inst

/-! T3: the type of a data field mentions an instance of the wrapper. -/
structure +defeq Bar where
  val : Int
-- (a) the instance of the wrapper is transported
instance : LE Bar := newtype_inst
instance decA : DecidableLE Bar := newtype_inst
#print decA
-- (b) the instance of the wrapper is written by hand, with the same meaning
structure +defeq Baz where
  val : Int
instance : LE Baz := ⟨fun a b => a.val ≤ b.val⟩
instance decB : DecidableLE Baz := newtype_inst
-- (c) the instance of the wrapper is a plain `def` with the attribute `instance`
structure +defeq Qux where
  val : Int
def Qux.le : LE Qux := ⟨fun a b => a.val ≤ b.val⟩
attribute [instance] Qux.le
instance decC : DecidableLE Qux := newtype_inst
-- (d) the instance of the wrapper has a different meaning
structure +defeq Rev where
  val : Int
instance : LE Rev := ⟨fun a b => b.val ≤ a.val⟩
/--
error: Convertible: cannot convert: the proof of
  a.val ≤ b.val
is not a proof of
  a ≤ b
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  DecidableLE Int
to type
  DecidableLE Rev
-/
#guard_msgs in
instance decD : DecidableLE Rev := newtype_inst

/-! T4: a dependent data field whose type mentions an earlier field of the same instance. -/
class Pointed (α : Type) extends LE α where
  bot : α
  decBot : ∀ a : α, Decidable (bot ≤ a)
  default_le : Subtype fun a : α => bot ≤ a
instance : Pointed Nat := ⟨0, fun _ => inferInstance, ⟨0, Nat.le_refl _⟩⟩
structure +defeq N where
  toNat : Nat
instance pointedN : Pointed N := newtype_inst
#print pointedN
example : pointedN.default_le.val.toNat = 0 := rfl

/-! T5: the source instance is built from instances for the parts of the field type. -/
structure +defeq P where
  val : Int × Option Int
instance : BEq P := newtype_inst
instance : Hashable P := newtype_inst
instance : Ord (Int × Option Int) := lexOrd
instance ordP : Ord P := newtype_inst
#print ordP
instance : LawfulBEq P := newtype_inst

/-! T6: the wrapper is inside the type, and instances for the parts exist. -/
instance : Add Foo := newtype_inst
instance : BEq Foo := newtype_inst
@[instance_reducible] def beqPair : BEq (Foo × Foo) := via_inst (BEq (Int × Int))
#print beqPair
#print decC
