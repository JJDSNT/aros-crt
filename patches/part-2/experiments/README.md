# Test builds of step 5

**Experiments. None is a candidate, none is in a base, none is qualified.** Hosted x86_64, one CPU only. Derived from AROS, under its licence.

| Patch | Applies to | What | Result |
| --- | --- | --- | --- |
| `identity-form-c.diff` | part 2 (`5e0716c030` with `../../part-1` and `..`) | identity and ends as a lower part, the account above it, a trial client in `bsdsocket` | [page](../../../docs/identity-in-aros.md) |
| `run-notice.diff` | **unchanged** `5e0716c030` | alternative E: a number for each run and `TNA_RUNENDS` in the existing hooks, a trial client in `bsdsocket` | [the same page](../../../docs/identity-in-aros.md#3-what-taskresource-has-already) |
| `small-q.diff` | **unchanged** `5e0716c030`; contains `one-mechanism.diff` | rule Q kept by `stdc` alone, one memory for each module's number | [page](../../../docs/rule-q-in-the-crt.md) |
| `exit-statement.diff` | `small-q.diff` | the startup code says what is to be closed after `Exit()`; `libpthread` counts who is in the code, `dos` lowers the count; F104 in genmodule | [page](../../../docs/exit-by-statement.md), [threads](../../../docs/who-leaves-last.md) |
| `loader-keeps.diff` | `exit-statement.diff` | what a library gave stays, after the library, for the program that had loaded it; `stdc` alone | [page](../../../docs/memory-after-a-library.md) |
| `small-memory.diff` | `loader-keeps.diff` | a library's memory without a pool, as in M.2, and late if there is no memory at the opening; a task's words put aside in a frame | [page](../../../docs/form-of-the-memory.md) |
| `synthesis.diff` | `small-memory.diff` | how long a C memory lives is decided by a core of its own, checked outside AROS; who is a holder is a parameter (`OPENERS`); a block can also stay for the one in whose name it was asked for (`MADE`) | [page](../../../docs/convergence.md#4-a-synthesis-tried) |
| `slice.diff` | **unchanged** `5e0716c030`; contains its own form of `posixc-close-race.patch` | the state of the C library by two finders; `vfork()` and `libpthread` say for whom they work | [page](../../../docs/slice.md) |
| `slice-2.diff` | `slice.diff` on **unchanged** `5e0716c030`; brings `bases/5e07-posixc-0.57.patch` itself, do not apply that before | in a library's call each thing is asked for by itself: [slice 2](../../../docs/slice-2.md). Only `posixc` |
| `slice-3.diff` | `slice-2.diff` | who holds what a library or a child of `vfork()` has left behind, chosen at run time: [slice 3](../../../docs/slice-3.md). `stdc`, and one correction in `posixc` (place and object). Now with [the child in the memory of its program](../../../docs/transfer-and-loans.md), and [`realloc()` that keeps the right, and the end of a loan](../../../docs/rights-before-mechanisms.md) |
| `evolution.diff` | `slice-4.diff` | stage A5, step 1: a module states that it makes an opening; `posixc` keeps that with the base and the number. genmodule, `task.resource`, `posixc`; libraries have to be linked again. *Experiment, not accepted* | [page](../../../docs/a5-first-steps.md) |
| `stream-asks.diff` | `slice-4.diff` | stage A5, [trial with streams](../../../docs/a-stream-says-whose-it-is.md): a stream is asked who opened it. `posixc` only. *Candidate, hosted x86_64 with one CPU; fails where the address of an ended opener is used again* |
| `slice-4.diff` | `slice-3.diff` | how a program, its threads and its loans end: [slice 4](../../../docs/slice-4.md), and [how a library ends](../../../docs/slice-4-libraries.md). `dos`, `task.resource`, `libpthread`, `posixc`; programs have to be linked again. `lddemon` has to be built again as well |
| `last-use.diff` | `slice-4.diff` | stage A5, [the last use of a run](../../../docs/last-use-in-aros.md): told once, by a place for each who works; ring, or search with `PLACES_SEARCH`. *Experiment, both compared with Slice 4; hosted x86_64, one CPU; no choice made* | [page](../../../docs/last-use-in-aros.md) |
| `openings.diff` | `last-use.diff` | stage A5, step 2, [who has opened what](../../../docs/who-opened-what.md): kept by `lddemon`, one question. *Experiment; hosted x86_64, one CPU; short of H6 and H8 until step 6* | [page](../../../docs/who-opened-what.md) |
| `f109-notice.diff` | **unchanged** `5e0716c030` | only says what a thread gets instead of its packet (F109). *No correction* | [page](../../../docs/slice.md#76-the-thread-that-stops-now-and-then-f109) |
| `layer-small.diff` | parts 1 and 2 with `0007` | M.2's form of memory in the ownership layer, for an equal comparison | [page](../../../docs/convergence.md#1-equal-conditions) |
| `remtask-window.diff` | **unchanged** `5e0716c030`, pc-x86_64-smp | shows the cause of F105: a time made longer, and the missing word; without its second part it hangs. *No correction* | [page](../../../docs/what-only-exec-knows.md#5-f105-remtask-can-wait-for-ever) |
| `one-mechanism.diff` | **unchanged** `5e0716c030`; contains `run-notice.diff` without its client in `bsdsocket` | the hooks called outside the lock; genmodule, `malloc()` and `lddemon` use the number of the run | [page](../../../docs/one-mechanism.md) |
| `rule-q.diff` | part 2; since taken over as [`0007`](../0007-a-loaded-library-keeps-one-memory.patch) | one memory for each loading of a library; it gets it back when it opens the C library again | [page](../../../docs/closing-the-crt.md#rule-q-run) |

Programs: [`sockrun`, `hookdead`, `qgrow`, `qrace`, `growth`](../../../tests/part-2).
