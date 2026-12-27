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

## What this does not decide

The cost of a count for each call on a descriptor (S11); whether spin locks are used at all; the final names and structures. S13, S15 and S16 exist without M: *they are not made worse by it, and M cannot be qualified on several processors before they are dealt with.*
