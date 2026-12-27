# How much memory may stay: criteria

2026-12-26. Decision D7. **Written before anything is judged by it.** Limits in numbers come from reference measurements, and are entered *before* the results of S2 are looked at.

**Three kinds that are never added up:** *held*, somebody who has a right to it is still there; *forgotten*, nobody gave it back but its owner is still there; *lost*, no owner is left. **Lost has to be 0.**

| | Criterion | How it is seen |
| --- | --- | --- |
| **M1** | **Nothing is lost:** when run and library have ended, all is back | T30 *u, e*; T03; margin of the measurement 256 bytes |
| **M2** | **No growth with the number of runs** while a library stays, *if client and library give back what they took* | the same after 5 and after 25 rounds |
| **M3** | **No growth with the number of loadings** in a program that lives long, under the same condition | own test `tidy`, 5 and 25 rounds |
| **M4** | **Forgotten blocks cost what they are, and no more than a bounded addition.** One block of 100 bytes must not hold a pool of 64 KB for each round | rounds with one small forgotten block; bytes held for each byte forgotten |
| **M5** | **A client that lives long** holds back only what can still have been given to it | A stays; others load, use and unload; bytes after 5 and 25 rounds |
| **M6** | **Fixed cost** of a loaded library, and of a run, stated for each | T30 *e*; `mcount`; an idle system with all its libraries |

## Limits, set 2026-12-26 before S2 has run

*For the owner to change. The values of M.2 without the change were known when they were set.*

| | Reference | Limit |
| --- | --- | --- |
| **M4**, held beyond the forgotten bytes, for each library that was unloaded | base 0.6 KB a round, for 2 blocks (the program's pool takes them); M.2 78 KB | **5 KB**: one page for a pool, and what describes it |
| **M5**, a long-lived program that never opened the library | base 0 to 0.6 KB | **0** |
| **M5**, one that opened it each time | - | **as M4**, all back when it ends |
| **M6**, a library in use, its first small block | base 2.5 KB (form *one*), 36 KB (*each*); R.1 2.5 or 7 KB; M.2 35 KB | **8 KB** in both forms |

**What was to be decided, as written first:**

- M4, the addition: from what the base holds for the same rounds, and from the granularity of a pool.
- M6: from the number of modules that open the C library in an idle system, against the memory of the smallest target that is supported. Known: 35 KB for each library in M.2; 2.5 or 36 KB in the base.

*By reading, M.2 fails M4:* `cycle` holds 78 KB for each round, for two forgotten blocks. *And the rule foreseen for memory between clients (note a run when it opens) makes M5 harder*, for more runs count as holders. **So both are judged together.**

## 2026-12-27: M6 was measured wrongly

*Nothing above is changed.* The record of T30 *e* that the numbers for M6 come from mixes a block left on purpose, the library's cost and the number of programs. Measured apart: [what a library costs](memory-within-limits.md#what-a-library-costs-measured-again). The base itself costs 13 and 20.5 KB. **The limit of 8 KB stands until the owner decides.** From now on M6 is `mfix`: fixed, for a further client, in use, left after unloading.
