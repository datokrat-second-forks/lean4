import Lean
/-! `Convertible` solver tests with `structure +defeq` wrappers. -/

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

/-!
The instance set of `StateRefT'`, `BaseIO`, `EIO` and `MonadCacheT` from the core library, with
the type synonym replaced by a one-field structure and `inferInstanceAs` replaced by
`newtype_inst` or `via_inst`.
-/

open Lean Lean.Order

/-! ## `StateRefT'` as a one-field structure over `ReaderT (ST.Ref ω σ) m` -/

structure +defeq SRefT (ω σ : Type) (m : Type → Type) (α : Type) where
  run : ReaderT (ST.Ref ω σ) m α

namespace SRefT
variable {ω σ : Type} {m : Type → Type}

-- src/Init/Control/StateRef.lean
instance [Monad m] : Monad (SRefT ω σ m) := via_inst (Monad (ReaderT _ _))
instance : MonadLift m (SRefT ω σ m) := newtype_inst
instance (σ m) : MonadFunctor m (SRefT ω σ m) := via_inst (MonadFunctor m (ReaderT _ _))
instance [Alternative m] [Monad m] : Alternative (SRefT ω σ m) := via_inst (Alternative (ReaderT _ _))
instance [Monad m] [MonadAttach m] : MonadAttach (SRefT ω σ m) := via_inst (MonadAttach (ReaderT _ _))
instance (ε) [MonadExceptOf ε m] : MonadExceptOf ε (SRefT ω σ m) := newtype_inst
instance (ω σ : Type) (m : Type → Type) : MonadControl m (SRefT ω σ m) :=
  via_inst (MonadControl m (ReaderT _ _))
instance {m : Type → Type} {ω σ : Type} [MonadFinally m] : MonadFinally (SRefT ω σ m) :=
  via_inst (MonadFinally (ReaderT _ _))

-- src/Init/Control/Lawful/Instances.lean
instance [Monad m] [LawfulMonad m] : LawfulMonad (SRefT ω σ m) :=
  via_inst (LawfulMonad (ReaderT (ST.Ref ω σ) m))

-- src/Init/Control/Lawful/MonadAttach/Instances.lean
instance [Monad m] [MonadAttach m] [LawfulMonad m] [WeaklyLawfulMonadAttach m] :
    WeaklyLawfulMonadAttach (SRefT ω σ m) :=
  via_inst (WeaklyLawfulMonadAttach (ReaderT (ST.Ref ω σ) m))
instance [Monad m] [MonadAttach m] [LawfulMonad m] [LawfulMonadAttach m] :
    LawfulMonadAttach (SRefT ω σ m) :=
  via_inst (LawfulMonadAttach (ReaderT (ST.Ref ω σ) m))

-- src/Init/Internal/Order/Basic.lean
instance [inst : PartialOrder (m α)] : PartialOrder (SRefT ω σ m α) := newtype_inst
instance [inst : CCPO (m α)] : CCPO (SRefT ω σ m α) := newtype_inst
instance [Monad m] [∀ α, PartialOrder (m α)] [MonoBind m] : MonoBind (SRefT ω σ m) :=
  via_inst (MonoBind (ReaderT (ST.Ref ω σ) m))
instance [Monad m] [MonadTail m] : MonadTail (SRefT ω σ m) :=
  via_inst (MonadTail (ReaderT (ST.Ref ω σ) m))

-- src/Lean/Exception.lean
instance [Monad m] [MonadRecDepth m] : MonadRecDepth (SRefT ω σ m) :=
  via_inst (MonadRecDepth (ReaderT _ _))

end SRefT

/-! ## `BaseIO` and `EIO` -/

structure +defeq BaseIO' (α : Type) where
  run : ST IO.RealWorld α

instance : Monad BaseIO' := via_inst (Monad (ST IO.RealWorld))
instance : MonadFinally BaseIO' := via_inst (MonadFinally (ST IO.RealWorld))
instance : MonadAttach BaseIO' := via_inst (MonadAttach (ST IO.RealWorld))
instance : MonadTail BaseIO' := via_inst (MonadTail (ST IO.RealWorld))

structure +defeq EIO' (ε : Type) (α : Type) where
  run : EST ε IO.RealWorld α

instance : Monad (EIO' ε) := via_inst (Monad (EST ε IO.RealWorld))
instance : MonadFinally (EIO' ε) := via_inst (MonadFinally (EST ε IO.RealWorld))
instance : MonadAttach (EIO' ε) := via_inst (MonadAttach (EST ε IO.RealWorld))
instance : MonadExceptOf ε (EIO' ε) := via_inst (MonadExceptOf ε (EST ε IO.RealWorld))
instance [Inhabited ε] : Inhabited (EIO' ε α) := via_inst (Inhabited (EST ε IO.RealWorld α))
instance [Nonempty ε] : CCPO (EIO' ε α) := via_inst (CCPO (EST ε IO.RealWorld α))
instance [Nonempty ε] : MonoBind (EIO' ε) := via_inst (MonoBind (EST ε IO.RealWorld))
instance [Nonempty ε] : MonadTail (EIO' ε) := via_inst (MonadTail (EST ε IO.RealWorld))

/-! ## A wrapper over a wrapper: `MonadCacheT` over `StateRefT'` -/

structure +defeq CacheT {ω} (α β : Type) (m : Type → Type) [STWorld ω m] [BEq α] [Hashable α] (γ : Type) where
  run : SRefT ω (Std.HashMap α β) m γ

namespace CacheT
variable {ω α β : Type} {m : Type → Type} [STWorld ω m] [BEq α] [Hashable α] [Monad m]

instance : Monad (CacheT α β m) := newtype_inst
instance : MonadLift m (CacheT α β m) := newtype_inst
instance (ε) [MonadExceptOf ε m] : MonadExceptOf ε (CacheT α β m) := newtype_inst
instance : MonadControl m (CacheT α β m) := newtype_inst
instance [MonadFinally m] : MonadFinally (CacheT α β m) := newtype_inst
instance [Alternative m] : Alternative (CacheT α β m) := newtype_inst
instance [MonadRecDepth m] : MonadRecDepth (CacheT α β m) := newtype_inst
instance [LawfulMonad m] : LawfulMonad (CacheT α β m) := newtype_inst
end CacheT

/-! ## An application monad -/

structure Config where
  verbose : Bool
structure AppState where
  counter : Nat := 0
  log : Array String := #[]

structure +defeq AppM (α : Type) where
  run : ReaderT Config (StateT AppState (ExceptT String IO)) α

deriving_newtype instance Monad, (MonadReaderOf Config), (MonadStateOf AppState),
  (MonadExceptOf String), MonadFinally for AppM

-- `MonadLift` has no instance for the whole stack. `convert%` wraps the lifted action.
instance : MonadLift IO AppM :=
  ⟨fun x => convert% (liftM x : ReaderT Config (StateT AppState (ExceptT String IO)) _)⟩

def step (msg : String) : AppM Unit := do
  if (← read).verbose then
    modify fun s => { s with log := s.log.push msg }
  modify fun s => { s with counter := s.counter + 1 }

def prog : AppM Nat := do
  step "a"
  step "b"
  try
    if (← get).counter > 1 then throw "too many"
  catch e =>
    step s!"caught {e}"
  for i in [0:3] do
    step s!"loop {i}"
  let t ← (IO.monoMsNow : IO Nat)
  return (← get).counter + (t - t)

/-- info: Except.ok (6, #["a", "b", "caught too many", "loop 0", "loop 1", "loop 2"]) -/
#guard_msgs in
#eval do
  let r ← (prog.run { verbose := true } |>.run {}).run
  match r with
  | .ok (n, s) => return Except.ok (n, s.log)
  | .error e => return Except.error e

/-! The same stack without `IO` is lawful. -/

structure +defeq PureM (α : Type) where
  run : ReaderT Config (StateT AppState (Except String)) α

deriving_newtype instance Monad, LawfulMonad, (MonadReaderOf Config), (MonadStateOf AppState),
  (MonadExceptOf String) for PureM

example : (pure 1 >>= fun x => pure (x + 1) : PureM Nat) = pure 2 := by simp
example (x : PureM Nat) : (do let a ← x; pure a) = x := by simp
