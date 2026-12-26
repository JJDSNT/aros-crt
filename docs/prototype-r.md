# R.1: design of the smallest prototype

2026-12-26, **before any code**. **[Results](prototype-r-results.md).** Line name: `5e07+close1+R.1`. It is an *experiment*: not a choice of architecture, not a candidate for upstream. Everything here that is not marked *read in the source* is a hypothesis the prototype has to try.

## The question it has to answer

Can the C library's state belong to **the run of a program**, with the start and end of the run seen by whoever starts it, **without** changing a public interface or the source of programs and libraries?

It does *not* answer: whose is a number that a library keeps (that is step 2, M), or how long a library's own memory should live.

## Where the present system decides, read in the source

| Place | How it recognises "the same program" today |
| --- | --- |
| `OpenLib` of `posixc`, written by genmodule (`pertaskbase`) | task, and `pr_ReturnAddr` of the process |
| `__init_memstuff()` in `stdc` | a second time, by itself: task and `pr_ReturnAddr`, in a slot of its own |
| `__stdc_threaderrnoptr()` | by the task only; the first base it opened. **This is why `errno` of a nested or following program is wrong** |
| `relbases.c` | by the task only; its table is never freed |
| the end | the last `CloseLibrary()`. If a library that stays holds a base, there is no end |

Three different keys for one question, and none of them is told about an end. `pr_ReturnAddr` is an address on a stack, and two programs started one after the other can have the same.

## The core

**C1. Record of the run.** Number never used again, the starter's record, count of tasks inside, list of memory pools, list of `posixc` bases, state *running / ended*. Kept by `stdc`, found through **one** storage slot of the task. Made on the first opening of `stdc` in a run.

**C2. Notice of start and end.** `RunCommand()` puts the slot aside, clears it, runs the program, reports the end, puts it back. The process start in `dos.library` reports the end of a process's main program in the same way. `dos` knows nothing about C: it calls hooks found by name in the public semaphore list, as `pthread` finds those of `posixc` today (`crt.thread-hooks.v1`). *No public function, no packet, no change of a structure.* A hook that is registered while the program runs is called at its end too, so the first C program of the system is covered.

**C3. Threads join.** The thread hook that exists puts the creator's record into the thread's slot and counts it. `detach.c` lets its second process join in the same way. All other new processes begin without a record.

**C4. errno for each thread and run.** The slot of the task leads to a small cell for *this task in this run*: record and `errno`. The nested program gets a cell of its own; the old one comes back with C2.

**C5. A block knows its pool.** The header of a block names the pool it came from, and `free()` and `realloc()` use that instead of the caller's. Size of the header: from 16 to 32 bytes on x86_64, to keep the alignment.

**C6. The end.** When the program has returned to its starter *and* no thread is left inside: files of the record are closed on that process, while DOS may still be used; pools are deleted; the bases are marked *ended*. A marked base that a library still holds can be closed later, and then only its own memory is given back. It does not touch files, output or directory. If threads are left, the last one does this.

**C7. A base of an ended run is never used again.** `OpenLib` compares the number of the run, not `pr_ReturnAddr`.

### What the core does not contain

| Not contained | Consequence, known beforehand |
| --- | --- |
| ends by `RemTask()`, plain tasks | nobody notices the end |
| ending blocked threads | T05 stays as it is |
| `exec()`, keys, slot numbers, `pthread_sigmask()` | T09, T21 *k*, T22, P1 stay as they are: independent repairs |
| statement "for myself", high numbers | T07 after the client's end fails. **That is the line, not the core** |
| other state of `stdc` with an owner: registered functions, locale beyond today's | stays with the base |
| SMP, m68k | not looked at |

## Points at risk

1. **`exec()` and `vfork()`** find what they inherit through the *earlier base of the same task* (`__GM_GetBaseParent()`). If C2 clears the slot, that way is gone. The record names its starter's record, and the parent has to be found through it. *Most likely place of a regression*: T09, T14, norootreltest in B1.
2. **Libraries of the guest are not built anew.** `freetype2.library` holds the base of the run that opened it. After C6 this is a marked base. A call through it, in a later run, must find the state of the run that is running, or fail without damage. For `posixc` the slot decides already; for `stdc` the pointer decides. **Whether that is enough is open.** T01, T04, T18 and T26 look at it.
3. **C6 on the wrong process.** The last thread is a process, so DOS works there, but directory and output are its own.
4. **Two C libraries of different age.** Block headers differ. The four libraries have to be exchanged together.
5. **Cost.** One more access for each `errno`; 16 bytes more for each block. To be measured, not guessed.

## How faults of the core are kept apart from faults of the line

*The owner's condition: a fault of the shared core must not be taken for an insufficiency of R or M.*

1. **The core has tests of its own**, before the suite: number of records after 100 programs, nested, detached, ended by `exit()`, `Exit()` and return; every start has one end; a thread that outlives `main()`; a block freed by another run; memory after the end.
2. **In steps, each tried by itself:** C5 alone; then C1, C2, C7; then C6; then C3; then C4. A verdict that changes belongs to one step.
3. **For every unexpected failure one question first:** *would M, on the same core, fail too?* If so, it is the core or this code. If only R, the line.

| Result | Counts against |
| --- | --- |
| core test fails | this implementation |
| T07 after the end, T27 *m* | R by definition |
| T01, T03, T10, T11, T16, T19, T25 | core, hence R **and** M |
| T08, T13, T23 *c* | core (C5) or the look-up in this implementation; to be examined |
| T05, T09, T21 *k*, T22, P1 | nobody: independent |

## Predictions

Suite 2.2, against `5e07+close1`. Only what is expected to *change*, and what must not. Written before the code; they are not altered afterwards.

| Test | `5e07+close1` | R.1 | Because of |
| --- | --- | --- | --- |
| T01 *a, c*, T02 | fail | **pass** | C2, C7 |
| T03 *a* | fail | **pass** | C6 |
| T03 *b* | fail | **pass**, *less sure*: a library keeps the memory of the marked base | C6 |
| T04 | fail | **pass** | C6: a marked base writes nothing |
| T05 | fail | fail | not contained |
| T06 | not reproduced | the same | not touched |
| T07 *a*, both forms | *one* pass, *each* fail | **pass** | the table belongs to the run |
| T07 *b, c*, isolation | *b one* pass; the others fail | **fail**, all; *b one* **gets worse** | line R: the library's number is looked up in the next client's table |
| T08 *b one, c one* | fail | **pass** | table of the run |
| T08, others | pass | pass | |
| T09, T12, T14 | as today | no change | risk 1 |
| T10 *a* errno; *b* library | fail | **pass** | C4; C2 |
| T11, T17 | pass | pass | C4 must not harm it |
| T13 *b one* | fail | **pass** | C5 |
| T13, others | pass | pass | |
| T16 | loss | **0 bytes** at `Exit()` of a process or command; not for `RemTask()` | C2, C6 |
| T18 | pass | pass | |
| T19 errno | fail | **pass** | C4 |
| T19 *a* locale | fail | **pass** | C7 |
| T20 *o, l* | pass | pass | |
| T20 *r0* stream at exit | fail | **undecided** | as *r* |
| T20 *r* | crash | **undecided**: C3 gives the thread the record, but the table of `relbases.c` holds the base of the thread | risk |
| T21 *k, r*, T22, P1 | fail | fail | not contained |
| T21 *p, q, f, t* | pass | pass | C3 must not harm it |
| T23 *n* errno | fail | **pass** | C4 |
| T23 *c one* descriptor | fail | **pass** | table of the run |
| T23, others | pass | pass | |
| T24 *a* | pass | pass | C3; *the likeliest regression after T09* |
| T25 *e, u* mask, errno, locale; *l* all | fail | **pass** | C2, C4, C6 |
| T25, others | pass | pass | |
| T26 *a* | pass | pass | C6 |
| T26 *d* (reported) | differs | no difference | C6: a marked base does not touch the directory |
| T27 *m* (reported) | intact | **lost** | line R by definition |
| B1 | 130 of 131 constant | no regression | |

**Regressions that are predicted:** T07 *b one* and T27 *m*. Both follow from the definition of R, and are the reason why M is the other alternative.

**What would refute the core:** starts or ends that `RunCommand()` and the process start do not see; a stock library that keeps working only because the base of an ended run is still usable; or `exec()` and `vfork()` that cannot be kept without the caller's base in the slot.

## Tests that a prototype has to be broken for

[Rule 3](suite-maturity.md#rules-that-make-the-limits-bearable-in-stage-3): no *pass* counts there before the test has once noticed a fault that was put in.

| Test | Fault put in |
| --- | --- |
| T23 *c* | the cell of one run is given to the other client |
| T24 *a* | the detached process does not join: C6 happens when the starter returns |
| T27 *q* | the table of the run is taken away during a callback |

## Order of work

1. The design and predictions are published (this document).
2. Copy of the tree in a directory of its own; steps as above; core tests after each.
3. Deliberate faults; then the whole suite, five runs for each case, `5e07+close1` beside it in the same campaign; 20 runs for T05, T06, T11, T20, T23; B1.
4. Comparison with the predictions; every difference classed; report to the owner before step 2 (M) begins.

The code is kept on a branch `experiment/r1-core` or as a patch file, and nowhere else. **It ends early** if the core cannot be made to pass its own tests without touching a public interface: that is then the result.

## Progress

*Design and predictions above stay as written; corrections are noted here.*

| Step | State |
| --- | --- |
| **C5**, a block knows its pool | **works, 2026-12-26** ([patch](../patches/prototype-r/0001-c5-block-knows-its-pool.patch), [verdicts](evidence/prototype-r)) |
| C1, C2, C7 start and end of a run | [built](../patches/prototype-r/0002-c1c2c7-start-and-end-of-a-run.patch); with the [correction for threads](../patches/prototype-r/0003-c2-threads-keep-the-base-of-their-program.patch); **works**, one run of the whole suite, [results below](#progress) |
| C6 end of a run | [files and directory](../patches/prototype-r/0004-c6a-files-and-directory-at-the-end.patch), [memory](../patches/prototype-r/0005-c6b-memory-at-the-end.patch); **works**, one run of the whole suite, [results below](#progress). After `Exit()` 46 KB stay |
| C3, C4 | mostly done by the steps above; what is left is open |

**C5.** Beside `5e07+close1` in the same campaign: T13 two runs; T03, T16, T21, T27 one run each. *Predicted: only T13 b one changes. Observed: only T13 b one changes*, from a crash in 2 of 2 to *pass* in 2 of 2. This is a first look, too few runs to call it qualified; the whole suite follows with the complete core.

- *Correction of the design:* the header does **not** grow on x86_64. It had 16 bytes already and used 8. On m68k it had 8 and used 4, so by reading it does not grow there either; not built.
- *Limit:* a block that is freed after its pool has gone was an error before and still is. It is another error now: the dead pool is used, not the caller's.
- Only `stdc.library` changes; the interface does not.

**C1, C2, C7 as built.** `RunCommand()` calls hooks from the public semaphore list before and after a program. `stdc` puts the caller's memory context and `errno` cell aside, `posixc` the caller's base; afterwards they come back. A value that is freed meanwhile is struck from the record. Changes to the design, found while reading:

- **There is no separate record yet.** What is put aside and put back *is* the run, as long as nothing is ended (C6).
- **`posixc` found its state by the base a call came through**, not by who runs. That is why a library linked to the base of its first client fails T08 *b*. The code written by genmodule now asks for the base of the running program first. *genmodule therefore belongs to the core.*
- **`exec()` hands its base over by a flag** (`EXEC_PARENT`); only then the new program sees it. This is the answer to risk 1, to be tried.
- **C4 comes with it** for nested and following programs.
- *Known hole:* a task removed by `RemTask()` in the middle of a program leaves its record in the list.

*Expected of this step alone*, against `5e07+close1`: **pass** instead of fail: T01 *a, c*, T02, T07 *a* each, T08 *b one, c one*, T10 *a* errno, T10 *b*, T19 errno and locale, T23 *n* errno, T23 *c one* descriptor, T25 *e, u*. **Worse:** T07 *b one*. **Unchanged, because nothing is ended:** T03, T04, T16, T25 *l*. T09, T12, T14, T24, T26: unchanged. T20 *r*: open.

*Seen* (whole suite 2.2, one run each, beside `5e07+close1`; [verdicts](evidence/prototype-r/c2-cases.txt), files `c2-*`). One run is enough to steer the work, not to qualify it. As expected: T01 *a, c*, T02, T08 *b one, c one*, T10 *a, b*, T19 errno and *a* locale, T23 *n* and *c one*, T25 *e, u*; T07 *b one* worse; T09, T12, T14, T24, T26 unchanged, so **`exec()` and `vfork()` show no harm**. Not as expected:

| Test | Expected | Seen | Class and reason |
| --- | --- | --- | --- |
| T07 *a one* | pass | **fail**, before: pass | *Prediction.* Two programs run at once and the library writes to its own file while the second one calls. Its number is looked up in the table of the second: the text lands in that program's file. The same reason as for *b*, so **line R by definition**, not the core. M would keep the library's table |
| T07 *a each* | pass | fail, as before | the same |
| T03 *a* | unchanged | **pass** | *Prediction.* The memory was lost because the next program went on with the context of the one before. With a context of its own, closing gives it back. Nothing needs to be ended for that |
| T20 *o* | not named; the table above says pass | **crash at the end**, and the mask of the thread is not the program's | *This implementation.* genmodule's new rule, "the running task's base first", also held for threads, which have a base of their own. Files opened in a thread came from memory that went with the thread |

The predictions above stay as they were written. Consequence for the comparison: **R changes the answer for a library that serves two programs at once and holds a file.** Today that works in the form with one base; under R it does not. This weighs more than T07 *b*, where the first program has already ended.

**Correction (patch 0003).** A thread's base is marked; calls that come through the program's base stay with it. *Expected:* T20 *o* passes again, all else as with patch 0002. T20 *r* crashes as before.

*Limit found:* the new rule of genmodule applies to every library with one base for each task (`z1`, `png`, `jfif` and others). Only `stdc` and `posixc` were rebuilt here; what it does to the others is **not tested**.

**The correction works as expected.** T20 *o* passes in all eight properties, [5 of 5 runs](evidence/prototype-r/c2b-t20-five-runs.txt) with valid controls; every other verdict of the suite is as with patch 0002 (files `c2b-*`, one run each). T20 *r* still crashes, 5 of 5, as it does without the prototype.

*Not done in this step:* the core's own tests (number of records, nested and detached programs, `exit()` and `Exit()`), and the hole of `RemTask()`. They come with C6, before the whole suite counts.

**A worsening of steps C1, C2, C7 that the report above left out.** T16 *a* is only measured, so `compare.py` does not show it. A program that leaves with `Exit()` lost 12757 bytes on the base, and loses **124950** with patches 0002 and 0003. Each run has a memory context of its own now, and after `Exit()` nobody ends it; before, the next program went on with it. C6 has to repair this.

### C6, in two parts, so that a change belongs to one of them

**C6 a, files and directory** ([patch 0004](../patches/prototype-r/0004-c6a-files-and-directory-at-the-end.patch)). At the end of a run whose base is still held, the directory goes back at once, because the starter goes on with it. Files and locks go at once too, or with the last thread. In a process the end is reported after `pr_ExitCode`, which may still be code of the program. *Known gap:* a thread that is created but has not started yet is not counted.

*Expected before the first run:* T04 passes; T25 *l* passes in all four properties; T26 *d* does not differ any more; T16 *a* gets a little better, by the files only. T24 and T20 *o* unchanged. T03 *b* unchanged: memory is part b. Everything else unchanged.

*Seen* (T01 to T04, T08, T16, T18, T20, T23 to T26, one run each; [verdicts](evidence/prototype-r/c6a-complement.txt), files `c6a-*`): **all as expected.** T04 and the four properties of T25 *l* pass, T26 *d* does not differ, T16 *a* goes from 124950 to 124196 bytes. *Not expected:* T20 *r0*, stream at exit, passes (it was "undecided"). A program linked with `relbases.o` never closes its base; its files are now closed at its end, before it is unloaded.

**C6 b, memory** ([patch 0005](../patches/prototype-r/0005-c6b-memory-at-the-end.patch)). At the end the pool of the run is deleted, or with the last base that another task of the program opened. Through a base of an ended run, `malloc()` takes from the run that calls, and `free()` first asks whether the pool of the block still exists. *Known weakness:* for that it reads the header of a block that may be gone. The hooks are now called in reverse order at the end.

*Expected before the first run:* T03 *b* passes. T16 *a* falls back to about 12800 bytes, **not to 0** as the table above says: the bases themselves stay, because nobody can tell a base that `Exit()` left behind from one that a library holds. T27 *m*, both forms: the library's memory is lost, by definition of R. Everything else in the suite as with patch 0004.

*Seen* (whole suite, one run each, compared with patches 0001 to 0003; [verdicts](evidence/prototype-r/c6b-cases.txt), files `c6b-*`). Nothing in the suite got worse. T03 *b* passes, T27 *m one* loses the library's memory, both as expected. **Three things not as expected:**

| Test | Expected | Seen | Class and reason |
| --- | --- | --- | --- |
| T16 *a* | about 12800 bytes | **46390** (`5e07+close1`: 12757; before C6: 124950) | *Prediction.* By reading: what stays are the bases, up to six for a program (`posixc`, and those of `stdc` and `stdcio` that each opens for itself), each with its table of functions. On the base the next program went on with them; that sharing was the fault behind T01 and T02. **So `Exit()` costs more than today**, about 34 KB for each program |
| T09 *d, e*, end of data | unchanged | **pass** | *Prediction.* The new program uses a library that keeps its base, and with it the writing end of the pipe. It is closed at the end now: the same reason as T25 *l*. [Five runs](evidence/prototype-r/t09-five-runs.txt): 0 of 5 before C6, 5 of 5 from C6 a on |
| T27 *m each* | lost | no loss seen | *Insufficient evidence.* As on the base. Such a library closes its own base with its client, so the memory should be freed already; the test only sees that nobody has written over it yet |

**A way to give the 46 KB back, not tried:** the start code of a program gives its bases to `__posixc_startup()`. If the run remembered them, its end could close exactly these after `Exit()`. That is an addition to the design and is not made now.

**[The core's own tests](../tests/prototype-r/README.md)** ([output](evidence/prototype-r/core-tests.txt), one run): 100 programs that return, call `exit()` or `Exit()` have 100 starts and 100 ends each; six nested programs end in the right order; the end of a process is told; a thread that outlives `main()` can still write to the program's file and finds its memory, and the file is closed when it leaves. The versions before C6 fail the last two, so the test can notice them.

**Where the core stands.** Every *pass* that the table of predictions gives to C1, C2, C4, C5, C6 or C7 is there, but T07 *a* (line R) and the 0 bytes of T16. *Still open before the whole suite counts:* the deliberate faults (T23 *c*, T24 *a*, T27 *q*), five runs, B1, T20 *r*, `RemTask()`, a thread that has not started when `main()` leaves, and other libraries built with the changed genmodule.

### Deliberate faults, before the whole suite

[Patches](../patches/prototype-r/faults) on top of 0005, only for this. *Expected before the first run, with controls that stay valid:*

| Test | Fault | Expected |
| --- | --- | --- |
| T23 *c* | the state and the `errno` cell opened last serve every program | descriptor, own mask and `errno` fail, in both forms |
| T24 *a* | a command that uses no C library ends, and with it the files of the program that opened its base last | *works on* fails |
| T27 *q* | the test library's failing call takes the program's files and mask away | *context* differs, in both forms |

*First form, no use:* fault 1 crashed the programs, fault 2 for T24 also hit the control ([1](evidence/prototype-r/fault-1-first-form.txt), [2](evidence/prototype-r/fault-2-first-form.txt)). That says something about the faults, nothing about the tests. They were rewritten: *one table, one mask and one `errno` for everybody*, and *the end of any other command ends the detached program*. The expectations stayed.

*Seen, second form* ([1](evidence/prototype-r/fault-1.txt), [2](evidence/prototype-r/fault-2.txt), two runs each, controls valid):

| Test | Noticed |
| --- | --- |
| T23 *c* descriptor, own mask | **yes**, both forms |
| T23 *c* `errno` | **no.** Both programs provoke the same error, so one cell for everybody always holds the right number. *This property is blind to a shared cell; its pass does not count.* T23 *p, n* and T10 give each program a number of its own |
| T24 *a* works on | **yes** |
| T27 *q* context | **yes**, both forms |

The suite stays as it is (2.2 is frozen); T23 *c* `errno` is a case for the next version.

### The whole suite: what will be run

`5e07+close1` and R.1 (patches 0001 to 0005, `5e07+close1+R.1-c6b`) in one campaign, five runs for each case; T05, T06, T11, T20 and T23 fifteen more; B1. Compared with the table of predictions above, which stays unchanged.

### What the whole suite did not see, and B1 did

The campaign ran as announced: five runs of the suite ([verdicts](evidence/prototype-r/whole-cases.txt), files `whole-*`), [fifteen more](evidence/prototype-r/whole-fifteen-more.txt) of the five tests, [B1](evidence/prototype-r/b1.tsv). The suite gave the same verdicts as the single run before. **B1 has one regression**: `cunit-crt-uselocale` used to go through all its tests, with four failures; with R.1 it ends early with code 20, 3 of 3.

**Cause, shown: a fault of this implementation, in patch 0005.** A thread is a process, so its end is told as well. Its slot names the memory context of its *program*. `stdc` took that for the thread's own and deleted the pool. **When any thread had ended, the memory of the running program was gone.** The core's own tests now have this case: three threads come and go, then the program's block is no longer whole and `malloc()` fails; with patch 0004 both are right.

- Class: *this implementation*. Not the line, not the core's design.
- **The suite has a gap here:** no test asks whether a program's `malloc()` memory is still there after a thread has ended. T20, T21 and T11 passed on a system that destroyed it. That is a case for the next version, and a reason to distrust "nothing got worse" where the suite does not look.
- The results of `c6b` with threads were obtained on this faulty system. **They do not count; all of R.1 is run again.**

**Correction, [patch 0006](../patches/prototype-r/0006-c6b-the-end-of-a-thread-is-not-the-end-of-its-program.patch):** only the task that began a run can end it. *Expected:* the new case of the core's tests passes; `cunit-crt-uselocale` is as on the base; every verdict of the suite as with patch 0005.

*Seen after the correction:* all as expected. Everything of R.1 was run again. **[Results, compared with the predictions](prototype-r-results.md).**
