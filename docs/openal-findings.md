# Findings from the OpenAL port

Observed on 2026-12-24 while porting OpenAL Soft 1.24.3, a C++17 engine, to a resident `openal.library` ([aros-openal](https://github.com/JJDSNT/aros-openal), branch `claude/openal-1.24.3`). They are input for this project's gates. No correction was started here, and R1 stays on hold.

Baseline unless stated: hosted x86_64, pair `2026-12-22-d02e9b6ff6-gcc10.5`, upstream `d02e9b6ff6`, GCC 10.5.0. Other targets, native AROS and SMP were not tested. Source references are to that upstream revision.

Each finding is marked **observed** (a test here or in aros-openal shows it), **source** (read, not run) or **hypothesis**.

| # | Finding | Basis | Gate | Issue |
| --- | --- | --- | --- | --- |
| F1 | A C++ library loaded by a Shell command and then retained makes later commands of that Shell lose their output or hang | observed | R1, R2 | [0002](../AI_context/issues/ISSUE-0002.md) |
| F2 | A real C++ library leaks its loader's `umask` to later programs; a runtime process of its own prevents it | observed | R1, R4 | [0003](../AI_context/issues/ISSUE-0003.md) |
| F3 | Which program a task belongs to has no direct answer in AROS | source | R1 | [0002](../AI_context/issues/ISSUE-0002.md) |
| F4 | `getenv()` through a shared base reads the caller's variable but stores it for everyone | observed | R4 | [0003](../AI_context/issues/ISSUE-0003.md) |
| F5 | A library's exceptions abort unless it registers its own unwind tables | observed | **new, C++** | [0005](../AI_context/issues/ISSUE-0005.md) |
| F6 | Destructors of a library's static C++ objects never run | observed | **new, C++** | [0005](../AI_context/issues/ISSUE-0005.md) |
| F7 | The order of allocator, runtime, unwind tables and constructors is left to each port | observed, source | **new, C++** | [0005](../AI_context/issues/ISSUE-0005.md) |
| F8 | Thread-specific storage of tasks not created by pthreads is never freed | observed | R5 | [0006](../AI_context/issues/ISSUE-0006.md) |
| F9 | A reused pthread key shows the deleted key's value; destructors do not run for those tasks | observed | R5 | [0006](../AI_context/issues/ISSUE-0006.md) |
| F10 | GCC compiles a library's own `calloc()` into a call to itself | observed | toolchain | [0005](../AI_context/issues/ISSUE-0005.md) |
| F11 | Position-independent code links without an error and is refused only by the loader | observed | toolchain | [0005](../AI_context/issues/ISSUE-0005.md) |

F5 to F7 are treated in [C++ in resident libraries](cxx-resident-libraries.md). Reproducers: [tests/reproducers/openal](../tests/reproducers/openal/README.md). Logs: [docs/evidence/openal](evidence/openal).

## F1. The R0 defect with a minimal C++ library

A library with one global object and the ordinary automatic opening of the C runtime was loaded by a command of the Shell, then kept open by another process. Later commands of the same Shell write to a redirected output.

| Who loaded the library | Runs where later output was lost or a command hung |
| --- | --- |
| A command of that Shell; retained | **9 of 13** |
| Another process; retained | 0 of 6 |
| A command of that Shell; expunged after each command | 0 of 3 |

[Log](evidence/openal/retained-library-output.log). This agrees with the R0 mechanism (binding to the first client's base) and adds a consumer that is small and has nothing in common with Inference. The base that caused each failure was not traced. It is intermittent, so a candidate correction needs repeated runs: one passing run says little.

## F2. The loader's umask, and ownership by a process

The first OpenAL prototype opened `posixc` in its loader's task. The loader's `umask 123` appeared in later programs. The second one opened it in a process owned by the library, and later programs kept `022`. Audio was identical in both. [Log in aros-openal](https://github.com/JJDSNT/aros-openal/blob/claude/spatial-architecture/docs/evidence/2026-12-24-library-lifetime.log).

The finished library was tested again in the same way: `022` after a loader with `123`, in 3 of 3 runs ([log](https://github.com/JJDSNT/aros-openal/blob/claude/openal-1.24.3/docs/evidence/openal-1.24.3/loader-state.log)).

This is Inference's `src/runtime/crt.c` reused with almost no change. It is a second consumer of candidate C in [architecture](architecture.md), and shows that the technique isn't specific to Inference. It costs a process and its stack for each library, and has to orphan the process before it opens anything. **It remains a workaround in the consumer**: two ports now carry the same file.

## F3. Identity of a program

`openal.library` keeps a current context for each program, so it has to relate a calling task to a program. AROS has no call for that. The port uses the task that opened the library, then follows `et_Parent` in the ETask, and treats a task with a CLI of its own as another program. Its limits:

- children are given to their grandparent when their parent ends, so a task that outlives its program can be attributed to the Shell;
- an orphaned process has no relation to its program at all;
- a command run in the same process as its Shell can only be told from the next one by its opening and closing of the library.

This is the same question as R1's execution identity, from a consumer that isn't a CRT. An identity that R1 defines should be readable by libraries, not only by genmodule's code.

## F4. Caller-relative and owner-relative state in one call

With one `posixc` base used by two processes, each `getenv()` read the calling process's own local variable, but returned the same storage. After the child's call, the pointer that the parent held read `of-the-child`. [Log](evidence/openal/ctxprobe.log).

So a library with its own runtime gets the right environment but not a safe result. The lookup uses the calling task (`GetVar()`), the cache belongs to the base (`compiler/crt/posixc/getenv.c`). A resident-owner contract has to say, for each function, which side both the **input** and the **returned storage** belong to. OpenAL calls `GetVar()` with its own buffer instead.

## F8, F9. pthread and tasks it did not create

A resident library with the static pthread link library is called by tasks that pthreads does not know. `ctxprobe tls` runs 200 such tasks ([log](evidence/openal/ctxprobe.log)):

- **528 bytes lost for each task** that stored a value; 0 in the control without a store. `GetTLSValues()` (`compiler/pthread/pthread.c`) allocates `PTHREAD_KEYS_MAX` pointers for the task in a task storage slot. The slot ends with the task, and nothing frees the array. For a library that stays in memory this grows with every client.
- **0 of 205 destructors ran.** `pthread_getspecific()` documents this; `thread_local` objects and libstdc++'s per-thread exception state rely on them.
- **A new key returned the deleted key's value** (`0x5678`). `pthread_getspecific()` lists this under BUGS. libgcc's emulated TLS and libstdc++ each use keys from the module's 64, so a library's own key can meet a stale value.

POSIX requires a new key to read as NULL in every thread, so F9 is a defect and not only a limitation. OpenAL avoids all three by not using `thread_local` for state of calling tasks.

Directions to compare, none selected: release at task end through the existing task-exit hooks of `task.resource` or exec; a generation number for each key, stored beside the value; allocation of only the slots in use.

**Update, 2026-12-24:** continued in [pthread keys](pthread-keys.md), with more faults and candidate patches.

## New fronts

1. **C++ in resident libraries** (F5 to F7, F10, F11): [analysis](cxx-resident-libraries.md), [ISSUE-0005](../AI_context/issues/ISSUE-0005.md). It does not depend on R1's answer.
2. **pthread storage of foreign tasks** (F8, F9): [ISSUE-0006](../AI_context/issues/ISSUE-0006.md). It fits R5, but F8 and F9 are small and could be separate corrections before it.
3. **An identity that libraries can read** (F3): a requirement to add to R1, not a separate front.

## Not a CRT finding

The port also found a [race in ahi.device](https://github.com/JJDSNT/aros-openal/blob/claude/openal-1.24.3/docs/ahi-default-mode-race.md). It is recorded there and is outside this project's scope.

## Corrections to earlier statements

While porting OpenAL it was assumed that `getenv()` in a library with its own runtime reads the runtime process's environment. The test for F4 disproved that. It was also expected that a library's static destructors would run when its first client exits. They were never seen to run on their own in these layouts (F6).
