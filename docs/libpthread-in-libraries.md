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

**Seen later (2026-12-29):** the library's own base outlives the client, but its C library state is not that of the call that made the thread, unless the client happens to be the loader. [Both rules run side by side](coherent-crt.md#9-first-attempt-to-refute-threads-of-a-module-with-relative-bases). *The decision stays in force, and what is meant when nothing is said is [decided](design-part-1.md#creator-responsible-beneficiary): the library.*

**Rejected:** *`__aros_getoffsettable()` returns the library's base when the task has none*: smaller, and covers every kind of task, but hides the call of somebody who really has no base, in every library. *Search thread 0 last*: a new thread is recognised, a new client is not (G2, G3). *Clear thread 0 when its task ends*: needs a hook in the task's end, for something nobody needs.

**Compatibility.** No function or type changes. A library that is not linked again keeps its behaviour. With the new `libpthread` and an old genmodule, or the reverse, nothing changes. **One change to be seen:** in a library, `pthread_self()` of the *loader* is no longer 0 but a number above the table, *as for every other client today*. Functions that look a thread up by number refuse it, as for them.

## Dependencies

| | |
| --- | --- |
| 0002, 0003 | need 0001; independent of each other |
| M | needs none of them to be *right*, but real libraries with threads do not work without them. In M, who a module *is* comes from the same place: `__aros_modulebase` replaces the search through segments ([S7](smp-design.md#the-places)) |
| keys (ISSUE-0006) | **G6 is not met and not touched here.** The loader's values now lie where those of all clients lie: they are not freed when a client ends (528 bytes, K2) and may be read after the library was loaded again (K3). Those are defects for *every* client today, with a [rework](../AI_context/issues/ISSUE-0006.md) of its own. *The three belong together before a library with threads and keys is called right* |
| slots (F25) | ~~K3 needs its repair~~ *Corrected 2026-12-27:* not with the rework of the keys, [shown](#results-1) |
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

## Results

Four runs of each case, 224 in all, on the unchanged C libraries ([all lines](evidence/libpthread/campaign.txt)). **Every prediction holds.** One run of the unchanged system did not start for want of a display; it is counted as no run.

| | Unchanged | 0001+0002 | 0001+0003 | all |
| --- | --- | --- | --- | --- |
| a new client is taken for the loader and reads its value | 7 of 7 | 0 of 8 | 8 of 8 | **0 of 8** |
| form *one*: a thread at that address does not know itself, reads the value, its destructor does not run | 8 of 8 | 0 of 8 | 8 of 8 | **0 of 8** |
| the same thread, to be cancelled: hangs | 4 of 4 | 0 of 4 | 4 of 4 | **0 of 4** |
| form *each*: every thread crashes | 12 of 12 | 12 of 12 | 0 of 12 | **0 of 12** |
| form *each*: the four faults of form *one* | hidden by the crash | hidden by the crash | 8 of 8 | **0 of 8** |
| new key reads the old value (G6, not touched) | 8 of 8 | 8 of 8 | 8 of 8 | **8 of 8** |
| ordinary program, 104 checks | right | right | right | **right** |

**A real library:** zstd with workers, on the same base, one run of three cases. Unchanged: two crash when a worker starts. With all patches: all three right, unloaded, memory back ([lines](evidence/libpthread/zstd.txt)).

### Against our invariants

| | |
| --- | --- |
| **identity** (G2) | holds |
| **values of one task are nobody else's** (G3) | holds between loader, clients and threads. *Not* after the library is loaded again (K3), nor for a key used again (G6): both ISSUE-0006 |
| **validity of keys** (G6) | **not met, not touched** |
| **destructors** (G4) | run once, with the thread's own value. *For tasks that `libpthread` did not make there are none; whether that is owed is QA-039, open* |
| **what is held comes back** | the values of a client that has ended stay, 528 bytes (K2). *The loader is now one of these clients* |

### What is missing before it is qualified

Upstream's own `pthread` tests; the library `norootrellibs` (F58); AArch64 and m68k; several processors ([S16](smp-design.md#the-places)); the other libraries that use `libpthread` (Mesa, OpenAL), linked again; the three subjects G6, K2 and K3 together with these patches. **State: cause shown, correction tested, *candidate*.**

## Together with the correction of the keys

2026-12-27, authorized with the independent qualifications. **Predictions, written before any run.** *K* is the [rework of the keys](../patches/pthread-keys/rework/) alone (0001, 0002); *all+K* is that, and then our three patches. They apply one after the other without a conflict.

**Found by reading, and it changes a dependency:** the rework takes the values of foreign tasks out of the storage slots and into a list of `libpthread`'s own, with a hook that hears of the end of a task. With it *no code of `libpthread` uses a slot any more*. So K2 and K3 should go with G6, and **K3 does not need the repair of the slots**, against what the table above says. The loader, a client like others since 0002, should gain the most: its values are freed when it ends.

| Case | Unchanged | K | all | **all+K** |
| --- | --- | --- | --- | --- |
| *key* (G6) | old value | NULL | old value | **NULL** |
| *self*, *thread*, *worker*: G2 to G5 | broken | broken as unchanged | right | **right** |
| form *each*: a thread starts | crash | crash | right | **right** |
| *own*, 104 checks | right | right | right | **right** |
| `keyprobe` *threads*, *foreign*: new key | old values | NULL | old values | **NULL** |
| `keyprobe leak`, `keystress` *end, remove, process*: bytes for each task (K2) | 528 | 0 | 528 | **0** |
| `keyprobe reload value` (K3) | old value | NULL | old value | **NULL** |
| `keyprobe reload self` (K3) | crash | NULL | crash | **NULL** |
| `keystress unload 10`: wrong values of the survivor | 10 or 11 | 0 | the same | **0** |
| `keystress mix 8` | old values, bytes lost | 0, 0, 0 | as unchanged | **0, 0, 0** |
| upstream's tests with threads | pass | pass | pass | **pass** |

*Less sure:* `keyprobe` *leak* and *unload* with *all*, for there the loader's values move from the library into a slot, so it may lose 528 bytes more than unchanged.

**Two additions while the runs were going on, 2026-12-27, before the runs they concern:**

- *The instrument was wrong for K.* `tests/libpthread/run.sh` compiled `pthread.c` and `pthread_create.c` of the given source and took the rest from the installed library. Enough for our three patches, which change only these two; **the rework of the keys also changes `pthread_key_create.c`, `pthread_getspecific.c` and `pthread_setspecific.c`.** Seen because *key* still read the old value. Those runs are discarded. It now compiles everything. The predictions stand. *A control is added:* unchanged and *all* once more with the new form, expected as before.
- *`keyprobe reload` and `keystress unload` flush memory, so they meet [F50](../AI_context/findings.md)*, which stops or crashes the unchanged system by itself. Some runs did not end, with and without K. So the same three commands run a second time on `5e07+close1+nf1`, where the late `Flush()` is left out (a diagnostic, no repair). *Expected there:* every run of K and *all+K* ends; unchanged and *all* fail only in *reload self*. **If a run of K does not end there, K has a fault of its own.**

### Results

2026-12-27. **All verdicts as predicted.** [Threads of a library](evidence/libpthread/with-keys.txt), 140 guests (four each for K and all+K, one each for the control); [keys](evidence/libpthread/with-keys-keyprobe.txt), three guests each, and six each without F50.

| | Unchanged | K | all | all+K |
| --- | --- | --- | --- | --- |
| *key*, both forms (G6) | old value | **NULL** | old value | **NULL** |
| *self, thread, worker* | wrong, crash or no end | the same | right | **right** |
| bytes lost for each task | 528 | **0** | 528 | **0** |
| after the library was loaded again: *value*; *self* | old value; crash | **NULL; NULL** | old value; crash | **NULL; NULL** |
| *mix 8*: old values, bytes | 6 500, 370 000 | **0, 0** | 6 600, 380 000 | **0, 0** |
| upstream's tests with threads | pass | pass | pass | pass |

- **The two corrections work together, and each does its part alone.** With both, G1 to G6, K2 and K3 hold.
- **K3 does not need the repair of the slots.** The table of [dependencies](#dependencies) is corrected by this.
- *Less sure* had been whether *all* loses more memory than the unchanged library; it does not, in these cases.
- **Runs that did not end** in the commands that flush memory (*none, value, unload*): 3 of 9, 3 of 9, 2 of 9, 2 of 9, in the order of the table. **Without F50's late flush: 0 of 12** (*value, unload*) for each of the four, and *self* ends for K and all+K in 6 of 6. So they come from F50, and not from the corrections. *Where a trap was reported it was in `emul-handler`; the others left none.*

**Still missing:** F58 has no repair; Mesa and OpenAL linked again, `zstd` with K; AArch64 with these patches; m68k, where the question of [the reloads](../AI_context/issues/ISSUE-0006.md) is suspended; several processors; the cost of the list of foreign tasks with many tasks. At unloading, the rework takes its hook out under a semaphore, perhaps under `Forbid()` (A6): *by reading, no case yet*. **State: candidates, to be proposed together.**
