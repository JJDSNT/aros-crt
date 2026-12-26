# Third test set: results of T10 and T09

**Accepted by the owner, 2026-12-26.** *Point 1 at the end was an oversight: [QA-003 already has it](contract-decisions.md#2026-12-26-after-t10-and-t09).*

2026-12-26. [Design, grounds, predictions](third-test-set.md), published before the runs. [Evidence](evidence/qualification-4/README.md). *Pass* means: **the expected behaviour was observed in the valid runs made.** It does not show that there is no defect. No ranking, no choice.

## In short

- **R1 repairs what it was made for in T10** (a library that the caller opens after a nested program) and changes nothing else here.
- **`exec()` hands most things on correctly**, everywhere. Two guarantees of POSIX fail in *all* systems: an ignored signal does not stay ignored, and without `vfork()` a descriptor marked close-on-exec stays open.
- **A library opened by the new program keeps its pipe** in upstream, R1 and the release of deadwood2's line. The reader sees the end only when the library is unloaded. In the newer revision of that line this is gone.
- **New: errno belongs to the task upstream, not to the program.** A nested program starts with its caller's errno and changes it.
- 430 runs, all ended, no crash. Three predictions were wrong.

## Results

5 runs for each case; every *pass* and *fail* was 5 of 5. S0 passes on all four.

### T10. After a nested program (QA-010)

| Property | upstream | r1 | dw2 |
| --- | --- | --- | --- |
| mask, signal, file, exit | pass | pass | pass |
| locale | pass | pass | not testable: only one locale |
| **errno** | **fail** | **fail** | pass |
| **library**, opened after the nested program | **fail** | pass | inconclusive, as predicted: also without a nested program such a library does not reach the file |

### T09. exec() (QA-019, QA-020)

*a:* after `vfork()`. *b:* without. One entry where both agree.

| Property | upstream | r1 | dw2 | dw2n |
| --- | --- | --- | --- | --- |
| directory, variable, open descriptor, caught signal, exit functions, flushed data, result | pass | pass | pass | pass |
| **mask** | pass | pass | **fail** | **fail** |
| **closed**: a | pass | pass | pass | pass |
| **closed**: b | **fail** | **fail** | **fail** | **fail** |
| **ignored signal** | **fail** | **fail** | **fail** | **fail** |
| **parent** (a) | pass | pass | **fail**: its exit function does not run | **fail**, the same |
| **c**: marked pipe | pass | pass | pass | pass |
| **d**: library opened from `main()` | **fail** | **fail** | pass | pass |
| **e**: library opened before `main()` | **fail** | **fail** | **fail** | pass |

*dw2n* is a mixed system: the release with only the newer `crt.library`, linked by hand. It ran T09 alone, and says nothing about a whole newer system.

**Reported only.** Data left in a buffer without `fflush()` does not appear in the file, on every system. POSIX obliges the program to flush, so this is neither a pass nor a fault.

## Causes

| | Cause | How it is shown |
| --- | --- | --- |
| **errno** (T10) | stdc keeps one errno for each *task*, that of the first base opened there. A nested program runs in the same task | source (`__stdc_threaderrno.c`); [diagnostic](evidence/qualification-4/diagnostics.log.gz), 3 of 3: B *starts* with A's 77. In dw2 it starts with 0 |
| **library** (T10) | after the nested program the slot names B's base | R0 and R1; only dos.library differs between the two columns |
| **closed**, b | `__close_on_exec_fdescs()` is called only on the way after `vfork()` | source, both lines; a passes, b fails |
| **ignored** | the table of handlers is in the C library's state; the new program gets a new one | source; nothing hands it on |
| **mask** in dw2 | the passage that hands it on is disabled | source |
| **parent** in dw2 | the child's `_exit()` seems to mark the *parent's* state as an abnormal end, which skips exit functions | diagnostic: lost with `vfork()` and `_exit()`, runs without, 3 of 3. The mechanism is read from the source, not isolated |
| **d, e** upstream | the C library's state that stays with the library holds the descriptors | R0; consistent with the source, not isolated here |
| **e** in dw2 | every opening during the start of the program copies the descriptors | **e fails in dw2 and passes in dw2n; only `crt.library` differs** |

## Wrong predictions

| Predicted | Observed | Class |
| --- | --- | --- |
| errno in T10 passes upstream and in r1 | fails | **prediction.** We knew that errno belongs to the task, and did not apply it to a nested program |
| parent passes in dw2 | fails | **prediction**; already seen in the controls, before the subjects ran |
| d fails in dw2 | passes | **test.** The library was opened too late to form the situation described there. *e* was added, with its prediction published first; d stays as it is |

All other predictions held. Changes to controls made before the first subject ran are listed in the [design](third-test-set.md#changes-to-the-controls-before-the-first-run-of-a-subject).

## What the failures mean

| Class | Results |
| --- | --- |
| **Insufficient against our contract** | all failures above |
| **Restriction declared by the model** | none known to us for these |
| **Independent of who owns the state of a library** | *closed* b and *ignored*: something is not carried out in `exec()`. They can be corrected under any architecture |
| **Bearing on the architecture** | *errno*, *library*, *d* and *e* |

**Two pairs worth noticing**, observations and no judgement on a design:

- **errno.** Upstream it belongs to the task: threads are right (T11), a nested program is wrong. In dw2 it belongs to the program: a nested program is right, threads are wrong. What is needed is *each thread of each program*.
- **Pipe.** After `exec()`, the state of a library holds descriptors of its client: upstream because the state stays, in dw2 because it is copied. The newer revision no longer copies them for a library. Whether a library that has to work on its client's descriptors can do so there was not run; by its source nothing new was added for that.

## Strength of the grounds

- **errno, T10:** `RunCommand()` is not a C function, so C does not say what it may do to errno. Our ground is that B is another program. A caller that uses `system()` could not claim this. *B starting with a value other than 0* is stronger: C says that errno is zero at program startup. **That is an observation of a diagnostic, no test yet.**
- **Exit functions and buffers:** only what POSIX says is judged. That unwritten data disappears is reported as the way of these systems.

## Consistency of the new common base

R1 with posixc of `a6367f8b2c`, every earlier case once (70 runs): the verdicts are those of the older R1. Upstream on this base was *next* in the third comparison. No new qualification.

## Not covered

- An `exec()` that fails; memory of the old image: open, not run.
- User and group ids, supplementary groups and `sigprocmask()` across `exec()`.
- Nested programs started through a Shell; more than one level; a nested program that uses threads.
- One CPU, hosted x86_64.

**None of these keeps alternatives from being compared**, in our view, except perhaps the Shell as starter: an alternative that acts in `RunCommand()` is tested, one that acts elsewhere might not be. To be settled when the initial set is closed.

## For the owner

1. Add to the contract that a program *starts* with errno zero, whoever runs it (C 7.5)? It would make T10's point on errno stronger and is testable at once.
2. Next, by the [decided order](contract-decisions.md#when-the-initial-set-is-complete): T05, T06, T13, rest of T17, on upstream and R1. They are not designed yet and wait for authorization.
