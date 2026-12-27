# Closing a library's files without waiting under `Forbid()`

2026-12-27. Experiment 1 of 2, authorized by the owner after [stage 4B](evaluation-4b.md) (point A). *Written before the code and the runs.* **Throw-away, no proposal of an implementation.**

## The question

M falls if a library's files cannot be closed by somebody who may wait. What has to hold together:

1. Nobody waits under `Forbid()` because a library is unloaded.
2. **What the library wrote arrives**, also what it had not flushed: `fclose()` at the end, a buffer of its own (`setvbuf()`), a last line written by a destructor.
3. The next copy of the library finds the files complete.
4. Everything comes back: memory, code, numbers.
5. Libraries that hold nothing go at once, as today. A low-memory handler lives by that.

## What happens today, by reading

`RemLibrary()`, `CloseLibrary()` and the low-memory handler of `lddemon` call the library's expunge function under `Forbid()`. It closes the C library, that closes files, and `Close()` waits for the file system. *The base does this as well*, when a library with one base for all has a file open. Two dangers:

- **`Forbid()` is broken** for the time of waiting: whoever relied on it is wrong.
- **A file system can wait for itself.** If the task that unloads is the one that serves the file, it sends itself a message and waits for the answer for ever. A file system that needs memory and starts the low-memory handler is in this place.

## Alternatives

| | | |
| --- | --- | --- |
| **a** | only the C library's bases are closed later, by another process | *rejected:* the library's memory and code go first. A stream may use a buffer *inside the library* (`setvbuf()`), and its last data would come from memory that is gone. Destructors still wait |
| **b** | refuse, close the files in the background, unload at the next attempt | *rejected:* in between somebody may open the library, and it has lost its files |
| **c** | **take the library out of the list at once; a process that may wait does all the rest**, in the usual order | **tried here.** No library has to be linked again; `lddemon` only |
| d | the library's author closes everything before | a rule for the contract, cannot be enforced; `mown` shows how easily it is forgotten |

**Of c in detail:** a C library is asked whether the module holds files or has threads. If not, everything is as today. If yes, the library moves to a list of `lddemon`, where nobody finds it, and a process of its own calls the expunge function *without* `Forbid()` and unloads the code. If the library refuses, it goes back into the public list. **Who opens a library of the same name meanwhile waits** until the old copy is gone.

*Prices known beforehand:* one more process with its stack; memory of such a library is back a little later, so an allocation that needed it can fail; a file system that itself opens *the same* library while its files are being closed would wait for ever.

## Tests

`muse`, form *one* and *each*. Every `Wait()` of the unloading task under `Forbid()` is counted, by a replaced vector.

| | Test | Has to be so |
| --- | --- | --- |
| **U-w** | unload while the library has a stream open with unflushed data | no wait under `Forbid()` |
| **U-f** | the same with a buffer of the library's own, static and from `malloc()`; a destructor adds a line | the file is complete |
| **U-n** | unload, and open again at once: the new copy reads the file | complete, 25 of 25 |
| **U-h** | the file lies on a small file system of the test's own; *its* task unloads the library | the file system goes on, the data arrive |
| **U-m** | unloading by the low-memory handler | gone, file complete |
| **U-l** | 25 rounds | memory back as before the change |
| **U-t** | T31 *b*: a thread of the library lives | ended in order, no wait under `Forbid()` |

## Predictions

| | Base | M (*w*) | c |
| --- | --- | --- | --- |
| U-w, waits | more than 0 | more than 0 | **0** |
| U-f | complete, *less sure for the static buffer* | complete | **complete** |
| U-n | complete | complete | **complete** |
| U-h | **hangs** | **hangs** | **goes on** |
| U-m | gone | gone | gone, *a moment later* |
| U-l | - | 0 lost with *tidy* | the same |
| U-t | *less sure* | waits under `Forbid()` | no wait |

**M falls** if c cannot be made to hold all five points, *and the reason lies in M and not in this way of doing it*.

## Results

2026-12-27, system [`M.2-u`](../patches/prototype-m/faults/u-unload-by-a-process.patch), hosted x86_64, one processor. Two to four runs of each case on u, one to four on the base and w. Evidence: [unloading](evidence/s4/unloading.txt), [threads and suite](evidence/s4/threads-and-suite.txt).

| | Base | w | **c** (*u*) |
| --- | --- | --- | --- |
| **U-w**, waits under `Forbid()` | 4 | 4 | **0** |
| **U-f**, three kinds of buffer | complete | complete | **complete**, at most a tick later |
| **U-n** | 25 of 25 | 25 of 25 | **25 of 25** |
| **U-h**, the file system's own task unloads | **hangs** | **hangs** | **goes on, all bytes there** |
| **U-m**, low memory | 3 of 4 complete with 4 waits; **once a crash** | complete, 4 waits | **complete, 0 waits** |
| **U-l**, *tidy*, 20 rounds | - | 16 bytes | 0 and 16 bytes; *each* 112 and 128 |
| **U-t**, a thread of the library lives | - | 2 waits | **0 waits, ended in order** |
| Whole suite, one run | - | reference | **the same in 60 lines** (T16 *a* 52 and 54 bytes) |

**The predictions held,** with two things that were not foreseen:

- **The base crashed once in four runs of U-m,** in `emul-handler`, in its main function. *The cause was not looked for.* It is not counted for or against c.
- **The first version of c did not cover form *each*:** when the *last client's* close unloads the library, the base that closes is the client's and not the public one. Three waits. Corrected in the patch; 0 in both later runs.

**So the danger was real, on the base too:** a file system that unloads a library with a file open waits for itself for ever. It is not a fault of M. M makes it more frequent, for more libraries have files of their own.

### What it costs, and what is not covered

- One process with 32 KB of stack: about 25 KB less free memory after the start. *Outside the limits agreed for M4 to M6, which count something else.* It could be made only when needed; not tried.
- **A library that uses `stdcio` without `posixc` is not recognised as busy,** and goes the old way. The question is put to `posixc` only.
- **A wait in the library's own exit code is not foreseen** if it has neither files, a directory nor threads.
- *By design, not tested:* a file system that opens the same library while its files are being closed waits for ever.
- *Seen in [experiment 2](real-libraries-2.md):* if a library's thread never ends, only the unloading process waits, and the system goes on. Under `Forbid()` in the task that asks, that same case stopped the run. *By design, not tested:* every further unloading of a busy library then waits behind it, and so does whoever opens the stuck one.
- m68k, more than one processor and libraries in the kickstart: not tested.
