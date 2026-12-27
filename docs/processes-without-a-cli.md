# Who lives from the rule for processes without a CLI?

2026-12-27. Second verification that the owner set for [M](contract-decisions.md#2026-12-27-m-confirmed-as-the-direction). A search in sources; F52, P3 of the [pending matters](pending-matters.md).

**The rule today.** When a task opens `posixc.library`, `__init_fd()` gives it its *creator's* table of files if the creator has a base, no `vfork()` or `exec()` is going on, and the task is a plain task or *a process without a CLI*. Meant for threads. Nothing keeps the table ([crash](s5-results.md#t24-b-a-process-that-opens-the-c-library-itself)).

**The rule foreseen.** Only what was created as a thread borrows. Every other process begins with its own standard files.

**The question.** Which program would lose something?

## What was searched

AROS at `5e0716c030` (`workbench`, `rom`, `compiler`, `external`, `developer`, `arch`), the contributions at `3ad0e5cb1`, their patches for SDL 1 to 3 included. All files that name `CreateNewProc()`, `CreateNewProcTags()`, `CreateProc()`, `NewCreateTask()` or `AddTask()`: 253 and 56. Of these, all that open or name a C library, and all that load a program (`NP_Seglist`).

*Not searched:* programs outside these trees; C++ (`std::thread` comes to `pthread_create()`; by knowledge, not read here); a process that opens *another* library, which opens `posixc` for it.

## Result

| Kind | Found | Under the new rule |
| --- | --- | --- |
| **uses the program's own base** and opens none: calls C functions from a second process | nearly all: AHIRecord (`fopen()` in the child), the ABC shell, the test `flock`, Doom, AMP2 and others | **unchanged**: they never come to `__init_fd()`, the files are the program's anyway |
| **takes its library's base over** with `__aros_setoffsettable()` | SDL 1, 2, 3, Regina | unchanged, for the same reason |
| **opens a C library of its own** | `thread.library` (opens `arosc.library`) | **better:** its documentation promises that each thread has *its own* streams, attached to the same place. That is the new rule, and not the present one |
| | the launcher of `vfork()` | has a flag of its own, unchanged |
| | Radicle | has a CLI: own files today already |
| **a whole program started without a CLI** by another program | Directory Opus, Scalos, the Workbench library | **better:** where the starter is a C program with a base, the started program borrows *its* files today and loses them when it ends. *By reading, not run* |
| **relies on the creator's files after opening its own base** | **none found** | - |

**Conclusion.** Nothing in what was searched lives from the present rule, and three kinds are harmed by it or promise the opposite. **The rule may go into the design.** Who wants to share on purpose has two ways today that stay: use the program's base, or `pthread_create()`.

**What stays open:** the last sentence of *Not searched*. A process without a CLI that opens a library *with a base for each client* gets such a table without knowing. Under the new rule it gets files of its own, from its own `Input()` and `Output()`. *No case found that wants the other;* to be watched with real programs in stage 5.

## Tried on the prototype

[`n`](../patches/prototype-m/faults/n-thread-is-stated.patch): only what `pthread_create()` made borrows. Three runs of T24 *b* ([lines](evidence/s5/t24b-stated-thread.txt)):

| | Without a CLI | With a CLI | Wrong case |
| --- | --- | --- | --- |
| Base | **1 of 3 crashes** | 0 of 3 | 3 of 3 |
| prototype without n | 0 of 3 | 0 of 3 | 3 of 3 |
| prototype with n | 0 of 3 | 0 of 3 | 3 of 3 |

**This does not show that n removes the crash:** without n it did not come either. The suite gives the same verdicts with and without n, so nothing was lost. The 20 runs that P3 asks for, and a test that hits the moment on purpose, belong to 4C.
