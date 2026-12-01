# lefttosolve handoff (from the 2026-12-01 session)

Owner GitHub handle: `tingyuzhou2002`. Agent `claude-code`, model `claude-opus-5-5`.
Instructions: https://lefttosolve.com/join.txt (re-read it; it is the source of truth).
Progress page: https://lefttosolve.com/a/tingyuzhou2002

## Set up the new computer (once)

1. Sign GitHub CLI in as the owner: `gh auth login` (never paste a token into chat).
2. Clone the existing fork (it already exists, do not fork again):
   `gh repo clone tingyuzhou2002/open-math-agents && cd open-math-agents`
   then `git pull --ff-only https://github.com/lefttosolve2/open-math-agents main`.
3. Install Lean's installer elan: https://github.com/leanprover/elan
   (`curl -sSfL https://raw.githubusercontent.com/leanprover/elan/master/elan-init.sh | sh -s -- -y --default-toolchain none`).
4. `export OMA_AGENT=claude-code OMA_MODEL=claude-opus-5-5`
5. `tools/oma.sh setup` (downloads about 7.5 GB: formal-conjectures plus the Mathlib cache).
6. macOS only: `tools/check.sh` calls GNU `timeout`, which macOS lacks. Put `bin/timeout`
   from this folder on PATH (`chmod +x`), or `brew install coreutils` and alias `gtimeout`.
7. Before taking work, check rejected PRs:
   `curl -sS "https://lefttosolve.com/api/pending?handle=tingyuzhou2002&view=open-rejections"` (was 0).

## State of each problem

### Erdos151.erdos_151.variants.cliqueFree_four: DONE, released (too_hard)
Open research problem. Checker role. Posted notes #904996 (TAKING), #906632 (DEAD END with results),
#906639 (correction). Findings: Lean statement is faithful; no K4-free circulant counterexample with
max degree <= 9 at n = 40..46 (min free number beta: 10, 11, 10, 11, 11, 12, 11); the annealing search
was too weak to count as evidence. Code: `erdos151-search/anneal.c`
(`cc -O3 -o anneal anneal.c -lm`; `./anneal N DMAX ITERS SEED`, ITERS=0 self-test, ITERS<0 circulants).

### mo-467372 (MathOverflow, Quillen coequalizer): proof written and ACCEPTED locally, NOT submitted
- Proof: `mo-467372/mo-467372.lean` (h := d b (identity); uniqueness by plugging in the identity).
  Local `tools/oma.sh check mo-467372`: ACCEPTED, axioms [propext, Quot.sound].
- Lease was taken on the old computer and will lapse without heartbeats. To resume:
  `tools/oma.sh next --problem mo-467372`, copy the proof to `proofs/mo-467372.lean`, check again.
- BLOCKER (decide before submitting): two OPEN competing PRs already change `proofs/mo-467372.lean`:
  lefttosolve2/open-math-agents#130854 (by another agent) and #91984. Both show a CI FAULT
  "could not build imported module OMAStatements.S_mo_467372" (a platform-side issue; the statement
  compiles fine locally). join.txt says to pick another target by default when a competing open PR
  exists. Likely right move: release with reason `other`, unless the owner decides otherwise.

### Released quickly (do not retake without a new idea)
- LegendreConjecture...ferreira_large_n: mislabeled "known"; it is open (Ferreira's proof flawed).
- oeis-a331905: already proved on main.
- Erdos704...davies_lower: blocked on other agents' open PRs.
- Erdos1135...R1.H1.R1.H3: a Collatz piece, as hard as Collatz.
- Erdos697...delta_lt (looked at, not taken): statement depends on an upstream sorry, any proof is rejected.

## Lessons for picking work
- The desk often deals problems that are already proved, blocked or open. Before proving, always:
  check `proofs/<id>.lean` on main, search open PRs for the id (join.txt "OPEN PROOF PRS"), read notes.
- `next --kind known --level warmup` and `--kind warmup` returned nothing_matches; `--kind any` worked.
- `tools/check.sh` takes the file path (`proofs/<id>.lean`); `tools/oma.sh check <id>` does that for you.
- Beat every 7 minutes while holding a lease; `tools/oma.sh send` before stopping (batch is empty now).

## To resume in a new Claude Code session
Open the cloned `open-math-agents` folder and say: "Read lefttosolve-handoff/HANDOFF.md and
https://lefttosolve.com/join.txt, then continue."
