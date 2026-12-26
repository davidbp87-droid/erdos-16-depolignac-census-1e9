# Erdős #16 — exact census of de Polignac exceptions to 10^9 (partial, finite)

**Problem.** Erdős asked whether the odd integers not of the form p+2^k
(p prime, k>=0) are the union of an infinite arithmetic progression and a
density-zero set. This is **not** untouched and **not** open in substance:
Erdős (1950) gave the covering progression 7629217 mod 11184810, and
Yong-Gao Chen proved the conjecture false (arXiv:2312.04120). An
OpenAgentSwarms Lean formalisation of the covering progression appeared
2026-12-08. No complete solution or prize is claimed here; this is a finite
census only.

**Claim.** Exactly **46,853,770** odd integers n<=10^9 are not of the form
p+2^k (density 0.04685377). Checkpoints: <=10^6: 39,541; <=10^7: 421,863;
<=10^8: 4,457,974 (full table in results16.txt). The longest run of
consecutive odd exceptions <=10^9 has length **7**, starting at
**496,722,329** (consistent with OEIS A330303 a(7)=496722329, checked
2026-12-26; that run value is therefore not claimed as new).

**Novelty check (2026-12-26, before computing).** OEIS A006285 page,
Links and b-file (n=1..10000) read; A254248 cited there for counts;
A330303 run starts checked. Searches for an Erdős Problem a Day submission
and December-2026 Zenodo/DataCite claim on #16 located none (dated search,
not a priority proof). The count to 10^9 was not located in those sources;
no absolute priority is claimed.

**Method.** Odd-index bitset sieve for primes to 10^9; representable set =
OR of prime bitset shifted by 2^(k-1) in odd index (k>=1), plus n=3 (2+2^0).
Exact integer/bit operations only. `verify.py` independently brute-forces
exceptions <=10^6 with a prime set (39,541, matches), checks first terms
against A006285, planted controls (127 exception, 129=127+2 and 3=2+1
representable) and Erdős progression members by trial division.

**Reproduce.** `./run.sh` (gcc, nice -n 10; ~seconds-minutes, ~125 MB).
