# Erdős Problem #141: census of consecutive primes in arithmetic progression up to 2·10^14

CPAP-k = k consecutive primes in arithmetic progression, a window counted when its last term is at most x.
Finite data only; it does not settle any case of the problem.

| x | π(x) | k=3 | k=4 | k=5 | k=6 | k≥7 |
|---|---|---|---|---|---|---|
| 10^13 | 346,065,536,839 | 6,470,105,925 | 241,128,065 | 1,019,741 | 24,383 | 0 |
| 10^14 | 3,204,941,750,802 | 56,004,962,289 | 1,944,758,064 | 9,479,337 | 225,231 | 0 |
| 2·10^14 | 6,270,424,651,315 | 107,467,094,729 | 3,657,695,727 | 18,466,219 | 437,222 | 0 |

So no CPAP-7 ends below 2·10^14 and the longest block below 2·10^14 has length 6. All 437,222 CPAP-6 are listed in
`cpap6_list_2e14.txt.xz` (start, difference): 434,868 with difference 30, 2,343 with 60, 11 with 90.

## Method and checks

- `code/pg3f.cpp` (primesieve 12.0 and AVX-512), 20,000 chunks of 10^10; `code/combine141.py` adds windows across
  chunk boundaries. It is a different program from the one behind our 10^14 census, and reproduces its counts and
  its full list of 225,231 CPAP-6 exactly.
- All 437,222 listed CPAP-6 rechecked with sympy (six consecutive primes, not extendable to seven).
- Blind reviewer (separate Claude instance, verdict CORRECT, programs in `check_reviewer/`): audited the window
  logic; rebuilt all totals with its own combiner; rechecked every CPAP-6 by Miller–Rabin; recomputed 94 chunks with
  its own sieve (no primesieve), all identical.
- Not checked: the other chunks (about 99.5 %) were not re-sieved, so the k = 3, 4, 5 totals there and the
  completeness of the list rest on one run above 10^14.
- Second session (before publishing): checked that the list has 437,222 entries with the stated split by difference, that its part ending at or below 10^14 equals our 10^14 list (225,231 entries) exactly, and re-verified 320 entries (300 random plus the last 20) by Miller–Rabin as six consecutive primes not extendable at either end. It did not re-sieve any chunk.

Raw window files (not in the repository): `w_2e14.tar.xz`, SHA-256 1913ffcea32ddcd27e30b395599429604d54846a09c2304a3297eab34cb61cc6.

Tools: Claude Sonnet (Anthropic, via Claude Code) wrote and ran the programs. No human check is claimed.
