# Evidence for the second round

Observations only. What they mean for a scenario is yours to decide. Counts are "times seen / runs". Unless stated: hosted x86_64, **one CPU**, test programs that provoke a condition on purpose, so the counts say nothing about how often it occurs. No SMP, m68k or native run. **Missing evidence is not evidence of absence.** The amount of evidence differs: A was tested, B was not; for B there are only reports by its maintainers.

## Model A

`E-A1`, `E-A3` to `E-A6` and `E-A9` with C libraries of the revision given. `E-A2`, `E-A7`, `E-A8` and `E-A10` with revisions a few days older (`d02e9b6ff6`, `8ccf1f6826`) of the parts concerned.

| | Observation |
| --- | --- |
| **E-A1** | One command of a Shell opens a library (freetype2, expat) that stays loaded. A later command of that Shell received the posixc base of the ended command: 50/50. The same without any resident library, when the earlier program left by `Exit()` or never closed: 30/30. Without a library that stays and with ordinary end: 0/80 |
| **E-A2** | In such later programs descriptor 1 held the ended program's file handle (1123 of 1123); in programs with a base of their own it was their `Output()` (2442 of 2442). Runs with the wrong handle sometimes lost output, crashed or hung |
| **E-A3** | A umask of 077 set by the earlier program was found by the later one, 2/2, and a file that it created had those permissions, 2/2; without a library that stays 0/5. With posixc libraries of a revision some days older the umask was also found, 2/2, but the file had ordinary permissions, 0/3 |
| **E-A4** | When the library was unloaded later, buffers of a file that somebody else had meanwhile opened under the same address were written early: 2/2 and 15/15; with the older posixc 0/3 |
| **E-A5** | A program that runs another one in its own process, which uses a library that stays: afterwards a C library opened by the *caller* got another base than the caller's own, 15/15. The caller's calls through its own base were not reported as failing |
| **E-A6** | Memory that commands did not free stayed until the library was unloaded, and came back then. Without such a library it came back at once |
| **E-A7** | Thread keys: a key created after another was deleted reads the old key's value, 3/3. After a library had been unloaded and loaded again, a task that had lived on read its value from the first load, 3/3, or crashed, 3/3; without a reload 0/3 |
| **E-A8** | A C++ library built with GCC 10.5 aborted on an exception thrown and caught inside it, until it registered its unwind tables itself |
| **E-A9** | `vfork()`, output in the child and `_exit()` without `exec()`: works 5/5. With the older libraries: trap at address 0, 1/1 |
| **E-A10** | One posixc base used by two processes: each `getenv()` read the caller's variable, but both results were in the same buffer |
| **E-A11** | Not tested by us: pipes after `vfork()` and `exec()`, errno of plain tasks, streams of workers, failures while opening, programs that detach, children that outlive a parent, expunge of the C libraries themselves with all users gone |

## Model B, reports of its maintainers

| | Report |
| --- | --- |
| **E-B1** | "Standard streams are not initialized in the context of first opener ... When the opener is gone, streams become invalid. Visible as crash in GLExcess demo the second time it is run." A special function for Mesa and Nouveau was added; it is called a workaround that needs a proper solution (2026-07) |
| **E-B2** | `gcc -pipe`: the compiler opened a library which opened its own C library. The assembler waited for ever for the end of the pipe. Corrected in 2026-12 by copying descriptors only to the program's base |
| **E-B3** | Two threads of a browser received the same descriptor from `open()`/`opendir()`. Corrected in 2024-08 with a semaphore |
| **E-B4** | The line is in daily use with large programs (compiler, browser). This shows that ordinary use works, not which scenario holds |

## The cases with trees of their own: what their maintainers corrected afterwards

| | Report |
| --- | --- |
| **HO-1** | "Not returning TRUE stops library expunge and leave library in half-removed state." Two functions were changed to return a value |
| **HO-2** | "This can happen in C++ when there is a global object which creates a static object in its constructor ... before [the start code] had a chance to run and create" the program context. A second list was added |
| **HO-3** | "create detached pthread and not join it -> this leaves entry in threads array with task field set ... create another pthread and have it get the exec task address same as in step 1 ... will not have a clear" table. "Guaranteed on 64-bit AROS due to how process structure is allocated". A check of `finished` was added |
| **HO-4** | "a race condition can cause child task to free the fake CrtBase before parent has a chance to run fflush()". Seen as a crash in a test. The flush was moved to the child |

## The pairs

| | Observation |
| --- | --- |
| **pair-1** | left is the later one. No experiment of ours compares them |
| **pair-2** | left is the later one. E-A3, E-A4 and E-A9 compare libraries from before and after this change |
| **pair-3** | right is the later one; see E-B2 |
