# Complementary round: T20 to T27, and the baseline B1

2026-12-26. Authorized by the owner after the [coverage review](coverage-review.md). **Expectations, grounds, controls and predictions are fixed here before the code.** An independent review of design, code and controls comes before the first run of a subject. Rules: [first test set](first-test-set.md); [decisions](contract-decisions.md).

Systems: **upstream** and **r1** on the [common base](third-test-set.md#systems), *unchanged*: not the base with a corrected `close()`. No test closes a descriptor that another thread is copying. 5 runs for each case.

## What a result says

| Class | Used for | If the behaviour differs |
| --- | --- | --- |
| **judged** | grounded, mandatory or conditional entries | *fail*: a violation is shown |
| **reported** | *proposed*, assumption or open entries | *differs*: the test can detect it. **No violation** |

Both need working controls: *must pass* does so in every run, *wrong case* is noticed in every run, property by property.

## T20. Threads share the state of their program

QA-026, 028 to 031, 041; the last case QA-043. The program sets, a thread uses or makes, ends and is joined, the program goes on.

| Property | Situation | Expected | Ground |
| --- | --- | --- | --- |
| **descriptor** | thread opens and writes, ends; `main()` writes on | file has both parts | POSIX `pthread_exit()`: process resources are not released |
| **stream** | thread `fopen()`s, ends; `main()` writes and closes | complete | same |
| **stream at exit** | the same, but nobody closes it | complete after the program's end | C99 7.20.4.3 `exit()` flushes all open streams |
| **mask** | `main()`: `umask(077)`; thread creates a file | no rights for group and others | POSIX: one mask for each process |
| **locale** | `main()`: `C.UTF-8`; thread asks | the same | C99 7.11, POSIX `setlocale()` |
| **random** | `main()`: `srand(5)` and 3 numbers; the thread takes the next | the 4th of that sequence | C99 7.20.2: one sequence. No calls at once |
| **handler** | `main()` sets a handler; thread asks | the same | POSIX: actions belong to the process |
| **exit function** | thread calls `atexit()`, ends | runs once, after `main()` has ended | C99 7.20.4.2 |

- *o:* linked in the ordinary way. *r:* with `relbases.o`. Judged each; **QA-041** follows: the two agree.
- *l_one, l_each:* `main()` writes P1, a pthread hands the descriptor to L, which writes, `main()` writes P2.
- **Must pass:** the thread's part called as a function. **Wrong case:** as a function, and it does something else in each property. For *l*: L is not called.
- **Predicted.** *o*, *l*: pass. *r*: descriptor, stream, locale pass (table and memory record are the creator's); **stream at exit, mask, random, handler, exit function fail**, for a thread has a base of its own. Both systems alike.

## T21. What ended threads leave behind

QA-037. 200 threads or tasks one after the other, after 20 for warming up; each uses `malloc()`, `free()`, `snprintf()`, errno. Free memory before and after.

*p:* pthread, with a key and a destructor. *q:* pthread without. *f:* plain process. *t:* plain task. *k:* process with a key. *r:* *q* linked with `relbases.o`.

- **memory:** less than 32 bytes lost for each. Ground: an ended thread owns nothing the program could still reach. **destructor** (*p*): ran 220 times.
- **Must pass:** the same number of threads or tasks of that kind that call no C function. **Wrong case:** each loses 64 bytes by `AllocMem()`.
- **Predicted:** *p, q, f, t* pass. ***k* fails** (measured before, keys of foreign tasks, ISSUE-0006). ***r* fails** (table and opening are never given back).

## T22. Keys and slot numbers used again

QA-038, 060, 087. Programs `keyprobe` and `slotprobe` of ISSUE-0006 and 0007, unchanged; new is the judgement.

| Case | Situation | Expected | Class |
| --- | --- | --- | --- |
| *a* | key deleted and created again while a pthread and `main()` hold values | both read NULL | judged, 038 |
| *b* | library with a key is unloaded and loaded again; a task that had stored a value lives on | reads NULL | judged, 087 |
| *c* | a task called `pthread_self()` in one library; that is unloaded; another library gets the slot number, and the task opens it | the task survives | judged, 087 |

- **Must pass:** *a, b:* a task that stored nothing; *c:* the task's slots are cleared first. **Wrong case:** the value is stored again just before it is read; for *c* no harmless wrong case exists, for a failure is a crash. The probe's *victim* case, with a planted value, stands for it: it must crash.
- **Predicted:** *a, b, c* **fail** on both. *This guards a repair that does not depend on the architecture.*

## T23. The same program several times

QA-074, 102; QA-043 and 045 for the last case; QA-046 reported.

- *p:* three processes run the same file at the same time, each loads it. *n:* three runs nested in one process, each loaded separately.
- Each sets its own **mask, errno, stream, standard output, allocation, `strtok()` position, exit function**, waits until all have done so (*n*: runs the next), and then looks at its own state. Character tables are read before and after.
- *c_one, c_each:* two programs hold L at once and take turns, twice: each hands over its descriptor, and lets L fail.
- **Expected:** each finds its own. Ground: C99 5.1.2, program startup; condition 1. For *c*: QA-043, 045.
- **Must pass:** one program alone. **Wrong case:** before looking, the program does what another would have done.
- **Predicted.** *p*: pass. *n*: **errno fails**, as T10. *c_one*: **the second client's descriptor fails** (T08); *c_each*: pass. r1 as upstream.
- **Not covered:** code made to be shared by several runs. We know no supported way to build a C program so on x86_64. *Recorded as a gap.*

## T24. A program that detaches

QA-069; *b:* QA-014 reported.

*a:* built with `-detach`, started by a Shell script. It sets mask, a file, an exit function; the Shell runs another program with the same acts, then ends; then the program goes on.

- **Properties:** **returns** (the Shell goes on while it works); **works on** (own mask, file complete); **end** (exit function once, at its own end, and its file can be deleted); **other** (the other program finds a clean start and is not disturbed).
- *b:* a program starts a process that outlives it, its code kept in memory; the next command runs; the process sets mask and errno. Reported: the state of the next command.
- **Must pass:** the same, not detached, run by itself. **Wrong case:** it does the others' acts itself, and never ends within the time.
- **Predicted:** *a* passes. *b:* no difference seen, or a crash; unsure.

## T25. Ways of ending

QA-008, 009; QA-004 to 006.

**Clean next program.** A sets mask, locale, errno, handler, directory; allocates. Then B, in the same process, tells what it finds: **mask, errno, locale, handler**.

*e:* A leaves by `Exit()`. *u:* A opens `posixc.library` and never closes it. *s:* A ends by `raise(SIGTERM)`, no handler.

**Effects outside.** *l:* A calls `chdir()`, locks a file, leaves a stream unclosed, uses a library that stays, ends normally. Then: **directory** of the process is as before; **lock**: B gets it at once; **data**: the file is complete; **file**: can be deleted.

- Ground: C99 startup for B; `chdir()` and `flock()` autodocs; C99 `exit()`.
- *A's own losses in* e *are allowed and not judged; the directory in* e *is reported.*
- **Must pass:** B alone; for *l*, A without the library. **Wrong case:** B does A's acts first; for *l*, A is still running.
- **Predicted, upstream:** *e, u*: **mask, errno, locale, handler fail**. *s*: passes. *l*: **directory, lock, data, file fail** (T04, by the same cause). **r1:** *u* passes; *e* passes; *l* fails as upstream: r1 separates the next program, and still ends nothing.

## T26. Unloading while another program runs

QA-011; QA-013 reported.

*a:* A uses a library that stays, ends. B, in the same process, sets its state, causes the unloading, and looks: **mask, errno, locale, stream, allocation, ends**. *d:* another process, in another directory, causes it: **its directory** and **its standard output**, reported.

- **Must pass:** the same without unloading. **Wrong case:** B changes its state itself instead.
- **Predicted, upstream:** *a:* **fails**, state is shared with the base that goes. **r1:** passes (repaired since `latenested`). *d:* directory not disturbed unless A changed its own; A does so here, therefore **differs** on both.

## T27. A library's own memory; callbacks

**Reported only:** QA-053, 101 are assumptions.

- *m_one, m_each:* L allocates for itself while A calls it; A ends; other programs use memory; B, in the same process, asks L for the contents.
- *x_one, x_each:* `exit()` runs two functions. The first uses L, which calls the C library; the second, registered by `on_exit()`, looks at the status it is given.
- *q_one, q_each:* the comparison function of `qsort()` uses L.
- **Must pass:** no end of A; no L in the callback. **Wrong case:** L frees first; the first function calls `exit(9)`; the comparison is reversed.
- **Predicted:** *m*: **differs**, upstream only if the memory is released at A's end, which the retained base prevents: **intact upstream, lost in r1** for *one*. *x*, *q*: no difference.

## P1. `pthread_sigmask()`

QA-100. One call to block a signal, one to ask. **Predicted: -1, ENOSYS.** *Fail* for want of the function.

## B1. Baseline

Upstream's own tests in `crt/stdc`, `crt/posixc`, `library`, `misc/pthread*` at `5e0716c030`, unchanged, one guest for each test, on both systems; repeated 3 times. **Recorded, not judged**: outcome and last lines. Tests that need a person, a network or the host are left out by name. Also a list of vectors and public structures of the three C libraries: names, offsets, sizes. It is the reference for every later change.

## Wrong ideas that have to be caught

From the [review](coverage-review.md#3-would-the-set-unmask-wrong-solutions): state for each worker: T20 *r*. End noticed only by the program's own end code: T25. Run recognised by its code: **not caught** (see the review below). Everything ends when the Shell's call returns: T24. Client's state switched on and not put back: T23 *c*, T27. For each we have to **see a test fail**, by a system or by its wrong case; which of the two is said in the results.

## Changes before the first run of a subject

Only controls have run (twice in the final form, [log](evidence/complement/README.md)). Expectations and predictions above are unchanged.

- **T20 *r*, new case *r0*:** linked with `relbases.o` and *without any thread*, a program lost the stream that it had not closed. So *r* cannot supply its own "must pass". The controls for *r* are those of *o*; *r0* is judged as a subject of its own. **No longer blind there.**
- **T21 *r*:** a thread that calls no C function already lost 33 KB. Its controls are those of *q*. **Not blind either.**
- **T22 *b, c*:** the library was first unloaded by asking for all memory at once. That sometimes stopped the guest, also in a program without threads, early after the start. *Origin not determined; not followed.* Now only the library in question is removed, as in the earlier sets.
- **T22 *c*, wrong case:** `slotprobe victim`, as announced: it crashes in every run. A crash counts as *differs* in this test only, since "the task survives" is what is expected.
- **T25 *s*:** `raise(SIGTERM)` without a handler opens a requester and waits for a person. *s* now leaves by `_exit()`.
- **T25 *l*, wrong case:** A changes the directory without `chdir()`, for that is undone even by `_exit()`.
- **T26 *d*, output:** no wrong case; now a record.
- **T27, wrong cases** do not use L any more. In the first form one of them showed the subject's own defect: after L had been used, `on_exit()` got status 0. **T27 *x* is no longer blind; I now expect it to differ.** The memory is overwritten before it is freed.
- **T23:** character tables are a record, for no wrong case can change them.

## Independent review, before the first run of a subject

Two readers who had written none of it, of two model families, the second technically isolated: [task and reports](evidence/complement/review/task.md) ([1](evidence/complement/review/reader-1.md), [2](evidence/complement/review/reader-2.md)). **Both found faults that would have misled.** Predictions are unchanged, except where a line below says so.

| Found | Answer |
| --- | --- |
| T22 *b* could not fail: libpthread reads the survivor's slot only after another task has stored something | a third task stores first |
| T20 *l*: a failing write by L counted as "did not arise" | now a result |
| T23 *p*: the guest could be shut down while runs 2 and 3 were still ending; undefined arithmetic in a record | first driver ends last; every driver must have ended, in all tests; unsigned |
| T21: a loss below 32 bytes for each thread passed; "destructor" had no controls; wrong results in a thread counted as invalid | limit 8 bytes, below the smallest piece of memory; controls added; new property **work** (*without a wrong case*) |
| T22 *c*: "must pass" was another program path; a time limit counted as a violation; the case could be missed unnoticed | `cross ... clean`; only a crash counts; missed cases are invalid |
| T22 *a, b*: storing not verified, reuse of the number not shown | verified; shown as a record |
| T23 *c*: own state of the clients not examined; errno 0 = 0 passed | own writes between the calls, **own mask**; a real error is required |
| T24 *a*: overlap, end of the Shell and of the process were assumed; errno saved too early; two programs wrote one log | each is waited for and checked |
| T27 *m*: a freed block that nobody overwrites looks intact; the wrong case read freed memory | reads "no loss seen"; the wrong case overwrites without freeing |
| T27 *x, q*: exchanged memory too, which is QA-044; context after `qsort()` not examined | only a failing call; new property **context** |
| Registration by `atexit()` may fail legally | required, else invalid |
| P1 accepted a failed query | requires success. *A later pass of P1 will not show QA-100: a mask common to all threads would pass* |

Answered by a statement, not by code:

- **"A run is recognised by its code" is *not* caught by T23**, for each run loads its own copy. *I withdraw that claim.* It needs code that several runs share, and we know no supported way to build such a C program on x86_64. **Gap, for the owner to accept by name.** Such code cannot be excluded for other targets.
- **T25 *s*:** ending by a signal or break is not covered. Gap.
- **Grounds.** *umask* of the next program: not C99. The mask belongs to the program that set it (`umask()`, POSIX; condition 1); compared with B alone, not with a fixed number. ***rand()* in threads:** AROS documents "one seed value per stdc.library", normally one for each task (`stdc/rand.c`), and C99 knows no threads. POSIX requires no thread safety, but knows one sequence for the process. The expectation stands with that contradiction named. **T22 *b*** is judged by QA-087 alone.
- **T26 *a*:** a crash stays *inconclusive* by the rule, with a record if it happened during the unloading.
- **T27 *m_each*** had no prediction. By the source: loss, for the block belongs to a base that ends with A.
- The wrong cases of T23, T24 and T26 damage the program's *own* state. They show that a difference is seen, not that every way of interference would be.

**Second, short reading** by reader 1, of the changes: two results could still be filed as "did not arise" (T23 *c* and T20 *l* after a failing own write; T24 *a* if the program does not detach); one time limit still counted as a crash (T22 *c*); late crashes in the background were not noticed (all tests). Repaired. And a limit: *`malloc()` takes memory in pieces of 64 KiB, so 200 threads cannot show a small loss.* T21 now runs **5000** threads or tasks of each kind (*r*: 300). **work** became a record.

## After the campaign

T22 *c* and its *must pass* were changed after their first result: the slot that is passed on is now the one that the next library uses second. [Why](qualification-6.md#a-fault-of-ours-found-after-the-campaign). Nothing else was changed.
