# S5: tests for code that is nobody's program

2026-12-26, stage 4B. **Design and predictions, before any code of the tests.** Expectations come from the [contract of the life of tasks](task-life-contract.md) (rules in brackets) and the catalogue, not from a system. Subjects: `5e07+close1` and M.2-b, hosted x86_64, one processor. **Results on M.2 are preliminary** until they are repeated on the qualified base (owner, 2026-12-26).

*The question behind all of them:* is there **one rule**, sayable in a sentence, by which the C library knows for whom code acts that no program is running? If not, the direction is open again.

## A new library for the tests

`qwork.library`, in the forms *one* (one base for all) and *each* (a base for each client). It has `libpthread` linked in, as Mesa and OpenAL do. Functions: start a worker; give it a job; ask how the last job went; stop the workers. A job is one of: write to the library's own file; check and renew the library's own memory; cause an error and keep `errno`; read from a number that the client gave; compute until told to stop.

The client learns of the end of a job through signals of `exec`, never through the C library, so that the test does not rest on what it tests.

## The cases

| | Case | Scenarios | What has to be so |
| --- | --- | --- | --- |
| **T31 *a*** | **The worker goes on.** A opens the library; it starts a worker, which takes memory and opens a file; A sets umask, directory and its own open file, and ends. Other memory is taken and written over. B gives the worker a job | QA-056, 053, 055; E1, W1, W3, W5 | *worker*: does the job. *memory*, *file*: the library's, whole. **A's end**: A's file is closed and its lock free *while the worker lives*. *A's memory* is back. *B's state* and B's `errno` untouched |
| **T31 *b*** | **Unloading.** Nobody has the library open, the worker lives; unloading is asked for; then the worker is stopped, and it is asked for again | QA-056, 080; U1, U3 | *refused* the first time, *at once* (below one second); the worker works on afterwards; *unloaded* the second time |
| **T31 *c*** | **On behalf of A.** The worker reads from A's number, step by step, through signals. A ends in the middle, without a word. B opens a file, which gets the same number. The worker goes on reading | QA-050; W2, W4, E2 | before A's end: reads A's file. Afterwards: **a clean error; never B's file**. Memory that A handed over is still whole. The worker lives and does B's job |
| **T31 *d*** | as *c*, but the job is finished before A ends | QA-050 | A's file has everything; `errno` of worker and A are apart |
| **T32** | **Two libraries.** `qgroup.library` uses `qwork.library`; the program uses both. A block made by one is freed through the other; both write to one file of the program | QA-051 | same contents; everything is back; both can be unloaded, in either order |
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
| T32 *one* | pass | pass; the brackets nest |
| T32 *each* | *less sure* | *less sure* |
| T33 *p* | pass | pass: `dos` tells the start before the first code |
| T33 *l* | fails in umask and directory | pass for memory and file; umask and directory *less sure* |
| T33 *m* | crash or an error | the same |
| T25 *b* | as *e* and *l* | pass |
| T24 *b* | crash | crash |
| T34 | does not end | does not end |

**What would end the direction:** that a worker cannot be told from a program's thread although `libpthread` knows the module it is part of. **What only shows a fault of the prototype:** T31 *a, c* as predicted, for there the module is not *asked*, though it could be.

## Order

1. T31 in form *one*, then *each*: the largest unknown.
2. T25 *b*, T27 *k*, T22 *c*, G4: close gaps, small.
3. T32, T33, T24 *b*, T34.

Each test first with its controls, then on the base, then on M.2; two runs, five for what decides something.
