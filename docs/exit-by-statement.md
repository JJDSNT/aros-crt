# The end by `Exit()`, told by the startup code

2026-12-28. An experiment on the small build ([rule Q in the CRT](rule-q-in-the-crt.md)), branch `exit-statement`; `small-q` and part 2 stay as they were. **Test build, no proposal. Hosted x86_64, one CPU.** *Design and predictions were written before any run.*

**Question.** A program that leaves by `Exit()` leaves the libraries open that its startup code had opened (F72). Part 2 finds out by return addresses which these were. Can the startup code *say* it, as [proposed](what-binaries-cost-us.md#the-end-after-exit-f72-f84), without harm where it matters: libraries that were declared and not opened, a start that fails, order, nested programs, threads that go on?

## Limits set by the owner

- The freedom to change the binary interface is no need to change it. Public interfaces are kept where that brings no artificial complexity.
- A clean refusal protects against incompatibility that has been shown. It is no excuse for introducing one.
- The earlier implementation stays as reference; all invariants and criteria stay. **Less code is no aim of its own.** The small form is not presumed to be the final one.

## Design

| | |
| --- | --- |
| **When** | in `CallEntry()` of `dos`, at the place to which `Exit()` comes back. *That place is reached by `Exit()` only,* so nobody has to find out whether a program was left. It runs on the program's own stack, for `RunCommand()` and for processes |
| **Record** | in the frame of that `CallEntry()`. No memory is asked for, so nothing can be refused; a nested program has its own |
| **Statement** | the startup code puts one function there *before* it opens the first library, and takes it back when it comes to its own end |
| **What the function does** | closes by the list from which the libraries were opened. A library that is not open has no base there |
| **Order** | that of the list, as at an ordinary end: `posixc`, `stdcio`, `stdc` (read in a linked program) |
| **Before that** | a new set of functions, `LEFT`. `posixc`'s startup code puts back the two bases that it had exchanged. `libpthread` says *no* while a thread lives; then nothing is closed |
| **Not run** | destructors, exit functions, the set `EXIT`: `Exit()` skips them. Text in buffers is not written, as in part 2 |
| **Not done** | if the program took its code away from its caller (`cli_Module`) |

**Found while designing: a statement of data only would be wrong.** At its start a program puts its own `stdc` and `stdcio` into the base of `posixc`. If nobody puts them back, `posixc` closes the *program's* bases as its own, and they are closed twice. Part 2 never met this, since there all three are the same base. *So the simple form has a duty that the other had removed.*

**Interfaces.** Three private functions are added at the end of `task.resource`. No public function, vector, structure or register changes. A new program on an old system finds that they are missing and behaves as today; an old program on the new system says nothing and behaves as today. **So no refusal is needed.**

## Predictions

| | Case | Expected |
| --- | --- | --- |
| **E1** | `left` with an ordinary program, 16 times: in the Shell, as a process, from Workbench, nested by `SystemTags()` | no base stays. What remains is F82 (32 bytes each) and F83, as in part 2 |
| **E2** | the same program *not* linked again | as on the small build without this: 4 `stdc`, 2 `stdcio`, 1 `posixc` each; nothing crashes |
| **E3** | the new program on the *unchanged* system | as an old one there |
| **E4** | what the program opened by its own call | stays |
| **E5** | declared, optional and not there; declared and closed by the program itself | the others are closed once, nothing twice |
| **E6** | memory fails at the *n*-th request of the start, for every *n* | the same remains with `Exit()` as with an ordinary end |
| **E7** | a constructor calls `Exit()`; an exit function calls `Exit()` | closed, once |
| **E8** | a program runs another that leaves; then goes on with files, memory, `errno`; then leaves itself | nothing of the outer one is touched |
| **E9** | a thread works on after `Exit()` | it works on, nothing is closed. *Without the "no" of `libpthread`: damage* |
| **E10** | a thread that has ended before | closed |
| **E11** | `keep`: code that stays, an heir | as unchanged |
| **E12** | text in buffers | not written, files closed |
| **E13** | a tool in front of `OpenLibrary()` that calls on (F84) | closed all the same |
| **E14** | the whole suite | as the small build: programs of the suite are not linked again |

**What would refute the form:** E5 to E10 wrong for a reason that needs a list of openings in the system.

## Results

[Output](evidence/part-2/step-5-exit.txt), one run for each case.

| | |
| --- | --- |
| **E1** | as predicted: no base stays. 32 bytes each (F82), from Workbench 338 (F82, F83) |
| **E2, E3** | as predicted |
| **E4** | 3 `stdc`, 1 `stdcio`, 1 `posixc` for each program: its own openings |
| **E5, E7, E8, E11, E12** | as predicted. A library that must be there and is not: refused with a message, nothing left |
| **E6** | **first wrong: a crash at the 9th request,** with an ordinary end too. [F104](../AI_context/findings.md), a fault of AROS. Mended in genmodule: 152 cases each for `end` and `leave`, no base left |
| **E9** | **the first form was not enough,** though its test passed: the Shell unloads the code all the same, and nothing ever came back. [Who leaves last](who-leaves-last.md) |
| **E10** | closed; a thread that has ended leaves about 50 bytes for each program, in part 2 about 1000 |
| **E13** | 0 bytes: F84 does not arise |
| **E14** | whole suite: every verdict as on the small build before, also with the second form of [who leaves last](who-leaves-last.md#the-code-without-the-shells-conventions). *So it sees nothing of all this* |

**F104, the crash at the start.** When a library that has a base for each task is opened, the base's address is written into a word of the task. That can need memory. The code written by genmodule did not look whether it had succeeded; and if the opening failed later, the word went on naming a base that was freed. *Unchanged AROS crashes in the same place in a process that is new, at its 9th request, part 2 at the 12th.* In a Shell it goes well there, as the room exists already. **We had first taken it for a regression of the small build, and our first repair, of one of the two words, changed nothing.**

## What follows, and what not

- **What was declared and what is open are told apart by the program's own list,** with no return address and no request for memory. *Shown on one CPU.*
- The statement has a duty that part 2 had not: to undo the exchange of bases in `posixc`.
- **Not covered:** `RemTask()` and a crash (all stays, as before); a process made with `CreateNewProc()` that uses the program's bases, *in part 2 neither*; two processes in one segment that is not pure; programs of `relbases.c` (F81); `CallEntry()` of m68k. Nothing on several CPUs, m68k, AArch64.
- **Origin not determined:** 16 to 50 bytes for each program beyond F82, when `exits` leaves (50) or its threads end after it (80 to 84).
