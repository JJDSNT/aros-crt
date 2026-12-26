# Independent review of T01 to T19, and what became of it

2026-12-26. Two readers who had not written the tests, and did not see each other's work, went through T01 to T19, their controls and the judge of suite 2.1. [Task](evidence/review-t01-t19/task.md), reports as received: [reader 1](evidence/review-t01-t19/reader-1.md), [reader 2](evidence/review-t01-t19/reader-2.md). The reports are material to weigh, not decisions. Every finding was checked against code and records before it was accepted.

**In short.** The review was needed. The judge could call a crashed, missing or damaged run a *pass*, and it could miss some violations. Most of this was never seen in our records: judged again with the corrected rules, **no violation of suite 2.1 disappears and no new one appears**, except T13 *b one*, where the judge had not carried out a decision of ours. The corrections are [suite 2.2](suite-versions.md#what-changed-in-suite-22).

Numbers: 1.B4 is finding B4 of reader 1; 2.7 is finding 7 of reader 2.

## Accepted and corrected in 2.2

| Finding | What was wrong | Now |
| --- | --- | --- |
| 1.B11, 2.1 | missing runs and controls were not noticed; verdicts followed a failed self-check | the campaign keeps its table of cases; a missing run counts as crashed, by name; no verdicts after a failed S0 |
| 1.B8, 2.2 | T17 *w, x*: a crash of the first program was hidden | both programs have to end |
| 1.S13, 2.2 | T17 *w, x*: `main` might read `errno` before the thread had failed | the program waits for the failure |
| 1.B3, 2.6 | T06 said *pass* where the design allows only *not reproduced* | *not reproduced*, for both properties |
| 1.B2, 2.6 | T06: a violation was dropped as *invalid* when something else also went wrong | a violation that was seen always counts |
| 1.B4, 2.7 | T06 *own file* also failed when a written mark was missing; two handles that append can overwrite each other in AROS, for another reason | only copies that were granted and could not be written to count; its wrong case is now such a copy |
| 1.B5 | T04: lost data passed | the five bytes have to be in the file after the owner closed it |
| 1.B6, 2.11 | T07: text in B's own output was not noticed; two properties in one verdict | output is read; *isolation* and *continuation* are judged apart |
| 1.S5, 2.11 | T07: no controls for streams and for the form *each* | five cases more |
| 1.S4 | T07: B's own failure counted as a violation | *invalid* |
| 1.B7, 2.19 | T01b *pass* although we had decided that it counts as inconclusive | the judge says so |
| 1.B1, 2.10 | T03: margin 0, although two readings differ by up to 80 bytes; unfinished reference runs were used; a reference that itself loses memory widened the margin | at least 256 bytes for the sum; a steady small loss is still found by its repetition; references have to be complete and steady |
| 1.B9, 2.13 | T09, T10, T19: a missing line stopped the judge, or nothing was printed | the run is broken, and is printed |
| 1.B10 | T09 *d, e*: a hang *before* the situation was a fail | the situation has to be shown first |
| 1.S1, 2.12 | T07, T08, T17: whether A still held the library, or it was in memory, was not always asked | always asked |
| 1.S2 | T01, T02: whether B reached its end was not asked | asked |
| 1.S3, 2.15 | a record without lock was noticed in one log only | in all; a missing driver log counts as not ended |
| 2.14 | T17: a library call that reports success passed | *invalid* |
| 2.4 | T19 *signal*: C allows `SIG_IGN` at the start too | compared with B alone |
| 1.S6, 2.9, 1.S7 | T14: what the child did was not looked at; one wrong case for several parts | the child writes through its copy and reports its `close()`; three verdicts. T12: two |
| 1.S8, 2.20 | T18: unknown whether the owner got the memory of the library | the driver looks for the address of the library base; if it was not met, *invalid* |
| 1.S6 | T18: `errno` had no wrong case | a record, no verdict |
| 1.S11 | T05: the program ended, but a waiting thread could stay | the watcher looks for the task of the thread |
| 1.S12, 2.17 | T15, T16: failed programs in the loop were not noticed | counted by the driver; then *invalid* |
| 1.S10, 2.16 | T13 had no verdict, although QA-044 is decided | verdict *exchange*; a crash during the exchange is a failure, as [decided](contract-decisions.md#2026-12-26-after-the-coverage-review) |

## Accepted as limits, not changed

| Finding | Limit, and when it has to be looked at again |
| --- | --- |
| 2.5 | T05, T06 and T11 share `volatile` variables between threads. C does not define that. With one CPU and this compiler the accesses are what the source says. **Before SMP it has to be repaired** |
| 2.3 | T19 *random* only asks that B does not go on with A's sequence. That B starts as after `srand(1)` is not judged; the text of the verdict says so |
| 1.S9 | T03b subtracts what a library keeps of the C library's state after the *first* program; the amount is printed. A line that changes that amount has to be looked at by hand |
| 2.10 | T03a is a net sum. A loss that a later release balances is not seen |
| 2.8 | "Did not end within 10 s" is what was observed. A test needs a limit. The limit is fixed and part of the text |
| 1.S7 | T14 has no pipe between parent and child (QA-021). T09 has one, for `exec()` |
| 1.S10 | T13 measures the second 1000 rounds only. A single loss before is not seen |
| notes | T02 no user ids; T10 only `LC_CTYPE`, and not the standard output of A; T11 no switch inside a failing function; T17 one error value; T19 *n* exit functions; T09 *a, b* "must pass" without `exec()` |

## Not accepted

| Finding | Why |
| --- | --- |
| 2.18: T02's wrong case would not differ on a system whose default is 077 | right, but then the result is *inconclusive*, never a wrong verdict |
| 2.7, in part: a granted copy may fail to write for a legitimate reason | a write of one byte to an ordinary file, without signals. No such reason is known here. The number is printed |
| 2.1, in part: 2 runs instead of 5 | the number of runs was stated with every result of the stabilization. Results that are to count for a line need 5 |

## What this says about our own work

- **Tests of the judge were missing.** The rules had been tried only on records of runs that went well. There are now [records with known verdicts](../tests/qualification/judge-tests), changed as a fault would change them. The judge of 2.1 gives the right answer to 15 of 55, that of 2.2 to all.
- One finding of an earlier review (two processes writing one log) had been received and not acted upon until it damaged a result. Findings are therefore answered one by one, as here.
- Controls showed that a rule *can* notice a fault. They did not show that a broken run cannot pass. These are two questions.
