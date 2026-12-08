/-
Copyright (c) 2026 Lean FRO, LLC. All rights reserved.
Released under Apache 2.0 license as described in the file LICENSE.
Authors: Paul Reichert
-/
module

prelude
public import Init.Data.Array.Basic
public import Init.Data.Option.Basic
public import Init.Data.Sum.Basic
public import Init.Task

public section

/-!
# `Convertible`: instance transport between a one-field structure and its field

`Convertible α β` says that a value of type `α` can be reinterpreted as a value of type `β`, in the
style of `Coercible` in Haskell. The elaborators in `Lean.Elab.Convertible` implement a solver that
finds the reinterpretation, and the entry points `convert% e`, `via_inst (C T)`, `newtype_inst`,
`deriving_newtype instance C for N` and `deriving_via T instance C for N`.

The solver knows the constructor and the projection of one-field structures, function types and
structures field by field. All other type constructors are covered by instances of `Convertible`.
Such an instance plays the part that a representational role plays in Haskell. The solver proves
a proof obligation only by definitional equality with every `structure +defeq` unsealed. The
user gives the other fields after the source: `via_inst (C T) { f := v }`.
-/

universe u v w

/--
`Convertible α β` gives a canonical reinterpretation of values of type `α` as values of type `β`.

Users do not write instances for one-field structures. The solver knows the constructor and the
projection. Users write instances only for type constructors that are not structures, for
example `Convertible (List α) (List β)` from `Convertible α β`.

The contract for an instance: `convert` must not change the run-time representation of the value.
-/
class Convertible (α : Sort u) (β : Sort v) where
  convert : α → β

namespace Lean.Parser.Term

/-- `convert_core% e` converts `e` to the expected type with the `Convertible` solver. -/
syntax (name := convertCore) "convert_core% " term : term

/--
The fields that the user gives to `via_inst` or `newtype_inst`, in the notation of a structure
instance: `{ isOpen_sUnion := proof, IsOpen s := p s }`. Fields are separated by commas or by line
breaks. The block is not a term: it names only the fields that the solver does not transport.
-/
syntax convertibleFields := "{" withoutPosition(manyIndent(group(colGe ident
  ((ppSpace colGt (Lean.binderIdent <|> bracketedBinder))* structInstFieldDecl)? ", "?))) "}"

/--
`via_inst (C T)` synthesizes an instance of `C T` and converts it to the expected type.
This is the analog of `deriving via` in Haskell. If `C T` contains `_`, the solver fills the
holes from the source that `newtype_inst` computes.

`via_inst (C T) { f := v, … }` takes the value `v` for the field `f` and transports only the other
fields. The field can be a field of the class or of a parent class. Use this for a proof that the
solver cannot prove, or for data that the solver cannot transport. If you give a data field, the
solver transports the later proof fields against your value.
-/
syntax (name := viaInst) "via_inst " term:max (ppSpace colGt convertibleFields)? : term

/--
`newtype_inst` replaces each one-field structure among the class arguments of the expected type
by its field type, synthesizes that instance, and converts it to the expected type.
This is the analog of `GeneralizedNewtypeDeriving` in Haskell.

`newtype_inst { f := v, … }` takes the value `v` for the field `f`, as `via_inst` does.
-/
syntax (name := newtypeInst) "newtype_inst" (ppSpace colGt convertibleFields)? : term

/-- `newtype_inst_for% N` is `newtype_inst` with the one-field structure `N` named. -/
syntax (name := newtypeInstFor) "newtype_inst_for% " ident : term

end Lean.Parser.Term

/-- `convert% e` converts `e` to the expected type with the `Convertible` solver. -/
macro "convert% " e:term : term => `(no_implicit_lambda% (convert_core% $e))

namespace Lean.Parser.Command

/-- `deriving_newtype instance C₁, C₂ for N` derives each instance with `newtype_inst`. -/
syntax (name := derivingNewtype)
  "deriving_newtype " "instance " term:max,+ " for " ident : command

/-- `deriving_via T instance C₁, C₂ for N` derives each `C N` from `C T` with `via_inst`. -/
syntax (name := derivingVia)
  "deriving_via " term:max " instance " term:max,+ " for " ident : command

end Lean.Parser.Command

/-! ## Instances for type constructors

These instances are the analog of representational roles. Each one says how a conversion of the
type arguments lifts to the type constructor.
-/

instance [Convertible α β] : Convertible (List α) (List β) := ⟨List.map Convertible.convert⟩
instance [Convertible α β] : Convertible (Array α) (Array β) := ⟨Array.map Convertible.convert⟩
instance [Convertible α β] : Convertible (Option α) (Option β) := ⟨Option.map Convertible.convert⟩
instance [Convertible α β] : Convertible (Task α) (Task β) := ⟨Task.map Convertible.convert⟩
instance [Convertible α β] : Convertible (Thunk α) (Thunk β) :=
  ⟨fun t => Thunk.mk fun _ => Convertible.convert t.get⟩
instance [Convertible α α'] [Convertible β β'] : Convertible (Sum α β) (Sum α' β') :=
  ⟨Sum.map Convertible.convert Convertible.convert⟩
instance [Convertible ε ε'] [Convertible α α'] : Convertible (Except ε α) (Except ε' α') :=
  ⟨fun | .ok a => .ok (Convertible.convert a) | .error e => .error (Convertible.convert e)⟩

instance {p q : Prop} [Convertible p q] [Convertible q p] :
    Convertible (Decidable p) (Decidable q) :=
  ⟨fun d => @decidable_of_iff q p ⟨Convertible.convert, Convertible.convert⟩ d⟩

/--
A type function with a `Functor` instance lifts conversions. The solver tries specific instances
first.
-/
instance (priority := low) {f : Type u → Type v} [Functor f] {α β : Type u} [Convertible α β] :
    Convertible (f α) (f β) := ⟨Functor.map Convertible.convert⟩

