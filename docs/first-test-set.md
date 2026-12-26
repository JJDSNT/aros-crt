# The first set of executable tests: design

Date: 2026-12-25. **Authorized by the owner** up to the first comparison of upstream and R1; second version, with the owner's precisions, [listed at the end](#11-changes-in-the-second-version). **Expectations, thresholds and predictions were fixed here before any code was written or run.** The text turns [catalogue](qualification/catalogue.md), [decisions](contract-decisions.md) and earlier experiments into tests that can be implemented. Rules for verdicts: [suite](qualification-suite.md#3-rules-for-a-verdict) and [method](architectural-tdd.md), unchanged.

## 1. In short

- **16 tests and a self-check**, in four groups: known failures, open questions on the present system, legitimate behaviour, and comparisons taken from R1.
- **13 judge a guarantee. T13, T15 and T16 do not**, and neither do parts of T07, because their expectation is an assumption or open. They report.
- **Every test looks only at what a program can see:** contents and rights of files, return values, free memory, whether something ends.
- **Three systems are compared:** upstream, upstream with the R1 restoration, later deadwood2's line. They are expected to fail in *different* places.
- **Most provocations exist already** in R0, R1 and the `heir` programs. New are mainly a small test library, the judge, T05 to T09, and T11 and T12.

**Correction of my own proposal.** I had named exchange of memory as a guarantee that "should pass today". It is an *assumption* of class *preserve* (QA-044). It stays in the set and gives no verdict of violation.

## 2. The tests

**Status:** *known*: seen in an experiment. *Predicted*: read in the source. *Unknown*: neither. **None of them is Red**; no qualification test has been run.

| | Test | Trace | Class | Present upstream |
| --- | --- | --- | --- | --- |
| **T01** | next program writes to its own output | QA-001 | mandatory | known: fails |
| **T02** | next program does not get the last one's file rights | QA-002 | mandatory | known: fails |
| **T03** | memory of ended programs comes back | QA-007 | mandatory | known: fails |
| **T04** | unloading a library leaves foreign files alone | QA-012 | mandatory | known: fails |
| **T05** | a program ends although its thread is blocked | QA-036 | mandatory | predicted: does not end |
| **T06** | a number that is closed and copied at once never leads to another file | QA-081 | mandatory | predicted: possible, rare |
| **T07** | a library's own file: isolation and continuity | QA-105, QA-054 | E1 mandatory; after the client's end *open* | predicted: own file works; one case fails |
| **T08** | a library uses its client's descriptor | QA-043, E1 | mandatory | predicted: works for the first client; a later one reaches the wrong file |
| **T09** | `exec()` closes what it has to close | QA-019 | mandatory | predicted: right after `vfork()`, wrong without it |
| **T10** | a program finds its own state after a nested one | QA-010 | mandatory | known inside; visible effect unknown |
| **T11** | each thread has its own errno; a caller sees a library's | QA-025, 045 | mandatory | predicted: holds |
| **T12** | what a program changes in the Shell on purpose stays | QA-016 | mandatory | unknown |
| **T13** | memory passes between program and library | QA-044 | *preserve* | predicted: holds for the loading program |
| **T14** | `vfork()` and `_exit()` | QA-021, 022 | mandatory | known: holds in part |
| **T15** | loss for each command in a library with its own libpthread | R1 | *comparison* | known: 0 bytes; with R1: 528 |
| **T16** | loss for each program that leaves by `Exit()` | R1 | *comparison* | known: 12.8 KB; with R1: 125 KB |

**R0's central scenario** is T01 with T02 and T03. **The reference to R1** is the whole of group 1 with T15 (section 5).

The catalogue was changed first: [QA-007, 019, 043 and 105](contract-decisions.md#2026-12-25-expectations-of-the-catalogue).

## 3. Common to all tests

**Parts**

| | |
| --- | --- |
| **Driver** | no C library of its own; starts programs in one process as the Shell does, with equal stacks (as in `r1driver.c`, `heir.c`), or in another process |
| **Programs A, B** | ordinary C, linked against the system under test. Results are reported through dos.library, never through the C library, which may be the damaged part |
| **Library L** | small, ours, in two forms: *one base for all* (as freetype2) and *one for each client* (as z1). Functions: open, write to and close a file of its own; write to a given number; create a file; return and take memory; fail with a known errno |
| **Judge** | on the host. Reads logs and files, compares with the expectation, knows nothing of slots or bases |

**Two things that must not be mixed** (the first version did):

| | What it is | Rule |
| --- | --- | --- |
| **Situation** | what a user could describe: A used a library, it stayed loaded, A ended, B ran | must have arisen in **every** system, or the run is *invalid* |
| **Provocation** | internal circumstances that make a *known* defect visible: same task and stack, memory of a handle used again | recorded, **never a condition for passing**. It has to be shown once that the same steps reveal the defect in a system that has it |

So a design in which the circumstance cannot arise can pass. If a test passes, but its steps never revealed the defect in the system where it is known, the test is not qualified, and its *pass* says nothing.

**Verdicts**

| | |
| --- | --- |
| **pass** | the situation arose in every run and the expectation held |
| **fail** | it arose and a run differs. One run suffices; the number is reported |
| **invalid** | the situation did not arise |
| **inconclusive** | crash, trap or time limit of unknown origin; a control failed; results vary without explanation |
| **not reproduced** | for races: the fault was sought and not seen. No *pass* |
| **reported** | no guarantee is judged |

- **Red** is a *fail* of a *grounded, mandatory* expectation in a test whose two controls worked. Nothing else.
- **One passing test is not Green.** Green belongs to the whole of the applicable guarantees.
- A crash is a *fail* only where its way from the violated expectation is shown.

**Controls.** Each test has a case that **must pass**, and a *wrong case* that the judge **must report as failure by the same rule**: a program or driver that does the wrong thing on purpose. Both are independent of the system. If either behaves otherwise, the test is *inconclusive* on that system. *Limit:* the wrong case shows that the test sees the effect, not that it finds every fault behind it. That is what the known defects of the reference are for.

**If a result differs from the prediction,** neither test nor expectation is adapted. The published prediction stays. The divergence is examined and classed as: fault of the test, of the prediction, question for the contract, **insufficient evidence**, or **inconclusive**. The last two are full answers; nothing is assigned too early.

**Runs.** A fresh system for each run. Fixed cases: 5 runs. Races: section T06. Limit: 60 s for a run; a run took 10 to 19 s in R1. Numbers are fixed before the first run and not raised afterwards to reach a result.

## 4. The tests in detail

### Group 1: known failures

**T01. Output of the next program (QA-001)**

| | |
| --- | --- |
| **Situation** | A writes a line to file 1 and uses L, which stays loaded. A ends. B runs in the same process, output to file 2, and writes a line with `printf()` |
| **Cases** | *a:* file 1 stays open in the driver until B has ended. *b:* file 1 is closed when A ends, as the Shell does |
| **Expected** | file 2 holds B's line exactly, file 1 only A's; B ends |
| **May vary** | buffering and time of writing, up to B's end |
| **Must fail** | present upstream, case a: R0 found A's handle in B in all 1123 programs, so the line should reach file 1. *This case itself has not been run* |
| **Must pass** | the same without L |
| **Remark** | case a needs no use of freed memory and should give the same result each time. Case b is the ordinary use, with crashes and hangs; it is reported beside it, and its crashes have a known origin |
| **Reuse** | `r1driver.c`, R0 `hold-*`, `output-layer` |

**T02. File rights (QA-002)**

| | |
| --- | --- |
| **Situation** | A calls `umask(077)`, uses L, ends. B creates a file with mode 0666 |
| **Expected** | the file has the same rights, and `umask()` in B returns the same value, as when B runs *alone* |
| **May vary** | the default itself; the comparison is with B alone, not with a fixed number |
| **Must fail / pass** | present upstream (15 of 15 runs in R1) / without L |
| **Limit** | in deadwood2's line `open()` does not use the umask (read). There only the returned value says something |
| **Reuse** | `heir.c`, mode `umask` |

**T03. Memory (QA-007)**

| | |
| --- | --- |
| **Situation** | twelve programs in one process; each allocates 1 MiB with `malloc()` and leaves it. The first uses a library that stays. Free memory is read after each |
| **T03a, growth** | after the first, no further program leaves anything behind |
| **T03b, the first one** | its memory is back when it has ended, *although the library stays* |
| **What belongs to the system** | the loaded library, and what it holds for itself, may stay. It is measured by the same steps with a first program that uses the library and leaves **nothing**. T03b is the difference of the two |
| **Margin** | uncertainty of the *measurement* only: the largest spread seen in the controls (no library; and nothing left behind). **It is no permitted loss.** Loss for each program is given in bytes in every case. A loss that repeats is a failure, however small, unless the control without any library shows the same; then this is a finding about the control |
| **Must pass** | the same without a library |
| **Wrong case** | programs that take 1 MiB from the system and never return it: both parts have to report it |
| **Known** | growth of 1058 KiB for each (R0); none with R1. The first program's memory stayed until the unloading *in both* (R1, `pool`) |
| **Scope** | memory that the *programs* allocate. What a library allocates is E3, open |
| **Reuse** | R0 `growth-*`, `r1driver pool` |

**T04. Unloading and foreign files (QA-012)**

| | |
| --- | --- |
| **Situation** | A writes to its output and uses the library; A ends; its output is closed. Somebody else has a file open, with five bytes not written yet. The library is unloaded |
| **Expected** | the five bytes reach the disk only when their owner closes or flushes |
| **Must arise** | the library was loaded and is gone after the unloading; the bytes were pending before it. **Nothing else** |
| **Provocation, recorded** | the new file got the memory of the old handle. The driver tries to bring this about |
| **Must pass / wrong case** | the same without the library / the owner flushes at that moment |
| **Known** | upstream fails (15 of 15), also with R1 (5 of 5) |
| **Reuse** | `heir.c`, mode `flush` |

### Group 2: questions on the present system

**T05. A program ends although its thread is blocked (QA-036)**

| | |
| --- | --- |
| **Situation** | a pthread waits; `main()` returns. *a:* in `read()` on an empty pipe whose writing end the program itself holds. *b:* on a mutex that the main thread holds. *c:* on a condition |
| **Expected** | the program ends. A file that `main()` had open can be deleted afterwards |
| **10 s** | a parameter of the test, far above the control. **No limit of the contract and no measure of speed.** "Did not end within 10 s" is what a report says |
| **May vary** | how the thread ends, and whether its cleanup functions run |
| **Must fail / pass** | a program whose `main()` never returns: the watcher has to report it / the same program with threads that have ended |
| **Prediction** | a and b do not end, c does (`__pthread_Exit_Func()`; c is handled in the source) |
| **Ground** | POSIX, return from `main()`, for the program's *own pthreads*. Plain AROS processes are not included; E2 forbids to deduce that |
| **Limit** | here reaching the limit *is* the result. The watcher is another process, so that a stuck program can be told from a stuck system |
| **Reuse** | upstream's `pthreadcondexit.c` for c; the rest new |

**T06. Copying a number while it is closed (QA-081)**

| | |
| --- | --- |
| **Situation** | thread 1 repeats: copy number *n* to a high number, write a mark through the copy, close it. *a:* with `fcntl(F_DUPFD)`. *b:* with `dup2()`. Thread 2 repeats: open file F as *n*; close *n*; free a lower number; open file G, which takes the lower one; write; close |
| **Expected** | each mark that was written successfully is in **F**. None is in G. The copy may fail with `EBADF` |
| **Why this form** | *n* never means G. So a mark in G cannot be a legitimate order of events. Rounds in which G got *n* are left out and counted |
| **Ground** | the C library names POSIX.1-2008 for most of these functions, and 2001 for some. `close()`, `open()`, `write()` and `fcntl()` are in the list of functions that are atomic to each other on regular files in the editions of 2001, 2017 and 2024 (2.9.7). `dup2()` is in those of 2017 and 2024, not in 2001. `dup()` is in none. **So case a is the main one.** The first edition of 2008 itself was not read |
| **Must fail / pass** | a program that itself writes a mark to G now and then / the same two threads with a lock around both sequences |
| **Runs** | 3 systems of 45 s each, all with the same number of rounds, fixed after one trial for speed |
| **Result** | a mark in G: *fail*. None: ***not reproduced***, never *pass* |
| **Limit** | with one CPU the gap is a few instructions. A library with an artificial wait in the gap can show that the test *would* see the fault. This is a **probe** of our test: kept apart, no evidence against upstream |
| **Reuse** | idea of `widen.sh`; workers from `fdtrace.c`. Upstream's `fd_concurrent` asks another question, whether a number is given out twice |

**T07. A library's own file (E1, QA-054)**

| | |
| --- | --- |
| **Situation** | in A's call, L (one base for all) opens a log of its own and keeps the *number*. Later, in a call by B, L writes to it. Before that, B put a file of its own on the same number with `dup2()` |
| **Cases** | *a:* A still runs, B in another process. *b:* A has ended, B in another process. *c:* A has ended, B in the same process. Each also with a kept `FILE` |
| **Expected** | **isolation**, all cases: nothing of L's reaches B's file, and nothing of B's reaches L's log. **Continuity**, case a: L's text is in its log |
| **Open** | continuity in b and c (E4). Written, error or lost is *reported* |
| **Must fail / pass** | an L that writes to a number told by B instead of its own / L called only by A |
| **Prediction** | upstream: a and b hold, since L keeps looking in the base of its first client. In c the next program can take over that base, and B's `dup2()` would close L's log: *fail* |
| **Weight** | decides whether the compositions that follow the execution would lose something that works today ([second phase](confrontation-second-phase.md#2-cs12-property-permission-validity-context)) |
| **Reuse** | none; needs L |

**T08. The client's descriptor (QA-043, E1)**

| | |
| --- | --- |
| **Situation** | a program opens a file, passes its number to L, L writes, the program goes on writing |
| **Cases** | *a:* A, the program that loaded L. *b:* B in another process, while A still runs. *c:* as b, with number 1, B's own output. All with both forms of L |
| **Expected** | both texts in the client's file, in order |
| **If not** | *fail*, in every case and with both forms of L: L's interface offers this operation, and the contract of an interface does not depend on how it is built. Text in *another* program's file is a violation of isolation as well |
| **Contract of L** | written in its header **before** the test: "writes to the descriptor of the calling program". Otherwise we would create the duty that we test |
| **A real library** | z1 with `gzdopen()`, for a to c. It gives the expectation a ground outside our own code |
| **Cause** | apart from the verdict. A failure says that the guarantee is not met, not whether the C library, the generated code or the way L is built is at fault |
| **Must fail / pass** | an L that writes to its own file instead / the program writes both texts itself |
| **Prediction** | upstream: a holds; b and c hold with a base for each client. With one base: b fails with an error, **c writes into A's output**. deadwood2's line: a to c fail |
| **Reuse** | none; needs L |

**T09. What `exec()` has to close (QA-019)**

| | |
| --- | --- |
| **Situation** | a program has two open files, one marked close-on-exec, and calls `exec()`. The new program asks for both numbers |
| **Cases** | *a:* after `vfork()`. *b:* without. *c:* as a, with the writing end of a pipe marked: the reader has to see the end of data |
| **Expected** | the marked number is closed (`EBADF`), the other is open at the same position. In a the parent's own descriptors are unchanged |
| **Must fail / pass** | the same without the mark: the test has to find the number open / the program closes it itself before `exec()` |
| **Prediction** | a and c hold. **b fails:** the only caller of `__close_on_exec_fdescs()` is the way after `vfork()`, and the copy for the new program takes the marked ones along (`__exec.c`, `__copy_fdarray()`) |
| **Not covered** | a start of the new program that fails: open question of N1b |
| **Reuse** | upstream's `execl2.c` and its slave as pattern |

### Group 3: legitimate behaviour that must not be lost

| | Situation and expectation | Must fail | Limit |
| --- | --- | --- | --- |
| **T10** QA-010 | A sets umask, locale and an exit function, opens a file, runs B in its process; B uses L and changes all of them. Afterwards A's are as before, and its file is usable, *a:* directly; *b:* by an L with a base for each client that A opens only now | B is a function of A instead of a program of its own | R0 and R1 saw another *base* after the nested program, not a visible fault. Case b looks for one. *a* should pass today, *b* is unknown |
| **T11** QA-025, 045 | four pthreads fail in different C functions at once; each reads the error of its own call. A function of L fails; the caller reads that errno | errno passed through one variable that all share | one CPU: the threads yield between failing and reading. deadwood2's line is expected to fail |
| **T12** QA-016 | a program changes the Shell's directory with `CurrentDir()` and a variable with `SetVar()`; the next command sees both | a program that takes both back | protects against a solution that isolates too much |
| **T13** QA-044 | L returns memory, A frees it, and the reverse, 1000 times; contents intact, free memory not less | L frees nothing: the loss must be seen | ***preserve*:** a loss is reported for a decision, no violation. Damage of memory can stay unseen |
| **T14** QA-021, 022 | the child after `vfork()` closes and copies descriptors, then `_exit(7)`; the parent reads 7, its descriptors are unchanged | parent and child are told different numbers | reuse of `heir.c vfork` and upstream's `vfork_context.c`, without its look into bases |

### Group 4: comparison

**T15. A loss that a local improvement brings (R1).** 100 commands, each using a library with its own libpthread (`keyprobe.library`), memory before and after. **No guarantee is judged:** the memory was allocated in a library, and whether QA-007 covers it is open (E3). It is reported as a *difference to the unchanged system*. R1: 0 bytes without the restoration, 528 with it.

**T16. Loss at `Exit()` (R1).** 50 programs that leave by dos.library `Exit()`; memory for each. *No guarantee is judged:* the documentation allows such a loss for the program itself (QA-008). Reported as a difference. R1: 12.8 KB before, 125 KB with the restoration.

**Wrong case of T15 and T16:** programs that lose 512 bytes each; the measurement has to find them.

**What this set does not see of R1.** Its gravest regression is that a program writes its `errno` into memory of somebody else after an unloading. We know it only by looking inside. The old probe (`r1driver expunge`) is run beside the set and reported as a **probe**. *The suite does not cover this yet.*

**Self-check S0.** B alone, without A and L, passes T01 and T02, and an empty run ends in time. If S0 fails, no other result of that system counts.

## 5. What the first comparison has to show

**Predictions, fixed before the first run.** *k*: known from earlier experiments with other programs; *p*: predicted.

| | Upstream | Upstream + R1 | What it would show |
| --- | --- | --- | --- |
| **T01a, T01b** output | fail (*k* inside, *p* here); b can also crash | pass *k* | improvement |
| **T02** rights | fail *k* | pass *k* | improvement |
| **T03a** growth | fail *k* | pass *k* | improvement |
| **T03b** first program | fail *k* | **fail** *k* | insufficiency that stays |
| **T04** foreign file | fail *k* | **fail** *k* | insufficiency that stays |
| **T11** errno of threads | pass *p* | pass *p* | legitimate, kept |
| **T12** Shell | pass *p* | pass *p* | legitimate, kept |
| **T14** `vfork()` | pass *k* in part | pass *k* in part | legitimate, kept |
| **T15** own libpthread | 0 bytes *k* | **528 bytes** *k* | regression |
| **T16** `Exit()` | 12.8 KB *k* | **125 KB** *k* | regression |
| *probe:* errno in foreign memory | no *k* | **yes** *k* | regression, not covered by the suite |

If the set does not show defects, improvements, insufficiencies, regressions *and* kept properties, it is unfit, whatever the single results are.

**Later:** T05 and T06 fail or may fail in both. T07 fails in c without R1, passes with it. T08 fails with one base for all, for a later client. T09 fails in b. T10 a passes. deadwood2's line: T01 passes, T08 and T11 fail, T13 *lost*, by reading.

## 6. Systems and revisions

| | Choice | Why |
| --- | --- | --- |
| **First** | upstream `5e0716c030`, hosted x86_64, one CPU; built C libraries and dos.library on the guest `2026-12-22-d02e9b6ff6-gcc10.5`, compiler of the same pair | all source readings and R1 are from it; the build exists |
| **Second** | the same with [r1/0001](../patches/r1/0001-runcommand-restore-slots.patch), an experiment and no candidate | comparison of section 5 |
| **Third** | current upstream, fixed at that time | **before anything is said about "upstream today"**. `master` is 12 commits ahead (`ffe26671f1`); one of them, `c74bd51a17`, changes the reservation of descriptors, near T06. The gap of T06 itself is not touched by it |
| **Later** | deadwood2's line: the binary release `ABIv11_2026.09` for linux-x86_64 with its SDK, or a build of `90b917a214`, the revision that was read | **no condition for beginning.** The release is older than that revision: the readings must be checked against it. Programs have to be compiled again, and L needs its own description file, since that line has one `crt.library`. Whether the release runs in our environment is untried |

**Equal in everything but the object of comparison.** The first two systems differ in **one file**, `dos.library`, built from the same tree in the same way with and without the patch. Programs, libraries, guest, order and limits are the same files.

**The composition is mixed, and is recorded in full** with each result: kernel, handlers and all other libraries from `d02e9b6ff6`; `posixc`, `stdc`, `stdcio` and `dos.library` from `5e0716c030`.

**Different from the original R1 experiment:** programs are linked with the SDK of `5e0716c030`, including libpthread, which is linked into each program. R1 used the one of `d02e9b6ff6`. The test programs are new as well. **Old and new numbers are therefore not assumed to be comparable;** agreement or difference is reported. PR #2904 is in neither system.

Other targets and more than one CPU follow when the set works here.

## 7. Organisation

```
tests/qualification/
  README.md         purpose, how to run, how to read a result
  expectations.tsv  test, case, catalogue entry, class, expected, controls, runs, limit
  driver/           starts programs; validity record; watcher
  cases/            T01 ... T15, one source each; controls in the same source
  library/          L: one source, a description file for each form and system
  systems/          how a system is put together; no knowledge of it in the tests
  judge.py          logs and files to verdicts
  run.sh            builds, starts guests in parallel, calls the judge
```

- **Not in this folder:** anything that reads slots, addresses of bases or open counts. That stays in `tests/reproducers`, also the waiting library for T06.
- **Expectations are data**, separate from tests and judge. Changing one is a commit of its own, with the reason.
- **`trace.tsv` and the catalogue's coverage** are updated when a test exists, not before.
- Results: `docs/evidence/qualification-1/`, with revision, checksums, commands, logs, expected and observed.
- Guests are overlays on the read-only image, as before; no network, no shared resource. At most four at once.

**Reuse**

| Taken over | From | Changed |
| --- | --- | --- |
| guest, limits, trap detection, manifest | `pthread-keys/run.sh` | system as a parameter |
| starting programs like the Shell | `r1driver.c`, `heir.c` | without looking at slots |
| T02, T04, part of T14 | `heir.c` | comparison with B alone; verdict to the judge |
| T03, T15 | `r1driver.c pool`, `keys`; `keylib` | thresholds fixed |
| library with a description file | `keylib`, `cxxlib` | functions of L |
| **not reused** | verdicts `isolation`, `fd1`, `bindings`, `stable` of R0; "ANOTHER base", "STILL NAMES IT" of R1 | they look inside; they stay probes |

## 8. Order

1. Driver, judge, systems, S0 and **T02** with both controls: one complete way.
2. T01, T03, T04, T11, T12, T14, T15, T16; the probe beside them. Upstream and R1.
3. **Stop. Results to the owner.** Everything below waits.
4. L; T07, T08 with z1, T13, T10; T05, T09; T06 last.
5. Current upstream. deadwood2's line in a stage of its own.

## 9. What this set does not show

- **It selects no architecture.** It contains no test for E3 to E6, where the variants differ, and none for groups of modules, C++, sockets, Workbench start or detached programs.
- **16 tests stand against 105 entries** of the catalogue; mandatory entries that are missing here are listed there.
- It provokes conditions on purpose and says nothing about how often they occur.
- One author wrote expectations, predictions and tests. Controls and the comparison with R1 are the remedy that we have; a second reader of the code before the first run would help.

## 10. Decided with the authorization

Catalogue changed; the contract of the interface decides in T08, not the number of bases; `5e0716c030` first, current upstream afterwards; writing and running the set locally up to the first comparison.

## 11. Changes in the second version

| | Changed | By |
| --- | --- | --- |
| **T03** | divided into growth and first program; no tolerance of 10 %; what the system keeps is measured apart | owner; division and prediction for R1: author |
| **Validity** | situation and provocation separated; a run is no longer invalid because an internal circumstance is missing | owner for T04; made general by the author |
| **T05** | the limit is a parameter of the test | owner |
| **T06** | `fcntl()` as main case; editions of POSIX named; *not reproduced* as a verdict of its own | owner; editions checked by the author |
| **T08** | mandatory for each client and each form; written contract of L; z1; cause apart | owner; contract and cause: author |
| **T16, probe** | added, so that all known regressions of R1 are looked at | author |
| **First comparison** | with T11, T12 and T14, which should pass | owner asked for kept properties; choice by the author |
| **Divergences** | *insufficient evidence* and *inconclusive* as classes | owner |
| **Equal systems** | one file differs; differences from the old R1 recorded | owner |
