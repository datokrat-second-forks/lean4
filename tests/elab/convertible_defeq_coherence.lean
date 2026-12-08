/-!
The solver builds a new instance only for the instance that is declared and for its fields. At
every other position (a function argument, an instance binder of a method, a function result), an
instance in the converted value must be the instance that instance synthesis finds in the local
context, up to definitional equality at implicit transparency. The solver then uses the
synthesized instance.
-/

structure +defeq MyNat where
  val : Nat

/-! An instance as the argument of a function. The solver would build an `LE Nat` from the bound
variable `a : LE MyNat`, but instance synthesis in that context finds `instLENat`. -/

structure +defeq Bla (α : Type) where
  val : LE α → α

open Classical in
noncomputable instance : Inhabited (LE Nat → Nat) where
  default := fun _ => if 0 ≤ 1 then 0 else 1

/--
error: Convertible: cannot convert in field `default`: the solver would build the instance
  { le := fun a a_1 => { val := a } ≤ { val := a_1 } }
of
  LE Nat
but instance synthesis in this context gives the instance
  instLENat
and the two are not definitionally equal at implicit transparency.

The failure occurred while the solver converted a value of type
  Inhabited (LE Nat → Nat)
to type
  Inhabited (Bla MyNat)

Hint: Give the field `default` yourself:
  via_inst (Inhabited (LE Nat → Nat)) { default := _ }
-/
#guard_msgs in
noncomputable instance : Inhabited (Bla MyNat) := via_inst (Inhabited (LE Nat → Nat))

/-! An instance in the result of a function whose type is not a class. The converted value agrees
with the instance that instance synthesis finds, and the solver uses that instance. -/

instance instLEMyNat : LE MyNat := via_inst (LE Nat)

def pairFn : Nat → MyNat × LE MyNat := convert% (fun n : Nat => (n, (inferInstance : LE Nat)))
#print pairFn

/-! Without an instance of `LE` for the target type, the solver does not build one there. -/

structure +defeq MyInt where
  val : Int

/--
error: Convertible: cannot convert in field `snd`: the solver would build an instance of
  LE MyInt
from
  (a✝, inferInstance).snd
but instance synthesis finds no instance of this class in this context. The solver builds a new instance only for the instance that is declared and for its fields.

The failure occurred while the solver converted a value of type
  Int → Int × LE Int
to type
  Int → MyInt × LE MyInt
-/
#guard_msgs in
def pairFnInt : Int → MyInt × LE MyInt := convert% (fun n : Int => (n, (inferInstance : LE Int)))

/-! The whole value is opted in, also when its type is a class with a parameter. -/

@[instance_reducible]
def leFnInt : Unit → LE MyInt := convert% (fun _ => (inferInstance : LE Int))

/-! All instances of `Decidable p` are equal, so an instance binder of class `Decidable` is not
restricted. -/

class Dedup (α : Type) where
  dedup : [DecidableEq α] → List α → List α

instance : Dedup Nat := ⟨fun xs => xs.eraseDups⟩
instance : Dedup MyNat := via_inst (Dedup Nat)
