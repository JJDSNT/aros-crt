# Several processors: the design, on paper

2026-12-27. First verification that the owner set for [M](contract-decisions.md#2026-12-27-m-confirmed-as-the-direction). **By reading; nothing here was run on several processors.** Hosted SMP is no platform for it. Subject: the prototype `M.2-u` with [`p`](memory-within-limits.md) and [`n`](processes-without-a-cli.md).

**Result.** 16 places of the prototype are unsafe or doubtful with several processors. *Each has a rule that needs nothing which M does not have:* owners, holders, identity and ends stay what they are. **No place was found that asks for another architecture.** Three need care, for they concern the order of ends: S1, S9, S12.

## What the system gives

| | Read in the source (`5e0716c030`) |
| --- | --- |
| `Forbid()` | with SMP on `pc` it counts for *the processor it is called on* (`arch/all-pc/exec/exec_platform.h`, `TLS_INC_B(Sched.TDNestCnt)`). **It keeps no other processor out** |
| list of libraries | has a lock of its own (`LibListSpinLock`), taken by `AddLibrary()` and others. A search with `Forbid()` alone is not protected |
| `FindSemaphore()` | takes the lock of its list. What it returns is safe only as long as nobody frees it |
| semaphores | the means for data that several tasks change; may wait, so never under `Forbid()` or a spin lock |
| a task's slots | written by the task itself; a child reads its parent under a lock |

## Rules

1. **`Forbid()` protects no data.** It may stay only where a task ends and its code must not go before it.
2. **Whoever keeps a pointer to a shared object holds a count on it.** No "is it still in the list?" by address: *a new object may have the old address*. Where no count can be held (a slot of a sleeping task), the slot names address *and* a number that is never given twice, both compared under the lock.
3. **An end has two steps:** first nobody can begin to use the object any more (*closing*, under its lock), then the last one that uses it frees it. The step "last" is decided by the count, inside the lock, once.
4. **One lock for each owner** (program or library) for its blocks, files and holders. *One lock for the lists of owners*, held for searching and entering, **never while memory is allocated, a file is closed, or foreign code is called.**
5. **Order of locks:** list of owners, then owner of the library, then owner of the program, then a table of files. Never two owners of the same kind at once; who needs that takes a count, lets go and begins again.
6. **A flag that another task reads** is read and written under the lock that belongs to it, or atomically with stated order. No reliance on the strong order of x86.

## The places

| | Where | What can go wrong | Rule |
| --- | --- | --- | --- |
| **S1** | `malloc.c` `__stdc_memctx_live()`: an owner is recognised by its address in the list | freed and allocated again at the same address: a slot names the wrong owner. *Possible with one processor too* | 2: address and number |
| **S2** | `malloc.c` `__stdc_running_pool()`: `ctx->pool`, `lastuser` read without the lock | the run is not noted as holder, or a pool is used that is being deleted | 4; `lastuser` goes, or belongs to the run and not to the library |
| **S3** | `malloc.c` `__stdc_memsem`: one lock for all | no fault; *every library waits for every other*, and `__stdc_module_free()` goes through all owners under it | 4: the block names its owner, whose count the block holds |
| **S4** | `malloc.c` `__stdc_module_alloc()`: the block is entered after it was allocated, the owner may have ended meanwhile | the block hangs on a freed list | 3: take part in the owner before allocating |
| **S5** | `malloc.c` `__stdc_run_gone()` begins again after each removal, and destroys other owners inside the loop | time grows with the square of holders, all under one lock | 3 and 4: list of holdings on the run's side as well |
| **S6** | `__stdc_runhook.c` `modules`, `loaded`, `saved`: `__stdc_memsem` is taken inside `runsem`, and `runsem` inside `__stdc_memsem` (`destroy` calls `__stdc_run_forget()`) | **two locks in both orders: two tasks can wait for each other for ever.** *Possible with one processor too* | 5 |
| **S7** | `__stdc_runhook.c` `__stdc_module_of_code()`: walks through segments of a library | the library is unloaded while its segments are read | a count on the module's record while reading; better: the module *says* who it is, [as `libpthread` needs anyway](libpthread-in-libraries.md) |
| **S8** | `__stdc_run_forget()` writes into records on *other tasks' stacks* | safe only if the owner of the record leaves the list under the same lock; it does. **Kept safe by rule 4, or replaced by 2** | 2 |
| **S9** | `__posixc_runhook.c` `end_run()`, `threads_inside()`: does the last thread or the program close the files? | decided under one lock today, so *once*; but files are closed, which may wait long, with this lock held | 3: count of the program's threads; the last one closes, outside the lock |
| **S10** | `__fdesc.c` `fd_owner`, `run_program`: a thread keeps the address of its program's base | freed by a close of the program's base before the thread is done | 2: the thread holds a count on it |
| **S11** | table of files: descriptor read under the lock, used after it | closed and freed by another thread during the use (the class of [the repair of `close()`](qualification-6.md#the-repair-of-close)) | a count on the descriptor for the time of the call |
| **S12** | **the end of a client against a thread that works for it** (D of the [evaluation](evaluation-4b.md)) | the thread calls into a client's base that is being given back. *No run has ever hit it* | the [contract](task-life-contract.md) decides whose the thread is; a library's thread takes the library's base, never a client's. Whoever works for a client takes part in the *library's* record of that client (a count under the library's lock); closing waits for the count, *with the limit QA-107 names* |
| **S13** | `lddemon.c`: `LibList`, `dl_Leaving`, `lib_OpenCnt` under `Forbid()` | a library is opened on one processor while the other takes it out; the unloader takes a head that is removed at the same time | 1: the lock of the list; for `dl_Leaving` a lock of its own. *Opening and unloading have this weakness in the unchanged system too* |
| **S14** | `lddemon.c` `is_busy()`: asked under `Forbid()`, acted on afterwards | the answer is old when it is used | no question at all: the unloader always does the work, or the module takes the first step (*closing*) under its own lock |
| **S15** | `writestart.c` (genmodule): `taskopencount`, `lib_OpenCnt` of the bases for each client changed without a lock | two tasks of one client: count lost, base freed too early or never. *In genmodule today* | atomic, or under the library's lock. A repair for itself |
| **S16** | `libpthread`: `threads[]` searched by task address; `canceled` and the signal; `Forbid()` before the last `Signal()` in `StarterFunc()` | a wrong thread is recognised ([F55](libpthread-in-libraries.md)); *closing may unload the code while its last instructions run on another processor*, for `Forbid()` does not stop that one | identity: F55. End: the joiner waits for the *task* to be gone, not for a flag it sets shortly before. **Also in the unchanged library** |

*S6, found here, needs no second processor:* one task ends the last owner while another loads a library. **It is a fault of the prototype, not of M**, and one reason more not to take the code over.

## What is shown when

| | Before the code of the part is called ready |
| --- | --- |
| **on one processor** | a test for S1 (address used again), S6 (both orders, stopped in the middle), S10 and S12 (a thread stopped exactly there): by a stop built into a *test build*, not by luck |
| **on several** | P5 of the [pending matters](pending-matters.md): native, several processors at once shown, preferably AArch64 hardware or `pc` hardware. The system's own locks and signals are tested first. *QEMU is a second choice: it hides weak order* |
| **not shown by either** | that no race exists. The rules above are therefore checked by reading, function by function, against a list of shared objects with their lock |

## S13, and what the runs say

2026-12-28. S13 was found by reading on 2026-12-27. **F86 is its first run.** Three things, kept apart:

| | |
| --- | --- |
| **Predicted** (S13) | a library is opened on one processor while the other takes it out; the unchanged system has this weakness too |
| **Inherited defect** (F86), *shown in emulation*, unchanged `5e0716c030`, AArch64 and native PC | `OpenLibrary()` returns NULL though the file is there; or it returns a library that is gone, and its user crashes |
| **Of our making** | no new kind of failure found. What our parts change in how often and how long: [below](#what-our-parts-change) |

**The rule of S13, "the lock of the list", is not enough.** It protects the list. The runs show two gaps that lie *between* two uses of the lock:

1. **`lddemon` looks, then Exec looks again.** In every refusal the library was in the list at the first look and gone at the second. Two correct locks do not close this.
2. **Exec has the pointer, and the library counts the opening only in its own `Open` function.** Exec cannot hold a spin lock over that call, for `Open` may wait. Meanwhile `Expunge` sees a count of 0.

So S13 needs rules 2 and 3 as well: *whoever has found the library holds a count on it before the lock is let go; and unloading has a first step, "closing", under the same lock, after which nobody finds it.* Whoever comes then loads it again and is not refused. How the count is kept without changing `struct Library`, the vectors, or what `lib_OpenCnt` shows to old programs is **open and not designed**.

**Where it belongs:** Exec (`OpenLibrary()`, `RemLibrary()`), `lddemon`, and the `Open` and `Expunge` that genmodule writes. All exist without M, with one CPU nothing of it is seen. *A front of its own.* M depends on it before it can be qualified on several CPUs.

**The cause of the crashes, by experiment.** `hrace` *g*, *e*: E uses what it has opened. *h*, *i*: the same, but a library that is no longer in the list when D is done is not touched.

| | Opened and gone, of 250 rounds | Crashes |
| --- | --- | --- |
| *g*, *e*, unchanged and step 4, both targets | not counted | **15 of 30** runs, 14 of them among those of 400 rounds, one of 1 250; three more did not end; at 250 rounds none of 4 crashed |
| *h*, unchanged | 67 to 122 | **0 of 6** |
| *h*, *i*, step 4 | 26 to 100 | **0 of 12** |

**Correction, the same day: this comparison was not equal and proves less than we wrote.** *h* and *i* ran 250 rounds, the crashes came in runs of 400 and more, and in *h*, *i* E also waits for D, which changes the timing. Repeated with an equal control, 400 rounds each, three runs of each kind on each system. The only difference is whether E uses a library that has gone:

| | Unchanged, AArch64 and PC | Step 4, AArch64 and PC |
| --- | --- | --- |
| used all the same (*j*, *k*) | **6 of 6 crash** | **12 of 12 crash** |
| not touched (*h*, *i*) | **0 of 6**; it had gone in 82 to 161 rounds | **0 of 12**; in 23 to 156 rounds |

So the crash comes from using a library that Exec has handed out and that has gone. *Shown, in emulation, and inherited.*

**With nothing but opening and unloading** (`loadmany`: four processes, one library, 150 rounds each, three runs on each of the four systems): plain, **no run came to its end; but only 4 of the 12 are known to have begun the test.** Repeated, each guest up to three times: 9 more are known to have begun, and all 9 crashed. Together *13 of 13 valid runs did not end, 7 of them unchanged*. Guests with no record of a beginning are not counted; some of them crashed, and a crash may lose the record. When only these two operations exclude each other: **12 of 12, none of 7 200 openings refused.** That speaks for the exclusion of these two being enough here; *the semaphore of the test is no proposal*, for it lets one library load at a time and `RemLibrary()` may come under `Forbid()`.

`loadtest` S4 *j* does the same as `loadmany` and stopped there in 2 of 3 runs on all CPUs. *That it is the same fault follows from the situation; `loadtest` itself was not run with the exclusion.*

The same experiment covers the message "Semaphore in an illegal state" and the crash in `CheckSemaphore()`, seen with step 4 only, 4 times in 18 runs of *e* and *g*. **The same cause is not shown.** The crashes of *j*, *k* are at another place, before any semaphore, so they say nothing about it. What we have: 3 of 9 runs of *e* showed it, and none of 9 guests of *n*, 400 rounds and more, where opening and unloading exclude each other. That points to the same occasion. The mechanism is read, not shown. The unchanged system crashes in `FreePooled()` instead. *Read:* both are the first thing `malloc()` or `free()` of a library that is gone touches, the lock of our memory or the pool of theirs.

### What our parts change

**Refusals: no increase that can be repeated.** Runs in turn, the two systems side by side, 250 rounds each:

| | Unchanged | Step 4 |
| --- | --- | --- |
| native PC, ten runs each (*v*, *q*, *r*) | 252 of 2 500 | 235 of 2 500 |
| AArch64, six runs each (*v*, *q*) | 87 of 1 500; again with a [right control](closing-step-4.md#an-error-of-ours-in-the-aarch64-control) 91 | 81 of 1 500 |

*An earlier report of ours, "8 to 55 % instead of 4 %", came from single runs and does not hold as a general statement.* **But three runs of *g* on the PC, all with step 4, refused 138 of 250, 174 and 223 of 400.** In *g* E uses libraries that are gone and may damage the system without a crash. In *h* at 400 rounds the two systems refuse the same: PC 94 and 92 of 1 200, AArch64 50 and 58. That points to damage as the reason and does not prove it. *Open.*

**The window** from the first look to the second, for E, means of three runs each:

| | Unchanged | Step 4 | Step 4, nothing else ending beside it (*q*) |
| --- | --- | --- | --- |
| native PC, cycles | 32 000 to 42 000 | 50 000 to 71 000 | 44 000 to 62 000 |
| AArch64, ticks of 16 ns | 650 to 980 | 2 900 to 3 700 | 2 100 to 2 700 |

It **is** longer, and most of that is not contention. The only code of ours in it is one call, `CurrentTaskContext()`: measured alone 8 400 cycles and 485 ticks, *about half and a third of the difference*. The rest is not explained; the emulator translates code again after a library is unloaded, *a guess*. **It is not a cost that M needs:** the question can be asked before the first look. Closing the window makes its length irrelevant.

**The end of C**, a holder without a block, takes 6 million cycles on the PC in *v* and *h* (3 ms, unchanged system 14 000), in *a*, *f* 0.3 million, on AArch64 always short. Not explained: *open*, a matter of time and not of correctness.

**After our call has left it** (patch `0006`; in turn, three runs each, 250 rounds): PC 15 500 to 18 600 cycles, beside 14 900 to 18 100 unchanged; AArch64 1 140 to 1 220 ticks, beside 950 to 970. *The PC is where the unchanged system is, within its spread; on AArch64 about 250 ticks more remained.* **Corrected:** with a [right control](closing-step-4.md#an-error-of-ours-in-the-aarch64-control), in turn, 609 to 733 with ours, 513 to 1 019 unchanged: no difference to be seen. So most of the difference was the way we did it, no cost of the model. The windows of F86 themselves are open as before.

**The 128 bytes are explained, and no leak.** With every allocation noted: one of 128 bytes, always by the actor C, from inside `SetTaskStorageSlot()` of `task.resource`. It is the table of slots of a task that still lives when we measure. *In 6 of 6 cases it was free when the task had ended*, with step 4 before and after the repair. 128 bytes were seen once on the PC too, in a run without the notes. The text as it was before:

**128 bytes** stay on AArch64 with step 4 in *n*, in 5 of 11 guests: never in one of 100 rounds, once in a guest, and not again in 800 more rounds. So nothing that grows with use. *Origin not known; not seen on the PC, and the unchanged system can not run* n. *Open.*

| Kept apart | State |
| --- | --- |
| refusals and crashes at an opening during an unloading | **F86, inherited** |
| semaphore error, step 4 only | *open:* very likely the occasion of F86, mechanism not shown |
| `loadtest`, first crash | our old executables: the same crash on one CPU; right ones 58 of 58 |
| `loadtest`, S4 *j* | situation of F86, see above |
| 128 bytes | explained: a live task's own table, freed with it |
| three runs with many refusals; slow end of C on the PC (still there after the repair, 5 million cycles) | open, *ours until shown otherwise* |

## What this does not decide

The cost of a count for each call on a descriptor (S11); whether spin locks are used at all; the final names and structures. S13, S15 and S16 exist without M: *they are not made worse by it, and M cannot be qualified on several processors before they are dealt with.*
