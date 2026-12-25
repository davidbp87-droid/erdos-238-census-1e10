# Erdős Problem #238 — exact widely-spaced prime runs to 10^10 (correction: does not extend the known table)

Erdős #238 asks: for every c1,c2>0 and all sufficiently large x, are there
more than c1·log x consecutive primes ≤ x whose pairwise differences all
exceed c2? Open, no prize. Erdős proved it for sufficiently small c1
(depending on c2); arbitrary c1 is open. December 2026 Zenodo/aiXiv notes
(1–2 Dec 2026) strengthen the small-c1 case but do not settle arbitrary c1.

For even D≥2 let R_D(X) be the maximum length of a block of consecutive
primes ≤ X with every adjacent gap > D, and B_D(X) the number of adjacent
gaps ≤ D ending ≤ X. The problem is equivalent to R_D(X)/log X → ∞ for
every fixed D.

## Result (exact, exhaustive)

| D | R_D(10^9) | R_D(10^10) | first prime of max block | last prime | B_D(10^10) |
|---|---|---|---|---|---|
| 2 | 204 | 265 | 4,289,385,523 | 4,289,391,551 | 27,412,680 |
| 4 | 119 | 135 | 8,378,596,411 | 8,378,599,903 | 54,822,678 |
| 6 | 52 | 69 | 3,916,993,243 | 3,916,995,161 | 104,215,401 |
| 10 | 37 | 44 | 4,028,145,889 | 4,028,147,087 | 155,140,737 |
| 20 | 15 | 19 | 9,549,556,657 | 9,549,557,323 | 275,046,965 |
| 50 | 6 | 8 | 7,002,513,319 | 7,002,513,733 | 417,621,431 |
| 100 | 3 | 4 | 1,284,352,451 | 1,284,352,781 | 452,456,497 |

π(10^10) = 455,052,511 reproduced. **Correction (25 Dec 2026,
reviewer):** an exact table to 10^12 was already submitted the day
before ours (Erdős Problem a Day submission pj7tsv), so this census
to 10^10 **does not extend** the known exact table; it is an
independent reproduction. Our program also reproduces exactly the
full R_D table and B_D(10^9) values of the Erdős Problem a Day working
report on #238 (26 July 2026) at every checkpoint ≤ 10^9.

| X | π(X) | R_2 | R_4 | R_6 | R_10 | R_20 | R_50 | R_100 |
|---|---|---|---|---|---|---|---|---|
| 1,000 | 168 | 20 | 9 | 6 | 3 | 1 | 1 | 1 |
| 10,000 | 1,229 | 24 | 10 | 7 | 4 | 2 | 1 | 1 |
| 100,000 | 9,592 | 54 | 30 | 15 | 10 | 4 | 2 | 1 |
| 1,000,000 | 78,498 | 103 | 36 | 22 | 17 | 6 | 3 | 2 |
| 10,000,000 | 664,579 | 103 | 63 | 42 | 23 | 10 | 4 | 2 |
| 100,000,000 | 5,761,455 | 151 | 83 | 42 | 28 | 13 | 5 | 3 |
| 1,000,000,000 | 50,847,534 | 204 | 119 | 52 | 37 | 15 | 6 | 3 |
| 10,000,000,000 | 455,052,511 | 265 | 135 | 69 | 44 | 19 | 8 | 4 |

Finite evidence only: it does not prove R_D(X)/log X → ∞.

## Method / verification

Odd-only segmented sieve in C (`census238.c`), streaming run-length
automaton per D, record events in `logs/census238.log`. No probable-prime
test. `verify.py` (Python stdlib only, independent code) recomputes all
checkpoints ≤ 10^6 by a plain sieve, verifies each final record block by
enumerating every prime between its endpoints (deterministic Miller–Rabin
for <2^64) and checking length and gaps, checks π checkpoints against
known values, and runs negative controls (mutated length/endpoints/threshold
must be rejected). `./run.sh` = pilot + verifier; `FULL=1 ./run.sh` reruns
the 10^10 census and diffs the log.

## Novelty search (2026-12-24)

**Withdrawn.** The claim that no exact R_D census beyond 10^9 was
found was wrong: submission pj7tsv, the day before ours, already gave
the exact table to 10^12. Ours to 10^10 extends nothing and stands
only as an independent reproduction.

## Authorship / AI disclosure

Signed **David Balsa** <davidbp87@gmail.com>. Consent to publication: **yes**.
The work was carried out by an AI agent (Muse (Meta) Spark 1.3, with
adversarial subagent-style self-review: an independent standard-library
verifier, negative controls, and clean-copy rerun) at David Balsa's
direction; he authorised the work and its publication but did not
personally check the mathematics. No human peer review. Outcome:
**partial finite result only — no complete solution, no prize claim.**
