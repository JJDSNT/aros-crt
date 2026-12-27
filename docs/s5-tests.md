# S5: tests for code that is nobody's program

2026-12-26, stage 4B. **Design and predictions, before any code of the tests.** Expectations come from the [contract of the life of tasks](task-life-contract.md) (rules in brackets) and the catalogue, not from a system. Subjects: `5e07+close1` and M.2-b, hosted x86_64, one processor. **Results on M.2 are preliminary** until they are repeated on the qualified base (owner, 2026-12-26).

*The question behind all of them:* can three relations be kept apart, **who created** a task, **who is responsible** for it, **on whose behalf** it works now? [What each answer means for M](#what-the-results-mean-for-m).

**Revised before any code, after two rounds of remarks by the owner.** The predictions of the first version stand unchanged; new cases have their own. What was changed: T31 *c* judged by contents, *c2*, *e*, *f* new, T32's unloading, the criterion for M.

## A new library for the tests

`qwork.library`, in the forms *one* (one base for all) and *each* (a base for each client). It has `libpthread` linked in, as Mesa and OpenAL do. Functions: start a worker; give it a job; ask how the last job went; stop the workers. A job is one of: write to the library's own file; check and renew the library's own memory; cause an error and keep `errno`; read from a number that the client gave; compute until told to stop.

The client learns of the end of a job through signals of `exec`, never through the C library, so that the test does not rest on what it tests.

## The cases

| | Case | Scenarios | What has to be so |
| --- | --- | --- | --- |
| **T31 *a*** | **The worker goes on.** A opens the library; it starts a worker, which takes memory and opens a file; A sets umask, directory and its own open file, and ends. Other memory is taken and written over. B gives the worker a job | QA-056, 053, 055; E1, W1, W3, W5 | *worker*: does the job. *memory*, *file*: the library's, whole. **A's end**: A's file is closed and its lock free *while the worker lives*. *A's memory* is back. *B's state* and B's `errno` untouched |
| **T31 *b*** | **Unloading.** Nobody has the library open, the worker lives; unloading is asked for; then the worker is stopped, and it is asked for again | QA-056, 080; U1, U3 | *refused* the first time, *at once* (below one second); the worker works on afterwards; *unloaded* the second time |
| **T31 *c*** | **On behalf of A.** The worker reads from A's number, step by step, through signals. A ends in the middle, without a word. B opens many files, so that low numbers are taken. The worker goes on reading | QA-050; W2, W4, E2 | **judged by what was read:** each file has a text of its own. Before A's end: A's text. Afterwards an *error*. **B's text: isolation broken. A's text: state kept without a right.** That B got the same number is likely, not required; it is recorded, for without it the result says less |
| **T31 *c2*** | as *c*, but during A's call the library makes a copy with `dup()`, and the worker uses that | QA-050, 105; W2b | *three questions apart:* does the copy lead to A's file while A lives? Does it **still after A's end**? Can the library close it afterwards, and is the file free then? **`dup()` alone proves no ownership** |
| **T31 *e*** | **A pool.** The worker was made during A's call. A and B both live; each has a file under the same number, if the system allows. The worker gets a job from A, then one from B, then one from A | QA-050, 046; **W2a** | each job reads *its client's* text. *The case nearest to Mesa, OpenAL and Inference* |
| **T31 *e2*** | the same with a copy made in each client's call | W2a, W2b | the same |
| **T31 *f*** | **A function of the program**, called by the worker while the program lives: it writes to the program's file and takes memory | QA-101; W2c | works with the program's things. *After the client has closed the library, it is not called any more:* the test library forgets it. **Not provoked:** a call after the program is over; it would jump into code that is gone, and shows nothing about the C library |
| **T31 *d*** | as *c*, but the job is finished before A ends | QA-050 | A's file has everything; `errno` of worker and A are apart |
| **T32** | **Two libraries.** `qgroup.library` uses `qwork.library`; the program uses both. A block made by one is freed through the other; both write to one file of the program | QA-051 | same contents; everything is back. **Unloading follows who depends on whom:** `qwork` is *refused* while `qgroup` is there and holds it, *unloaded* once nobody does. A refusal with a reason is right, one without is a failure; so is an unloading while somebody depends on it. Libraries that hold *each other* are QA-065, not this case |
| **T33 *p*** | **Earliest code of a program.** A constructor calls `malloc()`, `open()`, sets `errno`; `main()` uses the results. Before it ran a program that left a library behind | QA-078, 001 | works; belongs to *this* program: after its end the memory is back, the file closed |
| **T33 *l*** | **Constructor of a library**, form *one*: the same while the library is loaded by A. A ends, B uses the results | QA-058 in part, 055; W5 | works for B; umask and directory of A do not matter |
| **T33 *m*** | the same, form *each*: no program is there and the C library is not open yet | QA-058 | *reported only:* what happens. The rule for it is not written |
| **T25 *b*** | **End by a break** (gap G2): the program is waiting; it gets CTRL-C, and also `raise(SIGINT)` with the default action | QA-004 to 009; E1, L1 | the four properties of T25 *l* and *e* |
| **T24 *b*** | exists. A process that opened the C library itself outlives its command. **Now with a verdict** | QA-014; T3 | next command untouched; its memory whole; its call on a file that was not handed over fails cleanly |
| **T34** | a thread that computes, `main()` returns | QA-107 | the program ends within 20 s. **Expected to fail everywhere:** a *red* that stays, so that the limit is not forgotten |

## Controls

| | Must pass | Wrong case, has to be reported |
| --- | --- | --- |
| T31 *a* | the job is done in B's call itself, by a library that A did not use | the worker's block is overwritten before the check; A's end is *looked at* while A still holds its file |
| T31 *b* | no worker was ever started: unloaded the first time | the library says *stopped* without having stopped: the second request must be reported as refused |
| T31 *c* | A does not end; the worker reads to the end | B hands its own number to the worker: B's file is read, and must be reported |
| T32 | one library alone | one block is not given back |
| T33 | the same calls in `main()` | the constructor is left out |
| T25 *b* | the program returns from `main()` | as in T25 today: everything is set again before looking |
| T34 | the thread waits in a loop with a point of cancellation: ends | *the subject itself* on every known system |

**No wrong case may rest on the defect that it is to unmask;** that is how T22 *c* lost its own ([slots](slots-repair.md#first-results)).

## Also to be added, from the open gaps

- **T27 *k*** (G3): check *h1* becomes a case of the suite, both forms, several runs. Wrong case: the block is overwritten.
- **T22 *c***: a wrong case that stores under the *new* number.
- **G4:** faults f1 and f2 of R once in M; T23 *c*, T24 *a* and T27 *q* have to report them.

This is **suite 2.6**. It changes no expectation of 2.5, but gives T24 *b* a verdict, on the ground of the contract.

## Predictions

By reading. *Less sure* is said where it is so.

| | Base | M.2-b |
| --- | --- | --- |
| T31 *a* worker | does it | does it, *less sure* |
| T31 *a* memory, file | whole, *because the library keeps A's state* | whole |
| **T31 *a*, A's end** | fail | **fail:** M closes a program's files only when no thread that entered under it is left, and a library's worker counts as such a thread. This is keeping the state of a run that is over |
| T31 *a*, A's memory | fail | fail, same reason |
| T31 *a*, B's state | fail | pass |
| T31 *b* | not refused; waits in the sweep, *or* crash | the same |
| T31 *c*, before A's end | reads | reads |
| **T31 *c*, after** | reads A's file on, or B's | **reads A's file on:** not B's, but not a clean error either |
| T31 *d* | pass | pass |
| *c2*, copy while A lives | A's text | A's text |
| *c2*, after A's end | A's text, *because the library keeps A's state* | **error**: the copy is made by the library's code, but in A's run; *less sure* |
| **T31 *e*, B's job** | in form *one*: A's text, or whoever loaded the library | **A's text: wrong file.** The worker counts as a thread of A's run |
| T31 *e2*, B's job | *less sure* | *less sure*: B's text if the copy gets a library's number, which leads to one place whoever asks |
| T31 *f* | pass in *each*, *less sure* in *one* | program's file: fails, *less sure* |
| T32 *one* | pass | pass; the brackets nest |
| T32 *each* | *less sure* | *less sure* |
| T33 *p* | pass | pass: `dos` tells the start before the first code |
| T33 *l* | fails in umask and directory | pass for memory and file; umask and directory *less sure* |
| T33 *m* | crash or an error | the same |
| T25 *b* | as *e* and *l* | pass |
| T24 *b* | crash | crash |
| T34 | does not end | does not end |

## What the results mean for M

| Seen | Then |
| --- | --- |
| The prototype fails, and the three relations *can* be kept apart | the design of M is revised |
| It works only if the library **says** something | **an alternative of full value**, not a defeat: weighed with its costs (who has to change, what happens to a library that says nothing, whether a wrong statement is noticed) beside those of the others. The owner decides |
| **No mechanism that exists today** can do it | *an insufficiency of the means, not of M*: what would be needed is described, and whether AROS could offer it |
| A library's thread can go on *only* by keeping the state of a client that is over, or a client reaches another's things and **no conceivable means within M** prevents it | **the direction is open again** |

The last two rows must not be confused. For the last one an *argument* is needed, why nothing within M can help; a failing test is not enough.

## Order

1. T31 in form *one*, then *each*: the largest unknown.
2. T25 *b*, T27 *k*, T22 *c*, G4: close gaps, small.
3. T32, T33, T24 *b*, T34.

Each test first with its controls, then on the base, then on M.2; two runs, five for what decides something.

## Record of the instrument

[tests/s5](../tests/s5/run.sh): `qwork.library`, `t31`, and the script that builds both forms. *Published after its controls had run on the base, before any subject ran on any system.*

- First run of the controls was void: `%ld` reads 32 bits of an argument of `dos.library`. Now `%p`, as in the suite; all numbers in the reports are hexadecimal.
- Controls on the base, form *one*, one run each: `pass_a`, `pass_b`, `pass_c` pass; `wrong_a` is noticed three times over (bytes, A's file not free, state), `wrong_c` by B's text.
- *e*, *e2* and *f* have no control of their own: *e* is judged by contents, as *c* is, and shares its controls.

## The rest of S5: predictions for the prototype with the owner of descriptors repaired

2026-12-26, before the runs ([tests](../tests/s5/run2.sh)); the table above keeps its predictions, this adds **s5b** and what was left out:

| | Base | M.2-b, s5b |
| --- | --- | --- |
| T25 *b* `raise(SIGINT)`, `abort()`, CTRL-C in `sigsuspend()` | as after `return`: lock and data kept, umask and directory passed on | lock free, data written, umask and directory right |
| T33 *p* | constructor's memory and file work; *file not free, memory kept*, for a library stayed before | works; both back |
| T34 | does not end | does not end |
| T32 | same contents, `qwork` refused while `qgroup` holds it, then both go | the same |
| T24 *b* | crash | crash |

*Corrected before the repeat, 2026-12-26 (predictions unchanged):* the first runs of T25 *b* with a signal did not end on any system. `raise()` and `abort()` ask a person to press OK in a requester. The test now answers it. Its first form did not put the replaced function back when `abort()` ran no exit functions, so that form counts for nothing.

### T24 *b*, the process that opens the C library itself, before the runs

The old T24 *b* uses the bases of the *program* after its end, which the contract does not promise (T3). The subject of S5 opens its own ([test](../tests/s5/ends.c), `spawn`, `next`). **Predicted.** *Base:* it works, for its base is the one of the program that stays; it writes into the ended program's file, which is not free. *M.2-b, s5b:* own file, mask and memory work, the next command is untouched, the ended program's number gives an error and its file is free. *Less sure on M.2-b,* where a worker of a library kept a pointer to a base that is gone.

**The controls on the base refuted the first prediction:** the process crashes there. By the place (`AllocPooled()` with no pool) and by reading, `__init_fd()` lets *every* process without a CLI use the table of its creator, also one that is no thread, and nothing keeps that table. **New prediction, before the runs:** with a CLI (*cli*) the process has a table of its own, and works on all systems; the ended program's number is an error for it. If it crashes as well, the cause is another. Without a CLI: crash on the base and M.2-b; on s5b a clean error in place of its *own* file too, for its table was its creator's.

**First runs count for nothing:** without a CLI it crashed in some and seemed to work in others on the same system, for memory that was given back keeps its contents until somebody takes it; and the program's number 3 was used again by the process for its own file. Now the next command takes and overwrites small blocks, and the program's file has number 40. *Predictions stay*, except s5b without a CLI: it crashes too, for the change clears the pointer only in bases of threads.

### G3 and G4, before the runs

- **G3** (a library's own memory stays when its client has ended and the library has not): check *h1*, five runs for each form of the library. **Predicted:** M.2-b and s5b whole in all.
- **G4** (faults put into M on purpose; [fault 1](../patches/prototype-m/faults/g4-r-fault-1.patch), [fault 2](../patches/prototype-m/faults/g4-r-fault-2.patch), the same as in R.1). **Predicted:** fault 1 is reported by T23 *c*, in both forms; fault 2 by T24 *a* and T27 *q*. M.2-b without a fault: T23 *c* and T24 *a* pass.

**Results and corrections:** [s5-results.md](s5-results.md). The predictions above stay as they were.
