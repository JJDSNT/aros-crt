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
