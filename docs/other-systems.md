# What other systems say to our hypotheses

2026-12-28, asked for by the owner. **Instruments to confront our hypotheses, not oracles.** Only reading; nothing here was run. Each line names its source; what we did not find is said. The question to each: *who depends on the mechanism, and what does it guarantee?*

## In short

| Hypothesis | Support | **Against, or a limit** |
| --- | --- | --- |
| 1. Hooks can be called outside the lock, and still be taken out safely | **FreeBSD, NetBSD, RTEMS, Windows NT:** all call without the list's lock | FreeBSD broke the very case of a hook that takes itself out, *for years* |
| 2. The record of a call belongs on the stack of who calls | **RTEMS: the same, found independently,** also for a thread that is stopped meanwhile | RTEMS does not wait at removal: *its code never goes* |
| 3. An end needs an order | **RTEMS:** what is built on the C library hears before it | MorphOS needed two releases to get an order right |
| 4. A destructor for each word of a task is enough | MorphOS chose that | **No:** a word has no program and no library, only a task. And after it: memory still in use at the end |
| 5. Who outlives whom has to be counted by the system | **Plan 9:** a count for each group | *each group counts itself.* No common account of owners |
| 6. A library's C library is its own | **RISC OS:** since the beginning | *the module says so itself, and changes the context at each entry* |

**The most useful result is about 5.** Plan 9 keeps what outlives a process, for four kinds of resource, **without any shared infrastructure of ownership**: each kind has a counter and its own closing function. It supports the owner's distinction: *that something must be preserved does not yet say that a common layer must do it.*

## MorphOS 3.14 to 3.16

[3.14](https://www.morphos-team.net/releasenotes/3.14), [3.15](https://www.morphos-team.net/releasenotes/3.15), [3.16](https://www.morphos-team.net/releasenotes/3.16), [exec](https://morphos-team.net/sdk/exec.html).

- **3.14:** thread-local storage *in exec*, with a destructor for each index; for libpthread and gcc. The C library calls the destructors before its `atexit()` handlers.
- **3.15:** the order was wrong. Now every destructor is called once before any is called again.
- **3.16:** `TLSFree()` clears the index *in all tasks*. The destructors are called once more just before the memory of `malloc()` goes, against use after free. `_exit()` behaves as `exit()` in the main program.
- **The documentation puts two duties on the caller:** the destructor's code has to stay as long as the index exists, and nobody may use an index that is freed.

*What it says to us.* (a) The faults of three releases are **order at the end** and **life of what the end needs**: our open points, not our solved ones. (b) The validity of code that we give with `RemTaskNotifyHook()` is there **a duty of the caller.** (c) The word belongs to a *task*. Whether several programs in one task are told apart is not said in what we read. (d) `TLSFree()` and stale words: AROS has the same question with `FreeTaskStorageSlot()`; *not examined by us for the number of the run.*

## RISC OS

[`SharedCLibrary_LibInitModule`](https://www.riscosopen.org/wiki/documentation/show/SharedCLibrary_LibInitModule), documentation; *the source could not be fetched.*

A resident module is registered by a call of its own, other than a program's. It gives the workspace in which its copy of the library's data lies. *At each entry* into the module it has to set the offsets of its data, **and save those that were there before and put them back.**

- The same gesture as ours: *put aside, set, bring back* (R, M, C). There it is the module's written duty; with us `lddemon` does it for the set-up, and **for a call nobody does (F99).**
- **It does not depend on who loaded the module.** That is what rule Q reaches for in AROS.
- *Not transferable:* old AROS libraries know of no such duty.

## Plan 9

[`rfork`](https://9fans.github.io/plan9port/man/man3/rfork.html), sources [`pgrp.c`](https://github.com/0intro/plan9/blob/main/sys/src/9/port/pgrp.c), `proc.c`, `sysproc.c`. Files, names, environment and rendezvous are *groups*. A process holds each; the last one closes it (`decref() == 0`). `pexit()` first takes all of them off the process under a lock, and closes them after.

- **A resource's life is apart from the process, and apart for each kind.** No owner object that all share.
- Against us: our owner of part 1 puts all kinds under *one* end. *Its reason was that several services need the same end.* The end can be told without the account.
- Not transferable: the child says at its birth what it shares; in AROS nobody says so ([earlier page](f79-other-models.md)).

## FreeBSD

[`EVENTHANDLER(9)`](https://man.freebsd.org/EVENTHANDLER(9)), [`subr_eventhandler.c`](https://cgit.freebsd.org/src/tree/sys/kern/subr_eventhandler.c), [D12561](https://reviews.freebsd.org/D12561). Handlers are called without the list's lock. Who is taken out meanwhile is marked dead and removed when nobody goes through the list. `eventhandler_deregister()` then waits, so that a module can be unloaded. From inside a handler `..._nowait()` has to be used: *waiting had been added, and broke that case, until D12561.*

- **The same two needs as ours,** solved with two functions; we have one that finds out and answers FALSE.
- *Difference:* there one waits until the whole **list** is at rest; ours waits for the one hook. With a list that is always in use, theirs can wait long. *By reading.*

## NetBSD

[`kern_hook.c`](https://github.com/NetBSD/src/blob/trunk/sys/kern/kern_hook.c), [`kern_exit.c`](https://github.com/NetBSD/src/blob/trunk/sys/kern/kern_exit.c), [`specificdata(9)`](https://man.netbsd.org/specificdata.9).

- **Two generations side by side.** The hooks at the end of a process are called under a read lock, *as those of `task.resource` today*. The newer `simplehook` calls outside the lock, waits for the one that runs, and does not wait if the caller is that one: **our rules 1 and 2, exactly.** But only one telling at a time; a second one gets `EBUSY`. AROS tells from many tasks at once.
- **Phases at an end:** other threads first, then files, then hooks, then memory, and at last the destructors of attached data. *Files are not left to destructors.*

## RTEMS

[User extensions](https://docs.rtems.org/docs/5.3/c-user/user_extensions.html), [`userextiterate.c`](https://github.com/RTEMS/rtems/blob/main/cpukit/score/src/userextiterate.c), `userextremoveset.c`, `userextimpl.h`.

- The walk through the list is a record *on the stack of who calls*; who removes an entry moves these records on; the thread keeps a chain of its records, and when it ends **they are taken out before its stack goes.** *It is our design, and we did not know it.*
- **It runs on several CPUs. The taking away is a step of thread termination in the kernel itself:** so the condition that we name for exec has a precedent.
- Termination and deletion are told **in reverse order, so that what is built on the C library hears first.** *Our reverse order of hooks failed for exactly this reason (`posixc` sets up its hook before it opens `stdc`): order of registration is only right if registration follows dependence.*
- *Difference:* no waiting at removal. The code is linked in and never goes.

## Windows NT

[Notification of processes](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ntddk/nf-ntddk-pssetcreateprocessnotifyroutineex2), [run-down protection](https://learn.microsoft.com/en-us/windows-hardware/drivers/kernel/run-down-protection), [`DllMain`](https://learn.microsoft.com/en-us/windows/win32/dlls/dllmain).

- Removal waits for all calls in flight. *From inside the call it is forbidden;* ours answers instead.
- **Run-down protection** is a small counter for "may still be used, no new users any more". That is a *hold* without an owner.
- **`DllMain` tells whether a DLL is unloaded or the process ends.** At a process end it should *not* free its heap, for other threads may have been stopped in the middle of it. **To be tested with us:** a program's threads stopped by the end, and our freeing of its pool.

## AmigaOS, classic: which premises no longer hold

From our earlier pages ([contracts at handing on](handed-on-contracts.md), [root cause](root-cause-analysis.md)); no new source was read.

| Premise of a C library that is linked into each program | With the shared runtime |
| --- | --- |
| each program has its own copy of heap, files and `errno` | the copy is *looked for*, by the running task |
| a library has a C library of its own, or none | it opens the same `stdc.library` as programs, in the name of whoever runs |
| the end of a program is its own code: it closes what it opened | also `Exit()` has to work, for bases that the author never saw |
| the heap goes with the program, *and nobody else's* | a heap can be shared without anybody knowing |

**Only the first two are lost by sharing the code. They were never lost by RISC OS, which shares it as well:** there each client *says* who it is. So the loss is no necessity of a shared runtime. It comes from guessing the client.

## AROS, 1996 and 1997

[What `iet_RT` was](what-iet-rt-was.md), [the run](tracking-of-1998-run.md). It is nearest to Plan 9 in that the account hung on the task, and nearest to nobody in that *one* list held all kinds. **None of the systems above keeps one account of all kinds of resource; each has a tellable end and services that keep their own.** *That speaks for the hooks and against a common account, ours and theirs. It is no proof:* none of them has to live with old binaries that say nothing.
