# Who owns what in the AROS C runtime: a systemic view

Marks: **[read]** (file, function), **[derived]**, **[known]** (general knowledge, not checked here), **[guess]**. Nothing was **tried**, because I could only read.

## Short answer

The system has good ways to count *openers* and to find the *current task*. It has no object for what the C runtime really serves: **a program, meaning one run of some code with all its tasks**. Every part works this out for itself from hints, and the hints can be wrong. The most serious result is that a shared library can become a hidden co-owner of whichever program happened to load it.

I propose to make this owner explicit and small, inside `stdc.library`, and to give each library its own owner. `task.resource` should only get a safer basic service. I do not propose resource tracking for the whole system.

## 1. What the system does today

**Bases**
- `stdc` and `stdcio` make a new base for each open. `posixc` makes one per task. [read: `stdc.conf`, `stdcio.conf`, `posixc.conf`]
- The per-task open reuses a base if the task and `pr_ReturnAddr` both match. If the task has no base in its slot, it looks at the parent task's slot. [read: `writestart.c`, `writeopenlib`]
- `pr_ReturnAddr` is documented as the "program identifier", "supposed to contain a unique value per program". [read: comment in `arch/m68k-all/dos/exit.c`]
- It is an address on the program's stack. `RunCommand()` allocates and frees that stack for each command. [read: `runcommand.c`] Two commands run one after the other can therefore get the same value. [derived]

**Memory**
- All stdc bases of one program share a counted record (`__stdc_memctx`) with the malloc pool and the global locale. The pool dies with the last base. [read: `stdc/malloc.c`, `__init_memstuff`, `__exit_memstuff`; `__stdc_intbase.h`]
- This record is already almost a "program" object. It is found by inference, not handed over. [derived]

**Threads and children**
- pthread runs enter and leave hooks that posixc has registered under a public name. [read: `pthread_create.c`, `RunCRTThreadHooks`; `__threadhook.c`]
- A task without a CLI that has a parent base is taken to be a thread and uses the creator's descriptors. [read: `__fdesc.c`, `__init_fd`] So a plain child process made with `CreateNewProc()` that opens posixc is also treated as a thread. [derived]

**Shared libraries: the central problem**
- A module's automatic libraries are opened during its init. [read: `autoinit/functions.c`, `_set_libinit`] On most CPUs init runs in the task of the first opener. On m68k it runs in the loader daemon. [read: `lddemon.c`, `INIT_IN_LDDEMON_CONTEXT`]
- So **the same library source has a different owner on m68k and on x86_64**. [derived]
- If the first opener is a C program, the library joins that program's pool and locale. If it uses posixc, it also raises the count on the program's own posixc base. When the program ends, neither count reaches zero. Pool, open descriptors and locale then stay until the library is expunged. [derived]
- The authors know this effect. The option `norootrellibs` exists because the program's base "cannot be freed" and a later program can get it "with the earlier program's state". [read: `genmodule/config.h`] Only `usergroup`, `z1`, `lzma` and a test use it. [read: `*.conf`]
- That option covers only relative libraries, not the ordinary automatic ones. `muimaster` links stdc the ordinary way. `m68kemu` links posixc, stdcio and stdc the ordinary way and is marked `noexpunge`. [read: their `mmakefile.src`; `m68kemu.conf`] So the first process that runs a 68k program probably leaves its posixc base behind until reboot. [derived]
- Local repairs keep appearing around this one cause:
  - usergroup is released through the exit list to break a reference cycle. [read: `posixc/__optionallibs.c`]
  - `random.c` avoids `malloc()`, because the base can outlive the program. [read]
  - `posixc_startup.c` saves and restores bindings. [read]
  - stdio checks on close whether its handles still belong to this process. [read: `stdc/__stdio.c`, `__close_stdio`]

**Task slots**
- Freeing a slot number does not clear it in the tasks that used it. [read: `FreeTaskStorageSlot.c`; also noted in `pthread.c`, `__pthread_Exit_Func`] A new user of that number can find an old pointer. `malloc.c` checks that its pointer is live; `__stdc_threaderrnoptr()` does not. [read]
- `OpenLib` detects an old base only by reading fields inside it, possibly in freed memory. [read: `writeopenlib`; the danger is derived]
- Slot numbers leak. Expunge frees the per-task slot but not `__GM_BaseSlot`. [read: `writeexpungelib`] `relbases.c` allocates one per program and never frees it, nor the bases and tables it opens. [read]
- A task's slot table is as long as its highest used number. [read: `SetTaskStorageSlot.c`] So these leaks slowly enlarge the tables of unrelated tasks. [derived]
- A wrapper that would save and restore slots around `NewStackSwap()` exists but is compiled out. [read: `task_init.c`, `#if (0)`] Nested programs depend on every library closing correctly. [derived]

**End of a task or of the system**
- `RemTask()` frees `tc_MemEntry` and the slot table. It does not act on what the slots point to. [read: `remtask.c`; `exec_util.c`, `Exec_CleanupETask`] A killed C program leaks its bases, pool, files and library counts. [derived]
- Shutdown runs reset callbacks only. It ends no programs and flushes no streams. [read: `shutdowna.c`, `doresetcallbacks.c`]

**Failing together**
- Low memory starts an expunge in whichever task was allocating. [read: `memory.c`, `checkMemHandlers`; `lddemon.c`, `LDFlush`] Library close code therefore runs in a foreign task. Code that asks "who am I?" gets a wrong answer exactly then. [derived]
- If a per-opener open fails, the generated code frees the new base, but does not close the relative libraries already opened, and leaves the offset slot pointing at the freed base. [read: `writeopenlib`]
- If `CreateNewProc()` fails inside `vfork()`, `VFORK_PARENT` stays set and the signal is not freed. [read: `__vfork.c`, `parent_createchild`] A later thread can then be handled like a vfork child. [derived]
- `LDFlush` holds the library list lock while expunge code may call `CloseLibrary()`, which waits for an object semaphore. Openers take these two in the opposite order. [read: `lddemon.c`] This may deadlock on several CPUs. [derived; I did not read the lock implementation]

**Who pays**
- Each base has its own vector table. stdc has about 525 entries and posixc about 800. [derived from counting the `.conf` files] An entry has 8 bytes on x86_64 and 6 on m68k. [read: `cpu.h`]
- A pthread worker gets one posixc, one stdcio and two stdc bases, because stdcio opens its own. [read: `__posixc_publish_stdbases`; comment in `malloc.c`] That is about 15 KB of tables per thread on x86_64, and about 11 KB on m68k, before any data. [derived]
- A normal posixc program holds about four stdc bases. [derived]
- Tasks without C pay little: a list entry in `task.resource` and a check for notify hooks. [read: `task_execfuncs.c`] They also suffer from pinned memory and unwanted expunges. [derived]

## 2. The responsibilities, by nature

| Responsibility | Facts needed | Who can know them |
|---|---|---|
| Begin and end of a program | first and last instruction | its startup code; `RunCommand()` and `DosEntry()` see the outside |
| Membership (is this task a thread of P?) | intention at creation | only the creator: pthread, vfork, the program |
| Release of memory, streams, descriptors | all members are gone | whoever counts members |
| errno, thread locale | the current task | the task itself |
| Code may be unloaded | no opener, no running call, no registered pointer | the library, with the loader; nobody knows this alone |
| Death of a task without cleanup | that it happened | exec |
| Passing something on | that ownership moves | only giver and receiver |
| Shutdown | that it starts, in what order | exec and drivers |

Two points follow. [derived]
- **Exec can see that a task died, but not whether that ended a program.**
- **The loader can see who triggered a load, but this says nothing about who should own the library's resources.** Today that accident decides ownership.

## 3. What must be guaranteed

**From documented contracts**
- `malloc()` memory is freed "when the application exits". [read: `malloc.c`]
- A program starts in the "C" locale. [read: C11 quoted in `__locale.c`] A new program that joins an old record breaks this, because `lc_ready` is already set. [derived]
- Open and close are counted in pairs, and expunge must not wait. [known: AmigaOS library rules]

**From compatibility**
- Classic programs may pass memory, locks and messages between tasks and may outlive their creator. [known] So the system must not free a task's things without being asked.
- Existing AROS programs hold one global base used by several tasks. [read: comment in `relbases.c`] So "one base, one task" can not be required.
- Old startup code can not announce anything new, so a fallback must remain. [derived]

**From logic**
1. Each resource has exactly one responsible owner at each moment.
2. An owner lives at least as long as its last member.
3. The owner must not depend on load order, CPU type or a reused address.
4. A name (slot number, task pointer, return address) must not be reused while old copies count as valid.
5. Release must work in a foreign task, or be refused there.
6. A failed step returns to the state before it.
7. Code stays while someone can still jump into it.

**Matters of choice**
- What happens to a killed program: leak, or clean up.
- Whether shutdown flushes streams.
- Whether threads get full bases.
- Whether descriptor numbers are system-wide.
- Where the owner is stored.

## 4. Similar parts of the system

- **DOS processes: really similar.** `DosEntry()` uses flags such as `PRF_CLOSEINPUT` and `PRF_FREESEGLIST`. [read: `createnewproc.c`] The creator states what must be released, and the end of the process does it. This is the best model here: responsibility is recorded, not guessed.
- **Security contexts: similar.** They are attached to the opening task, inherited by children, and pushed and popped with open and close. [read: comment in `security_plugins.c`]
- **`fd.library`: only looks similar.** Numbers have references, but the owner is a *subsystem* such as "posixc", not a program. [read: `fd_alloc.c`] It can not clean up after one dead program. [derived]
- **`tc_MemEntry`: only partly similar.** It works because freeing memory needs no context and no order. Closing a stream needs both.
- **Task notify hooks: a trap.** They run in the task that calls `RemTask()`. [read: `task.h`] They suit records about a task, but not library closes that assume "my own task".

## 5. Architectures

### A. Repair in place
Fix the slot leaks, the failed-open path and the vfork error path. Open ordinary automatic libraries of a module under a neutral owner. Check every value read from a slot.
- **Cost:** small. **Burden:** `genmodule` and the C runtime.
- **Weakness:** program identity stays a guess.
- **Shown wrong if:** new special cases of the `norootrellibs` kind still appear after the repairs.

### B. Explicit runtime owner (my proposal)
Extend `__stdc_memctx` into the one owner record: pool, locale, exit list, descriptor table, member count, state (*running, ending, dead*). The rules:
- **New startup code creates it** and passes it on. It does not search for it.
- **A thread or vfork child joins by request** of its creator. The present enter hook can carry this.
- **A shared library gets its own owner at init**, on every CPU type. It never joins the loading program.
- **At the end of the program** the owner runs exit functions, closes streams and descriptors, and drops its own reference. A late member keeps only the memory alive, not the files.
- **Old programs** use today's inference as a marked fallback.

Costs and burdens:
- A new private call in stdc, and work in startup, `genmodule` and pthread. Programs that use no C pay nothing.
- **Library authors carry a real burden.** Memory allocated inside a library then belongs to the library. If the program calls `free()` on it, exec raises a mixed-pool alert, although it then frees from the right pool. [read: `memory.c`, `InternalFreePooled`] Today this already happens to every program except the one that loaded the library. [derived] B makes a random fault regular.

Shown wrong if:
- many existing libraries return `malloc()` memory for the caller to free;
- or most resources really belong to a single *call*, not to a program or library.

### C. System-wide process owner in dos or exec
Every process gets a cleanup list that runs when it ends or is killed.
- **Gain:** the only design that also cleans up after killed programs.
- **Cost:** ROM space and work for every process, including those without C. It collides with the Amiga habit of handing things over without telling anyone. Cleanup in the killer's task breaks close code that needs its own task.
- **Shown wrong if:** classic programs lose resources they had legally passed on.

**Recommendation:** A's plain bug fixes first, because they are right in any design. Then B. Not C as a default, though dos could later offer an *optional* cleanup list that B uses.

## 6. Who answers, and where it stands

These are two questions. The one who *knows* is often not the one who should *store*.

| Task | Answers for it | Where it stands |
|---|---|---|
| Declaring begin and end | the program's startup code | linked into the program |
| Declaring membership | pthread, vfork | in the creator |
| Owner record, counting, release | C runtime | `stdc.library`, the lowest layer that all C users share |
| Descriptors in the owner | posixc | code in posixc, attached to the record by a release function, so stdc need not know posixc |
| Library's own owner | the library | generated by `genmodule`, so that authors can not forget it |
| Safe slots | `task.resource` | ROM; a generation number per slot id is enough |
| Code lifetime | library and loader | `lddemon`, as today |
| Death of a task | exec only reports it | no C knowledge in ROM |

ROM should not know the C runtime. Boot modules mostly use the static C library [read: `m68k-amiga/boot/mmakefile.src`], and small m68k systems should not pay for the shared one. [derived]

One danger must be designed in: if posixc puts a release function into a record held by stdc, posixc must stay loaded until it has run. The record must hold an open count on posixc for this. That is a cycle, so it must be broken at the *ending* state, not at the last close. [derived]

## 7. What I do not know

| Open question | How to find out |
|---|---|
| How often is a program's base really pinned? | Count live contexts and `lib_OpenCnt` after each command; run a MUI program first in a fresh Shell |
| Does `pr_ReturnAddr` really repeat? | Print it for 100 commands in one Shell |
| Which libraries return `malloc()` memory to callers? | Search the public APIs; log mixed-pool alerts for some weeks |
| Can the lock order in `LDFlush` deadlock? | Stress test with several CPUs, little memory, many opens |
| How many old programs create tasks that call C functions without a base? | Log calls to `__stdc_threaderrnoptr()` from tasks without a base |
| Real memory cost per thread on m68k | Measure free memory before and after 10 threads |
| Do out-of-tree programs rely on a library sharing their pool or locale? | Can not be found in this tree; needs a test release |

## My three weakest points

1. **The pinning effect is reasoned, not seen.** Comments in `config.h` and `__optionallibs.c` support it, but how often it occurs, and thus how urgent B is, is unknown. For `muimaster` and `m68kemu` I read only build files and the generator, not a generated module.
2. **B may move the problem to library authors.** I did not check which libraries hand out `malloc()` memory. If many do, "a library owns its own memory" could be the wrong rule.
3. **The fallback for old programs keeps the guess alive.** Old binaries will exist for a long time, so the system would carry both ways, with more complexity and faults at the border between them. I have no figure for how long, or how costly, that is.