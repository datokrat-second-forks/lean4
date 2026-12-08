import Lean
/-!
Quotations of `structure` commands: an unannotated antiquotation after `structure` is the name of
the structure, and the options of `structure` take an antiquotation only as `$cfg:optConfig`.
-/
open Lean Elab Command

elab "mk_plain " n:ident : command => do
  elabCommand (← `(structure $n where val : Nat))

elab "mk_defeq " n:ident : command => do
  elabCommand (← `(structure +defeq $n where val : Nat))

elab "mk_with_config " n:ident : command => do
  let `(command| structure $cfg:optConfig X where val : Nat) ← `(structure +defeq X where val : Nat)
    | throwError "unexpected syntax"
  elabCommand (← `(structure $cfg:optConfig $n where val : Nat))

mk_plain A
mk_defeq B
mk_with_config C

example : (A.mk 1).val = 1 := rfl
example : (B.mk 1).val = 1 := rfl
example : (C.mk 1).val = 1 := rfl

/-- info: true -/
#guard_msgs in
#eval return (← getEnv).getVirtualStructureInfo? ``B |>.isSome

/-- info: true -/
#guard_msgs in
#eval return (← getEnv).getVirtualStructureInfo? ``C |>.isSome

/-- info: false -/
#guard_msgs in
#eval return (← getEnv).getVirtualStructureInfo? ``A |>.isSome
