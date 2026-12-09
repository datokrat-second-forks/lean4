/-!
The equation theorem generators report an error instead of looping when splitting a `match` leaves
the goal unchanged. Before #17091 was fixed, this happened when the match equation of an
overlapping pattern did not apply because the alternatives have the `match`'s type only after
unfolding `Formula`.
-/

inductive T where
  | A : T
  | B : T → T
  | C : T

def Formula := Nat → Nat

def f (t : T) : Formula :=
  match t with
  | .A => id
  | .B _ => id
  | _ => id

/-- error: Failed to realize constant f.eq_1:
  failed to generate equational theorem for `f`: splitting made no progress at goal -/
#guard_msgs (substring := true) in
#check f.eq_1

def g (t : T) : Formula :=
  match t with
  | .A => id
  | .B t => g t
  | _ => id

/-- error: Failed to realize constant g.eq_1:
  failed to generate equational theorem for `g`
    no progress at goal -/
#guard_msgs (substring := true) in
#check g.eq_1
