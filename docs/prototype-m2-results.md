# M.2: results compared with the predictions

2026-12-26. First of three texts; the others are the [evaluation of maturity](prototype-m2-maturity.md) and the [proposal for stage 4](stage-4-proposal.md). [Design and predictions](prototype-m2.md) were published before the code. **An experiment, no choice.** Hosted x86_64, *one processor*, suite 2.5. M.2 = M.1 with [patches 0005 and 0006](../patches/prototype-m), system `5e07+close1+M.2-b`.

**In short.** Both corrections do what they were made for: a block that a library gave to a running program outlives the library, and `Exit()` leaves about 50 bytes instead of 46 KB. Against the base 39 judged failures are gone and no judged verdict is worse. Directed checks found **two insufficiencies that the suite does not see**: memory handed from one client to a later one, and `select()`.

## What was run

| | Runs | Result |
| --- | --- | --- |
| Whole suite 2.5 | 5 for each case, 1285 | 213 judged verdicts, against 205 of the base (T20 *r* crashes there). In the 205 both have: **39 better, 0 worse** |
| B1, 131 tests | 1 | as M.1 in all 131; against the base one differs, `random_state_release` |
| Sample of base and R.1 beside it | 1 | 28 verdicts each, as stored |
| Own tests, faults f2 and f3 | 1 or 2 | [record](evidence/prototype-m/m2-final/core-tests.txt); f3 is noticed by an own test only |
| Slots | 1 | [affected](slots-and-m.md) |
| Three directed checks | 1 or 2 | [memory, `select()`](m2-directed-checks.md), [real libraries](real-libraries.md) |

*Numbers count properties, not importance.* The [verdicts](evidence/prototype-m/m2-final) decide.

## Predictions

| | Predicted | Seen | |
| --- | --- | --- | --- |
| T30 *v*, both forms | pass (M.1: fail) | pass | right |
| T30 *u, e*: comes back | pass | pass, 0 bytes missing | right |
| T30 *e*, while the library stays | 35 KB | 35 KB, both forms | right; base and R.1 have 2.5 KB in one of the forms |
| T16, after `Exit()` | below 12.7 KB, hoped for 0 | 51 to 54 bytes | right. Not 0; origin of the bytes not looked at |
| T27 *m*, T07, T13, T18, T03, T25, T26, T04, T01 | as M.1 | as M.1 | right |
| `outlive` | whole | whole | right |
| `cycle` | 0 | 78 KB, then corrected | **wrong**, half implementation, half prediction ([note](prototype-m2.md#corrections-noted-during-the-work)) |
| B1 | as M.1 | as M.1 | right |
| h2, base in one Shell | lost | whole | **wrong**: contamination saves it there |

## `random_state_release`

The owner's two conditions are met. The original result is kept as a failure. The guarantee behind it holds, by a test of behaviour: after the first program has ended and its memory was used again, the library works on (`changed 0`) and can be unloaded. The wrong case, a program that leaves its bindings behind, crashes on base and R.1. *On M it does no harm, so on M the test has no wrong case that is noticed*, and its pass says less there.

## Cost

Two rounds, one system at a time, quiet host ([record](evidence/prototype-m/m2-final/cost.txt)). Differences below about 5 % are no finding.

| | Base | R.1 | M.2 |
| --- | --- | --- | --- |
| `errno` | 16 ns | 15 to 16 | 14 |
| `malloc()` and `free()` in a program | 207 to 215 ns | 212 | 210 to 215 |
| **`malloc()` in a library, `free()` in the program** | 225 to 227 ns | 222 to 235 | **392 to 400: about 1.75 times** |
| start and end of a program | 116 µs | 114 to 118 | 116 |
| memory for a library in use, while it stays (T30 *e*) | 2.5 or 36 KB, by form | 2.5 or 7 KB | 35 KB |

The slower call walks a list of runs under a semaphore. It is this implementation; whether the line can do it cheaper is not shown. **A run that starts with several libraries loaded was not timed.**

## Whose fault is what

| Seen | Belongs to |
| --- | --- |
| memory from one client to a later one is lost when the library is unloaded (*h2*) | **this implementation, by its rule**: a run is noted when the library allocates, not when it opens. A better rule is thought of, not shown |
| `select()` cannot take a library's number | **high numbers**, one way to realise M |
| crash after a slot number is used again | `task.resource`; M rests on it more than the base |
| failure of a slot, waiting under `Forbid()`, address as name | **this implementation**, in [exceptional conditions](aros-guarantees-needed.md#in-exceptional-conditions-on-one-processor-too). Read, not run |
| T05, T09, T21 *k, r*, T22, P1 | independent, as before |
| T20 *r*: mask, random, handler, exit function | core (C-6) |

## What this does not show

More than one processor; m68k; short memory; unloading while something else goes on; a library's own threads after its client; groups of libraries; C++; a real library with state of its own. The SMP builds of base and M.2 were made, **the exploratory look was not run**: it could not have changed any statement here.

*Better than predicted and unexplained:* P1 to P6 of [the list](open-points.md) stay there. A vanished symptom is not counted as a repair.
