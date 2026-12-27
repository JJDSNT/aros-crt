# S5: results so far

2026-12-26. Tests: [design and predictions](s5-tests.md). Hosted x86_64, one processor, `5e07+close1` against M.2-b. **Preliminary**: on the prototype, not on a qualified base. Only T31 has run. Evidence: [first runs](evidence/s5/t31-m2-one.txt), [five repeats](evidence/s5/t31-repeats.txt), [crashes](evidence/s5/crashes.txt).

## T31, form *one*

| | Base | M.2-b | As predicted? |
| --- | --- | --- | --- |
| *a* worker, its memory and file | whole, 6 of 6 | whole; then **crash in 2 of 6** when the worker is used or stopped later | **no** for M |
| *a* A's file closed at A's end | **fail** 6 of 6 | pass 6 of 6 | **no**: M was expected to keep it |
| *a* A's memory back while the worker lives | **fail** (about 205 000 bytes more missing than without A's 200 000) | **fail** (about 213 000) | yes |
| *a* B's state | **fail** (errno 77, umask, directory) | pass | yes |
| *b* unloading refused while the worker lives | **fail**: unloaded at once | **fail**, the same | yes (not refused); *no wait and no crash* |
| *c* worker reads A's number after A's end | **fail**: A's text, 6 of 6 | **fail: B's text in 5 of 6, a crash in 1** | **no**: worse than predicted |
| *c2* the same with a copy | A's text; A's file stays in use after the copy is closed | A's text; the library closes it, then A's file is free | **no**: an error was expected |
| *d* job done before A's end | pass | pass | yes |
| *e* B's job for A's worker | **fail**: error | **fail**: error | **no**: A's text was expected |
| *e2* the same with a copy made in B's call | **fail**: `dup()` itself fails | **pass 6 of 6**: B's text, and A's afterwards | was *less sure* |
| *f* function of the program | pass, 1 run | pass, 1 run | *less sure* for both |

*a, c, c2, e, e2:* one first run and five repeats; the first runs of *e* and *e2* had other steps. The rest: one run.

## What it means

**One fault of the prototype explains the most serious results.** A worker keeps a pointer to the base whose table of descriptors it uses (`fd_owner`). When that base is freed, M.2 clears the worker's `run_program` and **not** `fd_owner`. *Read in the code.* Afterwards the pointer leads to freed memory: a crash if it was written over, B's table if B's base came to lie there. Both were seen: the crashes are in `ObtainSemaphore()` in the worker, on a semaphore that is none, and the lock of that table is such a semaphore. *That it is this semaphore is not shown yet;* the repair, or a mark in the freed base, would show it.

It breaks isolation (QA-014, QA-050), so **M.2 as it is does not carry a library with a worker of its own.** By our table: *the prototype fails*; whether the three relations can be kept apart is not decided by this.

**The copy is the first way that worked without a statement.** `dup()` in the client's call gives a number of the library's own, for the library's code makes it. The worker then reaches the right file for A and for B (*e2*), and after A's end (*c2*); the library can give it back. *This is not shown to be ownership in general:* only for files, one kind of library, and it asks the author of the library to know that a copy is needed. A library that passes on the plain number (*e*) fails. `dup()` in the *base* fails or keeps A's file in use, so existing sources would gain nothing there.

**Two living programs never had the same number** above 2, on either system, though *e* tried 20. `fd.library` gives numbers out for the whole system. So *e* ends in an error and not in the wrong file. **Not tested: numbers 0 to 2**, which every program has. A worker that prints for B is the case to look at next.

**Unloading kills the worker.** `libpthread` cancels its threads when its module goes, and waits. Orderly for a worker that waits on a condition; not refused, as the contract asks (U3). A worker that computes would hold up the unloading; *read, not run*.

**A's memory** stays missing while the worker lives, on both. Which part of M.2 holds it is not examined. About 17 000 bytes stay missing at the end on M.2 when a program had used directory, umask and a file, also without a worker (`pass_a`); 0 on the base. **Open.**

## Form *each*: no result

**Every case crashed on both systems, controls included, before any of our code ran.** `libpthread` calls the C library as soon as it is loaded (`__stdc_set_taskexit()`), and a library of this form has no C library until a client opens it. So *such a library with `libpthread` cannot be loaded at all*. This is T33 *m* (QA-058), met by chance, and exists without M. No stock library in the sources combines the two. **Mesa's form is a third one**: `rellib`, but neither `pertaskbase` nor `norootrellibs`. T31 has to be built in that form.

## Corrections of the instrument

- `wrong_b` rested on the refusal it was to check, which neither system gives. It is replaced by `held`: the library is open while unloading is asked for; reported as still there on both.
- `a0` added: *a* without A's disturbance, for the memory. Its line "held free 0" means nothing, there is no such file.
- *e* now tries to reach the same number.

## The stale owner: experiments, before their runs

*Owner, 2026-12-26:* the repair of the pointer must not choose another client's context; an expired reference is not the same as having none; both the crash and the access to another's file have to go, with the library's own things and those legitimately handed over left whole; the end of a client and the work of the worker need an order. **Both are throw-away experiments, no proposal of an implementation.**

| | What it changes | For |
| --- | --- | --- |
| [**s5**](../patches/prototype-m/faults/s5-stale-owner-cleared.patch) | the worker falls back to its own, empty table | to show the *cause*, nothing more |
| [**s5b**](../patches/prototype-m/faults/s5-owner-expires.patch) | the owner becomes *expired*, a state of its own: nothing is found **and nothing can be made**. A lock in the *worker's* base is held around each use of the owner; the end of the client takes it before it changes the owner | the four points above |

**Weaknesses of s5, by reading:** it makes *expired* look like *no context*, so a later `open()` would quietly work in a table that nobody knows. And the code looks the owner up again when it *releases* the lock: if A ends in between, the worker releases a lock that it never took.

**Limits of s5b:** the memory of an entry comes from the owner's pool, outside this lock. Only the table of descriptors is covered, not other things that a thread reaches through its program. One processor; designed for more, not shown there.

New cases:

| | Case | Has to be so |
| --- | --- | --- |
| **T31 *g*** | the worker reads A's number **without a pause** for 3 s; A ends in the middle; B opens many files | A's text, then errors; **never B's**; no crash; own memory whole. Controls: *pass_g*, A stays; *wrong_g*, B's own number |
| **T31 *m*** | A **hands over** a block for good and ends; other memory is written over | the block is whole, the library can free it. Control: *pass_m*, A stays |
| **T31 *p*** | worker of A's time prints to number 1 for A, then for B | B's line is not in A's output; *in B's output, or an error* |

Predictions:

| | Base | M.2-b | s5 | s5b |
| --- | --- | --- | --- | --- |
| *a* | as before | crash in some | no crash | no crash |
| *c*, both reads after A's end | A, then B | B, B | **error, error** | **error, error** |
| *c2* copy | A | A | A | A |
| *g* | A only | B, or a crash | errors; *a crash is possible* | errors, no crash |
| *m* | whole | **not whole:** a program's memory goes with it | the same | the same |
| *p*, for B | A's output or error | *less sure* | error | error |

*If a job for B by B's plain number succeeds in s5b,* a context was chosen by chance, and the experiment has failed. That B's job ends in an error is **right for isolation and still not what QA-050 asks**: it needs a way to say for whom.

## The stale owner: results

Five runs each, *m0* two; [all of them](evidence/s5/t31-owner.txt).

| | Base | M.2-b | s5 | s5b |
| --- | --- | --- | --- | --- |
| *a* | (above) | crash in 2 of 6 | **no crash** | **no crash** |
| *c*, number of A after A's end | A's text | B's text, or a crash | **error** | **error** |
| *c*, a job for B by B's plain number | B's text | B's text | **error** | **error** |
| *c2*, a copy after A's end; *e2* | A's text; `dup()` fails | pass | pass | pass |
| *g* without a pause | A's text only | **A's, B's, other files' and errors** | A's, then errors | A's, then errors |
| *p*, printing for B | B's output | B's output | error | error |
| *own memory, own file* | whole | whole | whole | whole |
| *m*, block handed over, worker lives | whole | whole | whole | whole |
| ***m0*, the same without a worker** | whole | **crash** | not run | **crash** |

**The cause is shown.** With the one pointer changed, crashes and reading of other programs' files are gone, in every run; nothing of the library's own is harmed. *g* had shown the size of it: on M.2-b the worker read not only B's file but others too.

**No other client is chosen by itself:** in s5 and s5b a job for B by B's plain number ends in an error, as predicted. That on M.2-b, and on the base, B's jobs seemed to work was an accident, or contamination.

**s5 and s5b cannot be told apart by these runs.** The weaknesses of s5 are known from reading; the race needs a switch of tasks within a few instructions, and did not happen. *So the order between a client's end and the worker is designed in s5b, not shown.*

**Memory handed over for good is lost** (*m0*), on M as it is and with both experiments. *m* passed only because the living worker kept A's memory from going back, which is the keeping of an ended run's state that the contract does not allow. **I had predicted the loss for *m*, and the pass would have hidden it.** This is not met: E1 and decision D4. It has nothing to do with the owner of descriptors.

*Predicted wrongly:* *m* on M; *p* on M.2-b was left open.

**What is left of S5 a:** nothing here says how a worker is told *for whom* it works (*e*, *p*). A copy made in the client's call does it for files; for output by number 1 it would do as well, *not run*.

## What must not be mixed up in the evaluation at the end of 4B

Owner, 2026-12-26. *No new scope;* four distinctions.

| | Shown | Not shown, or not there |
| --- | --- | --- |
| **Isolation and function** | s5, s5b: a worker does not reach another program's files | **that it can work *for* B.** The clean error protects B and does nothing for B. QA-050 is *not met* by it |
| **Memory handed over** | it survives while a worker lives | that it survives **because of who owns it.** It has to depend on ownership and legitimate users only (E1, E3, D4). *m* passes for a wrong reason; **m and m0 are judged together:** both have to hold, or neither counts |
| **Order between a client's end and its workers** | no failure in five runs of *g* | **the guarantee.** No run is known to have hit the moment. It stays *designed, not shown*, whatever else s5b passes, and is open for more than one processor |
| **F50** | the crash goes without the late flush, 0 of 240; #2940 keeps the flushes of a usual end, and changes the order in one case | **with a library that stays, a right flush is missing** on the base, also with #2940; M.2-b has it ([test](slots-repair.md#f50-a-flush-that-is-right-must-stay)) |

## The rest of S5, G3 and G4

2026-12-26. Predictions: [tests](s5-tests.md). Evidence: [first runs](evidence/s5/rest-first-runs.txt), [T25 *b*](evidence/s5/t25b.txt), [T24 *b*](evidence/s5/t24b.txt), [G3](evidence/s5/g3.txt), [G4](evidence/s5/g4-faults-in-m.txt).

| | Base | M.2-b | s5b | Ends as |
| --- | --- | --- | --- | --- |
| **T25 *b***, ends by `SIGINT`, `abort()`, CTRL-C; 3 runs | lock held, data not written, umask and directory passed on | all four right | all four right | **shown** (G2) |
| **T33 *p***, constructor before `main()`; 2 runs | works; file and memory stay | works, both back | the same | **shown** |
| **T32**, two libraries; 2 runs | right | right | the *worker's* line is missing: error | order and memory **shown**; the worker is the case of T31 *p* |
| **T34**, a thread that computes and never waits | the program does not end | the same | the same | **owner's decision:** POSIX wants the end, AROS has no safe way to stop a task from outside |
| **G3**, library's memory stays; 5 runs, 2 forms | - | 10 of 10 | 10 of 10 | **shown** |
| **G4**, two faults put into M | - | both reported where predicted; without them all pass | - | **shown**: the tests notice |

**T32 on s5b refutes "the same".** The line reaches the file on the base and M.2-b only because the worker still uses the table of whoever started it; there the number happens to mean the same file.

### T24 *b*: a process that opens the C library itself

| | without a CLI | with a CLI |
| --- | --- | --- |
| Base | **crash in 4 of 11** | 0 of 8 |
| M.2-b | **crash in 3 of 10** | 0 of 8 |
| s5b | 0 of 10 | 0 of 8 |

*Not all forms of the test were equal; the forms are named in the evidence.* On the first two systems 7 of 21 against 0 of 16, p = 0.01.

- **Cause, by reading and by the experiment that removes it:** `__init_fd()` takes *every* process without a CLI for a thread and gives it its creator's table of files. Nothing keeps that table. With a CLI the process has its own, and the crash is gone. *Not a hidden symptom:* there is no longer any borrowed table that could be stale.
- **It is in the base**, so M did not bring it in; M.2-b keeps it. That s5b does not crash was **not** predicted, and is not explained. It is no proof that s5b is right: without a CLI the process has no table of its own there either.
- **For the contract:** *thread* must be something that is stated when it is created, and not guessed from a missing CLI. **Not met, and what is missing is described.** It is the same centre as T31: who is responsible for a task.

## Whose is a thread that a library creates

2026-12-26. *Idea and predictions were written before the build and the runs.* The largest unknown of S5: until now it was *possible, not shown* that creator, responsible and beneficiary can be kept apart within M.

**Idea.** `libpthread` is linked into each program and each module. So the code that starts a thread tells whose it is: `lddemon` knows the segments of what it loads. **Experiment** [`w`](../patches/prototype-m/faults/s5-thread-of-a-module.patch), together with s5b, s2, s2p, s3:

- a thread that a module's code created **uses the module's memory**, and the program does not wait for it;
- the client's files are *lent* to it until the client ends (as in s5b);
- a thread of a program: as before.

*No statement by the library is needed.* Creator and responsible coincide here **by default**; on whose behalf it works is still not known to the system (W2), and is settled by a copy in the client's call.

**Predicted**, forms *one* and *mesa*:

| | s5b | w |
| --- | --- | --- |
| *mnone* and *a*: A's memory back at A's end while the worker lives (*wown, wcopy, wgrow*: the 200000 bytes) | **no** | **yes** |
| the worker's own memory after A's end; blocks handed over by ways 1 to 3 | whole | whole |
| *m0* and now **also *m*** (plain block of A's, kept beyond A) | *m* whole for a wrong reason, *m0* lost | **both lost:** the wrong reason is gone |
| *c, c2, e2, g, pc* | error, or the right file | the same |
| A program's own threads: T05, T20, T27, the whole suite | - | no change against M.2-b |

**If A's memory is not back,** something else of A holds it, and the question stays open.

### Results

2026-12-27, three runs of each case, both forms ([evidence](evidence/s5/thread-of-a-module.txt)). **All predictions held.**

| Missing while the worker lives, form *one* | s5b | w |
| --- | --- | --- |
| A left nothing behind (*a0*) | 380 KB | 249 KB |
| A left 200 KB behind (*a*) | 602 KB | **249 KB: A's memory is back** |
| at the end (*a*) | 17 KB | **0** |

- The worker's memory and file, blocks handed over by ways 1 to 3: whole. Files: as in s5b.
- ***m* and *m0* are both lost now**, 3 of 3. The wrong reason for which *m* passed is gone.
- **Whole suite, one run:** [the same verdicts](evidence/s5/w-suite.txt) as [M.2-b](evidence/s5/w-suite-control.txt), 60 lines; one reported number differs, 54 for 52 bytes. *Without the "share" libraries and T08 "a half".*

**What it means.** *Creator, responsible and beneficiary can be kept apart within M*, for threads made with `pthread_create()`:

| | Known by |
| --- | --- |
| creator, and by default the responsible | the code that started the thread. **No statement by the library** |
| beneficiary | nobody but the library. Its way: a copy of the descriptor, made in the client's call |

**Limits.** A task made by `CreateNewProc()` names nobody (L3). A library in the kickstart is not loaded by `lddemon`, so its code is not known. Unloading while a worker lives is still not refused (U1). The segments are found by a search through all modules at each new thread. One processor.

## Next

S5 is closed for stage 4B. What follows from it: [evaluation](evaluation-4b.md).
