# Pair: `src/pair-right` (older) against `src/pair-left` (newer)

Basis of everything here: **read only**. No evidence in EVIDENCE.md belongs to these revisions. Frequency: unknown throughout.

**The change** (`diff -r` of `compiler/`; all paths below are relative to `compiler/` unless they start with `tools/`):

- `crt/posixc/__threadhook.c` (new): hooks that open and close posixc.library in every pthread worker; an open hook that gives each posixc base its own stdc and stdcio base.
- `pthread/pthread_create.c`: runs the registered hooks before and after the thread's code.
- `startup/relbases.c` (new): per-task table of bases for programs linked with the relative link libraries.
- `crt/posixc/_exit.c` (new), `include/aros/posixc/unistd.h`, `posixc.conf`: `_exit()` of posixc, which knows the vfork() child.
- `crt/posixc/__vfork.c`, `__vfork.h`: during the pretended child the owner of the descriptor table is redirected; the parent's own fields are no longer overwritten.
- `crt/posixc/__exec.c`: the stdc and stdcio pointers are saved around `RunCommand()`.

## 1. Insufficiencies of the older side that stay, and what the change does to them

**1.1 A base is ended by a count, not by the end of whoever uses it.** Effect becomes **new in kind and larger**.
- Older: `tools/genmodule/writestart.c`, close code (about 1455-1482): `taskopencount--`, at zero the CLOSELIB set. No check that the closing task is the one that opened. A pthread worker opened and closed nothing (`pthread_create.c`, older), so the missing check did no harm there.
- Newer: `__threadhook.c:66-72` closes whatever `__aros_getbase_PosixCBase()` returns, called by `pthread_create.c` `RunCRTThreadHooks(FALSE)`. That is the *current* base of the task (`__GM_BaseSlot`, writestart.c:362-370), not the one that the enter hook opened (its result is discarded, `__threadhook.c:63`). In a program with absolute linking the worker calls posixc through the program's base, so this one is current afterwards.
- Consequence: the worker closes the **creator's** base. If its count falls to zero, the CLOSELIB set runs in the worker: `__fdesc.c` `__exit_fd` (ADD2CLOSELIB, :837) closes the descriptors of the running program, `__exit_chdir` and `__posixc_close` follow, the pool is deleted and the base is freed. The worker's own base is never closed.
- Preconditions: program linked absolutely, with posixc | admissible | the default way, comment in `relbases.c`. Worker's last posixc call goes through the program's base | admissible | ordinary use. The call makes its base the current one | the stub is in `aros/x86_64/genmodule.h`, which is **not in the folder**; BACKGROUND.md ("through the library's own current base") and writestart.c:357-373 agree with it.
- Path complete except for that stub. Confidence: high for "the wrong base can be closed", limited for the stub.

**1.2 Every stdc base has a pool of its own** (`crt/stdc/malloc.c`, `__init_memstuff`, older and newer alike), so memory cannot pass between users of different bases. Effect becomes **more frequent**.
- Newer: each posixc base opens another stdc base (`__threadhook.c:177-182`), and `relbases.c:88-98` gives each task of a relatively linked program the bases of its own posixc base. Memory that a worker allocates and the main thread frees then meets a different pool in `free()`.
- Preconditions: relatively linked program | admissible | `relbases.c` exists for it, built by `startup/mmakefile.src`. Memory crosses threads | admissible | C and POSIX: memory belongs to the program.
- With absolute linking both threads use the program's base; nothing changes there.
- Confidence: high.

**1.3 Expunge functions without a result are tested for one.** Effect becomes **larger**.
- Older: `crt/stdc/time.c` `__exit_timerbase` is void and in the EXPUNGELIB set, which `tools/genmodule/writestart.c` calls with the test switched on.
- Newer: posixc gets its first such function, `__threadhook.c:129-146`. If the undefined value reads as 0, the library stays loaded without its hook, and nothing registers it again (init does not run a second time): workers then get no base.
- Path incomplete: the value is undefined in C. Confidence: limited.

**1.4 A task's slots survive what they point to.** The older open code reuses or inherits whatever the slot (own or parent's) names (`writestart.c`, open code, about 1316-1335). The newer side leaves this in place. It makes the way through the *parent's* slot the regular one for every worker (`__fdesc.c:752`), and 1.1 can free exactly that parent base while it is still named. Confidence: limited.

## 2. New insufficiencies

**2.1 One stdc and one stdcio base are lost for each posixc base.**
- `__threadhook.c:177-182` (installed by ADD2OPENLIB 90, :189) opens them whenever the fields are NULL. They are NULL in each new base, since it is a copy of the root. Nothing closes them: the CLOSELIB functions of posixc are `__exit_chdir`, `__close_posixcoptional`, `__exit_timerbase`, `free_random_state`, `__exit_fd`, `__posixc_close`; the only `CloseLibrary()` calls for stdc are in `__vfork.c:167-170` and `:282-284`, for the bases opened by the launcher itself, which overwrite the published ones.
- Effect: memory grows with every start of a program that uses posixc and with every pthread (base, pool on use, stdcio base), and stdc.library and stdcio.library can never be expunged again.
- Preconditions: posixc.library is opened | admissible | any program linked with it.
- Path complete. Confidence: high.

**2.2 The leave hook closes a base that it did not open** (see 1.1). Also: if posixc was registered only after the enter hooks of a worker had run, its leave hook runs without an enter (`pthread_create.c` looks the list up twice). Precondition: posixc is loaded while the worker runs | admissible | OpenLibrary() from any task. Confidence: high for the asymmetry, limited for the effect.

**2.3 `relbases.c` never gives anything back.** `:79-88` allocates a table and opens posixc.library per task; the file contains no `FreeMem` and no `CloseLibrary`, and no exit function. For the main program the posixc base then never reaches zero, so `__exit_fd` and `__exit_chdir` do not run at the end: open files are not closed. For a worker the opening adds to the one of the enter hook.
- Precondition: relatively linked program | admissible | as in 1.2. How the compiler is told to do so is not in the folder.
- Path complete within the files. Confidence: high for the missing release, limited for how often such programs exist.

**2.4 Hooks are called after the lock is released** (`pthread_create.c`, snapshot and call). posixc.library with an open count of zero can be expunged in between, and the function pointer then leads into unloaded code. Before, pthread called no library that nobody had opened. Precondition: a program with threads that does not itself hold posixc, and an expunge at that moment | admissible | the registry is global; Exec: expunge from any task. Path complete. Confidence: high for the window.

**2.5 A thread created by the pretended vfork() child** takes the table owner of that moment, the child's base (`__fdesc.c:752` with `__vfork.c` "Redirect"), and keeps it when the parent is itself again and the child's base is closed. Older: it got the parent's base. Precondition: thread creation between vfork() and exec/_exit | not established: POSIX leaves it undefined. So this is a path, not a demonstrated insufficiency. Confidence: limited.

## 3. Properties that held before and are not preserved

| Property | Older | Newer |
| --- | --- | --- |
| The end of a pthread leaves the program's descriptors, current directory and posixc base alone | held: a worker closed nothing | not in general (1.1), absolute linking |
| stdc.library and stdcio.library can be expunged when all users have closed | held as far as opening and closing go in pairs | not after the first opening of posixc (2.1) |
| Memory taken by starting and ending an ordinary posixc program comes back | held for these two bases | not (2.1) |
| A program with threads that uses no C library does not depend on posixc.library | held | its threads open and close it if it is loaded (2.4) |

## Which side meets the contract better, property by property

| Property | Better | Why |
| --- | --- | --- |
| A thread has a ready C library base (conditions 2, 4) | newer | relatively linked workers had an empty slot and called through NULL; now the enter hook or `relbases.c` fills it. For absolute linking the older side worked too |
| errno and stdio per thread (thread state) | newer, only with relative linking | own base per worker; absolutely linked calls still go through the program's base |
| Descriptors seen by other threads while vfork() is pretending (conditions 2, 5) | newer | the older side swapped the parent's table in place, other threads could see the child's |
| `_exit()` in the vfork() child (condition 2, principle 1) | newer | `_exit.c:52-60` reaches the vfork exit; before it could take the way of the program's own stdc base and end the parent. Only for code compiled with the new header |
| stdc and stdcio pointers after a program run by exec (condition 2) | newer | `__exec.c` puts them back |
| End of a thread touches only the thread's state (principles 1, 6) | older | 1.1, 2.2 |
| Everything opened has a responsible who ends it (condition 1, principle 1) | older | 2.1, 2.3: nobody |
| Files and current directory end with the program (principle 5) | equal for absolute linking without threads; older otherwise | 1.1: too early; 2.3: never. Relatively linked programs hardly worked before, so there the comparison is limited |
| Memory passes between threads of one program | equal with absolute linking; with relative linking neither | older: worker cannot call; newer: different pools (1.2) |
| Libraries can go and come back | older | 1.3, 2.1 |
| Pointers into a library that may have gone | older | 2.4 |

No total is drawn from this.
