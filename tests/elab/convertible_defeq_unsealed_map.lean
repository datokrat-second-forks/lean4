/-! Experiment: for a `structure +defeq`, a conversion under `List` as a sealed identity function. -/
structure +defeq B where
  val : Bool

-- The kernel accepts the identity function, because `List B` unfolds to `List Bool`.
def B.ofList : List Bool → List B := by unsealing_structure B => exact fun xs => xs

class Enum (α : Type) where
  all : List α
class EnumPerm (α : Type) [Enum α] : Prop where
  perm : ∀ l : List α, l.Perm Enum.all → Enum.all.Perm l
class EnumNodup (α : Type) [Enum α] : Prop where
  nodup : (Enum.all : List α).Nodup
variable (xs : List Bool)
instance instEnumBool : Enum Bool := ⟨[true, false]⟩
instance : EnumPerm Bool := ⟨fun _ h => h.symm⟩
instance : EnumNodup Bool := ⟨by decide⟩

-- The data: no `List.map`.
instance : Enum B := ⟨B.ofList Enum.all⟩
-- The laws: the source proof, after unsealing.
instance : EnumPerm B := by unsealing_structure B => exact (inferInstance : EnumPerm Bool)
instance : EnumNodup B := by unsealing_structure B => exact (inferInstance : EnumNodup Bool)
set_option trace.compiler.ir.result true in
def allB : List B := Enum.all
