/-!
Basic uses of `via_inst` on plain one-field structures (not `structure +defeq`).
The solver converts the data. For a law, the solver only checks that the two propositions are
definitionally equal. For a plain structure they usually are not, so the user gives the law in a
field block after the source. `convertible_defeq_basic.lean` has the same instances for
`structure +defeq`, where the solver proves the laws.
-/
set_option pp.proofs true

/-! Plain one-field structure over `Int`. -/

structure Foo where
  val : Int

instance : Add Foo := via_inst (Add Int)
instance : Mul Foo := via_inst (Mul Int)
instance : LE Foo := via_inst (LE Int)
instance : LT Foo := via_inst (LT Int)
instance : Inhabited Foo := via_inst (Inhabited Int)
instance : Hashable Foo := via_inst (Hashable Int)
instance : ToString Foo := via_inst (ToString Int)
instance : Ord Foo := via_inst (Ord Int)
instance : BEq Foo := via_inst (BEq Int)
instance : DecidableLE Foo := via_inst (DecidableLE Int)
instance {n : Nat} : OfNat Foo n := via_inst (OfNat Int n)

#print instAddFoo
#print instDecidableLEFoo
#print instOrdFoo

/-!
`DecidableEq Int` converts with `decidable_of_iff`, which needs a proof of `a.val = b.val → a = b`.
For a plain structure this proposition is not definitionally equal to the source law. A
`DecidableEq` instance is a function and has no fields, so the user cannot give the proof in a field
block. The user writes the instance by hand.
-/

/--
error: Convertible: cannot convert: the proof of
  a.val = b.val
is not a proof of
  a = b
The two propositions are not definitionally equal, also with every `structure +defeq` unsealed.

The failure occurred while the solver converted a value of type
  DecidableEq Int
to type
  DecidableEq Foo
-/
#guard_msgs in
example : DecidableEq Foo := via_inst (DecidableEq Int)

instance : DecidableEq Foo := fun a b =>
  decidable_of_iff (a.val = b.val) ⟨congrArg Foo.mk, congrArg Foo.val⟩

example (x y : Foo) : (x + y).val = x.val + y.val := by with_reducible_and_instances rfl
example : (⟨1⟩ : Foo) ≤ ⟨2⟩ := by decide
example : (⟨1⟩ : Foo) ≠ ⟨2⟩ := by decide

/-! Classes with laws. -/

instance : Std.TransOrd Foo := via_inst (Std.TransOrd Int) {
  eq_swap := Std.OrientedCmp.eq_swap (cmp := compare (α := Int))
  isLE_trans := Std.TransCmp.isLE_trans (cmp := compare (α := Int))
}
instance : Std.LawfulEqOrd Foo := via_inst (Std.LawfulEqOrd Int) {
  eq_of_compare := fun h => congrArg Foo.mk (Std.LawfulEqOrd.eq_of_compare h)
}
-- Instance synthesis finds `ReflBEq Foo` (through `Std.LawfulBEqOrd`), and the solver uses that
-- instance for the parent, so the block has no field `rfl`.
instance : LawfulBEq Foo := via_inst (LawfulBEq Int) {
  eq_of_beq := fun h => congrArg Foo.mk (LawfulBEq.eq_of_beq h)
}
instance : Std.Commutative (α := Foo) (· + ·) := via_inst (Std.Commutative (α := Int) (· + ·)) {
  comm a b := congrArg Foo.mk (Int.add_comm a.val b.val)
}
instance : Std.IsPreorder Foo := via_inst (Std.IsPreorder Int) {
  le_refl a := Int.le_refl a.val
  le_trans _ _ _ := Int.le_trans
}
instance : Std.LawfulOrderLT Foo := via_inst (Std.LawfulOrderLT Int) {
  lt_iff a b := Std.LawfulOrderLT.lt_iff a.val b.val
}

#print instTransOrdFoo

class CommMagma' (α : Type) extends Mul α where
  mul_comm : ∀ a b : α, a * b = b * a
  exists_sq : ∀ a : α, ∃ b, b = a * a
  cancel : ∀ a b : α, a ≠ b ∨ a * a = b * b

instance : CommMagma' Int := ⟨Int.mul_comm, fun a => ⟨_, rfl⟩, fun a b => by
  by_cases h : a = b
  · exact .inr (h ▸ rfl)
  · exact .inl h⟩
instance : CommMagma' Foo := via_inst (CommMagma' Int) {
  mul_comm a b := congrArg Foo.mk (Int.mul_comm a.val b.val)
  exists_sq _ := ⟨_, rfl⟩
  cancel a b := (Classical.em (a = b)).elim (fun h => .inr (h ▸ rfl)) .inl
}
#print instCommMagma'Foo

/-! A chain of wrappers and a parametrized wrapper. -/

structure Foo2 where
  toFoo : Foo

instance : Add Foo2 := via_inst (Add Int)
instance : Ord Foo2 := via_inst (Ord Int)
#print instAddFoo2

structure Wrap (n : Nat) where
  toFin : Fin n

instance : Inhabited (Wrap 3) := via_inst (Inhabited (Fin 3))
instance : LE (Wrap n) := via_inst (LE (Fin n))
instance : Inhabited (Option Foo) := via_inst (Inhabited (Option Int))

/-! A monad. -/

structure MyState (σ α : Type) where
  run : StateM σ α

instance : Monad (MyState σ) := via_inst (Monad (StateM σ))
/-! Every law of `LawfulMonad` is an equation in `MyState σ`, so the user gives each one. -/
instance : LawfulMonad (MyState σ) := via_inst (LawfulMonad (StateM σ)) {
  map_const := rfl
  id_map x := congrArg MyState.mk (id_map x.run)
  comp_map g h x := congrArg MyState.mk (comp_map g h x.run)
  seqLeft_eq x y := congrArg MyState.mk (seqLeft_eq x.run y.run)
  seqRight_eq x y := congrArg MyState.mk (seqRight_eq x.run y.run)
  pure_seq g x := congrArg MyState.mk (pure_seq g x.run)
  map_pure g x := congrArg MyState.mk (map_pure g x)
  seq_pure g x := congrArg MyState.mk (seq_pure g.run x)
  seq_assoc x g h := congrArg MyState.mk (seq_assoc x.run g.run h.run)
  bind_pure_comp f x := congrArg MyState.mk (bind_pure_comp f x.run)
  bind_map f x := congrArg MyState.mk (bind_map f.run x.run)
  pure_bind x f := congrArg MyState.mk (pure_bind x fun a => (f a).run)
  bind_assoc x f g := congrArg MyState.mk (bind_assoc x.run (fun a => (f a).run) fun a => (g a).run)
}
instance : MonadStateOf σ (MyState σ) := via_inst (MonadStateOf σ (StateM σ))

#print instMonadMyState
#print instLawfulMonadMyState
#print instMonadStateOfMyState
#print instInhabitedOptionFoo

def tick : MyState Nat Unit := modify (· + 1)
example : (do tick; tick; get : MyState Nat Nat).run 0 = (2, 2) := rfl

/-! Universe-polymorphic wrapper, classes with several arguments. -/

structure Wrapper (α : Type u) where
  val : α

instance [Add α] : Add (Wrapper α) := via_inst (Add α)
instance [HAppend α β γ] : HAppend (Wrapper α) (Wrapper β) (Wrapper γ) := via_inst (HAppend α β γ)
instance [Ord α] : Ord (Wrapper α) := via_inst (Ord α)
instance [BEq α] : BEq (Wrapper α) := via_inst (BEq α)
instance [Hashable α] : Hashable (Wrapper α) := via_inst (Hashable α)
instance [BEq α] [Hashable α] [LawfulHashable α] : LawfulHashable (Wrapper α) :=
  via_inst (LawfulHashable α) { hash_eq a b h := LawfulHashable.hash_eq a.val b.val h }

structure Arr (α : Type) where
  toArray : Array α

instance : GetElem (Arr α) Nat α (fun xs i => i < xs.toArray.size) :=
  via_inst (GetElem (Array α) Nat α (fun xs i => i < xs.size))
instance : Membership α (Arr α) := via_inst (Membership α (Array α))
instance : Append (Arr α) := via_inst (Append (Array α))
instance : Functor Arr := via_inst (Functor Array)
instance [Monad m] : ForIn m (Arr α) α := via_inst (ForIn m (Array α) α)
#print instGetElemArrNatLtSizeToArray
#print instFunctorArr

/-! A monad transformer wrapper and classes that relate two monads. -/

structure MyReaderT (ρ : Type) (m : Type → Type) (α : Type) where
  run : ReaderT ρ m α

instance [Monad m] : Monad (MyReaderT ρ m) := via_inst (Monad (ReaderT ρ m))
instance : MonadLift m (MyReaderT ρ m) := via_inst (MonadLift m (ReaderT ρ m))
instance [Monad m] : MonadReaderOf ρ (MyReaderT ρ m) := via_inst (MonadReaderOf ρ (ReaderT ρ m))
instance [Monad m] [MonadExceptOf ε m] : MonadExceptOf ε (MyReaderT ρ m) := via_inst (MonadExceptOf ε (ReaderT ρ m))
instance : MonadFunctor m (MyReaderT ρ m) := via_inst (MonadFunctor m (ReaderT ρ m))
instance [Monad m] : MonadControl m (MyReaderT ρ m) := via_inst (MonadControl m (ReaderT ρ m))
instance [Monad m] [MonadFinally m] : MonadFinally (MyReaderT ρ m) := via_inst (MonadFinally (ReaderT ρ m))
instance [Alternative m] [Monad m] : Alternative (MyReaderT ρ m) := via_inst (Alternative (ReaderT ρ m))
#print instMonadControlMyReaderTOfMonad

/-! A law about data that the solver converts with `List.map`. The user proves the law. -/

class Enum (α : Type) where
  all : List α
class LawfulEnum (α : Type) [Enum α] : Prop where
  complete : ∀ a : α, a ∈ Enum.all

instance : Enum Bool := ⟨[true, false]⟩
instance : LawfulEnum Bool := ⟨by decide⟩
structure B where
  val : Bool
instance : Enum B := via_inst (Enum Bool)
#print instEnumB
instance : LawfulEnum B := via_inst (LawfulEnum Bool) {
  complete a := List.mem_map.2 ⟨a.val, LawfulEnum.complete a.val, rfl⟩
}
