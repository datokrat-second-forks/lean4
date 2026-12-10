/-!
Regression test for #17091: the equation generators split the same goal again and again when
`isDefEq` rejects a match equation because a match alternative is type-correct only at `.default`
transparency. Now `split` fails in this case, and the generators retry with
`backward.isDefEq.respectTransparency.types` disabled and report the transparency problem.
-/

inductive T where
  | A : T
  | B : T → T → T
  | C : T

def Formula := Nat → Nat
def seq (F1 F2 : Formula) : Formula := fun Q => F1 (F2 Q)

/-! Structural recursion: the unfold theorem. -/

def mkFormula (t : T) : Formula :=
  match t with
  | .A => id
  | .B t1 t2 => seq (mkFormula t1) (mkFormula t2)
  | _ => id

def alwaysTrue (_ : Formula) : Prop := True

/--
warning: the equation generator for `mkFormula` failed on the proof of
  mkFormula t =
    match t with
    | T.A => id
    | t1.B t2 => seq (mkFormula t1) (mkFormula t2)
    | x => id
The equation generator succeeded only after it disabled `backward.isDefEq.respectTransparency.types`. The equation is not type-correct at `.implicit` transparency. Consider changing the definition, or marking some of the following as `@[implicit_reducible]`:
  Formula
Full error:
  Application type mismatch: The argument
    fun _ => id
  has type
    Unit → Nat → Nat
  but is expected to have type
    Unit → Formula
  in the application
    mkFormula.match_1 (fun t => Formula) t fun _ => id
-/
#guard_msgs in
example (t : T) : alwaysTrue (mkFormula t) := by
  induction t
  case A =>
    unfold mkFormula
    trivial
  all_goals trivial

/--
info: mkFormula.eq_3 : ∀ (t : T), (t = T.A → False) → (∀ (t1 t2 : T), t = t1.B t2 → False) → mkFormula t = id
---
warning: the equation generator for `mkFormula` failed on the proof of
  mkFormula t =
    match t with
    | T.A => id
    | t1.B t2 => seq (mkFormula t1) (mkFormula t2)
    | x => id
The equation generator succeeded only after it disabled `backward.isDefEq.respectTransparency.types`. The equation is not type-correct at `.implicit` transparency. Consider changing the definition, or marking some of the following as `@[implicit_reducible]`:
  Formula
Full error:
  Application type mismatch: The argument
    fun _ => id
  has type
    Unit → Nat → Nat
  but is expected to have type
    Unit → Formula
  in the application
    mkFormula.match_1 (fun t => Formula) t fun _ => id
-/
#guard_msgs in
#check @mkFormula.eq_3

/-! Non-recursive definition: `rwMatcherLHS?` proves the split equation theorems without the fallback. -/

def f (t : T) : Formula :=
  match t with
  | .A => id
  | .B _ _ => id
  | _ => id

/--
info: f.eq_3 : ∀ (t : T), (t = T.A → False) → (∀ (t1 t2 : T), t = t1.B t2 → False) → f t = id
-/
#guard_msgs in
#check @f.eq_3

/-! With the option disabled at definition time, the generators do not warn. -/

set_option backward.isDefEq.respectTransparency.types false in
def g (t : T) : Formula :=
  match t with
  | .A => id
  | .B _ _ => id
  | _ => id

/--
info: g.eq_3 : ∀ (t : T), (t = T.A → False) → (∀ (t1 t2 : T), t = t1.B t2 → False) → g t = id
-/
#guard_msgs in
#check @g.eq_3

/-! A type synonym that is `@[implicit_reducible]` needs no fallback. -/

@[implicit_reducible] def Formula' := Nat → Nat

def h (t : T) : Formula' :=
  match t with
  | .A => id
  | .B _ _ => id
  | _ => id

/--
info: h.eq_3 : ∀ (t : T), (t = T.A → False) → (∀ (t1 t2 : T), t = t1.B t2 → False) → h t = id
-/
#guard_msgs in
#check @h.eq_3
