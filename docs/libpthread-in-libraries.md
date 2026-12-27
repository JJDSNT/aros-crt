# Threads that a library makes: two corrections in `libpthread`

2026-12-27. F54 and F55. **Independent of M:** defects of the unchanged system, corrected and tested on it (`5e07+close1`). *Prepared in this repository only; nothing goes upstream without the owner's authorization.*

`libpthread` is linked into each program and into each library that uses it. **It does not know in which of the two it is.** Both defects come from that.

## What is owed, and by what

| | Guarantee | Basis |
| --- | --- | --- |
| **G1** | a thread can use the library that made it, from its first instruction | POSIX, `pthread_create()`; [contract of the life of tasks](task-life-contract.md) |
| **G2** | `pthread_self()` of a thread is what `pthread_create()` returned; nobody else gets it | POSIX |
| **G3** | values for a key belong to one task: a new thread or client reads NULL | POSIX; QA-038; **`libpthread`'s own comment:** "The slot dies with the task, so a new task at the same address starts empty" |
| **G4** | a thread's destructors run once, with its own values, when it ends | POSIX |
| **G5** | a thread that is cancelled ends, and the library can be unloaded | POSIX; `libpthread`'s exit function waits for it |
| **G6** | a key that was deleted does not give its values to a new one | POSIX; QA-038 |

## The causes

- **F54.** A library *with a base for each client* finds the libraries it uses through a value of the running task, which its functions set. A thread came in through none of them. Its first call, `setjmp()` in `libpthread` itself, crashes. *G1.*
- **F55.** At start `libpthread` notes the running task as thread 0, the main thread. In a program that is right. **In a library it is whoever happens to load it**, and it stays noted when that program has long ended. The next task at the same address *is* thread 0: *G2*. It then reads the dead program's values, for thread 0 keeps them in the library and not in a slot: *G3*. If it is a thread of the library, its own values go there as well, so its destructors never run: *G4*. And it does not see its cancellation: *G5*.

*So the hang first seen with zstd is one of four consequences.* The other three make no noise.

## The corrections

| | | |
| --- | --- | --- |
| [0001](../patches/libpthread/0001-genmodule-a-module-knows-its-own-base.patch) | genmodule | the start of each library notes its own base in `__aros_modulebase`, before any init function. 8 bytes. *Ground for the other two, no effect alone* |
| [0002](../patches/libpthread/0002-a-library-has-no-main-thread.patch) | F55 | a library has no main thread: thread 0 names no task. The loader is a client like the others, for whom `libpthread` has a way already (a number and values of their own in slots) |
| [0003](../patches/libpthread/0003-a-thread-of-a-library-has-its-base.patch) | F54 | a new thread gets **the library's own base**, decided by the owner; *not* the creating client's, which may end first |

**The legitimate context of a client is preserved:** a thread that works for a client, with its agreement, sets that client's base with `__aros_setoffsettable()`, as SDL does today. The correction acts before the thread's code, so what that code sets wins.

**Rejected:** *`__aros_getoffsettable()` returns the library's base when the task has none*: smaller, and covers every kind of task, but hides the call of somebody who really has no base, in every library. *Search thread 0 last*: a new thread is recognised, a new client is not (G2, G3). *Clear thread 0 when its task ends*: needs a hook in the task's end, for something nobody needs.

**Compatibility.** No function or type changes. A library that is not linked again keeps its behaviour. With the new `libpthread` and an old genmodule, or the reverse, nothing changes. **One change to be seen:** in a library, `pthread_self()` of the *loader* is no longer 0 but a number above the table, *as for every other client today*. Functions that look a thread up by number refuse it, as for them.

## Dependencies

| | |
| --- | --- |
| 0002, 0003 | need 0001; independent of each other |
| M | needs none of them to be *right*, but real libraries with threads do not work without them. In M, who a module *is* comes from the same place: `__aros_modulebase` replaces the search through segments ([S7](smp-design.md#the-places)) |
| keys (ISSUE-0006) | **G6 is not met and not touched here.** The loader's values now lie where those of all clients lie: they are not freed when a client ends (528 bytes, K2) and may be read after the library was loaded again (K3). Those are defects for *every* client today, with a [rework](../AI_context/issues/ISSUE-0006.md) of its own. *The three belong together before a library with threads and keys is called right* |
| slots (F25) | K3 needs its repair |
| destructors for clients | `libpthread` runs none for a task it did not make; documented there. For the loader too, before and after |
| `norootrellibs` | in a library with this option its own base has *no* C library. `libpthread` already crashes there when it is loaded, seen with and without the corrections, one run each: **F58**, not touched. In the tree: `z1`, `lzma`, `bz2`, `usergroup`; none was seen to start threads |

## Tests

[`tests/libpthread`](../tests/libpthread/README.md): a library in both forms, a client without a C library, and an ordinary program. The moment is arranged, not hoped for: the client looks at the address of the task and says if it was reached.

**Predictions**, after first single runs that shaped the test, before the campaign of 4 runs for each case. *Wrong case* `keep`: the loader does not end, so the address cannot be reached.

| Case | Unchanged | 0001+0002 | 0001+0003 | all |
| --- | --- | --- | --- | --- |
| *self* one, each | taken for the loader, reads its value | right | as unchanged | right |
| *thread, worker* one | G2 to G5 broken | right | as unchanged | right |
| *thread, worker* each | crash | crash | G2 to G5 broken | right |
| *key* | old value | old value | old value | **old value**: G6 is not touched |
| *keep, wkeep* | "address 0" | the same | the same | the same (*each*, *wkeep*: crash without 0003) |
| *own* program | right | right | right | right |
