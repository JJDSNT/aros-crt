# R.1: results of the prototype

2026-12-26. The [design and its predictions](prototype-r.md) were published before the code and are unchanged. **An experiment, not a choice of architecture.** Hosted x86_64, one processor. R.1 = `5e07+close1` with [patches 0001 to 0006](../patches/prototype-r), system `5e07+close1+R.1-c6c`.

**In short.** The state of the C library can belong to the run of a program, without a change of a public function, a structure or the source of a program. That removes 29 failures of the suite. It costs what the definition of R says: a library that serves several programs with one base loses its files and its memory to them. Two gaps are not the line's: `Exit()` leaves more behind than today, and the suite was blind to a serious fault of the first version.

## What was run

| | Base `5e07+close1` | R.1 |
| --- | --- | --- |
| Suite 2.2, all cases | 5 runs | 5 runs |
| T05, T06, T11, T20, T23 | 15 more | 15 more |
| B1, 131 tests of upstream | 3 runs | 3 runs |
| `norootreltest` | 20 more | 20 more |
| [Core's own tests](../tests/prototype-r/README.md) | not applicable | 1 run, all as expected but the bytes after `Exit()` |

Not in one campaign, as announced: R.1 was [run again after a correction](prototype-r.md#what-the-whole-suite-did-not-see-and-b1-did), the base was not. No run is missing. [Verdicts of R.1](evidence/prototype-r/r1-final), [of the base](evidence/prototype-r/whole-cases.txt) (files `whole-*`).

## Compared with the predictions

| Test | Predicted | Seen | |
| --- | --- | --- | --- |
| T01 *a, c*, T02, T03 *a, b*, T04 | pass | pass | right |
| T08 *b one, c one* | pass | pass | right |
| T10 *a* errno, *b* | pass | pass | right |
| T13 *b one* | pass | pass | right |
| T19 errno; *a* locale | pass | pass | right |
| T23 *n* errno, *c one* descriptor | pass | pass | right |
| T25 *e, u, l* | pass | pass | right |
| T26 *d* | no difference | no difference | right |
| T07 *b one* | worse | worse | right, **line R** |
| T27 *m one* | lost | lost | right, **line R** |
| T07 *a one* | pass | **fail; the base passes** | **wrong, line R** |
| T07 *a each* | pass | fail, as the base | **wrong, line R** |
| T27 *m each* | lost | no loss seen | insufficient evidence |
| T16, bytes after `Exit()` | 0 | **46 KB; the base 12.7 KB** | **wrong, core** |
| T09 *d, e*, end of data | no change | pass | wrong, for the better |
| T20 *r0*, stream at exit | undecided | pass | |
| T20 *r* | undecided | crash, as the base | open |
| T05, T09 others, T12, T14, T21, T22, T24, T26 *a*, P1 | no change | no change | right |
| T06 | not reproduced | not reproduced | says nothing |
| B1 | no regression | 130 of 131 the same; `norootreltest` varies on both | right |

Judged verdicts: **29 from fail to pass, 6 from pass to fail**, all six in T07 with one base. T07 *a* was a mistake in reasoning: that the first program is still running does not help, for the library's number is looked up in the table of the program that *calls*.

`norootreltest` ended in 20 of 23 runs with R.1, 17 of 23 on the base. **No conclusion:** too few runs for so small a difference. It crashes at the same place in `emul-handler` on both. The foreign flush of [ISSUE-0003](../AI_context/issues/ISSUE-0003.md) is a known cause; whether it is the one here was not looked at.

## Whose fault is what

*The question of the design: would M, on the same core, fail too?*

| Seen | Belongs to | Reason |
| --- | --- | --- |
| T07 *a, b, c*, T27 *m one* | **line R** | the library has no state of its own. M would give it one; that is a hypothesis until M has run |
| 46 KB after `Exit()` | **core**, so R and M | the bases stay, up to six for a program. Today the next program goes on with them, and that sharing is the fault behind T01 and T02. A way to give them back is noted, not tried |
| T20 *r* | open | the thread still finds a base of its own through `relbases.c` |
| the end of a thread took the memory of its program | this implementation, corrected | shown by a test of its own, before and after |
| T05, T21 *k, r*, T22, P1 | nobody here | independent repairs, not authorized |

## What this does not show

- **The suite did not notice that a running program lost its memory.** All verdicts were the same with and without the fault; one test of B1 found it. *Pass* means: right in what the suite looks at. Two cases for the next version are [noted](suite-maturity.md#found-while-it-was-used).
- genmodule was changed, and its rule holds for every library with a base for each task (`z1`, `png`, `jfif` and others). Only `stdc` and `posixc` were built with it.
- A program ended by `RemTask()`, and a thread that has not started when `main()` leaves: not handled.
- After the end of a run, `free()` through an old base reads the header of a block that may be gone.
- The cost in time, for each `errno` and each start of a program, was not measured.
- More than one processor, m68k, other targets: not looked at.

## For the decision

1. **R answers the question it was built for.** The core works on this target, and M would stand on it too.
2. **R alone is not enough** for a library with one base that keeps files or memory. Today such a library works while its first program lives; with R it does not. That is a loss of legitimate behaviour, so R as it stands does not meet the guarantees.
3. **The next experiment that tells something is M on the same core**, with T07, T27 *m* and T23 *c* as the tests that separate the lines. Before it, the two blind places of the suite should be closed, for M touches just those.
