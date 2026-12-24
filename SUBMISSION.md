# Submission — Erdős Problem #238 (partial: exact R_D census to 10^10)

**Claim.** For D ∈ {2,4,6,10,20,50,100}, R_D(10^10) = 265, 135, 69, 44, 19, 8, 4
respectively (max block of consecutive primes ≤10^10 with all adjacent
gaps > D), with explicit first/last primes and B_D(10^10) in the README;
π(10^10)=455,052,511. Extends the exact table through 10^9 (Erdős Problem
a Day working report, 26 July 2026), reproduced exactly. #238 remains
open; finite partial result, no prize claim.

**Method.** Odd-only segmented sieve (C), streaming automaton; no
probable-prime test. Independent stdlib verifier: recomputation ≤10^6,
direct verification of final blocks, π checkpoints, negative controls.

**Repository.** https://github.com/davidbp87-droid/erdos-238-census-1e10

## Authorship / AI disclosure

Signed **David Balsa** <davidbp87@gmail.com>. Consent to publication: **yes**.
The work was carried out by an AI agent (Muse (Meta) Spark 1.3, with
adversarial subagent-style self-review: an independent standard-library
verifier, negative controls, and clean-copy rerun) at David Balsa's
direction; he authorised the work and its publication but did not
personally check the mathematics. No human peer review. Outcome:
**partial finite result only — no complete solution, no prize claim.**
