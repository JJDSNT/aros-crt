# Who leaves last? Threads that outlive their program

2026-12-28, asked by the owner: **keep apart the end of the main execution and the end of the use of its resources.** Can `libpthread` itself answer for that time, without a shared account of ownership and without taking over duties of others? *Neither the need for a common infrastructure nor its needlessness is presumed.* Test build on branch `exit-statement`, no proposal. *Design, model and predictions were written before the runs of L1 to L5; the first form had been run before.*

## Three uses, not one

A program leaves by `Exit()`; a thread goes on. It still uses three things, and they are not known to the same component:

| What is still used | Who can answer for it | By what |
| --- | --- | --- |
| **the libraries** that the startup code opened | **`libpthread`:** it makes the threads and hears of their end | a count of its own: the program and its threads |
| **the code** and its data | whoever unloads it: the Shell, or `dos` for a process. *They can be told* | conventions that exist: `cli_Module` emptied, as on classic AmigaOS; `pr_SegList` of the last process, which `dos` unloads after the process has ended |
| **the last instruction** in that code | **nobody inside it.** Who says "I am gone" is still there while saying it | **only the caller,** that is `dos`, once the code has returned |

## Design

- `libpthread` counts who is in the program's code: the main part and each thread it makes.
- At `Exit()` with threads alive it takes the code away from the Shell, and nothing is closed. **Nobody waits.**
- **`dos` lowers the count,** when the main part or a thread has come back to it. *One word in the record that `CallEntry()` has in its frame anyway:* where to count down, and what to do at zero. `dos` knows neither threads nor libraries nor owners.
- Whoever was last closes the libraries, by the startup code's own list, and gives the code to its own process to be unloaded.
- The ordinary end waits for the threads, as today; now until `dos` has them back, and not only until they *say* that they have finished.

## Predictions

| | Case | Expected |
| --- | --- | --- |
| **L1** | the Shell runs the program, a thread goes on 2 s after `Exit()`, memory that is free is overwritten | new: the thread's work is right. Unchanged AROS and part 2, both linked with *their own* `libpthread`: the code is unloaded under it, damage |
| **L2** | the same, but the code is kept by whoever ran it | unchanged: right, all stays open. Part 2: damage, since `dos` closes at `Exit()` without asking for threads |
| **L3** | after the last thread | new: no base stays, the code is back. Repeated, no growth but F82 |
| **L4** | thread ended and joined before; ordinary end with threads; no threads | as before |
| **L5** | started as a process and from Workbench | as in the Shell |

## Results

[Runs](evidence/part-2/step-5-exit.txt), [model](evidence/part-2/step-5-last-model.txt).

| | Unchanged | Part 2, linked with its own `libpthread` | **Count in `libpthread`, lowered by `dos`** |
| --- | --- | --- | --- |
| **L1** run by the Shell | right once, **crash the second time** | **crash** | **right,** 3 of 3 |
| **L2** code kept by the caller | right; 4, 2 and 1 bases stay | **crash:** the libraries were closed at `Exit()` | **right, no base stays** |
| **L3** after the last thread | what was opened stays for good | - | bases, code and memory back, but for about 80 bytes |
| **L4** ended before; ordinary end | as before | as before; 1000 bytes each | as before; 53 bytes |
| **L5** process, Workbench | *not run* | *not run* | **right** |
| 80 programs, 4 threads each ending around `Exit()` | *not run* | *not run* | right, no base stays |

**Part 2 on equal terms does worse than unchanged AROS here.** *Its owner is held by the thread, so the fact is known; but `dos` closes by the program's end.* By reading, it could be mended by hanging the closing on the last holder. **The code would still go under the thread,** so it needs the second and third line of the first table as well.

**The model,** all orders of steps with up to 4 threads, one order of memory for all:

| Form | |
| --- | --- |
| close at `Exit()` without asking (part 2) | libraries and code go under the thread |
| `libpthread` says no, no more (our first form) | code goes under the thread; libraries stay for good |
| `libpthread` counts and lowers the count itself | **code goes under the last steps** of the main part or of a thread |
| **it counts, `dos` lowers** | no bad state; code and libraries back in every end |

## Answer

- **For the libraries: yes, `libpthread` can answer by itself.** No ownership, no common account.
- **For the code: with conventions that exist.** Its duty is only to say that the code is still in use; unloading stays with the Shell and `dos`.
- **One guarantee can not be had from inside:** *nobody runs in this code any more.* Only the caller can say it. **This is the whole common infrastructure that the case needs:** a word in a private record of `dos`. *It says nothing for or against an account for other purposes.*

**H7.** At `Exit()` nobody waits and no semaphore is asked for: one atomic step. The last one closes files and libraries, which may wait, *in its own time,* as at an ordinary end.

## Limits

- **A caller of `RunCommand()` that keeps the code** and unloads it when the call comes back can not be told. Then the code goes under the thread, *as today.* A resident command keeps its code as long as nobody removes it: its count of users is lowered too early.
- Only threads of `libpthread`. A thread that is removed, crashes, or calls `Exit()` itself is never counted down: all stays. *Nothing goes too early.*
- An ordinary end now waits until `dos` has the threads back. A library with threads that is unloaded can so wait a little longer; *not tried under `Forbid()`.*
- **One CPU.** The model assumes that all CPUs see one order of steps; the code uses atomic operations for that. *Not run.*
