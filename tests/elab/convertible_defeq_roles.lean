import Std.Data.HashMap
/-! Experiment: for a `structure +defeq`, the kernel does the work of the role system. -/
structure +defeq Foo where
  val : Int
deriving_newtype instance BEq, Hashable, Ord for Foo

/-- A wrapper with instances that are not the transported ones. -/
structure +defeq Down where
  val : Int
instance : BEq Down := ⟨fun a b => a.val == b.val⟩
instance : Hashable Down := ⟨fun a => hash (a.val + 1)⟩
instance : Ord Down := ⟨fun a b => compare b.val a.val⟩

-- The instances are arguments of the type. With the transported instances the two types are
-- definitionally equal after unsealing, and the identity function is accepted.
def r1 : Std.HashMap Int Nat → Std.HashMap Foo Nat := by unsealing_structure Foo => exact fun m => m
-- With different instances the kernel rejects it.
/--
error: Type mismatch
  m
has type
  @Std.HashMap Int Nat Int.instLinearOrderPackage.toBEq instHashableInt
but is expected to have type
  @Std.HashMap Down Nat instBEqDown instHashableDown
-/
#guard_msgs in
def r2 : Std.HashMap Int Nat → Std.HashMap Down Nat := by unsealing_structure Down => exact fun m => m

/-- An invariant by convention that depends on an instance argument. -/
structure Sorted (α : Type) [Ord α] where
  list : List α
def r3 : Sorted Int → Sorted Foo := by unsealing_structure Foo => exact fun m => m
/--
error: Type mismatch
  m
has type
  @Sorted Int instOrdInt
but is expected to have type
  @Sorted Down instOrdDown
-/
#guard_msgs in
def r4 : Sorted Int → Sorted Down := by unsealing_structure Down => exact fun m => m

-- The instance is an argument of the operations and not of the type: no check is possible.
def r5 : Std.HashMap.Raw Int Nat → Std.HashMap.Raw Down Nat := by unsealing_structure Down => exact fun m => m

-- A parameter that occurs in no field.
structure +defeq Meters where
  val : Float
structure +defeq Seconds where
  val : Float
structure Tagged (unit : Type) where
  val : Float
def r6 : Tagged Meters → Tagged Seconds := by
  unsealing_structure Meters => unsealing_structure Seconds => exact fun m => m
