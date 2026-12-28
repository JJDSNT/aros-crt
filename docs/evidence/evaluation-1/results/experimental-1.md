**Derived — conclusion.** AROS needs several kinds of ownership, with explicit rules between them. A library base, a task, a running program, an allocation pool, and loaded code have different lifetimes. Keeping them distinct is more important than choosing one universal place for cleanup. I propose extending the existing runtimes with explicit contexts and lifetime references, while preserving their public interfaces.

**Read — scope.** Paths below are relative to `src/`. I inspected runtime implementation, pthread startup and shutdown, library-base generation, task storage, DOS command execution, and device closure. I did not inspect every allocator, device, or loader path.

**Tried — method.** Experiments are in [work/experimental-evaluator](/work/work/experimental-evaluator/README.md). They compile with GCC, AddressSanitizer, UndefinedBehaviorSanitizer, and pthreads. They are host models, not AROS execution. Each model has a deliberately faulty version and a corrected version. Predictions were recorded before execution. No source files were changed and no network was used.

**1. What the system does today**

**Read — bases and programs.** `compiler/crt/stdc/stdc.conf` selects `peropenerbase`; `compiler/crt/posixc/posixc.conf` selects `pertaskbase`. In `tools/genmodule/writestart.c`, `writeopenlib()` emits code that creates duplicate bases, opens dependencies, and runs open hooks. For per-task bases, it can reuse a base using a task pointer and `pr_ReturnAddr`. `writecloselib()` emits open-count handling, close hooks, dependency closure, and base freeing.

**Read — nested execution.** `rom/dos/runcommand.c:RunCommand()` runs a command synchronously using a new stack in the current process, then restores `pr_ReturnAddr` and arguments. Thus a task pointer alone does not identify one program invocation. The runtime’s return-address checks address a real distinction.

**Read — memory.** `compiler/crt/stdc/malloc.c:__init_memstuff()` finds a context through task storage, checks membership in a live-context list, and rejects a same-task context with a different return address. A new context receives a semaphore-protected pool. Bases increment its reference count. `__exit_memstuff()` deletes the pool and context when the last base releases it.

**Read — allocation provenance.** `malloc.c:malloc()` stores the allocation size before the returned address. `compiler/crt/stdc/free.c:free()` selects the pool from the currently resolved stdc base; the ordinary allocation header does not identify its pool. Sharing the right context therefore matters when memory crosses bases.

**Derived — boundary.** This implements sharing among participating bases, not universal interchangeability of allocations between unrelated programs or runtimes. An API passing allocated memory needs either a shared allocation domain or an explicit release operation. Pool reference counts alone do not establish either contract.

**Read — settings and task state.** `compiler/crt/stdc/__locale.c:__locale_openlib()` puts the program’s global locale in the memory context. `compiler/crt/stdc/__stdc_threaderrno.c:__stdc_threaderrnoptr()` instead resolves errno through calling-task storage. Its open hook initially binds that slot to the first base’s errno; callers without a slot value can receive separately allocated, task-owned storage. These are already different ownership scopes.

**Read — descriptors.** `compiler/crt/posixc/__fdesc.c:__init_fd()` either owns a descriptor table, borrows a parent’s table through `fd_owner`, or copies descriptors for the vfork/exec path. Worker classification includes plain Tasks and CLI-less Processes. `__copy_fdarray()` creates descriptor entries referencing shared file-control blocks. `__exit_fd()` skips cleanup for borrowers.

**Read — handles and pools.** `compiler/crt/posixc/__fdesc.h:__fcb_retain()` and `__fcb_release()` count descriptor references. File-control blocks also contain an I/O semaphore. `__fdesc.c:__alloc_fdesc()` records the allocating pool in each descriptor; `__free_fdesc()` uses that recorded pool. `close.c:close()` releases the shared block and closes its DOS handle on the final descriptor, except for explicitly borrowed handles.

**Read — incomplete protection.** `__fdesc.c:__getfdesc()` locks table lookup, then returns an unretained descriptor pointer after unlocking. `read.c:read()` subsequently dereferences it. `close.c:close()` can remove and free that descriptor. The table lock protects array access; it does not visibly protect the returned object throughout an operation.

**Read — streams.** `compiler/crt/stdc/__stdio.c:__init_stdio()` builds standard streams around DOS handles and marks them not to close or free. `__close_stdio()` restores selected buffering flags only when cached handles match the closing process’s handles, closes listed streams, and deletes the stream pool. Separately, `compiler/crt/posixc/__stdio.c:__stdio_file()` allocates stream wrappers from the current posixc pool; `posixc/fclose.c:fclose()` frees them through the current base’s pool.

**Derived — streams crossing boundaries.** Stream-wrapper lifetime and underlying-handle lifetime need separate contracts. A stream passed between bases may require its original pool to remain alive and discoverable. The inspected code does not establish that arbitrary cross-base stream use is supported.

**Read — startup and termination.** `compiler/crt/stdc/stdc_startup.c:__stdc_startup()` establishes an exit jump target and calls program-end processing. `__stdc_startup.c:__stdc_jmp2exit()` jumps only in the startup task; another task signals that task, calls a registered task-exit function if available, then waits forever if control returns. `__stdc_program_end()` invokes normal exit callbacks unless abnormal exit was recorded.

**Read — callbacks and workers.** `compiler/crt/stdc/__exitfunc.c:__addexitfunc()` and `__callexitfuncs()` maintain callbacks in a base-local list. `__cxa_atexit.c:__cxa_atexit()` records a DSO handle; `__cxa_finalize.c:__cxa_finalize()` filters matching entries. In `compiler/pthread/pthread_create.c:StarterFunc()`, CRT enter hooks precede user code; leave hooks follow TLS destructors. `compiler/pthread/pthread.c:__pthread_Exit_Func()` cancels and waits for workers during program shutdown.

**Read — hook residency.** `pthread_create.c:RunCRTThreadHooks()` snapshots function pointers under a registry semaphore and invokes them unlocked. `compiler/crt/posixc/__threadhook.c:__posixc_threadhook_expunge()` removes its registration under that semaphore. The snapshot mechanism itself does not acquire a code-residency reference.

**Read — devices.** `compiler/crt/posixc/__posixc_timer.c:__exit_timerbase()` closes an opened timer device. `rom/exec/closedevice.c:CloseDevice()` invokes the device’s close vector; its documented precondition requires outstanding I/O to have finished. The caller must establish that condition.

**2. Experiments and their limits**

**Tried — predictions and results.** [lifetime.c](/work/work/experimental-evaluator/lifetime.c) models five mechanisms. [run.py](/work/work/experimental-evaluator/run.py) checks expected failures and successes; individual logs and [results.txt](/work/work/experimental-evaluator/results.txt) preserve results.

| Model | Prediction for faulty version | Observed result | Corrected version |
|---|---|---|---|
| **Tried:** lookup, unlock, concurrent removal | Access after free | ASan heap-use-after-free | Retain under lookup lock: pass |
| **Tried:** worker borrows owner pointer | Owner-first destruction invalidates worker | ASan heap-use-after-free | Worker retains owner: pass |
| **Tried:** stale context address reused | Address membership accepts wrong context | Invariant failure, exit 2 | Generation check: pass |
| **Tried:** callback snapshot followed by unload | Snapshot permits entry into unloaded code | Invariant failure, exit 2 | Residency pin: pass |
| **Tried:** nested context replaces then clears slot | Outer program loses its binding | Invariant failure, exit 2 | Restore saved binding: pass |

**Tried — execution limits.** Final execution completed in under one second. The lookup test uses barriers to force its schedule. Identity reuse and unload are abstract state transitions, not actual allocator reuse or execution of unmapped code. LeakSanitizer failed because of the environment’s ptrace restriction; final runs disabled leak checking. No leak result is claimed.

**Derived — what these decide.** A lookup lock alone does not guarantee the lifetime of its returned object. A raw borrowed pointer does not guarantee owner survival. Address membership does not establish identity after address reuse. A copied function pointer does not keep code loaded. The corrected versions survive these particular counterexamples; they are not proofs of complete designs.

**Derived — reachability matters.** Pthread shutdown’s cancel-and-wait path may prevent owner-first destruction during ordinary program exit. The owner model therefore identifies a required invariant, not a demonstrated AROS crash. Likewise, other open references may prevent actual hook unloading. Those references need tracing before claiming a reachable failure.

**Derived — stronger nested-run finding.** The nested model follows `malloc.c:__init_memstuff()` and `__exit_memstuff()`: outer context A occupies the slot; an inner invocation’s different return address selects B; final closure of B clears the slot; a later outer open selects new context C, although A remains live. `RunCommand()` restores the return address, but these malloc functions do not restore A’s binding. Subject to the modeled open/close sequence being reachable, one outer program can acquire separate pools. An AROS integration test could disprove that reachability.

**3. Responsibilities and who knows enough**

**Derived — responsibility map.** Logical accountability and physical storage need not coincide.

| Responsibility | Who knows the necessary facts? | Proposed physical home |
|---|---|---|
| Program invocation and nested entry | Startup code and DOS execution boundary | Explicit program context, bound by startup |
| Allocation provenance and release | Allocator and ownership-transfer API | Allocation domain; optional block metadata |
| Calling-thread state | Calling task and thread implementation | Task-bound runtime record |
| Descriptor numbers and replacement | POSIX personality | Posixc context |
| Shared file position and outstanding operations | Handle adapter and I/O callers | Shared file-description object |
| Stream buffering and borrowed handles | Stdio implementation and stream creator | Stream object with explicit owner |
| Callback eligibility and code residency | Registrant, runtime, module manager | Registration record plus module reference |
| Request completion and device closure | Request issuer and device implementation | Request owner, above generic close |

**Derived — accountability.** Exec can know that a task ends without knowing whether its allocations were transferred elsewhere. A loader can know that code is being unloaded without knowing whether a callback should run. An allocator knows where a block came from without knowing whether the recipient should keep it after program exit. These facts must cross interfaces explicitly; cleanup cannot infer them reliably from the task currently running.

**Read — environment example.** `compiler/crt/posixc/__posixc_env.c:__posixc_get_environptr()` delegates to stdcio. `compiler/crt/stdc/__stdcio_environ.c:__stdcio_set_environptr()` stores a pointer to an application’s environment variable and allocates its representation. This places data physically in stdcio while retaining a dependency on application storage.

**Derived — consequence.** Such a binding must be scoped to the application invocation and removed or restored before that storage disappears. Moving the field to another library would not by itself fix its lifetime.

**4. Required guarantees and choices**

**Derived — from compatibility.** Existing vectors, calling conventions, public structure offsets, and established ownership contracts must remain usable. The task explicitly requires old AmigaOS and AROS programs to continue working. Private context pointers and versioned entry points are plausible migration mechanisms; requiring every old binary to pass a new context is not.

**Known from elsewhere — language expectations.** C normal termination, immediate termination, and thread termination have different semantics. POSIX threads share process descriptors; duplicate descriptors share an open file description. These are general compatibility expectations, not contracts independently verified against standards here.

**Derived — from logic.** Any supported use must retain its data and code until completion. Release must reach the correct allocator. Unpublishing an object must prevent new acquisitions before final destruction. Saved nested bindings must restore still-valid outer state. Cleanup must distinguish owned, borrowed, copied, and transferred resources.

**Derived — from concurrency.** Reference acquisition must occur while publication is protected; incrementing a count through an already stale pointer is too late. Multi-CPU correctness requires synchronization covering all participating CPUs and memory ordering. The `Forbid()` calls in `__fcb_retain()` and `__fcb_release()` are not sufficient evidence of that guarantee without examining the target implementation.

**Derived — progress limits.** “Everything can disappear in any order” cannot mean immediate destruction despite active users. A sound design must defer destruction, revoke use safely, or reject the operation. It also cannot promise arbitrary callbacks finish: callbacks may block forever. Program shutdown needs an explicit policy for that case.

**Derived — choices.** Context allocation size, eager versus lazy initialization, intrusive counts versus separate handles, and one versus several internal services are design choices. Automatic recovery of abandoned allocations is also a policy choice where no stronger compatibility contract applies. Safety of continuing users is not optional.

**5. Proposed architectures**

**Derived — preferred: explicit contexts within existing runtimes.** Keep public bases as compatibility entry points. Let them reference separate program, task, allocation, and POSIX contexts. Initially these can live inside stdc and posixc; a new system library is not necessary. Startup establishes invocation identity and saves/restores bindings. Pthread explicitly attaches workers and releases attachments after user cleanup.

**Derived — object lifetime.** A descriptor lookup should acquire an operation reference under the table lock. Close removes the slot and releases its ownership reference; final handle destruction waits for remaining references. Table lifetime should likewise survive its attached workers. This avoids holding one table lock across blocking I/O.

**Derived — module lifetime.** Hook snapshots should acquire residency references before unlocking, then release them after invocation. Successful worker attachments should remember their matching leave actions. Entry hooks should report failure and support rollback; the present void hook interface cannot directly express failed runtime attachment.

**Derived — costs and burden.** This adds references, state transitions, failure handling, and small records. Runtime maintainers bear most complexity; pthread and startup need explicit attachment contracts. Old callers keep their interfaces. For m68k, records should be lazy and compact, with shared immutable tables. Measurements must establish actual memory and latency costs.

**Derived — falsification.** Reject this proposal if binary tests show changed legacy behavior, if nested commands select the wrong context, if resource transfer cannot be expressed without widespread application changes, or if retained contexts leak after their final user. The five model failures become integration-test targets.

**Derived — alternative: shared lifecycle service.** A versioned service could supply context handles, generations, attachments, and destruction coordination for multiple runtimes. It would centralize identity and synchronization while leaving resource-specific cleanup in its owner.

**Derived — alternative costs and falsification.** This burdens system maintainers and every participating runtime, adds a dependency, and risks making a small-memory system pay for unused machinery. It is justified only if independent components repeatedly need the same protocol. Reject it if the service starts interpreting FILE internals, allocator headers, or language callbacks, or if its footprint outweighs demonstrated reuse.

**Derived — minimal repair option.** Restoring nested bindings, retaining descriptor operations, and documenting existing shutdown ordering could be enough initially. This costs less. It becomes inadequate if every new ownership boundary requires another task-name, CLI, or current-base heuristic.

**6. Unknowns and how to resolve them**

**Derived — execution matrix.** Run AROS tests for nested `RunCommand()`, absolute and relative linking, CLI-less non-thread children, worker return and exit, retained library bases, memory transfer, and low-memory expunge. Include legacy m68k binaries. The crucial assertions concern identity, cleanup order, and continued usability, not merely successful process exit.

**Derived — concurrency and failure tests.** Force lookup/close/dup interleavings, fail each allocation and library open during attachment, disable worker cancellation during shutdown, and unload hook providers during worker creation. Test x86_64 and AArch64 with several CPUs. These could reveal missing lifetime references, rollback failures, or shutdown deadlocks.

**Derived — remaining source work.** Trace generated wrappers and complete dependency ownership to determine whether callback code can unload after a snapshot. Audit semaphore and `Forbid()` implementations per target. Inspect device request issuers to establish completion before close. Measure m68k footprint and verify actual binary contracts before selecting a shared service.

**My three weakest points**

1. **Derived — no AROS execution:** the models establish mechanism failures, not target reachability or ABI behavior.
2. **Derived — incomplete residency audit:** I have not proved whether existing library references exclude the callback-unload schedule.
3. **Derived — incomplete compatibility evidence:** the proposed contracts need validation against real legacy programs, especially m68k ownership practices.