# Contract of the life of tasks: proposal

2026-12-26. Decision D6 of the [passage to stage 4](contract-decisions.md#passage-to-stage-4-owner-2026-12-26). **For deliberation; nothing here is in force, and no test of S5 is run before the owner has decided.** It says what is owed, not how it is done. Based on the [principles](ownership-principles.md), E1, E2 and E7, and the catalogue.

## Words

- **Run:** a program from the moment `dos.library` enters its code until it is over. A command of a Shell is a run; so is a program in a process of its own. *Being in the same task does not make two runs one.*
- **Belongs to:** each task that uses the C library belongs to *one* run or to *one* library. That decides whose memory, files and settings it works with. `errno` is always the task's own.
- **Known task:** the C library has been told of it or has seen it enter: pthreads, and tasks that opened the C library themselves. *A plain task that only borrows the program's bases is not known.*

## The rules

| | Rule | Ground | Scenarios |
| --- | --- | --- | --- |
| **L1** | A run ends when `main()` returns, or by `exit()`, `_exit()`, `Exit()`, `abort()` or a break. Whichever way, *what the run owned comes back, and the next run finds nothing of it* | C 5.1.2.2.3, 7.20.4; QA-001 to 007 | T16, T25 |
| **L2** | **Order:** no new thread; threads end; exit functions, *only for `return` and `exit()`*; streams written, *the same*; files closed; memory last. What acts outside (locks, directory, output) ends at that moment | C 7.20.4.3 and 7.20.4.4; principle 5 | T25 |
| **L3** | **A pthread belongs to whoever created it:** the run, or the library whose code called `pthread_create()` | principle 2; `libpthread` is linked into each module, so it is known there | QA-027, 056 |
| **L4** | **End of a run with threads left.** They are cancelled. A thread that waits *through a function of the C library or of pthread* is woken. The run waits for them, *and none is removed by force*. No state is taken from under a thread that lives | POSIX: threads end with the process. Removing a task by force leaves its locks held | QA-036; T05, F28 |
| **L5** | **A process or task that the program started itself** (`CreateNewProc()`) works with the program's things while the program runs. The program should wait for it | QA-034 | T23 |
| **L6** | **If such a task lives longer and is known:** the run's memory stays until it has ended. Files, locks and settings end with `main()`, as in L2; its calls then fail cleanly. *If it is not known, nothing is owed to it* | ending too early destroys, too late wastes; E2 | QA-014, 070; T24 *b* |
| **L7** | **Documented detaching hands the run on** (`detach.c`): the run is over when the second process is over, files included | documented interface; principle 2 | QA-069; T24 *a* |
| **L8** | **A task of a library** works with the library's things, whoever's call created it, and goes on when that client ends. It may use a client's things only during a call that hands them over | principle 6; Mesa, OpenAL, Inference | QA-050, 053, 056 |
| **L9** | **A library ends its own tasks before it can be unloaded.** While a pthread of it lives, unloading is *refused*, not waited for | code must not go while it runs; nobody may wait during a sweep (A6) | QA-056, 080 |
| **L10** | **Exceptional end of one task.** `RemTask()` on a thread: the run must still be able to end (F29), and nothing is freed twice. What this task alone knew may stay until the run ends | QA-037 | none yet |
| **L11** | **A task that has crashed and is suspended** has not ended. Its run's things stay. *Others are not disturbed* | nothing says that it is over | - |
| **L12** | **Always, and before every rule above:** a run that is over never changes the state of a later one. *Harm that a task does by using memory it no longer has is outside* | E1, E7; QA-001, 014 | T24 *b* |

## What this changes

| | Today | By this contract |
| --- | --- | --- |
| blocked thread at the end (T05) | the program never ends | ends |
| plain process after its command (T24 *b*) | crash, or works in the next command's state | memory valid, files closed, no effect on the next |
| library's thread after the first client (S5) | works on the state of whoever loaded the library | works on the library's |
| library unloaded while its threads live | waits in the sweep | refused |

## Four questions for the owner

| | Question | Recommendation | Against it |
| --- | --- | --- | --- |
| **Q1** | A thread that *computes* and never reaches a point where it can be cancelled: does the program wait for ever? | **Yes.** It is the program's fault, it is visible, and force is worse | POSIX ends it. A limit in time would have to do something at its end, and there is nothing safe to do |
| **Q2** | L6: keep the *memory* for a known task that lives longer? | **Yes** | memory stays as long as the task; the alternative "all ends with `main()`" is simpler and hits programs that work today by luck |
| **Q3** | A task that a library starts with `CreateNewProc()`: the creator cannot be seen, the call looks like the program's | **the library has to say so**, by a means still to be designed; without it the task is the program's | a silent mistake is possible in old libraries |
| **Q4** | L9: a library whose threads never end cannot be unloaded | **accept**, it is measurable, and the library's author can end them | today such a library is unloaded after a wait |

## What it does not say

How a run or a library is recognised; what a constructor of a library may do (to be asked in S5); what a group of libraries is (QA-067); `chdir()` and `setenv()` between threads (QA-032, 033); `exec()`.
