module

/-!
Tests for `backward.dsimp.preventMistypedInstances`: after a definitional rewrite of an argument, `simp` and
`dsimp` check the instance arguments whose types depend on it at `.instances` transparency.
A resynthesized instance is adopted when it is defeq to the old one at `.implicit`
transparency. If there is none, `simp` simplifies the argument again and refuses only the steps
after which the instance argument has no usable replacement.

The check is enabled explicitly so that the tests are independent of the option's default,
which differs between toolchain branches.
-/

-- The defaults that the strict instance checks will have once they are enabled.
set_option backward.isDefEq.preventMistypedInstances true
set_option backward.dsimp.preventMistypedInstances true
set_option warn.repeatedInstanceRejections 64

set_option backward.dsimp.preventMistypedInstances true

class X (n : Nat)

@[implicit_reducible]
def natZero := 0

instance instXNatZero : X natZero where

theorem natZero_def : natZero = 0 := rfl

def g (m : Nat) [X m] : Nat := m + 1

theorem g_eq {m} [X m] : g m = m + 1 := by
  simp [g]

/-!
Refusal: there is no `X 0` instance, so the rewrite `natZero ↦ 0` inside `g` is refused with a
warning. `g_eq` then still applies, and the goal closes.
-/

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  g natZero
The instance argument
  instXNatZero
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : g natZero = 1 := by
  simp only [natZero_def, g_eq]

/-!
Adoption: `Y` has instances for both `natZeroY` and `0`, and they are defeq at `.implicit`
transparency. The rewrite goes through with the resynthesized instance, silently (the trace
shows the adoption).
-/

class Y (n : Nat)

@[implicit_reducible]
def natZeroY := 0

instance instYNatZeroY : Y natZeroY where
instance instY0 : Y 0 where

theorem natZeroY_def : natZeroY = 0 := rfl

def gY (m : Nat) [Y m] : Nat := m + 1

theorem gY_eq {m} [Y m] : gY m = m + 1 := by
  simp [gY]

/--
trace: [Meta.Tactic.simp.mistypedInstances] adopted resynthesized instance in
      gY natZeroY
    old instance
      instYNatZeroY
    new instance
      instY0
-/
#guard_msgs in
set_option trace.Meta.Tactic.simp.mistypedInstances true in
example : gY natZeroY = 1 := by
  simp only [natZeroY_def, gY_eq]

/-!
Standalone `dsimp` refuses the rewrite inside `g` but performs it elsewhere.
-/

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  g natZero
The instance argument
  instXNatZero
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : g natZero = natZero + 1 := by
  dsimp only [natZero_def]
  exact g_eq

/-!
`warning.simp.mistypedInstance := false` silences the warning; the refusal still happens.
-/

#guard_msgs in
set_option warning.simp.mistypedInstance false in
example : g natZero = 1 := by
  simp only [natZero_def, g_eq]

/-!
A class marked `@[tolerate_mistyped_instances]` is exempt: the rewrite goes through unchecked as in the
old behavior, producing the stale term `@gZ 0 instZNatZeroZ`. Since the class is also exempt
from the strict assignment check in `isDefEq`, `gZ_eq` still applies (the instance assignment
is checked at `.implicit`, where `natZeroZ` unfolds), and the goal closes silently.

The attribute is a backward compatibility feature, and each use logs a warning. The test runner
sets `linter.all false`, so the test turns the warning on.
-/

/--
warning: `tolerate_mistyped_instances` is a backward compatibility feature and will be removed in the future

Note: This linter can be disabled with `set_option linter.deprecated.tolerateMistypedInstances false`
-/
#guard_msgs in
set_option linter.deprecated.tolerateMistypedInstances true in
@[tolerate_mistyped_instances]
class Z (n : Nat)

@[implicit_reducible]
def natZeroZ := 0

instance instZNatZeroZ : Z natZeroZ where

theorem natZeroZ_def : natZeroZ = 0 := rfl

def gZ (m : Nat) [Z m] : Nat := m + 1

theorem gZ_eq {m} [Z m] : gZ m = m + 1 := by
  simp [gZ]

#guard_msgs in
example : gZ natZeroZ = 1 := by
  simp only [natZeroZ_def, gZ_eq]

/-!
The attribute can be applied retroactively and locally; outside the section, `X` is strict
again. `linter.deprecated.tolerateMistypedInstances` disables the warning.
-/

section
#guard_msgs in
set_option linter.deprecated.tolerateMistypedInstances true in
set_option linter.deprecated.tolerateMistypedInstances false in
attribute [local tolerate_mistyped_instances] X

#guard_msgs in
example : g natZero = 1 := by
  simp only [natZero_def, g_eq]

end

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  g natZero
The instance argument
  instXNatZero
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : g natZero = 1 := by
  simp only [natZero_def, g_eq]

/-!
Only classes can be marked.
-/

/--
error: invalid `tolerate_mistyped_instances`, `Nat.add` is not a class
-/
#guard_msgs in
attribute [tolerate_mistyped_instances] Nat.add

/-!
Propositional classes are exempt by default, without the attribute; same behavior as above.
-/

class P (n : Nat) : Prop

@[implicit_reducible]
def natZeroP := 0

instance instPNatZeroP : P natZeroP where

theorem natZeroP_def : natZeroP = 0 := rfl

def gP (m : Nat) [P m] : Nat := m + 1

theorem gP_eq {m} [P m] : gP m = m + 1 := by
  simp [gP]

#guard_msgs in
example : gP natZeroP = 1 := by
  simp only [natZeroP_def, gP_eq]

/-!
The same for a class whose result sort is written through an abbreviation of `Prop`. The test uses
`dsimp`, which runs the same check of instance arguments but builds no proof.
-/

abbrev MyProp := Prop

class PA (n : Nat) : MyProp

instance instPANatZeroP : PA natZeroP where

def gPA (m : Nat) [PA m] : Nat := m + 1

/-- trace: ⊢ gPA 0 = 1 -/
#guard_msgs in
example : gPA natZeroP = 1 := by
  dsimp only [natZeroP_def]
  trace_state
  rfl

/-!
With `simp`, the exemption lets `simp` rewrite as well, but `simp` then builds a congruence lemma
for `gPA` that casts the instance argument, and the kernel rejects the proof because of #17207
(`mkEqNDRec` does not reduce the result sort `MyProp` of the motive). Once #17207 is fixed, this
example compiles, and the expected message below must become empty.
-/

theorem gPA_eq {m} [PA m] : gPA m = m + 1 := by
  simp [gPA]

/--
error: (kernel) application type mismatch
  gPA m
argument has type
  PA m✝
but function has type
  [PA m] → Nat
-/
#guard_msgs in
example : gPA natZeroP = 1 := by
  simp only [natZeroP_def, gPA_eq]

/-!
`backward.dsimp.preventMistypedInstances := false` restores the old behavior: the stale term `@g 0 instXNatZero`
is produced, `g_eq` no longer applies, and the goal remains open.
-/

/--
error: unsolved goals
⊢ g 0 = 1
-/
#guard_msgs in
set_option backward.dsimp.preventMistypedInstances false in
example : g natZero = 1 := by
  simp only [natZero_def, g_eq]

/-!
Instance families: only the codomain of the type of an instance family is held to `.instances`
transparency, its binder types to `.implicit`. The rewrite `natZero ↦ 0` changes only the binder
type `Fin natZero` of the family `h`, so `dsimp` keeps it, although no instance of
`∀ _ : Fin 0, W` exists. (The family is an explicit argument, because a local instance needs
forward dependencies. `backward.dsimp.preventMistypedInstances` checks explicit arguments of class type as well.)
-/

class W where

def hW (n : Nat) (_ : ∀ _ : Fin n, W) : Nat := n

example (h : ∀ _ : Fin natZero, W) : hW natZero h = natZero := by
  dsimp only [natZero_def]
  guard_target =ₛ hW 0 h = 0
  rfl

/-!
## Refusal of single steps

The examples below have an instance argument without a usable replacement, so `dsimp` simplifies
the arguments again and checks the instance arguments after every step.
-/

@[reducible]
def natOne := 1

theorem natOne_def : natOne = 1 := rfl

/-!
Two arguments: only the rewrite `natZero ↦ 0` is refused. The rewrite `natOne ↦ 1` of the other
argument stays, because `X2 natZero natOne` and `X2 natZero 1` agree at `.instances` transparency.
-/

class X2 (a b : Nat)

instance instX2 : X2 natZero natOne where

def g2 (a b : Nat) [X2 a b] : Nat := a + b

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  g2 natZero natOne
The instance argument
  instX2
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : g2 natZero natOne = 1 := by
  dsimp only [natZero_def, natOne_def]
  guard_target =ₛ g2 natZero 1 = 1
  rfl

/-!
Nested applications: the two rewrites happen inside the same argument of `gS`, below `HAdd.hAdd`.
The check covers every enclosing application, and again only `natZero ↦ 0` is refused.
-/

class XS (n : Nat)

instance instXS : XS (natZero + natOne) where

def gS (m : Nat) [XS m] : Nat := m

theorem gS_eq {m} [XS m] : gS m = m := rfl

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  gS (natZero + natOne)
The instance argument
  instXS
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : gS (natZero + natOne) = 1 := by
  dsimp only [natZero_def, natOne_def]
  guard_target =ₛ gS (natZero + 1) = 1
  rfl

/-!
The same with `simp`, which simplifies the argument of `gS` with `dsimp` because the instance
argument depends on it. Afterwards `gS_eq` applies, and `natZero ↦ 0` is no longer refused.
-/

#guard_msgs in
set_option warning.simp.mistypedInstance false in
example : gS (natZero + natOne) = 1 := by
  simp only [natZero_def, natOne_def, gS_eq]

/-!
Next candidate theorem: `natZero_def` is refused, and `rewrite?` continues with `natZero_two`, for
whose result an instance exists.
-/

@[implicit_reducible]
def natZero2 := 0

theorem natZero_two : natZero = natZero2 := rfl

class XN (n : Nat)

instance instXN : XN natZero where
instance instXN2 : XN natZero2 where

def gN (m : Nat) [XN m] : Nat := m

/--
trace: [Meta.Tactic.simp.mistypedInstances] checking every step in the arguments of
      gN natZero
[Meta.Tactic.simp.mistypedInstances] refused the rewrite with natZero_def in
      gN natZero
    instance argument
      instXN
    has type
      XN natZero
    but would be expected to have type
      XN 0
[Meta.Tactic.simp.mistypedInstances] adopted resynthesized instance in
      gN natZero
    old instance
      instXN
    new instance
      instXN2
-/
#guard_msgs in
set_option warning.simp.mistypedInstance false in
set_option trace.Meta.Tactic.simp.mistypedInstances true in
example : gN natZero = 0 := by
  dsimp only [natZero_def, natZero_two]
  guard_target =ₛ gN natZero2 = 0
  rfl

/-!
Sibling arguments: `X3` has no instance for `0 natZeroB natZeroC`, so the rewrite of the first
argument is refused at first. After the second argument changed to `0`, `dsimp` visits the first
argument again, and now an instance exists. The rewrite of the third argument stays refused.
-/

@[implicit_reducible]
def natZeroB := 0

@[implicit_reducible]
def natZeroC := 0

theorem natZeroB_def : natZeroB = 0 := rfl
theorem natZeroC_def : natZeroC = 0 := rfl

class X3 (a b c : Nat)

instance instX3 : X3 natZero natZeroB natZeroC where
instance instX3' : X3 natZero 0 natZeroC where
instance instX3'' : X3 0 0 natZeroC where

def g3 (a b c : Nat) [X3 a b c] : Nat := a + b + c

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  g3 natZero natZeroB natZeroC
The instance argument
  instX3
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : g3 natZero natZeroB natZeroC = 0 := by
  dsimp only [natZero_def, natZeroB_def, natZeroC_def]
  guard_target =ₛ g3 0 0 natZeroC = 0
  rfl

/-!
Binders: the check also covers steps below a binder. The instance argument of `gF` depends on the
whole function, and again only `natZero ↦ 0` is refused.
-/

class XF (f : Nat → Nat)

instance instXF : XF (fun x => natZero + (natOne + x)) where

def gF (f : Nat → Nat) [XF f] : Nat := f 0

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  gF fun x => natZero + (natOne + x)
The instance argument
  instXF
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example : gF (fun x => natZero + (natOne + x)) = 1 := by
  dsimp only [natZero_def, natOne_def]
  guard_target =ₛ gF (fun x => natZero + (1 + x)) = 1
  rfl

/-!
Adoption below a binder: the instance that `dsimp` adopts for `gV` mentions the bound variable, and
the instance that it adopts for `gF` belongs to the rebuilt function. The rewrite `natZeroB ↦ 0`
is refused, because `XF` has no instance for its result.
-/

class XV (n m : Nat)

instance instXV (m : Nat) : XV natZero m where
instance instXV0 (m : Nat) : XV 0 m where

def gV (n m : Nat) [XV n m] : Nat := n + m

instance instXFV : XF (fun x => gV natZero x + natZeroB) where
instance instXFV0 : XF (fun x => gV 0 x + natZeroB) where

#guard_msgs in
set_option warning.simp.mistypedInstance false in
example : gF (fun x => gV natZero x + natZeroB) = 0 := by
  dsimp only [natZero_def, natZeroB_def]
  guard_target =ₛ gF (fun x => gV 0 x + natZeroB) = 0
  rfl

/-!
An argument that `simp` rewrites with a proof stays rewritten when the rewrite of another argument
is refused. Here `simp` rewrites `k + 0` with `Nat.add_zero`, and only `natZero ↦ 0` is refused.
-/

def gK (m : Nat) [X m] (k : Nat) : Nat := k

/--
warning: The simplifier did not apply the rewrite with natZero_def inside
  gK natZero (k + 0)
The instance argument
  instXNatZero
would then not have the expected type at `.instances` transparency, and no usable replacement instance was found.

Note: Disable this warning with `set_option warning.simp.mistypedInstance false`, or the whole check with `set_option backward.dsimp.preventMistypedInstances false`.
-/
#guard_msgs in
example (k : Nat) : gK natZero (k + 0) = k := by
  simp only [natZero_def, Nat.add_zero]
  guard_target =ₛ gK natZero k = k
  rfl
