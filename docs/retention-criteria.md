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

**Limits still to be set, and from what:**

- M4, the addition: from what the base holds for the same rounds, and from the granularity of a pool.
- M6: from the number of modules that open the C library in an idle system, against the memory of the smallest target that is supported. Known: 35 KB for each library in M.2; 2.5 or 36 KB in the base.

*By reading, M.2 fails M4:* `cycle` holds 78 KB for each round, for two forgotten blocks. *And the rule foreseen for memory between clients (note a run when it opens) makes M5 harder*, for more runs count as holders. **So both are judged together.**
