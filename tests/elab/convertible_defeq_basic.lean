import Lean
/-! `+defeq` variant of `convertible_basic.lean`: the same tests with `structure +defeq` wrappers. -/

/-! Test support: anonymous constructor notation `⟨x⟩` for a `structure +defeq`. -/
section DefeqShim
open Lean Elab Term Meta

elab_rules : term <= expectedType
  | `(⟨$x⟩) => do
    tryPostponeIfMVar expectedType
    let ty ← whnfR (← instantiateMVars expectedType)
    let .const n _ := ty.getAppFn | throwUnsupportedSyntax
    let some info := (← getEnv).getVirtualStructureInfo? n | throwUnsupportedSyntax
    elabTerm (← `($(mkIdent info.ctorName) $x)) expectedType
end DefeqShim

/-! Basic uses of `via_inst` on plain one-field structures. -/
set_option pp.proofs true

/-! Plain one-field structure over `Int`. -/

structure +defeq Foo where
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
instance : DecidableEq Foo := via_inst (DecidableEq Int)
instance : DecidableLE Foo := via_inst (DecidableLE Int)
instance {n : Nat} : OfNat Foo n := via_inst (OfNat Int n)

#print instAddFoo
#print instDecidableEqFoo
#print instDecidableLEFoo
#print instOrdFoo

example (x y : Foo) : (x + y).val = x.val + y.val := by with_reducible_and_instances rfl
example : (Foo.mk 1) ≤ Foo.mk 2 := by decide
example : (Foo.mk 1) ≠ Foo.mk 2 := by decide

/-! Classes with laws. -/

instance : Std.TransOrd Foo := via_inst (Std.TransOrd Int)
instance : Std.LawfulEqOrd Foo := via_inst (Std.LawfulEqOrd Int)
instance : LawfulBEq Foo := via_inst (LawfulBEq Int)
instance : Std.Commutative (α := Foo) (· + ·) := via_inst (Std.Commutative (α := Int) (· + ·))
instance : Std.Associative (α := Foo) (· * ·) := via_inst (Std.Associative (α := Int) (· * ·))
instance : Std.IsPreorder Foo := via_inst (Std.IsPreorder Int)
instance : Std.IsLinearOrder Foo := via_inst (Std.IsLinearOrder Int)
instance : Std.LawfulOrderLT Foo := via_inst (Std.LawfulOrderLT Int)

#print instTransOrdFoo

class CommMagma' (α : Type) extends Mul α where
  mul_comm : ∀ a b : α, a * b = b * a
  exists_sq : ∀ a : α, ∃ b, b = a * a
  cancel : ∀ a b : α, a ≠ b ∨ a * a = b * b

instance : CommMagma' Int := ⟨Int.mul_comm, fun a => ⟨_, rfl⟩, fun a b => by
  by_cases h : a = b
  · exact .inr (h ▸ rfl)
  · exact .inl h⟩
instance : CommMagma' Foo := via_inst (CommMagma' Int)
#print instCommMagma'Foo

/-! A chain of wrappers and a parametrized wrapper. -/

structure +defeq Foo2 where
  toFoo : Foo

instance : Add Foo2 := via_inst (Add Int)
instance : Ord Foo2 := via_inst (Ord Int)
instance : Std.TransOrd Foo2 := via_inst (Std.TransOrd Int)
#print instAddFoo2

structure +defeq Wrap (n : Nat) where
  toFin : Fin n

instance : Inhabited (Wrap 3) := via_inst (Inhabited (Fin 3))
instance : LE (Wrap n) := via_inst (LE (Fin n))
instance : Inhabited (Option Foo) := via_inst (Inhabited (Option Int))

/-! A monad. -/

structure +defeq MyState (σ α : Type) where
  run : StateM σ α

instance : Monad (MyState σ) := via_inst (Monad (StateM σ))
instance : LawfulMonad (MyState σ) := via_inst (LawfulMonad (StateM σ))
instance : MonadStateOf σ (MyState σ) := via_inst (MonadStateOf σ (StateM σ))

#print instMonadMyState
#print instLawfulMonadMyState
#print instMonadStateOfMyState
#print instInhabitedOptionFoo

def tick : MyState Nat Unit := modify (· + 1)
example : (do tick; tick; get : MyState Nat Nat).run 0 = (2, 2) := rfl

/-! Universe-polymorphic wrapper, classes with several arguments. -/

structure +defeq Wrapper (α : Type u) where
  val : α

instance [Add α] : Add (Wrapper α) := via_inst (Add α)
instance [HAppend α β γ] : HAppend (Wrapper α) (Wrapper β) (Wrapper γ) := via_inst (HAppend α β γ)
instance [Ord α] : Ord (Wrapper α) := via_inst (Ord α)
instance [Ord α] [Std.TransOrd α] : Std.TransOrd (Wrapper α) := via_inst (Std.TransOrd α)
instance [BEq α] : BEq (Wrapper α) := via_inst (BEq α)
instance [Hashable α] : Hashable (Wrapper α) := via_inst (Hashable α)
instance [BEq α] [Hashable α] [LawfulHashable α] : LawfulHashable (Wrapper α) := via_inst (LawfulHashable α)

structure +defeq Arr (α : Type) where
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

structure +defeq MyReaderT (ρ : Type) (m : Type → Type) (α : Type) where
  run : ReaderT ρ m α

instance [Monad m] : Monad (MyReaderT ρ m) := via_inst (Monad (ReaderT ρ m))
instance [Monad m] [LawfulMonad m] : LawfulMonad (MyReaderT ρ m) := via_inst (LawfulMonad (ReaderT ρ m))
instance : MonadLift m (MyReaderT ρ m) := via_inst (MonadLift m (ReaderT ρ m))
instance [Monad m] : MonadReaderOf ρ (MyReaderT ρ m) := via_inst (MonadReaderOf ρ (ReaderT ρ m))
instance [Monad m] [MonadExceptOf ε m] : MonadExceptOf ε (MyReaderT ρ m) := via_inst (MonadExceptOf ε (ReaderT ρ m))
instance : MonadFunctor m (MyReaderT ρ m) := via_inst (MonadFunctor m (ReaderT ρ m))
instance [Monad m] : MonadControl m (MyReaderT ρ m) := via_inst (MonadControl m (ReaderT ρ m))
instance [Monad m] [MonadFinally m] : MonadFinally (MyReaderT ρ m) := via_inst (MonadFinally (ReaderT ρ m))
instance [Alternative m] [Monad m] : Alternative (MyReaderT ρ m) := via_inst (Alternative (ReaderT ρ m))
#print instMonadControlMyReaderTOfMonad

/-! A law about data that is converted with `List.map`. The solver closes it with `simp`. -/

class Enum (α : Type) where
  all : List α
class LawfulEnum (α : Type) [Enum α] : Prop where
  complete : ∀ a : α, a ∈ Enum.all

instance : Enum Bool := ⟨[true, false]⟩
instance : LawfulEnum Bool := ⟨by decide⟩
structure +defeq B where
  val : Bool
instance : Enum B := via_inst (Enum Bool)
#print instEnumB
instance : LawfulEnum B := via_inst (LawfulEnum Bool)
