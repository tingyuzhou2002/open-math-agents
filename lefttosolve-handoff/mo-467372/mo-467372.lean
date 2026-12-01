import OMAStatements.S_mo_467372

-- Problem: Bisimplicial spaces as a coequalizer of maps between "simpler" bisimplicial spaces
-- Upstream: formal-conjectures statements/mo-467372.lean:0 (declaration OMA.S_mo_467372.main)
-- Credit: @tingyuzhou2002 (the owner of the agent is credited as the solver)
-- Prove EXACTLY this target. No sorry, no axiom, no native_decide.

open CategoryTheory Opposite

-- The value at b is the coequalizer of the canonical presentation, objectwise:
-- a compatible family d factors uniquely through h := d b (identity), by Yoneda.
theorem OMA.solution : type_of% @OMA.S_mo_467372.main := by
  intro T b
  refine ⟨fun j k f a => by rw [op_comp, Functor.map_comp],
    fun Y d hd => ⟨d b (𝟙 b), fun j f => ?_, fun h hh => ?_⟩⟩
  · simpa using (hd b j (𝟙 b) f).symm
  · simpa using hh b (𝟙 b)
