# Second comparison: own and shared resources of libraries

2026-12-25. [Design and predictions](second-test-set.md), published before the code. [Evidence](evidence/qualification-2/README.md). Systems as in the [first comparison](qualification-1.md): upstream `5e0716c030`, and the same with R1. **[Accepted](contract-decisions.md#2026-12-25-after-the-second-comparison) by the owner as a concluded step.** It shows limits of these configurations, *no general impossibility* of combining sharing and isolation.

## In short

- **No form of our library keeps all its promises, on either system.** With one base it works on its own file, but not on every client's. With a base for each client it is the other way round.
- **R1 exchanges one failure for another.** It protects the library's own file from the next program (T07 c). With the same step, the library no longer reaches that program's file (T08 d).
- **Errno in foreign memory is now covered by an ordinary test.** The owner of the memory finds the change. No look inside is needed.
- **T01c** shows upstream's fault in the ordinary case, five times of five.
- 450 runs, no crash, all controls worked. Every firm prediction held.

## The library's own file and the client's file

L is one source with one set of promises. *One*: one base for all clients. *Each*: a base for each client, as z1 has.

| | Case | One: upstream | One: R1 | Each: upstream | Each: R1 |
| --- | --- | --- | --- | --- | --- |
| **T07** own file | a: A runs, B in another process | pass | pass | **fail** | **fail** |
| | b: A has ended, other process | pass | pass | **fail** | **fail** |
| | c: A has ended, same process | **fail** | pass | **fail** | **fail** |
| **T08** client's file | a: A itself | pass | pass | pass | pass |
| | b: B in another process | **fail** | **fail** | pass | pass |
| | c: as b, B's output | **fail** | **fail** | pass | pass |
| | d: later program, same process | pass | **fail** | pass | pass |
| **T08 with z1** | a to d | | | pass | pass |

T07 gave the same verdict with a number and with a stream.

**What the failures look like**

| | |
| --- | --- |
| **T07** | L's log entry stands in B's own file. The log lacks it |
| **T08 b, d** | L gets an error; the text is nowhere |
| **T08 c** | L's text for B appears in **A's** output |

**In T07 b and c, continuity is not judged** (E4 is open). With one base the log went on, except in c upstream. The failures there are violations of *isolation*.

### Why, by reading the source

*Beside the verdict, not part of it.* A descriptor number means something only in one table. Which table is used depends on the base through which the library calls:

- **one base:** always the table of the program that loaded L;
- **a base for each client:** always the table of the present caller;
- **nothing in the call says** whether the number is the library's or the client's.

This is what the [assessment](confrontation-assessment.md) had found on paper: a library that says nothing cannot be served in both roles. **It is now an observed result** for these two forms on these two systems. It is no proof about other designs.

### Why T08 d passes upstream

Because of the fault of T01. The next program takes over the base that A left, and that is the one L uses. R1 removes the fault, and with it this accidental success. T07 c and T08 d are **one mechanism seen from two sides**, not two independent findings.

*For the comparison of solutions:* a design that only separates programs must be expected to lose T08 d. A design that only follows the caller must be expected to lose T07.

## The other tests

| | Guarantee | Upstream | R1 | Origin |
| --- | --- | --- | --- | --- |
| **T01c** | output, with a third party's file in between | **fail 5/5**: B's line in the third party's file | pass | experimental finding |
| **T17** | the caller reads errno of a library | pass, all six cases | pass, all six | prediction |
| **T18** | memory of somebody else is unchanged | pass | **fail 5/5**: one byte changed, value 9 | known from the probe |

- **T01b keeps its *inconclusive*.** T01c is a case of its own beside it.
- **T17 completes T11** for QA-045: callers in the loading program, in another process, and later. Not tested: a call from a pthread.
- **T18:** 9 is the errno of the call that failed in the program. The program itself also reads 9, so *it* notices nothing.
- **Limit of T18:** it sees a write only if the memory has a new owner at that moment. A pass is therefore weaker than a fail. The probe stays as additional evidence.

## Predictions and what happened

- **Firm predictions:** all held. T01c and T18 were known before and count for nothing here.
- **Left open in the prediction:** the stream, with a base for each client. In a it fails like the number.
- **In b and c** I expected possible crashes. There were none. But 2 of 20 runs differ: L's text appeared nowhere. *Compatible with* a stream whose memory was given back with A's base; not examined.
- **No divergence had to be classed.** That all came as predicted is no merit in itself: the tests were built from the same reading of the source.

- **One control was changed after the design was published**, before anything was run: in the wrong case of T07, B now writes L's text into its own file itself. As first written (through `QFdWrite()`), it would have depended on the form of L.

## What both sets show now

| | Upstream | With R1 |
| --- | --- | --- |
| **Defects known before** | T01, T02, T03, T04 | T03b and T04 remain |
| **Improved by R1** | | T01a, T01c, T02, T03a, T07 c with one base |
| **Made worse by R1** | | **T08 d with one base, T18**; T15 and T16 as measurements |
| **Fails in both** | T03b, T04, T07 with a base for each, T08 b and c with one base | the same |
| **Kept** | T11, T12, T14, T17; T08 with z1 | the same |

**Neither is acceptable, and there is no ranking.**

## Limits

- **L is ours.** z1 confirms T08 for *its* form only. No real library was tested for T07, nor one with a single base for T08.
- **A question for the contract:** may a library with a base for each client keep a C file in a variable that all clients share? QA-105 does not ask how a library is built, so the verdict is *fail*. One could also say that such a library is written wrongly. Nothing in the documentation that we have read says so.
- B's file was put on L's number on purpose. By chance it needs equally many open files.
- Still one CPU, one target, one retaining library in T01, T03, T04 and T18.
- Not covered: T05, T06, T09, T10, T13.

## Proposal: the real reference models

Facts read on 2026-12-25; nothing was downloaded, built or run.

### 1. Current upstream: a short check

- `master` was at `a6367f8b2c`, 13 commits after `5e0716c030`. **One** touches the C library: `c74bd51a17`, reservation of descriptors. None touches `dos.library` or the generator.
- *Expected:* the same results. *Work:* rebuild `posixc.library` in our tree and run both sets.
- *Purpose:* to be able to say "upstream today" at all.

### 2. deadwood2's line: the comparison that matters

This is a finished design in use, not an experiment: one `crt.library`, a base for each *opener*, and restored slots in `RunCommand()`.

| | |
| --- | --- |
| **What to run** | release `ABIv11_2026.09` for hosted x86_64 with its SDK. It contains the restoration and the way to share a base by permission |
| **Is it near enough to what we read?** | 46 commits before `90b917a214`. In the C library they change `exec()`, `vfork()` and which descriptors a new program gets. So it serves for all tests here **except T14**, which needs a build of the newer revision |
| **To be adapted** | guest as a parameter of the runner; programs compiled with its SDK; the description of L for *each*. **Judge, scripts and expectations stay as they are** |
| **z1 there** | an ordinary library with *one* base: a real library for the form that we lack here |
| **Unknown** | whether the release runs in our environment |
| **Limit of what it can say** | kernel, dos.library and everything else differ as well. Results describe the *system*; a cause in the C library has to be shown separately |

**Predictions, by reading, to be fixed again before a run:** T01, T02 and T07 with one base pass. T08 fails in all cases with one base, *also for the first client*, and with z1. T17 fails. If so, it keeps exactly what upstream loses, and the reverse.

### 3. Afterwards

T10 (a caller's state after a nested program) and T09 (`exec()`) before the races T05 and T06. T10 and T09 separate designs; T05 and T06 mostly concern single faults.

**I recommend 1 and 2 together as the next step**, with a first trial whether the release starts at all, and results before anything further.

## For the owner

1. Is this comparison accepted?
2. Are wording and class of **QA-106** (memory of somebody else, *mandatory*) confirmed?
3. Does T07 with a base for each client stay a *fail*, or does the contract question above have to be decided first? **I recommend keeping it**, with the question on record.
4. Is the next step authorized: the check of current upstream and deadwood2's release?

Suspended as before: solutions, the roadmap, upstream.
