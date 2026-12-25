# Erdős #931: no new pair of blocks with the same prime divisors up to 10^8

Pairs of blocks n1+1..n1+k1 and n2+1..n2+k2 with 3 <= k2 <= k1, n2 >= n1+k1, whose products have the same prime divisors.

**Result (computational).** For 3 <= k2 <= k1 <= 29 and n1, n2 <= 10^8 there are exactly 288 such pairs
(`data/pairs_n_le_1e8.txt`, columns k1 n1 k2 n2), and every one has n2 <= 893023.
So between 893023 and 10^8 there is no further example with block lengths up to 29.
16 pairs have k1=k2=3; 56 pairs have n2 <= 2(n1+k1).

This says nothing about finiteness (the open question). The site's #931 write-up reports 288 tuples and
56 violations, matching ours, and an independent sweep to 3*10^6 for k1=k2=3; we extend the range to 10^8.

## Checks
* `src/s.cpp` (`./s 100000000 29 4`): hashes the set of primes of every block, finds equal hashes.
* `src/check.cpp`: separate program (smallest-prime-factor sieve, direct union of primes, another hash).
* every listed pair re-checked by trial division.
* `src/brute.py`: exact set comparison for n <= 20000, k <= 16 agrees with s.cpp.
Both searches rely on 64-bit hashes: equal prime sets always give equal hashes, so no pair can be missed;
false matches are excluded by the trial-division check.

## Second session (independent recheck, 25 Dec 2026)

Before publication a second Claude session checked, with its own script (sympy factorisation, sharing no code with the
programs here): all 288 listed pairs are distinct, satisfy 3 ≤ k2 ≤ k1 ≤ 29 and n2 ≥ n1+k1, and have equal prime sets;
the counts 16 (k1 = k2 = 3) and 56 (n2 ≤ 2(n1+k1)) and the maximum n2 = 893023; and, by its own exhaustive comparison of
prime sets for all blocks with n ≤ 4000 and 3 ≤ k ≤ 12, the same 248 pairs as the list restricted to that range. It did not
re-run the search to 10^8. On 25 Dec 2026 the #931 page of erdosproblemaday.com listed no submissions.

Related work: a finiteness proof for each fixed (k1, k2), with a Lean formalisation, was posted on 15 Dec 2026
(github.com/dawncx0825/jsp-000773-erdos-931-paper). It gives no explicit bound or list of solutions; this table is
consistent with it and is not used by it. This session did not assess that proof.
