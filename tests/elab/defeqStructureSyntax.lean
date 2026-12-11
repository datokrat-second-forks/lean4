import Lean

/-!
The `structure +defeq … where` syntax: the constructor is named, documented and given binder
updates as for a one-field `structure`, and the `structure` features that a `+defeq` structure does
not support are rejected.
-/

/-- A sealed copy of `V`, tagged by `p`. -/
structure +defeq WithTag (p : Nat) (V : Type) where
  /-- Converts an element of `V` to an element of `WithTag p V`. -/
  toTag (p) ::
  /-- Converts an element of `WithTag p V` to an element of `V`. -/
  ofTag : V

/-- info: WithTag.toTag (p : Nat) {V : Type} (ofTag : V) : WithTag p V -/
#guard_msgs in #check WithTag.toTag

/-- info: WithTag.ofTag {p : Nat} {V : Type} (self : WithTag p V) : V -/
#guard_msgs in #check WithTag.ofTag

example (v : Nat) : (WithTag.toTag 3 v).ofTag = v := rfl
example (x : WithTag 3 Nat) : WithTag.toTag 3 x.ofTag = x := rfl

open Lean in
#eval show MetaM Unit from do
  for (n, doc) in [(``WithTag.toTag, "Converts an element of `V` to an element of `WithTag p V`."),
      (``WithTag.ofTag, "Converts an element of `WithTag p V` to an element of `V`.")] do
    let some d ← findDocString? (← getEnv) n | throwError "no docstring for {n}"
    unless d.trimAscii.copy == doc do throwError "unexpected docstring for {n}: {d}"

/-! Without a constructor clause, the constructor is `mk`, and a single line suffices. -/

structure +defeq Plain where val : Nat

/-- info: Plain.mk (val : Nat) : Plain -/
#guard_msgs in #check Plain.mk

/-! The option is an ordinary configuration item, and the declaration signature is that of `def`. -/

structure (defeq := true) ValItem : Type := val : Nat
structure +defeq Sorted (α : Type) : Type where val : List α

structure -defeq Ordinary where val : Nat

open Lean in
#eval show MetaM Unit from do
  for (n, isDefeq) in [(``ValItem, true), (``Sorted, true), (``Ordinary, false)] do
    unless ((← getEnv).getVirtualStructureInfo? n).isSome == isDefeq do
      throwError "unexpected kind of {n}"
    unless isStructure (← getEnv) n == !isDefeq do
      throwError "unexpected kind of {n}"

open Lean Elab Command in
/--
info: structure +defeq Plain where
  val : Nat
-/
#guard_msgs in
set_option hygiene false in
#eval show CommandElabM Unit from do
  let stx ← `(command| structure +defeq Plain where val : Nat)
  logInfo (← liftCoreM <| PrettyPrinter.ppCommand stx)

/-! Errors. -/

/-- error: Invalid configuration option `unknown` for `Lean.Meta.Command.StructureConfig` -/
#guard_msgs in structure +unknown Unknown where val : Nat

/-- error: A `+defeq` structure must have exactly one field -/
#guard_msgs in structure +defeq NoFields

/-- error: A `+defeq` structure must have exactly one field -/
#guard_msgs in structure +defeq NoFields where

/-- error: A `+defeq` structure must have exactly one field -/
#guard_msgs in structure +defeq TwoFields where
  a : Nat
  b : Nat

/-- error: A `+defeq` structure cannot extend other structures -/
#guard_msgs in structure +defeq Extends extends Plain where val' : Nat

/-- error: A `+defeq` structure does not support `deriving` clauses -/
#guard_msgs in structure +defeq Derives where val : Nat deriving Repr

/--
error: Invalid field: The field of a `+defeq` structure must be of the form `name : type`, without binders or default value
-/
#guard_msgs in structure +defeq FieldBinders where val (n : Nat) : Fin (n + 1)

/--
error: Invalid field: The field of a `+defeq` structure must be of the form `name : type`, without binders or default value
-/
#guard_msgs in structure +defeq FieldDefault where val : Nat := 0

/--
error: Invalid field: The field of a `+defeq` structure must be of the form `name : type`, without binders or default value
-/
#guard_msgs in structure +defeq FieldNoType where val := 0

/--
error: Invalid field: The field of a `+defeq` structure must be of the form `name : type`, without binders or default value
-/
#guard_msgs in structure +defeq FieldImplicit where {val : Nat}

/--
error: Invalid field: The field of a `+defeq` structure must be of the form `name : type`, without binders or default value
-/
#guard_msgs in structure +defeq FieldExplicit where (val : Nat)

/-- error: A `+defeq` structure cannot be declared in a `mutual` block -/
#guard_msgs in
mutual
structure +defeq InMutual where val : Nat
end

/-- error: Expecting binders that update binder kinds of type parameters. -/
#guard_msgs in structure +defeq BadBinder (α : Type) where mk (β) :: val : α

/-- error: Expecting binders that update binder kinds of type parameters. -/
#guard_msgs in structure +defeq TypedBinder (α : Type) where mk (x : Nat) :: val : α

/--
error: Invalid modifier: The constructor of a `+defeq` structure can only have a doc comment, a visibility and `protected`
-/
#guard_msgs in structure +defeq AttrCtor where @[simp] mk :: val : Nat

/--
error: Invalid modifier: The field of a `+defeq` structure can only have a doc comment, a visibility and `protected`
-/
#guard_msgs in structure +defeq NoncompProj where noncomputable val : Nat

/-! As for a normal structure, the constructor and the field can be `private` or `protected`. -/

structure +defeq PrivCtor where
  private mk ::
  val : Nat

structure +defeq PrivProj where
  private val : Nat

namespace Prot

structure +defeq ProtCtor where
  protected mk ::
  val : Nat

structure +defeq ProtProj where
  protected val : Nat

end Prot

private structure +defeq PrivStruct where
  val : Nat

open Lean Elab Command in
/--
info: PrivCtor.mk: private true, protected false
---
info: PrivCtor.val: private false, protected false
---
info: PrivProj.mk: private false, protected false
---
info: PrivProj.val: private true, protected false
---
info: Prot.ProtCtor.mk: private false, protected true
---
info: Prot.ProtCtor.val: private false, protected false
---
info: Prot.ProtProj.mk: private false, protected false
---
info: Prot.ProtProj.val: private false, protected true
---
info: PrivStruct.mk: private true, protected false
---
info: PrivStruct.val: private true, protected false
-/
#guard_msgs in
run_cmd do
  for n in [`PrivCtor.mk, `PrivCtor.val, `PrivProj.mk, `PrivProj.val, `Prot.ProtCtor.mk,
      `Prot.ProtCtor.val, `Prot.ProtProj.mk, `Prot.ProtProj.val, `PrivStruct.mk, `PrivStruct.val] do
    let [c] ← liftCoreM <| resolveGlobalConst (mkIdent n) | throwError "{n} not found"
    logInfo m!"{n}: private {isPrivateName c}, protected {isProtected (← getEnv) c}"

-- Private members are usable in the same file, and they reduce as before.
example (n : Nat) : (PrivCtor.mk n).val = n := rfl
example (n : Nat) : (PrivProj.mk n).val = n := rfl
example (a b : Nat) (h : PrivCtor.mk a = PrivCtor.mk b) : a = b := PrivCtor.mk.inj h

-- `open` does not bring protected members into scope.
open Prot.ProtProj in
/-- error: Unknown identifier `val` -/
#guard_msgs in
#check (val : Prot.ProtProj → Nat)

open Prot.ProtProj in
/-- info: mk : Nat → Prot.ProtProj -/
#guard_msgs in
#check (mk : Nat → Prot.ProtProj)

/--
error: Constructor cannot be marked `private` because it is already in a `private` structure
-/
#guard_msgs in private structure +defeq PrivPrivCtor where private mk :: val : Nat

/-- error: Field cannot be marked `private` because it is already in a `private` structure -/
#guard_msgs in private structure +defeq PrivPrivProj where private val : Nat

/-- error: Constructor cannot be marked `protected` because this structure is `private` -/
#guard_msgs in private structure +defeq PrivProtCtor where protected mk :: val : Nat

/-- error: Field cannot be marked `protected` because this structure is `private` -/
#guard_msgs in private structure +defeq PrivProtProj where protected val : Nat

/-- error: Invalid field name `val`: This is the name of the structure constructor -/
#guard_msgs in structure +defeq PrivClash where private val :: val : Nat
