# First comparison: upstream and R1

2026-12-25. First executed part of the [first test set](first-test-set.md). Expectations and predictions were [published](https://github.com/JJDSNT/aros-crt/commit/b9d55d7) before any code. [Evidence](evidence/qualification-1/README.md), [code](../tests/qualification/README.md). **[Accepted](contract-decisions.md#2026-12-25-after-the-first-comparison) by the owner as a concluded step; no approval of R1.** Continued in the [second comparison](qualification-2.md).

## In short

- **The set recognises all five kinds:** known defects, improvements by R1, insufficiencies that stay, regressions by R1, legitimate behaviour that is kept.
- **R1 repairs three tests** (output, rights, growth), **leaves two failing** (memory of the first program, foreign file at the unloading) and **brings three regressions**. One of these is seen by a probe only.
- **Neither system is acceptable, and this is no ranking.** Both violate mandatory guarantees.
- 270 runs, each in a fresh guest. All controls worked in all runs.
- Two results differed from the predictions. One was a fault of my test, the other shows that the *ordinary* case T01b can look right by accident.

Systems: upstream `5e0716c030`, and the same with [r1/0001](../patches/r1/0001-runcommand-restore-slots.patch). They differ in `dos.library` only. Hosted x86_64, one CPU. **This is not "upstream today".**

## Results

Five runs for each case. *Red* as defined: a grounded mandatory expectation, both controls worked.

| | Guarantee | Upstream | Upstream + R1 | Shows |
| --- | --- | --- | --- | --- |
| **T01a** | output of the next program, first file open | **fail 5/5**: B's line is in A's file, B's file is empty | pass | improvement |
| **T01b** | the same, first file closed | **inconclusive**: 2 crashed, 3 right [by accident](#t01b-right-by-accident) | pass | improvement, with reserve |
| **T02** | rights of the next program's file | **fail 5/5**: umask 077 instead of 022 | pass | improvement |
| **T03a** | later programs leave no memory | **fail 5/5**: 1088 KiB each | pass: 0 bytes | improvement |
| **T03b** | memory of the first program | **fail 5/5**: 1088 KiB stay | **fail 5/5**: 1088 KiB stay | insufficiency |
| **T04** | a foreign file at the unloading | **fail 5/5**: 5 bytes written without their owner | **fail 5/5**: the same | insufficiency |
| **T11** | errno of each thread | pass | pass | kept |
| **T12** | changes in the Shell stay | pass | pass | kept |
| **T14** | `vfork()`, `_exit()` | pass | pass | kept |

**Without a verdict**, bytes for each program:

| | Upstream | Upstream + R1 | |
| --- | --- | --- | --- |
| **T15** library with its own libpthread | 0 | **528** | regression |
| **T16** program that leaves by `Exit()` | 12.8 KB | **125 KB** | regression |
| *control: 512 bytes lost on purpose* | 512 | 512 | |

**Probe, looks inside, not part of the set:** after the library is unloaded, does a program write its `errno` into memory that belongs to somebody else?

| | Upstream | Upstream + R1 |
| --- | --- | --- |
| reached the check | 10 of 10 | 7 of 10 |
| wrote into foreign memory | **0** | **7 of 7** |

The three others trapped before the check, as in R1: two in posixc.library, one in `AllocAbs()`, which the probe itself calls.

**In T03b, what the library keeps for itself is not counted:** 925 KiB, measured with a first program that leaves nothing. The program's 1088 KiB come on top. Both are back after the unloading.

## Predictions and what happened

In the campaign, ten of eleven lines came as published. T01 did so for *a* only. T15 had already differed in the trial. The published table stays as it is.

| | Predicted | Found | Class |
| --- | --- | --- | --- |
| **T15 with R1** | 528 | first 0, in the trial | **fault of the test**, corrected before the campaign |
| **T01b upstream** | fail, or a crash | 3 right, 2 crashes | **the prediction was too simple, and the test has a blind spot** |

### T15: the situation had not arisen

The task that has to hold the library had not started, because of a wrong redirection. Then every command counts as the library's first thread, which needs no table. Two checks: the old programs still gave 528 with today's libraries, and the new program gave 528 with the old server. After the correction the campaign shows 528 in five of five. The judge now declares a run *invalid* if that task is missing.

*What this teaches:* without the published prediction, "0 bytes" would have passed as good news.

### T01b: right by accident

This is the ordinary case: the Shell closes A's output, then B gets a new one. Upstream, B still writes through A's old file handle. When B's new handle happens to lie at the same address, the text arrives in the right file, for a wrong reason.

A diagnostic opens somebody else's file in between, so that this file gets the address:

| 5 runs each | B's file | Somebody else's file |
| --- | --- | --- |
| **Upstream** | empty | `bytesfrom-B` in all five |
| **With R1** | `from-B` | `bytes`, as it should be |

- **Demonstrated:** B's output reaches a third party's file, or the right one by coincidence.
- **Compatible, not traced:** the two crashes. The memory allocator reports a damaged free block after B has started. Writing through a freed handle would do that.
- **The verdict stays *inconclusive*.** The test was not changed. The diagnostic is a candidate for a case of its own, for the owner to decide.

*What this teaches:* an ordinary run that looks right proves little here. It may also explain why such a defect goes unnoticed.

## Compared with the earlier experiments

Programs and driver are new and linked with another SDK, so agreement was not assumed.

| | Earlier | Now |
| --- | --- | --- |
| T02, T04 | fails 15/15 upstream; T04 also 5/5 with R1 | the same picture |
| T03 | R1: 2013 KiB after the first, then 1088 for each. R0: 1058 for each, with another program | 2013 KiB (925 + 1088), then 1088 |
| T15 | 0 and 528 | 0 and 528 |
| T16 | 12753 and 124945 bytes | about 12757 and 124952 bytes |
| errno probe | 0/56 and 56/56 | 0/10 and 7/7 |

The old results are neither replaced nor changed.

## What this does not show

- **Green for nobody.** These are 8 of 105 entries. T05 to T10 and T13 are not written: a library's own files, descriptors handed to libraries, races, `exec()`.
- **The gravest regression of R1 is not covered** by an ordinary test, only by the probe.
- **T11** tests threads of a program. That a caller sees the errno of a library (QA-045) needs the test library.
- **One library retains** in all tests (freetype2). Others may behave differently.
- One CPU, one target, hosted, a guest mixed from two revisions, five runs. Rare faults can be missed.
- **128 bytes** are missing once after the unloading with R1, 0 upstream. They do not grow with later programs. *Origin not determined.*
- R1 is an experiment. Nothing here says that restoring slots is the right design.

## For the owner

1. **Is this comparison accepted** as the first step?
2. **A case of its own for the third party's file (T01c)?** I recommend it. It shows the ordinary case without depending on an accident, and is written already.
3. **An ordinary test for errno in foreign memory?** I recommend trying it: otherwise a solution with the worst regression of R1 could pass.
4. **What next:** I recommend the test library with T07 and T08, before races and other revisions. Those two decide most between the compositions.

Suspended as before: further tests, solutions, the roadmap, upstream.
