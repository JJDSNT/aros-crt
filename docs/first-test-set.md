# The first set of executable tests: design

Date: 2026-12-25. For the project owner's authorization. **Design only: nothing here was written as code or run.** It turns [catalogue](qualification/catalogue.md), [decisions](contract-decisions.md) and earlier experiments into tests that can be implemented. Rules for verdicts: [suite](qualification-suite.md#3-rules-for-a-verdict) and [method](architectural-tdd.md), unchanged.

## 1. In short

- **15 tests and a self-check**, in four groups: known failures, open questions on the present system, legitimate behaviour, and one comparison taken from R1.
- **13 judge a guarantee. T13 and T15 do not**, and neither do parts of T07 and T08, because their expectation is an assumption or open. They report.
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
| **T07** | a library's own file: isolation and continuity | E1, QA-054 | E1 mandatory; after the client's end *open* | predicted: own file works; one case fails |
| **T08** | a library uses its client's descriptor | QA-043, E1 | mandatory; one form *open* | predicted: works for the first client; a later one reaches the wrong file |
| **T09** | `exec()` closes what it has to close | QA-019 | mandatory | predicted: right after `vfork()`, wrong without it |
| **T10** | a program finds its own state after a nested one | QA-010 | mandatory | known inside; visible effect unknown |
| **T11** | each thread has its own errno; a caller sees a library's | QA-025, 045 | mandatory | predicted: holds |
| **T12** | what a program changes in the Shell on purpose stays | QA-016 | mandatory | unknown |
| **T13** | memory passes between program and library | QA-044 | *preserve* | predicted: holds for the loading program |
| **T14** | `vfork()` and `_exit()` | QA-021, 022 | mandatory | known: holds in part |
| **T15** | loss for each command in a library with its own libpthread | R1 | *comparison* | known: 0 bytes; with R1: 528 |

**R0's central scenario** is T01 with T02 and T03. **The reference to R1** is the whole of group 1 with T15 (section 5).

### Two entries proposed for the catalogue

Not added yet; to be approved with this design:

- **from E1:** *a library's own open file stays usable, and leads to no other file, while the program during whose call it was opened still runs.* Mandatory.
- **precision of QA-019:** a descriptor marked close-on-exec is closed in the new program. The entry speaks of "closed and open descriptors" and does not name the mark.

## 3. Common to all tests

**Parts**

| | |
| --- | --- |
| **Driver** | no C library of its own; starts programs in one process as the Shell does, with equal stacks (as in `r1driver.c`, `heir.c`), or in another process |
| **Programs A, B** | ordinary C, linked against the system under test. Results are reported through dos.library, never through the C library, which may be the damaged part |
| **Library L** | small, ours, in two forms: *one base for all* (as freetype2) and *one for each client* (as z1). Functions: open, write to and close a file of its own; write to a given number; create a file; return and take memory; fail with a known errno |
| **Judge** | on the host. Reads logs and files, compares with the expectation, knows nothing of slots or bases |

**Validity.** A test counts only if its situation arose. The driver records this apart from the result: did the library stay loaded; did both programs get the same task and stack; was the number really taken; was the handle's memory reused. Not arisen: *invalid*, for whatever system. **The validity record may look at such conditions of the environment; the verdict may not use them.**

**Verdicts**

| | |
| --- | --- |
| **pass** | the situation arose in every run and the expectation held |
| **fail** | it arose and a run differs. One run suffices; the number is reported |
| **invalid** | it did not arise |
| **inconclusive** | crash, trap or time limit of unknown origin; the control failed; results vary without explanation |
| **reported** | no guarantee is judged |

- **Red** is a *fail* of a *grounded, mandatory* expectation in a test whose two controls worked. Nothing else.
- **One passing test is not Green.** Green belongs to the whole of the applicable guarantees.
- A crash is a *fail* only where its way from the violated expectation is shown.

**Controls.** Each test needs one case in which it **must report a failure** and one in which it **must pass**. If either does not behave so, all results of the test are *inconclusive*. For group 3, which should pass today, the failing control is a wrong consumer or library. *Limit:* that shows that the test sees the wrong effect, not that it would find every fault of a C library behind it. Where deadwood2's line really differs, it becomes the better control.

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
| **Situation** | ten programs in one process; each allocates 1 MiB with `malloc()` and does not free it. The first uses L. Free memory is read after each |
| **Expected** | from the third program on, missing memory grows by less than 10 % of what each one left |
| **May vary** | a constant part for the library that stays, including what the *first* program left: that is reported apart, since it is open whether the first program's memory may stay so long |
| **Must fail / pass** | present upstream: 1058 KiB for each (R0, 20 of 20) / the same without L: no growth (R1, `poolnone`) |
| **Scope** | only memory that the *programs* allocate. What a library allocates is E3, open |
| **Reuse** | R0 `growth-*`, `r1driver pool` |

**T04. Unloading and foreign files (QA-012)**

| | |
| --- | --- |
| **Situation** | A writes to its output and uses L; A ends; its output is closed. The driver opens another file and leaves five bytes in the buffer. L is unloaded |
| **Expected** | the five bytes reach the disk only when the driver closes or flushes |
| **Valid if** | the new file got the memory of the old handle; otherwise *invalid* |
| **Must fail / pass** | present upstream (15 of 15 runs) / without L |
| **Reuse** | `heir.c`, mode `flush` |

### Group 2: questions on the present system

**T05. A program ends although its thread is blocked (QA-036)**

| | |
| --- | --- |
| **Situation** | a pthread waits; `main()` returns. *a:* in `read()` on an empty pipe whose writing end the program itself holds. *b:* on a mutex that the main thread holds. *c:* on a condition |
| **Expected** | the program returns within 10 s. A file that `main()` had open can be deleted afterwards |
| **May vary** | how the thread ends, and whether its cleanup functions run |
| **Must fail / pass** | a program whose `main()` never returns: the watcher has to report it / the same program with threads that have ended |
| **Prediction** | a and b do not end, c does (`__pthread_Exit_Func()`; c is handled in the source) |
| **Ground** | POSIX, return from `main()`, for the program's *own pthreads*. Plain AROS processes are not included; E2 forbids to deduce that |
| **Limit** | here reaching the limit *is* the result. The watcher is another process, so that a stuck program can be told from a stuck system |
| **Reuse** | upstream's `pthreadcondexit.c` for c; the rest new |

**T06. Copying a number while it is closed (QA-081)**

| | |
| --- | --- |
| **Situation** | thread 1 repeats: copy number *n* to a high fixed number with `dup2()`, write a mark through it. Thread 2 repeats: open file F as *n*; close *n*; free a lower number; open file G, which takes the lower one; write; close |
| **Expected** | each mark that was written successfully is in **F**. None is in G. `dup2()` may fail with `EBADF` |
| **Why this form** | *n* never means G. So a mark in G cannot be a legitimate order of events. Rounds in which G got *n* are left out and counted |
| **Ground** | POSIX.1-2024, 2.9.7: `close()`, `dup2()`, `open()`, `write()` are atomic to each other on files. **`dup()` is not in that list**, so the test uses `dup2()`; my earlier example with `dup()` was weaker |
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
| **If not** | text in *another* program's file: *fail* in every form (isolation). An error or nothing written: *fail* for L with a base for each client and in case a; for b and c with *one* base *reported*, since the ground of QA-043 are ported libraries that have a base for each client. **Whether it extends to the other form is to be decided**, before the run |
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

**Self-check S0.** B alone, without A and L, passes T01 and T02, and an empty run ends in time. If S0 fails, no other result of that system counts.

## 5. What the set has to be able to tell apart

| | Upstream | Upstream + R1 restoration | deadwood2's line |
| --- | --- | --- | --- |
| T01, T02, T03 | **fail**, known | pass, known by the R0 and R1 probes | pass, read for T01; T02 and T03 not judged before |
| T04 | **fail**, known | **fail**, known (5 of 5) | not judged |
| T05, T06 | *fail / possible*, predicted | the same, not touched by R1 | not read |
| T07 | fail in c, predicted | c passes, predicted | pass, read |
| T08 | fail in c with one base, predicted | the same, predicted | **fail**, read |
| T09 | fail in b, predicted | the same, predicted | descriptors handed on; the mark not read |
| T10 | a passes, b unknown | pass, predicted | partly, read |
| T11 | pass, read | pass | **fail**, read |
| T12, T14 | unknown, in part known | the same | not read |
| T13 | pass for the loading program, read | the same | *lost*, read |
| T15 | 0, known | **528 bytes**, known | does not apply |

- **R1 shows the use of the whole set.** By T01 to T03 alone it would look like the solution. T04 stays, and T15 is new. A test set that did not show this would be unfit.
- **Upstream and deadwood2's line** should fail in opposite places: T01 to T03 against T08 and T11.
- **The table holds predictions and knowledge, no wanted results.** It is fixed before the first run. A deviation is examined in both directions: wrong reading, wrong test, or wrong expectation.

## 6. Systems and revisions

| | Choice | Why |
| --- | --- | --- |
| **First** | upstream `5e0716c030`, hosted x86_64, one CPU; built C libraries and dos.library on the guest `2026-12-22-d02e9b6ff6-gcc10.5`, compiler of the same pair | all source readings and R1 are from it; the build exists |
| **Second** | the same with [r1/0001](../patches/r1/0001-runcommand-restore-slots.patch), an experiment and no candidate | comparison of section 5 |
| **Third** | current upstream, fixed at that time | **before anything is said about "upstream today"**. `master` is 12 commits ahead (`ffe26671f1`); one of them, `c74bd51a17`, changes the reservation of descriptors, near T06. The gap of T06 itself is not touched by it |
| **Later** | deadwood2's line: the binary release `ABIv11_2026.09` for linux-x86_64 with its SDK, or a build of `90b917a214`, the revision that was read | **no condition for beginning.** The release is older than that revision: the readings must be checked against it. Programs have to be compiled again, and L needs its own description file, since that line has one `crt.library`. Whether the release runs in our environment is untried |

The guest is a mixture of two revisions. That was good enough for R1 and is recorded with each result. PR #2904 is not part of any of these systems.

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

## 8. Order of implementation

1. Driver, judge, system description, S0, and **T02** with both controls: the smallest complete way through everything.
2. T01, T03, T04; then the same on the R1 system. **Stop and look:** does the set tell upstream from R1 as section 5 says? If not, repair the tests first.
3. L; T07, T08, T13; T10 b.
4. T05, T09, T14; T11, T12, T10 a; T15.
5. T06 last: the most work for the least certain result.
6. Current upstream. Then a report. deadwood2's line separately.

**Done with this stage when** each test has a result with both controls, or a named reason why not; the table of section 5 is compared with what was seen; and nothing is claimed beyond the systems that ran.

## 9. What this set does not show

- **It selects no architecture.** It contains no test for E3 to E6, where the variants differ, and none for groups of modules, C++, sockets, Workbench start or detached programs.
- **15 tests stand against 104 entries** of the catalogue; mandatory entries that are missing here are listed there.
- It provokes conditions on purpose and says nothing about how often they occur.
- One author wrote expectations, predictions and tests. Controls and the comparison with R1 are the remedy that we have; a second reader of the code before the first run would help.

## 10. To be decided with the authorization

| | Question | Suggestion |
| --- | --- | --- |
| **1** | The two proposed entries (section 2) | adopt both |
| **2** | T08 with one base for all: is it a guarantee that a *later* client's descriptor works? | not yet; judge only isolation, report the rest |
| **3** | First system: `5e0716c030`, then current upstream | yes |
| **4** | Permission to write **and run** the set locally, steps 1 to 6, without deadwood2's line | needed for the next stage |
