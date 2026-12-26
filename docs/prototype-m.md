# M.1: design of the smallest prototype

2026-12-26, **before any code**. **[Results](prototype-m-results.md).** Line name: `5e07+close1+M.1`, on the core of [R.1](prototype-r.md) (patches 0001 to 0006). *An experiment, not a choice of architecture, not a candidate for upstream.* What is not marked *read in the source* is a hypothesis.

## The question

[R.1](prototype-r-results.md) showed what R lacks: a library with one base for all clients has no state of its own. **Can a library have its own files and memory, beside those of the program that calls, without a change of a public function or of the source of programs and libraries?** The [sheet of M](proposals.md#m-by-run-and-module) had left open whether `posixc` can know the module at all.

## What was read in the source

1. **The base through which a call comes is known inside the C library.** Every entry of `posixc` and `stdc` stores it in a slot of the task before the function runs (`AROS_GM_STACKCALL`, `__aros_setoffsettable`). R.1 then prefers the base of the running program; the other one is still there to be asked.
2. **Program and library share one `posixc` base only because the library is loaded while the program's slot is set.** Its `OpenLibrary()` finds the program's base and counts it up.
3. **Loading has one place:** `lddemon` calls `InitResident()` in the task of the opener. A library with one base opens its C libraries there.
4. A library with a base for each client opens them in its own `OpenLib`, written by genmodule.
5. Numbers from 3 on are reserved in `fd.library` for the whole system. Two programs get the same one only by `dup2()` or by inheritance.

## The parts

**M1. A module is loaded as nobody's program.** Around `InitResident()` the loader calls the hooks of the core: the caller's values are put aside, the library opens its C libraries and gets bases *of its own*, the caller's values come back. These bases are marked *module*. They belong to no run, so no end of a run touches them; they go when the library closes them, at unloading. **No relinking.** Libraries of the guest get it too.

**M2. A library with a base for each client.** The same around the opening in its `OpenLib`, with the bases of the module instead of new ones. This is in the code that genmodule writes, so *such a library has to be linked again*.

**M3. Who is meant, by kind of state.** *errno, locale, mask, directory:* the running program, as in R.1. *Memory:* `malloc()` through a module's base takes from the module's pool; a block knows its pool (C5), so anybody can free it. *New descriptors and streams:* the module's, if the call came through a module's base. *A task without a program* (a library's worker): the module's base for everything.

**M4. Numbers of a module** come from a range of their own, from 16384 on, each once in the system. Whoever uses such a number reaches the module's file; below it, the running program's table decides. A program cannot take a number of the range: `dup2()` gives `EBADF`.

**M5. The first three streams of a module** are closed. It was loaded by some program, whose output is not its own.

### Differences from the sheet, stated beforehand

| Sheet | M.1 | Effect |
| --- | --- | --- |
| memory belongs to the pair of run and module | **to the module** | the same while the library is loaded. If it is unloaded before its client ends, results that the client still holds are lost. *T13 and T18 look near it; no test looks at it.* |
| a program says "I go on" | not contained | as R.1 |
| all libraries linked again | only those with a base for each client | |

### What M.1 does not contain

`select()` with a module's number (`fd_set` ends at 64); inheritance of a module's numbers by `vfork()` and `exec()`; memory that `posixc` itself takes for a module's call (`opendir()`, `getcwd(NULL)`): it stays with the running program; a limit on memory that clients forget; libraries in the kickstart; everything that [R.1 does not contain](prototype-r.md#what-the-core-does-not-contain).

## Alternatives that were not taken

| Alternative | Why not here |
| --- | --- |
| The library asks for a base of its own by a new function | new interface, and every library linked again |
| Find the module from the return address | differs by processor; a callback or a link library misleads it |
| No range: a number is looked up at the module first, if the call came through its base | keeps small numbers and `select()`, but takes the wrong file *silently* when a client's number is equal. T29 is this case. It stays the fallback if the range proves too costly |
| Stock libraries unchanged, M only for relinked ones | then T04, T18 and B1 would say nothing about real libraries |

## Points at risk

1. **Loading of C libraries themselves** happens inside the same bracket. `posixc` opens `stdc` while it is loaded.
2. **Stock libraries change their behaviour without knowing it.** A library that writes to `stderr` or `stdout` of the first client writes nowhere. In R.1 it speaks to the running program, *if* it goes through `getoffsettable`; the stream itself is read from the base by code in the module ([S9](composition-review.md)). **This can be a regression, and no test of the suite looks at it.** A test of the core has to.
3. **Constructors of a C++ library** run at loading, with a base that has no program.
4. **Unloading** now closes files and needs DOS, in whatever task frees memory.
5. **The 46 KB of R.1** are the core's. Each module costs further bases, once for each loading.
6. A file opened by a module on one process is used from another. DOS allows it for ordinary files; for a console it was not looked at.

## Predictions

Suite 2.4, against `R.1` (c6c). Written before the code; not altered afterwards. *Not named: no change.*

| Test | R.1 | M.1 | Because of |
| --- | --- | --- | --- |
| T07 *one*: *an, as, bn, bs, cn, cs*, isolation | fail | **pass** | M1, M4 |
| T07 *one*: *a*, continuation | fail | **pass** | M1 |
| T07 *one*: *b, c*, continuation (reported) | lost | **goes on** | M1 |
| T07 *each*: isolation and *a* continuation | fail | **pass** | M2 |
| T07, all | same number | number refused | M4 |
| T27 *m one* (reported) | lost | **intact** | M3 |
| T27 *m each* | no loss seen | intact | M3 |
| T29 | pass | pass | M4; *would fail with the fallback* |
| T08, T17, T20 *l*, T23 *c*, T25 *l* | pass | pass | the client's numbers go to the running program |
| T13 | pass | pass | C5 |
| T03 *b*, T18 | pass | pass, *less sure*: the module's bases are its own, and unloading gives them back | |
| T15 | as today | **more bytes once**, not for each program | M1 |
| T16 | 46 KB | the same | core |
| T01, T02, T04, T10, T19, T25, T26 | as R.1 | the same | |
| T28 | pass | pass | |
| B1 | 130 of 131 | the same; *least sure of all*, risk 2 | |

**What would refute M in this form:** a stock library that worked and does not when it is loaded as nobody's program, for a reason that belongs to the idea; a module that needs the lowest number or `select()` and has no way out; memory that grows with each program although nobody forgets anything.

## Order of work

1. M1 and M5 alone, with core tests: a stock library that is loaded by one program and used by the next; a library that writes to `stdout`; loading, unloading and loading again, 20 times, with free memory compared.
2. M3 for memory. T27 *m one*.
3. M4 with streams. T07 *one*, T29.
4. M2. T07 *each*.
5. Deliberate faults: the mark is missing on one base; the range is not refused to programs; the module's pool is given to the run.
6. Whole suite with five runs and B1 for M.1 only; base and R.1 from their stored results, with a [sample beside it](suite-versions.md#what-has-to-run-again-since-2026-12-26); comparison; report before anything else.
