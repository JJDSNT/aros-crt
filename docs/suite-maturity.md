# How mature is the suite?

**Update, suite 2.2, same day:** L2 and L8 are closed: [independent review of T01 to T19](review-t01-t19.md), and [tests of the judge](../tests/qualification/judge-tests). The review found faults in the judge that this page did not know of, so the answer below was too confident. Rule 1 now holds for **2.2**. Known limits that came with the review are [listed there](review-t01-t19.md#accepted-as-limits-not-changed). The rest of the page is as written.

2026-12-26, suite 2.1, at the owner's question: *is there still a known deficiency of our instruments, controls, judge or diagnostics that could spoil the evaluation of the alternatives?*

## Answer

- **No known fault in the instruments is open.** The last one was found and corrected during this very evaluation.
- **There are known limits**, and two of them matter for the alternatives: a *pass* is weaker than a *fail*, and a crash gives no verdict.
- **Good enough to compare prototypes, with the rules below. Not enough to accept a solution.**
- **It can be frozen now as our internal version for stage 3. It cannot yet be called reproducible by others:** nobody else has tried.

## What was wrong with our own instruments, until today

| | Fault | Found by | A control would have shown it? |
| --- | --- | --- | --- |
| T15 | the program that has to hold the library had not started | a prediction that failed | no |
| T22 *c* | the case was not reached | a prediction that failed | **no**, both controls worked |
| records | two processes overwrote each other's line | a verdict that differed between runs | no |
| T06 *own file* (suite 2, a few hours old) | compared marks written with marks found, and not with **copies granted**: 43 of 87 granted copies were dead, and the judge said *pass* | reading the values | **no**, its wrong case was reported |
| T20 to T27 | several, before the first run | the two independent readers | partly |

**The pattern: controls show that a fault can be noticed. They do not show that the test reaches the case, or that the rule asks the whole question.** Published predictions and independent reading found those.

## Limits of our infrastructure that remain

| | Limit | What it can do to an evaluation | Before |
| --- | --- | --- | --- |
| **L1** | **Of 198 judged properties, 79 have been seen to fail on a real system, 111 only passed, 8 were only inconclusive.** T12, T14, T24 *a* and T26 *a* have never failed outside their wrong case | **false pass**: a line that breaks one of the 111 may not be noticed. For guarantees that hold today this is natural, but it is where a new design can do damage | each line: put a fault in on purpose, as for [G4](../AI_context/findings.md#gaps-accepted-provisionally) |
| **L2** | **Only T20 to T27 were read by somebody independent.** Code and controls of T01 to T19 were not; their expectations were | false pass, or a wrong fail | a choice of direction, and a release |
| **L3** | **A crash is *inconclusive*.** That is deliberate, but it hides the other properties of the same program (T20 *r*: eight) | no verdict where a line may in fact be better or worse | comparison: split such a program, as the diagnostic did |
| **L4** | **Few runs.** Five good ones out of five are compatible with a fault in up to 45 % of runs, two of two with 78 %, twenty with 14 % (95 % limit) | rare faults pass, above all simultaneous ones | choice of direction: at least 20 runs for T05, T06, T11, T20, T23 |
| **L5** | One target, one CPU, hosted; kernel and handlers older than the C libraries | says nothing about SMP, m68k, AArch64 | stage 5; one look at SMP before a direction, *not* on hosted SMP, which is exploratory only |
| **L6** | Four [accepted gaps](../AI_context/findings.md#gaps-accepted-provisionally), G1 to G4 | no statement there | as listed |
| **L7** | B1 compares end codes and what the tests say of themselves. 24 of 131 fail or do not end today | a worsening inside a test that fails already is not seen | acceptance |
| **L8** | The judge has no test of its own. Judging all stored records again gave the same verdicts for five campaigns, which shows that it is stable, not that it is right | wrong verdict | read with L2 |
| **L9** | **The same author writes expectations, tests, judge, and soon the prototypes** | a shared misunderstanding is invisible from inside | choice of direction |

## Faults of AROS that reach into our measurements

They are not ours to repair in the suite, and **not the fault of a line under test**. The base for all lines has them.

| Fault | What it does to a test | How it is told apart |
| --- | --- | --- |
| [late `Flush()`](../AI_context/issues/ISSUE-0003.md) at an unloading | the guest stops, or the task `EMU` crashes, now and then | `EMU` in the log, or no end after an unloading; the same case on `5e07+close1` |
| [closed base used as parent](../AI_context/issues/ISSUE-0008.md) | crash in `__init_fd()` | function in the log |
| output inherited from the program before (R0) | T01 *b*: crash in 2 of 51 runs with `5e07`, 2 of 28 with `5e07+close1` | T01 *a* and *c* show the same fault in every run; *b* is no measure |
| [slot numbers used again](../AI_context/issues/ISSUE-0007.md) | T22 *c* crashes | a subject of the suite itself |
| F05, F06: descriptor used while it is closed | possible crash in threaded cases | not covered by `close1` |

The other faults (T05, T07, T08, T13, T25 and so on) are **what the suite is for**. They are in the [list of findings](../AI_context/findings.md) and disturb no measurement.

## Rules that make the limits bearable in stage 3

1. Suite 2.1 is **frozen**: programs, cases, limits, judge. A fault in them is repaired only as a new version, with the reason, and then *all* lines are run again.
2. Predictions for each line are published first. An unexpected *pass* is examined like an unexpected failure.
3. No *pass* counts for a line in T23 *c*, T24 *a* or T27 *q* before the prototype has once been broken on purpose there and the test has said so.
4. A crash is never written as a result of the line before its place is known.
5. The reference runs beside each line, in the same campaign.

## Can it be frozen as a first reproducible version?

**Three meanings, three answers.**

| | |
| --- | --- |
| *Frozen*: fixed, named, no more additions | **yes, now**, as 2.1 |
| *Repeatable by us* | **shown**: reference and corrected base give the verdicts of suite 1 again, with programs built anew |
| *Reproducible by others* | **not shown.** It needs a run from a fresh clone, without `.work/`, by the written instructions only |

What still prevents the third: a script that builds a base, one command that runs and compares everything, the requirements of the host in writing, and the pair that is expected in our own directories ([list](release-assessment.md#what-stands-in-the-way)). Nothing there needs a new test.

**What could prevent closing the round: nothing known.** L2 is what I would do next for the suite itself. It is a reading, not an extension, and need not hold up the prototype.

## Found while it was used

*Both are closed in [suite 2.3](suite-versions.md#what-changed-in-suite-23).*

- **T23 *c*, `errno`, cannot notice a cell shared by both programs** (2026-12-26, by a [deliberate fault](prototype-r.md#deliberate-faults-before-the-whole-suite)): both provoke the same error. For the next version: two different errors. *Done in [suite 2.3](suite-versions.md#what-changed-in-suite-23), which notices the same fault.*
- **No test looks at the memory of a program after one of its threads has ended** (2026-12-26). The [prototype R.1](prototype-r.md#what-the-whole-suite-did-not-see-and-b1-did) destroyed it, and every verdict of the suite stayed the same; only B1 noticed. For the next version: a block from before the thread, looked at and followed by a new `malloc()` after the join.

## Audit of comparisons, 2026-12-27

In step 1 of part 2 two files of verdicts were compared as a whole. `judge.py` writes *all* systems of a campaign into each file, so they were always the same, and a regression (F79) was missed. **Were earlier comparisons touched? No.** Everything was compared again, system by system, with `compare.py`; where the records are still there, they were judged again first.

| Comparison | From | Result | As published |
| --- | --- | --- | --- |
| control to part 1, steps 1 and 2; to step 3 | records | 172 the same, each | yes |
| base to part 1, steps 1 to 3 (`P1-kz`) | verdicts | 244 the same | yes |
| to steps 4 and 5 | published comparison, made by system | 19 better, 5 worse (F76) | yes |
| repair of the slots | records | T22 *b*, T22 *c* differ | yes |
| base to M.1, M.1 to M.2 | published verdicts | only better; new cases of T30 pass | yes |
| M.2 to s3; p to n; w to its control | records or verdicts | the same | yes |
| **part 1 to step 1 of part 2** | records | **5 better, 2 worse** | **no: corrected** |
| step 1 to step 2 | records | 172 the same | yes |

*Why the others are right:* `compare.py` asks for file *and* system and stops if there is no such section. The wrong comparison was made with `diff`, by hand.

**From now on:** verdicts are compared only with `compare.py` or `verdicts.py`. *What both leave out, and has to be read by itself:* measured numbers (T15, T16), and how many of the runs failed (1 of 2 counts as 2 of 2).
