# Two real libraries on M: one with state of its own, one with workers

2026-12-27. Experiment 2 of 2, authorized by the owner after [stage 4B](evaluation-4b.md) (point E, and B). *Interfaces read, and predictions written, before any run.* Until now no real library had reached [state 3](real-libraries.md): *the mechanism mattered in it.*

## Which, and why these

| | `egl.library` | `zstd.library` |
| --- | --- | --- |
| **What** | Mesa 26.3 `libEGL`, as AROS builds it | zstd 1.6.0, with the AROS interface file |
| **Changed for this** | **nothing:** the stock file of the build | built with zstd's own option `ZSTD_MULTITHREAD` and `libpthread`, which AROS leaves out; no line of source changed |
| **State of its own** | one list of displays for all clients, from `calloc()`; an `atexit()` function | none that is global |
| **Workers** | none started in these tests | a pool of threads *for each context*, started inside a client's call |
| **Form** | *one* | a base for each client, with a root base (as Mesa) |

*Not taken:* OpenAL and Inference. Both open the C library in a process of their own, a workaround that hides what is to be seen, and need C++. *Limit:* two libraries, one of them with an option that AROS does not use today.

## What the interfaces themselves ask for

Read in the headers and sources, for the owner's condition that legitimate transfer and sharing be preserved.

| Interface | What it says | Rule of the contract |
| --- | --- | --- |
| `eglGetDisplay()` | the same display for everybody who asks for the same screen: **shared**, the library's | the library's own memory; system |
| `eglGetPlatformDisplay()` with a client's descriptor | the specification makes the library **copy it in the call**, *"since we'll need it past the call"* | W2b, the copy; exactly what M needs |
| `eglDebugMessageControlKHR()` | the library **keeps a function of the client**, for all, until another is set | W2c. *Nobody tells the library that the client has ended* |
| `atexit()` in AROS's EGL | replaced by the port: runs when the library goes, *"library data is shared"*, says its comment | U1. The port had to build by hand what M gives |
| `ZSTD_createCDict()`, `_loadDictionary()` | **copies** the dictionary | the library's own |
| `ZSTD_createDDict_byReference()`, `_refPrefix()`, `_refCDict()` | **lent:** *"must outlive"*, said each time | the client's duty; contract |
| workers of zstd | input is copied into the library's buffers, output is copied out in the client's call | workers touch the library's memory only |

**No interface was found here that hands over a plain block of the client's.** Two more that do not need way 4 of [memory](memory-handed-over.md#ways); it is no proof that none exists.

## Tests

| | Steps | Has to be so |
| --- | --- | --- |
| **E1** | A asks for the display, forgets 200 KB, ends; memory is written over; B asks | the same display, usable |
| **E2** | free memory after A's end, library loaded | A's 200 KB back |
| **E3** | the library is unloaded after both | its exit function runs, no crash, memory back |
| **E4** | B initializes the display, makes a context, ends without tidying; C does it again | works. *Whether a driver runs in this guest is not known; if the base cannot, no result* |
| **E5** | A sets a debug function and ends; B makes an error | *no interface can make this right;* recorded without a verdict |
| **Z1** | A and B each compress and unpack 4 MB with 2 workers, tidy up | right; memory back |
| **Z2** | A gives work to the workers and **ends without waiting or tidying** | A ends in bounded time |
| **Z3** | B uses the library after Z2 | right |
| **Z4** | A makes a dictionary object and hands it to B by its address; A ends | B packs and unpacks with it |
| **Z5** | the library is unloaded after Z2 | workers end, memory back, no wait under `Forbid()` |

## Predictions

| | Base | M.2-b | u (*all changes*) |
| --- | --- | --- | --- |
| E1 | same display, whole, *because A's memory is kept* | whole | **whole** |
| E2 | **not back** | back | **back** |
| E3 | no crash, *less sure* | back | **back** |
| E5 | calls code that is gone | the same | the same |
| Z1 | right | right | right |
| Z2 | **A does not end** | **A does not end** | **ends** |
| Z3, Z4 | not reached; Z4 whole | the same; Z4 *lost if the library is unloaded meanwhile*, else whole | **right** |
| Z5 | - | - | **memory back** |

## After the first run: a worker of `zstd` cannot start at all

*Written after one run of base and u, before any correction was tried.* **The predictions for Z1 were wrong, on every system, the base too.** The first worker crashes on entering, in `setjmp()`, before any code of zstd runs.

**Cause.** In a library with a base for each client, a call to the C library finds its base through a slot of the *running task* (`__aros_getoffsettable()`). A call through the library's vector sets it. A new thread came through no vector, so its slot is empty. `libpthread` calls `setjmp()` in the thread before anything else, so not even the library can help itself. It is the family [*a task is given its owner by hand*](workaround-patterns.md) (FreeType, Regina, SDL), in a form that no hand can reach. T31 met it as *"form each: no result"*, and that was not followed up. **M as it stands does nothing about it.**

*Second fact:* `pthread.h` of AROS brings `BYTE`, a signed type, and so clashes with zstd's own. The test goes round it with a header; no source of zstd was changed.

**Two ways to correct it, in `libpthread` only,** for that is linked into each module and so can see the module's own slot:

| | The thread gets | Expected |
| --- | --- | --- |
| **p** | the base of the *client* whose call created it (what SDL does by hand) | Z1 right. **Z2: crash or damage,** for that base is freed when A closes the library, and the worker still uses it |
| **r** | the library's *own* base, the root | Z1 right, Z2 to Z5 right. It fits the contract: a thread that a library makes is the library's |

*Limit of r, known beforehand:* a library that keeps a client's data **in the client's base** would not find it from the worker. It has to hand it over, as any argument.

**E1 to E3 and E5 are run with GL switched off** (`SetEnv SYS/GL none`), for Mesa's 25 MB library takes more than a minute to load here. *Since 2026-12-29: that was our test system; from the upper file layer it loads in seconds ([slice 2](slice-2.md#74-mesa-itself)).* `egl.library` is unchanged and allows for it.

## Three more cases, written before they were run

In Z2 and Z4 **A itself had loaded the library.** On the base the library then holds A's C library for good, and so A's memory with it. That hides what is to be seen.

| | Steps | Base, with *r* | u, with *r* |
| --- | --- | --- | --- |
| **Z6** | *another program* loads the library and ends; A gives work and leaves; much memory is written over; B works | **crash or damage:** the context is in A's memory, which goes with A | right |
| **Z7** | the same, with the dictionary of Z4 | **wrong or a crash** | right |
| **Z8** | Z2 five times over in one guest | the same memory each time | the same each time. *Seen in Z2: 256 bytes less after unloading on u, 0 on the base and M.2-b; whether once or each time is the question* |

**Z6 and Z7, first form: the condition was not met, so no result.** All was right on the base too. A probe in the library showed why: the test driver starts all programs in one process, and the C library of the base tells programs apart by *task and return address*. Both were equal, so A was taken for the program that had loaded the library, and shared its memory. The same can happen to commands of one Shell. **Z6p and Z7p** are the same steps with the loader in a process of its own; the predictions stay as they are.

## Results

2026-12-27, hosted x86_64, one processor. Test: [tests/real](../tests/real/run.sh). Evidence: [EGL](evidence/real-libraries/egl.txt); zstd with the loader [in the same process](evidence/real-libraries/zstd-loader-in-the-same-process.txt) and [in its own](evidence/real-libraries/zstd-loader-in-its-own-process.txt).

### `egl.library`, unchanged file

One run each.

| | Base | M.2-b | u |
| --- | --- | --- | --- |
| **E1**, the same display for B | yes | yes | yes |
| **E2**, held after A, *the loaded library included* | 613 KB | 408 KB | 347 KB |
| **E3**, unloaded: memory back | all | all | all |
| **E4**, with a driver | **no result:** Mesa did not finish loading in 7 minutes, base and u | - | no result |
| **E5** | the function is called after A's end, on all systems. *B is the same program and was loaded to the same place, so it was B's copy that answered.* Without that chance it is a call into nothing | | |

**The first real library in which M mattered (state 3):** A's 200 KB come back, and the display stays. The difference between base and M.2-b is 205 KB.

### `zstd.library`, with workers

| | Base | M.2-b | u |
| --- | --- | --- | --- |
| **Z1** as the system is | **crash** | not run | **crash** |
| Z2 with **p**, the client's base | **crash** | not run | **crash** |
| Z1 with **r**, the library's base | right, 3 of 3 | right, 1 of 1 | right, 3 of 3 |
| Z2, Z3 with r, *A had loaded the library* | right, 3 of 3 | right, 1 of 1 | right, 3 of 3 |
| Z5: waits under `Forbid()` while a worker lives | 2 | 2 | **0** |
| Z8, five rounds | nothing lost | nothing lost | nothing lost |
| **Z6p**, *another program had loaded it*; A leaves its workers | **crash, 3 of 3** | right, 8 of 8 | **right, 8 of 8** |
| **Z7p**, a dictionary from A to B | **destroyed, crash, 3 of 3** | right, 4 of 4 | **right, 4 of 4** |

*The last two rows are those with both corrections in `libpthread`.* **This is the plainest result so far for the reason of M:** a real library that keeps an object for another client loses it on the base and keeps it on M, *without a change of its source*.

**Predictions that were wrong:** Z1 (a crash was not foreseen); Z2 on the base and M.2-b (*"A does not end"*; it ends, for the threads are the library's `libpthread`'s and not the program's); Z6 and Z7 in their first form (see above).

### A second defect in `libpthread`: thread 0 of a library is its loader

With r only, **unloading waited for ever** in about half the runs of Z6p on M.2-b and u. On M.2-b the whole run stopped, for the wait is under `Forbid()`; on u only the unloading process.

- `libpthread` finds the calling thread by the address of its task. Place 0 is *the main thread*: the task that ran the start code. **In a library that is the program that loaded it.**
- When that program has ended, a new worker can get a task *at the same address*. It then takes itself for thread 0, does not see that it was cancelled, and sleeps on.
- **Shown:** in 4 of 7 runs it got stuck, *in all four* both addresses were equal. With place 0 left empty in a library: 0 of 20 stuck; then 24 of 24 good ends with the clean patch.
- *It also means* that such a worker has thread 0's storage and identity. Not tested.

It is once more the finding this project began with: **a library is bound to whoever loaded it.**

Both corrections are one [patch](../patches/prototype-m/faults/t-base-of-a-thread.patch) of `libpthread`, an experiment. They do not need M, and *alone they do not help*: the base still crashes in Z6p and Z7p. The library's base is told by a file of the test; the generated start of a module would have to do it. m68k and *weak symbols* in other compilers: not tested.

## What these libraries need

| Need | Found in | M |
| --- | --- | --- |
| an object of the library's, kept or shared beyond a client | the display, zstd's contexts and dictionaries | **given by the system** |
| workers that outlive the client | zstd | given, *with the correction of `libpthread`* |
| lent memory | zstd, *"must outlive"* | the client's duty, as everywhere |
| memory handed over | neither. `libpng` does it, and asks for memory from *its own* `png_malloc()` ([read](memory-handed-over.md), not run) | fits |
| a descriptor kept | EGL copies it in the call (a platform not built for AROS; read) | fits; it is the rule of the contract |
| a client's function kept | EGL's debug function | **only the contract.** There is no call by which the client says that it leaves |

**No library was found that keeps a client's plain block beyond the client.** So there is still no reason for a call that declares it; [the condition](contract-decisions.md) that legitimate transfer be preserved is met in the cases read. *Three libraries are no proof.*

**Limits.** Two libraries; `zstd` with an option that AROS leaves out; EGL without a driver and with one run; no C++; one processor.
