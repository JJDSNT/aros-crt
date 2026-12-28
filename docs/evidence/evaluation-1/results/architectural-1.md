# Who owns what in the AROS C runtime

I only read the sources; nothing was run, so no statement is marked **tried**. Marks: **[R]** read, **[D]** derived, **[K]** known from elsewhere, **[G]** guess. Paths are relative to `src/`.

## Short answer

The runtime has two notions that do not fit reality:

- **"Opener"** (`stdc`, `stdcio`): whoever called `OpenLibrary()`.
- **"Task"** (`posixc`): whichever task called it.

What really begins and ends are **programs, threads and modules**. The runtime guesses which of these it serves from traces such as a return address, a missing CLI or a parent task. The guess works for nested programs and pthreads. It fails for shared libraries, because a library is usually initialised in the task of the program that loads it first. The library's runtime is then booked on that program.

I propose making the owner explicit. This needs no new public interface for old programs.

## 1. What the system does today

**Three kinds of library base.** `genmodule` generates one shared base, one base per opener, or one per task (`tools/genmodule/writestart.c`, `writeopenlib`). `stdc` and `stdcio` are per opener, and `posixc` is per task (`stdc.conf`, `stdcio.conf`, `posixc.conf`). [R]

**Programs are recognised by a stack address.** A per-task base is reused if the task and `pr_ReturnAddr` match (`writestart.c:1559-1567`). `stdc` applies the same test to its malloc pool (`crt/stdc/malloc.c`, `__init_memstuff`). A comment in `arch/m68k-all/dos/exit.c:35` says that libc uses this field as program identifier. So a DOS field carries a hidden contract. [R]

**A program context already exists in embryo.** `struct __stdc_memctx` holds the pool and the global locale. It is counted and shared by "all the bases of one program" (`__stdc_intbase.h`). [R]

**Nested programs are separated by the stack swap.** `task.resource` wraps `NewStackSwap()` and saves and restores all task slots around it (`rom/task/task_execfuncs.c`). [R]

**The main defect: modules borrow the first program's runtime.**

- Except on m68k, `InitLib` runs in the caller's task (`rom/lddemon/lddemon.c`, `LDRequestObject`, `INIT_IN_LDDEMON_CONTEXT`). [R]
- `InitLib` opens the module's relative libraries for its root base (`writestart.c:1120`; `autoinit/functions.c`, `_set_libinit`). [R]
- `expat` does this with `stdc`, and `freetype2` with `posixc` (their `.conf` files). [R]
- For `stdc`, the library's base finds the program's context in the task slot and raises its count. The pool then lives until the library is expunged. Memory the program did not free is not returned at its exit, although the `malloc()` documentation promises that. Library and program also share one `setlocale()` state, but only for the first program. [D]
- For `posixc`, the library gets the program's own base and `taskopencount` becomes 2. When the program closes it, `CloseLib` returns early and no close hook runs. Descriptors stay open, and their numbers stay reserved in the system-wide `fd.library`. `__exit_chdir` does not restore the directory. [D]
- I found no other place that flushes `posixc` streams at exit: the only `fflush(NULL)` in `compiler/` is in `__vfork.c`. Buffered output may therefore stay unwritten. [R, conclusion D]
- When memory runs low, the hooks run in whichever task triggers the expunge. `__exit_chdir` then calls `CurrentDir()` in that foreign process. [D]

The authors know part of this. The option `norootrellibs` exists for exactly this reason (comment at `writestart.c:1114`). But `config.c:1371` allows it only for modules with duplicated bases, so `freetype2`, `glu`, `mesa3dgl` and `utf8proc` cannot use it. `png`, `tiff` and `zstd` could, but do not. [R]

**On m68k the result differs.** Libraries are initialised in the loader daemon's process, so they would share one context there, not the program's. The same source has two ownership models. [D]

**Threads.**

- `pthread` runs hooks that `posixc` registers through a named semaphore. The record layout is copied by hand into both files (`__threadhook.c`, `pthread_create.c`). [R]
- `__init_fd` takes any process without a CLI, whose parent has a `posixc` base, for a pthread worker. It stores a plain, uncounted pointer to the parent's base (`__fdesc.c:824-843`). [R]
- `pthread` waits for its threads at exit (`__pthread_Exit_Func`), so real workers are safe. A process made by `CreateNewProc()` that outlives its creator is left with a dangling pointer. [D]
- "Parent" is also not stable: when a parent dies, exec hands its children to the grandparent (`exec_util.c`, `Exec_CleanupETask`). [R]
- A pthread worker that calls `RunCommand()` passes its slot on. The context's task is the main task, so the test in `__init_memstuff` accepts it. The new program then shares its caller's heap and locale. [D]

**vfork.** The parent plays the child by swapping about ten fields and later swapping them back (`__vfork.c`, `parent_enterpretendchild`, `parent_leavepretendchild`). On failure, `parent_createchild` leaves `VFORK_PARENT` set and never frees the parent signal. [R] Later children would be treated as vfork children. [D]

**Failed opens are not undone.** If an open hook fails in a duplicated base, `writestart.c:1611-1623` frees the base. It does not run close hooks, does not close relative libraries, and leaves the base slot pointing at the freed memory. [R]

**Exit code of modules.** `__callexitfuncs` is called only from `__stdc_program_end`, and I found no caller of `__cxa_finalize`. `__dso_handle` is 0 in every module. [R] C++ destructors that a module registers through `__cxa_atexit` therefore never run. [D]

**Code that closes itself.** `posixc_thread_leave` is code inside `posixc` and calls `CloseLibrary()` on `posixc`. If that is the last close and an expunge is pending, it returns into unloaded code. [D]

**Cycles.** `posixc` opens `usergroup`, which opens `posixc`. An exit handler that re-queues itself until it is last breaks the cycle (`__optionallibs.c`). [R]

**What is sound.** `errno` is one location per thread, and for a thread without a base its memory hangs on the task (`__stdc_threaderrno.c`). Exec frees saved slots with the task. Locale objects are counted and carry an explicit owner. [R] These parts name their owner, and I found no fault in them.

## 2. The responsibilities, by their nature

| Responsibility | Lives as long as | Who can know the facts |
|---|---|---|
| Heap, streams, descriptors, directory, environment, locale, exit list | a program run | whoever starts the run: DOS, `exec*()`, the startup code |
| `errno`, thread locale | a thread | the thread's creator (start), exec (end) |
| A library's private runtime state | the loaded module | the module's init and expunge code |
| State of one user of a library | from open to close | the caller |
| Code in memory | the last reference into it | the loader, but only if everyone who stores a function pointer says so |
| "On whose behalf?" | one call | only the caller |

Two conclusions follow [D]:

- **The C runtime cannot find out for whom it is opened.** `OpenLibrary()` carries a name and a version. An open by a library during its init and an open by the program look the same: same task, same return address. No cleverer test inside `stdc` can repair that. The information must come from the place that has it.
- **"Ending" and "freeing" are two things.** Ending has effects: flush, close, restore the directory. It must happen at a definite moment in the right task. Freeing only needs that nobody still points there. One counter serves both today, so a foreign reference delays the effects as well as the freeing.

## 3. What a sound architecture must guarantee

| Guarantee | Derived from |
|---|---|
| G1. Every resource has one owner, fixed when it is created and not guessed later. | logic (section 2) |
| G2. When a program ends, its streams are flushed and closed and its memory returned, whatever libraries it used. | C standard [K]; `malloc()` documentation [R] |
| G3. Steps that touch process state run in that process. | logic: `CurrentDir()` acts on the caller |
| G4. Code is not unloaded while a stored pointer or a return address leads into it. | logic |
| G5. The result does not depend on which program loaded a library first. | logic; shared libraries have many users |
| G6. A failed open leaves nothing behind. | logic; `NULL` gives the caller nothing to close |
| G7. Public base fields, function offsets, startup symbols and the `OpenLibrary()` contract stay. | compatibility |
| G8. Classic programs get no automatic cleanup of raw exec resources. | compatibility: AmigaOS programs may leave memory, ports or code behind on purpose [K] |

**Matters of choice:**

- whether a module gets its own heap or one shared "system" heap
- whether a library sees the program's locale or always "C"
- where the pointer to the context is kept
- what happens to threads still running at exit
- whether leaks are reported

G8 matters most for the scope. AROS should not become Unix. Ownership is needed for what the *C runtime* hands out, not for everything.

## 4. Architectures

### A. Repair the border at module init

Keep all structures. Add one rule: *a module's init runs outside any program*. The loader brackets `InitResident()` with fresh task storage, much as `NewStackSwap()` already does around a program. The open and vfork error paths are repaired separately.

- **Cost:** small. If done in `LDInit`, it also covers library binaries that are not rebuilt.
- **Burdens:** the loader, and memory. Each module with a runtime gets its own pool, created with 64 KB puddles (`malloc.c:133`). That is too much for a small m68k, so module pools need a smaller size.
- **Details to solve:** `CloseLib` must write the per-task slot only if the slot still names the base being closed. The fallback to the *parent's* slots must be switched off during module init.
- **Leaves open:** the guesses about threads, children and vfork.
- **Wrong if:** existing libraries need slots that were set during init, or need the first caller's streams.

### B. An explicit context in `stdc.library` (my proposal, with A as first step)

`__stdc_memctx` grows into a real object, the *runtime context*:

- It has a kind (program or module), a state (running, ending, ended) and a reference count.
- It owns the pool, global locale and exit list. `posixc` attaches the descriptor table, directory, umask and user IDs.
- Bases remain, with their public layout, but become views: thread state plus a pointer to a context.
- **Joining is explicit.** A thread is given its creator's context. A program run creates one. A module init creates one. vfork creates a second one, and the task switches its *current context* instead of swapping ten fields.
- **Ending is an event, not a count.** The owner ends the context, in its own task, and the effects run once. The count only decides when the memory goes. Later use of an ended context fails cleanly.
- A module context ends at expunge, while the code is still loaded. Its exit list runs there, which also gives module destructors their place.

The end event needs care. `__stdc_program_end` is too early, because destructors and the `EXIT` set run after it (`initexitsets.c`, `__startup_initexit`). [R] The right moment is the program's own close of its runtime. Once modules no longer count on that base, this close is the last one again, also for old binaries. [D]

- **Cost:** medium. `posixc` state moves, and `__vfork.c`, `__exec.c`, `__fdesc.c` and `__threadhook.c` change. Each call that needs program state goes through one more pointer.
- **Burdens:** the runtime's maintainers. Thread libraries must pass a context on; those that do not still need today's guess as a fallback.
- **Wrong if:** there is state that belongs to neither program, thread nor module; if old binaries read private fields that move; or if the fallback turns out to be the normal case.

### C. Program runs as an object of DOS

DOS gives each run a unique number at `RunCommand()` and process start, and announces its end.

- **Cost:** ROM code on every platform, and a new system contract.
- **Gain:** the only variant that also notices a program that ends without its exit code, for example through `RemTask()`.
- **Burdens:** DOS, and everyone who starts code by other ways.
- **Wrong if:** important programs start others without DOS, or if cleanup after an abort breaks programs that leave things behind on purpose (G8).

I would take only the *number* from C, as a later replacement for `pr_ReturnAddr` as identity. I would not put resource tracking into DOS.

### D. A private, statically linked runtime in every module

This removes sharing and therefore most questions.

- **Cost:** memory for every module, which excludes small m68k systems. Streams and heap blocks can no longer cross borders. Old binaries still need the shared libraries, so both worlds must be maintained.
- **Fits:** early ROM modules. `stdc.static` is already used there (`rom/exec/mmakefile.src`). [R]

**Recommendation:** A now, because it repairs real damage at one place. Then B step by step, starting with descriptors and directory. C's number only if tests show that `pr_ReturnAddr` really fails.

### Notions that could go

- **"Per opener" as a unit of ownership.** It is a technical way to get a base, not an owner.
- **"No CLI means pthread".** It should be said, not inferred.
- **`VFORK_PARENT` and `EXEC_PARENT` as messages to a child** through the parent's memory. They become an argument when the context is created.
- **`norootrellibs`.** Under rule A it is mostly unnecessary.

## 5. Who answers, and where it stands

These are two questions, and the present trouble comes partly from mixing them.

| Matter | Who answers | Where it should stand |
|---|---|---|
| Begin of a program run | the launcher (DOS or `exec*()`) | today the startup code; later perhaps a run number from DOS |
| End of a program run | the program's startup code | statically linked into the program, as now |
| Heap, locale, exit list | the program or module context | `stdc.library`, the lowest runtime layer |
| Descriptors, directory, umask, IDs | the same context | implemented in `posixc.library`, attached to the context |
| Module runtime | the module | `autoinit/functions.c` for rebuilt modules, `lddemon` for old binaries |
| Joining a thread | the thread library | one shared header for the hook record, instead of two copies |
| End of thread memory | exec | the task's memory list, as `errno` does now |
| Unloading code | the loader | `lddemon` |
| Withdrawing callbacks | whoever registered them | the module's expunge code |
| Task slots | their allocator | `task.resource`, which stays a plain store without policy |

The border between `stdc` and `posixc` is in the right place for *functions*, but wrong for *lifetime*. Both serve the same program, yet each decides alone who that is, with different rules.

`lddemon` should not know about C. Rule A respects this: it says only "no task storage is inherited during init", which is neutral.

## 6. What I do not know, and how to find out

1. **Is the main defect real at run time?** Use a freshly loaded `expat.library`. Run a program that opens it, allocates 10 MB and exits without `free()`. Compare free memory before, after, and after a library flush. If the memory returns at exit, my chain is wrong. For `posixc`, do the same with `freetype2`: call `chdir()` and leave a file open with unflushed data. Then check the Shell's directory, the file and the descriptor numbers.
2. **Does another program ever adopt a leftover base?** A comment in `__optionallibs.c` says so. The slot restore in `NewStackSwap()` should prevent it, and I could not explain the difference. Log every reuse in `OpenLib`.
3. **Which libraries depend on the first caller's state during init?** Build the system with rule A and log every slot read that finds nothing during init.
4. **How many processes without a CLI open `posixc` and are not pthreads?** Log this in `__init_fd`.
5. **What does a pool cost before its first allocation, and what do module pools cost on m68k?** I did not read the pool code. Measure it.
6. **Do existing binaries read private base fields?** Search third-party code. The sources cannot tell.
7. **What happens on SMP when a base is closed on one CPU while a child reads its parent's slot on another?** `GetParentTaskStorageSlot()` itself warns that the value may already be freed. A stress test is needed.

## My three weakest points

1. **The main finding is derived, not tried.** It joins facts from five places (loader, generator, init code, `stdc`, `posixc`). One condition I missed, such as a library being loaded earlier by a system process, would make it rarer than I suggest.
2. **Rule A may be too blunt.** I looked at the configuration of the libraries, not at what each one does during init. I also have no numbers for the extra memory on m68k.
3. **Architecture B is only a sketch.** I did not design its locking, the order of ending between `stdc`, `stdcio` and `posixc`, or its behaviour when a program is removed without running its exit code. Its true cost may be clearly higher than "medium".