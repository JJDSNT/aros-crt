# Design of part 1: who runs, and whose is it

> **Environment, added 2026-12-28.** "AArch64 with four processors" here means a guest with four virtual CPUs in QEMU. That the tasks ran on several was not shown, so these runs count as one CPU until they are repeated; none is a qualification on hardware. [What each environment can show](validation-environments.md)

2026-12-27. Part 1 of the [definitive implementation](evaluation-before-4c.md#order-proposed) (4C-1). **[Approved](contract-decisions.md#2026-12-27-part-1-approved-implementation-begins) by the owner the same day.** The text up to *For the owner* is what was approved; what was made more precise before the code is [below](#precisions-before-the-code). All names are provisional. *Read* = read in the source at `5e0716c030`; *proposed* = our choice; *expected* = to be shown.

## In short

1. **An *owner* is an object of the system:** a run of a program, or a loaded library. It has a count of holders, a number that is never given twice, and a list of those who want to hear of its end.
2. **Each task knows in whose name it works now**: its *context*. A nested run puts a new context on top and takes it away at its end.
3. **Both live in `task.resource`**, reached by private functions. The place in the task is a field that [exists and that nobody uses](#where-the-context-lives). *So identity needs no storage slot, and does not depend on their repair.*
4. **Nobody is found by name any more.** Who wants to hear of an end enters itself *at that owner*. The *start* of a run needs no notice to anybody: its list is simply empty.
5. `dos` makes and ends runs, `lddemon` makes and ends owners for libraries, `libpthread` lets a thread join. The C libraries only ask.

This replaces the prototype's four named registers, its slot *in a run*, and its records on the stacks of other tasks. **Part 1 alone changes hardly anything a program can see.** It lays what memory (2), files (3) and threads (4) stand on.

## What it has to meet

| From | Requirement |
| --- | --- |
| [contract](task-life-contract.md) E1 | an end in three steps: logical end, withdrawal, release |
| E4, W1, W3, T4 | detaching; one responsible for each task; a library's thread outlives the client; `RemTask()` frees nothing twice |
| N1, N2 | one `errno` for each task in each run |
| [A2, A4, A5, A7, A10](aros-guarantees-needed.md) | room before the run begins; identity that is no address on a stack; m68k loads in another process; no address taken for a name; no hooks by name |
| [SMP](smp-design.md#rules) | rules 1 to 6 |
| K2, K3 of the [findings](../AI_context/findings.md) | no new public function in `dos.library`; small steps on master |

## The objects

```c
struct Owner {                  /* a run, or a loaded library */
    struct MinNode   ow_Node;       /* list of all owners */
    struct SignalSemaphore ow_Lock; /* for everything below */
    ULONG            ow_Number;     /* never given twice */
    UBYTE            ow_Kind;       /* RUN, MODULE */
    UBYTE            ow_State;      /* OPEN, CLOSING */
    ULONG            ow_Holders;
    struct MinList   ow_Clients;    /* who wants to hear of the end */
};
struct Context {                /* one task, working in the name of one owner */
    struct Context  *cx_Previous;   /* the run around this one */
    struct Owner    *cx_Owner;      /* holds a count */
    struct Task     *cx_Task;  ULONG cx_TaskID;
    APTR             cx_CData;      /* one word for stdc: errno and the like */
};
struct OwnerClient {            /* lies in the client's own base: no allocation */
    struct MinNode   oc_Node;
    APTR             oc_Key;        /* whose: the address of the library's base */
    void           (*oc_End)(struct OwnerClient *, ULONG how);
    void           (*oc_Gone)(struct OwnerClient *);
};
```

**Context and owner are two things** because the contract asks two questions: in whose *context* does a task run, and who is *responsible*. Threads of a program have a context each and one owner. That gives N1 and N2 without further means: a new context begins with `errno` 0, and the outer one keeps value and address.

### Operations

| | Does | Fails |
| --- | --- | --- |
| `BeginContext(owner, kind)` | without an owner: makes a new one and enters it. With one: joins it | no memory; the owner is closing |
| `EndContext(context, keep)` | leaves; whoever made the owner also ends it, unless `keep` | never |
| `EndOwner(owner, how)` | ends an owner that was kept | never |
| `CurrentContext(make)` | the calling task's; can make one when there is none | no memory, only with `make` |
| `HoldOwner()`, `DropOwner()` | a count; the last one frees | holding fails if closing, unless one is held already |
| `AddOwnerClient()`, `FindOwnerClient()`, `RemOwnerClient()` | enter, look up by key, leave | entering fails if closing |

### Where the context lives

`struct IntETask` has a field `iet_RT`, *"Structure for resource tracking"*. *Read:* it is in every target's structure, cleared when the task is made, and **no line of the tree reads or writes it**. `task.resource` already includes this private header for the slots.

| Compared with a slot | |
| --- | --- |
| writing cannot fail | a slot may need a longer array (A2) |
| nested runs | today a nested run writes into the slots of its caller: the code in `NewStackSwap()` that would put them aside is switched off (read, `#if (0)` in `task_init.c`). Were it switched on, *the caller's slots would be lost whenever there is no memory for the copy*. The field needs no copy: the outer context is reached through `cx_Previous` |
| 68k programs in the emulator | do not go through `NewStackSwap()`, but do go through `RunCommand()` |
| old values in a number used again (F25) | cannot happen |
| other tasks read it? | never. Whoever needs an owner of another task is *given* it, with a count |

*Remains with slots:* the base through which a call came, written at each entry of `stdc` and `posixc`. For that F25 stays a prerequisite.

## Beginning and end

### A command of a Shell

| Step | Who |
| --- | --- |
| 1. `BeginContext(NULL, RUN)`, before anything of the caller is changed. No memory: `RunCommand()` returns -1 with `ERROR_NO_FREE_STORE`, as it is documented | `dos` |
| 2. the program runs. The first C library it opens enters itself with the owner | program |
| 3. it returns, from `main()`, `exit()` or `Exit()`: all three come back to `RunCommand()` (*read*: `Exit()` jumps into `CallEntry()`) | |
| 4. `EndContext()`, **while the program's output, stack, rights and segments are still there**; `IoErr()` is kept | `dos` |

**Inside step 4**, the three steps of E1:

1. *Logical end:* state becomes CLOSING under the lock. From here nobody can enter, join or begin to hold.
2. *Withdrawal:* each client's `oc_End()` is called once, the last one entered first, **without any lock held**, in the task of the run. It gives back what acts outside, and lets go of everything it holds of *other* owners. Then the context is taken off the task. *After that the next program may start.*
3. *Release:* the count goes down. Whoever takes it to 0, now or much later and in any task, calls `oc_Gone()` and frees the record. `oc_Gone()` frees memory only: *it may run in a foreign task, where a file handle of the dead process means nothing* (F50).

### Others

| | |
| --- | --- |
| **A process** | its context is made *when something first asks for it*; `dos` ends it in `DosEntry()` if there is one, after the process's own exit function (`pr_ExitCode`) and before its streams are closed. Processes without a C library pay nothing. If memory is short, opening the C library fails, and that can be reported; `DosEntry()` could tell nobody |
| **Boot shell, BCPL programs on m68k** | the other callers of `CallEntry()` and `BCPL_thunk()`. `internal_RunBootShell()` is a run around which another program goes on: bracket as in `RunCommand()`. BCPL callbacks (`BCPL_WaitPkt()`) are *no* runs |
| **`RemTask()`** | `task.resource` stands in front of it already. *Of itself:* all contexts of the task end, the inner one first, before exec takes over. *Of another task:* **after** exec has stopped it, for on another processor it may still be running; found by task *and* `cx_TaskID`, as the `ETask` is gone. `how` says *not in the task of the run*, and then nothing may be flushed or waited for. *A task that calls `RemTask(NULL)` under `Forbid()`*, as some do before their code goes away, loses that protection if a client waits: known limit, case of P2 |
| **A crashed task** | holds its owner until somebody removes it. As today |
| **`vfork()`, `exec()`** | the program started by `exec()` is a run of its own. What it inherits is handed over by `posixc` on purpose, from `cx_Previous`; no other state is seen through it |
| **Detaching** with `detach.c` | nothing to do. *Read:* the first process opens no C library, and the whole program runs in the second, which is a run of its own. E4 holds by itself |
| **A plain task** | has no context, and borrows whatever base it uses, as today (limit L2). One that opens the C library itself gets an owner, ended at `RemTask()` |

## Libraries as owners

| Step | Who |
| --- | --- |
| 1. `BeginContext(NULL, MODULE)`, before the `Forbid()` around `InitResident()`; no memory: loading fails | `lddemon` |
| 2. the library initialises. What it opens is opened in its own name. Loading of others inside nests | library |
| 3. `EndContext(context, keep)`. If nobody holds or entered, the owner goes at once: *most libraries use no C library and cost nothing* | `lddemon` |
| 4. at unloading, after the library has left the list and **outside `Forbid()`**: `EndOwner()`, then `UnLoadSeg()` | `lddemon` |

- **The bracket stands around `InitResident()`, in the task that calls it.** So it is right on x86 (task of the opener) and on m68k (process of `lddemon`) without a difference. *Read:* there are three such places in `lddemon.c`: disk libraries, m68k code without a resident, and resident ones that had been flushed.
- **How code knows whose it is:** when a module is initialised, `CurrentContext()` names its owner. It keeps that, with a count. *The same line serves a program and a library.* So a thread made by a library joins the library (W1, W3), and nobody walks through segments (S7) or judges by return addresses. Our repair of `libpthread` finds this out in another way (`__aros_modulebase`); *whether that becomes unnecessary is seen in part 4, and is no reason to hold that repair back*.
- **A library with a base for each client** finds its base by `FindOwnerClient(current owner, its own base)` instead of by task, `pr_ReturnAddr` and name. Ten programs that leave by `Exit()` then no longer share one base (A4). *Still one base for each task, as now.* Needs linking again; old ones behave as today.
- **`oc_End` and `oc_Gone` are code of the client.** A library therefore refuses to be unloaded while one of its entries exists. *Read:* a function in `EXPUNGELIB` can refuse. A count of openings would not do, because closes are not balanced (A9).
- *Part 5 decides* who does step 4 when memory is short and the caller holds `Forbid()`. Fixed here: once, not under `Forbid()`, after the last opener.

## Several processors

| Place | Here |
| --- | --- |
| **S1** address used again | no pointer without a count, so nothing to compare. The number is for messages and tests |
| **S6** two locks in both orders | order: *list of owners*, then *one owner*. Clients are called with none held, so their locks cannot come between |
| **S8** records on other stacks | none left |
| **S7** segments being walked | not done any more |
| **S2, S4** use of an owner that is ending | enter first; entering fails if it is closing |
| **S9, S10, S12** last thread, base that is freed too early | the means is here (count, two functions); used in parts 3 and 4 |
| **S13, S14** | `lddemon`'s own lists: part 5. No question *are you busy* is part of this interface |
| **S15** `lib_OpenCnt` in genmodule | under the owner's lock for bases of this kind; the rest stays independent |

`CurrentContext()` reads the caller's own field, without a lock. `Forbid()` appears nowhere as protection. **Two owners' locks are never held together.**

**The danger that is left is a circle:** a library holds a run, the run holds the library, and neither ends. Rule: *`oc_End()` lets go of all it holds of others.* A test build lists owners that are CLOSING and still held, with the holders.

## Alternatives

| | Why not |
| --- | --- |
| **Hooks under a name** (the prototype) | anybody can enter (A10); all are called for all programs; a limit of four; a lock around foreign code |
| **Two more messages in `AddTaskNotifyHook()`** | exists, and is close. But it calls *everybody* for each program and holds its semaphore meanwhile. An end that closes files would stop the making of tasks in the whole system. Its five users in the tree would get messages they do not know |
| **Slots alone**, emptied for each run | no notice of an end; can fail; F25; a library's worker has no run to look at |
| **`pr_ReturnAddr`**, as today | an address used again; no end; none for plain tasks |
| **A function or field in `dos.library`** | K2. Also does not see `RemTask()` |
| **A resource of its own** | the same as this, plus one more module that has to stand in front of `RemTask()` too |
| **In exec** | exec's structures and locks are about to change (K4) |
| **The program's startup code reports** | old programs do not; `Exit()` and a crash pass it by |

**Against this design speaks:** `task.resource` learns what a run is, which until now nobody knew. Nine private functions, for which its table has four free places; the other five would be appended (K3 asks for the former). It uses a field that belongs to exec. *These are the points at which upstream may object. They touch the place, not the idea: objects and rules would be the same in a resource of its own.*

## Structural efficiency

| | |
| --- | --- |
| **E10** start of a program | no search by name, no hooks at the start; one allocation. *Aim:* a program without a C library at most 2 µs over the base (108 µs), one with it not above the prototype (118) |
| **E12** files closed under a lock | cannot happen: clients are called without one |
| **E2** one `stdc` for each owner | becomes possible (`FindOwnerClient()`); done in part 2 |
| **E1** tables of functions | not touched; part 2 |
| **Memory** | proposed limits: 0 bytes for a process or library without a C library; at most 256 for each run |
| **`errno`** | one read of a field instead of a slot; *aim: not slower than today* |

## Predictions and *Red*

A small probe, C programs, and *a build of `task.resource` with stops*, so that a moment is hit on purpose. Each has a wrong case that must fail. *Unchanged* stands for `5e07+close1`.

| | Case | Unchanged | Part 1 |
| --- | --- | --- | --- |
| **P1** | two commands of one Shell, and one inside another: told apart? the outer one the same afterwards? | commands have the same `pr_ReturnAddr` | **three different numbers, outer unchanged** |
| **P2** | end by `return`, `exit()`, `Exit()`, `RemTask(NULL)`, `RemTask()` by another | nobody is told | **told once each time**, in the right task or marked as foreign |
| **P3** | each allocation of a start fails once | starts with its caller's state | **`ERROR_NO_FREE_STORE`**, caller intact, nothing lost |
| **P4** | an owner's address comes back while an old holder lives (S1) | taken for the old one | **cannot come back while held** |
| **P5** | two tasks: one ends an owner, one enters or loads, stopped between the locks (S6) | prototype: both wait | **both go on**; entering is refused |
| **P6** | an owner ends while a thread holds it | - | `oc_End` at once, **`oc_Gone` once, at the last one** |
| **P7** | a library loaded by a program that then ends; one that loads another; one that fails to load | the library uses the program's context | **the library is its own owner**, still there afterwards; nothing left of the failed one |
| **P8** | thread of a program and thread of a library, each asks whose it is | both the same | **run; library** |
| **P9** | ten programs with `z1` open leave by `Exit()`, `z1` linked again | one shared base | **ten**; old `z1`: as now |
| **P10** | `errno` in a nested run (T10) | begins with 77 | *with stdc using the context:* **0; outer value and address back** |
| **P11** | `IoErr()` after a command; 68k program in the emulator; `exec()`; detached program | as documented | the same |
| **P12** | whole suite, B1, old binaries | results on record | **no change**, except T10 *errno* |

**What would refute it:** a program end that comes to neither `RunCommand()`, `DosEntry()` nor `RemTask()`; an owner that is never released with all programs ended; a stock program that needs its caller's context; a start more than 2 µs slower without a way out.

## In which order, if accepted

`task.resource` with probe (P1 to P6) · `dos` (P2, P3, P11) · `lddemon` (P7) · genmodule and `libpthread` (P8, P9) · `stdc` for `errno` (P10) · all (P12). Each step can be built and tested alone, and the system works after each.

*m68k is tried at the second step*, because of BCPL and loading in `lddemon`'s process, not at the end.

## What it does not settle

- **A library linked long ago that opens another library during a client's call** does so in the client's name: nobody has said otherwise. When the client ends, that base loses its contents while the library still names it. *Proposed:* the base itself stays until it is closed, as today, and calls through it fail cleanly. Part 2 has to show that; linking again removes the cause.
- Which memory and which files belong to whom: parts 2 and 3. A thread that cannot be ended (QA-107): part 4; *this design makes it neither better nor worse, and it stays not met*.
- Libraries in the kickstart, initialised before there is any context: the owner is made when first asked for. *Not checked for any of them.*
- Several processors: by reading only.

## For the owner

1. **The place:** owner and context in `task.resource`, with private functions, and the unused field of exec's private structure?
2. **A new C library needs the new `task.resource`.** Without it, it refuses to load and says so, and does not fall back to today's behaviour. Agreed?
3. **The late opening by an old library** counts for the running program until the library is linked again. Acceptable as a limit of *old* binaries, to be judged with part 2?
4. May the code of part 1 begin in the order above?

## Precisions before the code

2026-12-27, after the approval, for the four points the owner named. *Where they differ from the text above, these hold.*

### The lock

**One short lock for owners, contexts and lists of clients, and no semaphore in any owner.** Without SMP it is `Forbid()`, with SMP a spin lock with interrupts off, as `task.resource` guards its slots already.

- *Why not a semaphore:* a task that is removed while it waits for one, or holds one, leaves it broken for everybody. And who waits breaks a `Forbid()`, while the end of a library happens under one (A6).
- *What is done under it:* moving a node, counting, walking a short list. Never allocation, never foreign code, never a second lock. **So the order of locks (S6) has no subject here any more.** The locks of blocks and files (rule 4) belong to the C library, parts 2 and 3.
- *Price:* one lock for all owners instead of one for each. To be measured when several processors can be.

### Functions of a client while its library is unloaded

| Danger | Answer |
| --- | --- |
| the library goes while its entry exists | it refuses while its counter `oc_Users` is not 0 |
| **it goes while the last instructions of its function still run**: a function cannot itself say *I am done* | **`task.resource` counts down, after the function has returned.** The counting down is the last thing done |
| the function is in a *program*, whose code is gone after its end | such an entry is marked *end only*: it is dropped before its one call, and never touched again |
| the base is closed by somebody while the run ends | closing returns whether the caller is the last. If the end has begun, he is not, and must not free |
| **the owner is gone, but a base opened in its name is still open** (the late opening by an old library) | contents go, **the base itself stays until it is closed**, by whoever comes last. No invalid reference. *Its price: a program that leaves by `Exit()` leaves its bases behind, each its own instead of a shared one. Part 2 has to settle that* |

One function with three phases: `END` (once, in the run's task or marked as foreign), `GONE` (contents, memory only, any task), `FREE` (the base, only if nobody has it open).

`FindOwnerClient()` counts the use in the same step, under the lock. *Found, and then freed by another thread before it was counted* cannot happen.

### Ends at the same time

- **CLOSING is entered once,** under the lock; a second caller sees it and does nothing.
- Each client is moved to the list *ended* **before** its function is called. So a client is called once, and none is lost if the ending task is removed in the middle: whoever removes it goes on with the rest. *The function that was interrupted is not called again;* its `GONE` still comes.
- **A task removed by another** has no `ETask` afterwards. Its contexts are therefore in a list of `task.resource`, and are looked for *after* exec has stopped it.

### Circles

**A holder never delays an end, only the release of a record.** So a circle cannot stop a program or a system; it can only keep memory. Against that: `END` lets go of all that a client holds of others; code of a program or library that remembers its owner enters as *end only* instead of holding; and the probe lists owners that are CLOSING and still held.

### Numbers

`UQUAD`, counted under the lock, never 0. A million runs a second would use it up in 584 000 years. **And nothing rests on it:** a pointer to an owner is always covered by a count, a context or an entry. The number is for messages and tests. *`cx_TaskID` is exec's, with 32 bits.* It is compared only between the stop of a task and the clearing of its contexts; to be wrong, 2³² tasks would have to be made in between.

### Smaller things

- `errno` lies in the context itself (two words for the C library), so a thread needs no further allocation.
- `EndTaskContext()` also ends contexts above the given one, which a program left behind by `Exit()`.
- The nine functions are *appended*. The four free places may once have had an owner; nobody has looked into that.
- **Apart from its place:** the rules are in one file that knows neither the field nor exec's structures. Moving it to another module changes two macros and the table of functions. *The same file is compiled for the build machine* and tested there with real threads on several processors.

## Step 1: `task.resource`. Predictions

Written before the code.

| | On the build machine, 8 threads, with ThreadSanitizer | |
| --- | --- | --- |
| H1 | owners begun, joined, held, ended, dropped at random; clients entered, found, released during the end | each client `END` at most once, `GONE` once if it was there at the end, `FREE` or *last* exactly once; nothing left; no race reported |
| H2 | two ends at the same time; a removed ender whose rest is taken over | each client once |
| H3 | the library goes as soon as its counter is 0 | no function of it runs afterwards |

| | In a guest: `ownertest` | Control kernel | New |
| --- | --- | --- | --- |
| O1 | nested contexts: numbers differ, the outer one comes back, its two words unchanged, those of the inner one begin with 0 | no such function | right |
| O2 | end by return, by a task that removes itself, by one that is removed: called once, marked own or foreign | - | right |
| O3 | a second task holds the owner: `END` at once, `GONE` at its drop, in *its* task | - | right |
| O4 | joining and entering refused when closing | - | right |
| O5 | base still open after the end: contents gone, base there; last close frees | - | right |
| O6 | 10 000 owners: memory back to the byte | - | right |
| O7 | no memory for a context: refused, nothing changed | - | right |
| O8 | time for begin and end | - | below 2 µs |

**Faults put in on purpose,** each has to be found by at least one test: counter down before the call; client not moved before its call; release that ignores a running end; joining a closing owner; found without counting; contexts of a removed task forgotten.

## Step 1: results

2026-12-27, hosted x86_64, one processor. [Patch](../patches/part-1/0001-task-owners-and-contexts.patch), tests in [`tests/part-1`](../tests/part-1), records: [build machine](evidence/part-1/step-1-host.txt), [guest](evidence/part-1/step-1-guest.txt).

| | | |
| --- | --- | --- |
| H1-H3 | as predicted | 8 threads; no race for ThreadSanitizer, no use after release for AddressSanitizer |
| Six faults | **each found** | the joining of an ending owner by the deterministic case only, not by chance |
| O1-O7 | control kernel: no such functions. New: **20 of 20,** three runs | 10 000 owners: 0 bytes left |
| O8 | 0.36 to 0.44 µs for begin and end, 0.48 to 0.66 µs with one client | limit was 2 µs. `CurrentTaskContext()`: 4 to 5 ns |
| Slots | same verdicts as before, 8 of 13 | their repair is not in this patch |

**Found on the way: `task.resource` did not say its version.** genmodule fills in neither version nor size for a resource, so a client could not see whether the functions are there; my own test jumped to address 0 on the control kernel. The new one fills them in, an old one reads as 0. Version 1.9 is for people and messages; what decides is the size, because it shows that the functions are there. For all resources together that would be a repair of genmodule: F62 in the [findings](../AI_context/findings.md), not part of this. *Refusing openly, as decided, rests on this:* `TASKRES_HASOWNERS()`.

**Order of work, honestly:** the rules and their test for the build machine were written together. *Red* is the control kernel, which has no such functions, and the six faults; not a run of the test before the code.

**Limits.** A task removed by another between two of the short sections can leave one record behind, as any `RemTask()` on a task at work leaves things behind. Several processors: only the rules, on the build machine; the variant of `task.resource` with a spin lock is not built yet. m68k: with step 2.

## Step 2: `dos`

2026-12-27, hosted x86_64, one processor; [patch](../patches/part-1/0002-dos-start-and-end-of-a-program.patch), test [`runtest`](../tests/part-1/runtest.c). *Red* is the new `task.resource` with the `dos` of the base.

| | [*Red*](evidence/part-1/step-2-red.txt) | [*Green*](evidence/part-1/step-2-green.txt), three runs |
| --- | --- | --- |
| P1, P2, P3, P11: 15 checks | 6: nobody is told of the end of a program; failing memory leaves `IoErr()` at 0 | **15** |
| 1000 programs | - | 0 bytes left |
| `RunCommand()` of a program without a C library, four pairs of runs alone on the machine | 2.8 to 3.0 µs | 3.2 to 3.4 µs: **about 0.35 µs more**, limit 2 µs |

- *The two checks of `IoErr()` pass in Red as well*: there nobody is called who could spoil it. They count only in Green, where the called function does.
- `dos` calls itself 50.96. With an older `task.resource` it works as before and tells nobody; then a C library that needs owners must refuse.
- *A mistake on the way:* a missing header made `IoErr()` a call without its base, and the first guest crashed. The build script now refuses such warnings.

**Whole suite with steps 1 and 2:** [172 verdicts, none different](evidence/part-1/suite-steps-1-2.txt) from the control kernel, one run each.

## Step 3: `lddemon`

2026-12-27, the same; [patch](../patches/part-1/0003-lddemon-a-library-is-its-own-owner.patch), test [`loadtest`](../tests/part-1/loadtest.c) with libraries made by hand, so that neither genmodule nor a C library takes part.

| | [*Red*](evidence/part-1/step-3-red.txt) | [*Green*](evidence/part-1/step-3-green.txt), two runs |
| --- | --- | --- |
| P7: 10 checks | 3; the library works in the name of the program, and the guest does not even end: the end of the program calls code that was unloaded | **10** |
| 50 rounds of loading and unloading, with one that refuses | - | 0 bytes left |

**Changed from the design:**

- **The key between a library and its owner is the list of segments, not the base.** A library with a base for each client is closed through *another* base than the one that was loaded.
- **`lddemon` has no list and no lock of its own.** Its records are clients of an owner that belongs to `lddemon`, so `task.resource`'s lock guards them, with several processors too.
- **A module in ROM never says that it has gone** (no segments). What it left ends when it is set up again. At most one owner for each such module waits like that; its code does not go away. *Improved the same day, [below](#the-key-between-a-module-and-its-owner).*
- *`UnLoadSeg()` for a library with an owner now comes after `Permit()`.* If the caller has a `Forbid()` of its own, as the flushing of memory does, the end runs under it, and a client that waits breaks it. Known from [unloading without waiting](unloading-without-waiting.md), belongs to part 5.

### The key between a module and its owner

2026-12-27, on three questions of the project owner: segments used again; modules without segments; loading and unloading at the same time, with several processors above all. **The model of owners did not change. The association in `lddemon` needed four additions.** `loadtest` has six more checks for them: [*Red*](evidence/part-1/step-3b-red.txt) 13 of 16 with step 3 as it was, [*Green*](evidence/part-1/step-3b-green.txt) **16 of 16, three runs.**

**The list of segments is a key, not an identity.** The identity is the owner: a pointer covered by counts, and a number never given twice.

| Question | As it was | Added |
| --- | --- | --- |
| **The same segments again** (S1) | right: the record is taken away before `UnLoadSeg()`, so an address comes back only when no record has it. **39 of 40 reloads came to the same address, 40 of 40 owners were told right** | **A.** a module unloaded past `lddemon` would leave a record. The next load at that address recognises it, says so, and gives the owner up *without calling* its clients, whose code may be gone. Not tested: nobody in the tree was found to do it. **This prevents a call into code that is gone, but it leaves the owner an orphan: solved [below](#a-module-unloaded-past-lddemon)** |
| **Modules without segments** (S2) | key is the resident; the end came only when the module was set up again: safe, but late (*Red*) | **B.** `RemLibrary()` looks whether the module has left the system's list, and ends it then. If it goes later, at its last close, it is still ended when it comes again |
| | | **C.** the *kind* belongs to the key. On m68k a BPTR is an address divided by four and can equal the address of a resident. *Found by reasoning, not tested* |
| **At the same time** (S3) | one call to expunge returns the segments once, so one task has them; searching and taking away are under `task.resource`'s lock. **Gap:** between the module's appearing in the system's list and its record (*Red*). `Forbid()` closes it with one processor, *unless* the module waits after `AddLibrary()`; genmodule's code does not, a library made by hand may. With several processors it does not close it | **D.** `RemLibrary()` declines a module that *another* task is still setting up. It never waits for that, so a `Forbid()` of its caller holds. Opening and closing are kept out by the lock of the object already |

**Still open:**

- **Modules set up while the system starts:** [answered below](#initresident-the-one-place-where-a-module-becomes-an-owner), but for what they open *later*.
- **Several processors: compiled only.** `lddemon`, `dos` and the new files of `task.resource` compile for that variant without complaint; nothing of it has run.
- Flushing memory runs the end of a module while the system's lists are locked, as it does with the module's own expunge today. Part 5.

### A module unloaded past `lddemon`

2026-12-27, on a question of the project owner. **A limitation that is not solved, and it breaks our own invariant** that each owner ends once and releases what it holds. *Read in the code, not shown by a run.*

When the old record is thrown away, as in addition A, nobody takes the last count of its owner. So these stay for good:

- the record of the owner, and what its clients hold: bases, and later memory and files;
- the counter `oc_Users` of each C library that was entered, so **that library can never be unloaded again**.

Nor is it certain to be noticed at all: only a later module *at the same address* shows it. And ending the owner at that moment is no way out: an entry marked *end only* lies in the module's own data, so even walking through the list would touch memory that is gone.

**The proposal: notice it before the code goes, not after.** `UnLoadSeg()` is where segments are given back, and it looks up its own records by the same key already. If it asks `lddemon` first, the owner gets its ordinary end while the code is still there, whoever unloads. Addition A then remains as a guard for memory that is freed without `UnLoadSeg()`, for which no owner can be ended safely.

| | Case | Now, predicted | With the proposal |
| --- | --- | --- | --- |
| **S4 a** | expunge called directly, then `UnLoadSeg()` | nobody is told; the counter stays | **told once, its code still there; counter 0; 0 bytes left** |
| **S4 b** | the same 50 times | grows each time | **0 bytes** |
| **S4 c** | `RemLibrary()` as usual | told once | **told once, not twice** |
| **S4 d** | `UnLoadSeg()` of a program | - | nobody is told; cost measured |

**When:** in part 1, *before* genmodule and `libpthread` (step 4), because from then on C libraries enter themselves there. *Red* first. **Part 1 is not complete without it.**

**Done the same day.** `lddemon` puts itself before `UnLoadSeg()`, as it does with six functions of exec. [*Red*](evidence/part-1/step-3c-red.txt): S4 a and b fail as predicted, about 90 bytes lost each time without end. [*Green*](evidence/part-1/step-3c-green.txt), three runs: **20 of 20, 0 bytes, the counter back at 0, the guard of addition A never needed.**

*What remains:* a module whose memory is freed without `UnLoadSeg()`. Then even the list of its clients cannot be read, so the owner and what it holds are lost, and the system says so if the address comes back. The search of the tree for such code was not complete. *Cost for a program's segments: lost in the noise of loading* (0.9 to 1.2 ms for both together).

### On m68k

2026-12-27, emulated 68030, own ROM with steps 1 to 3 *before* S4, C libraries of the pair: [`ownertest` 20 of 20, `runtest` 15 of 15, `loadtest` 16 of 16](evidence/part-1/steps-1-3-m68k.txt), one run each. First attempts had run into the time limit.

**The cost there:** [below](#cost-on-m68k-and-what-it-consists-of).

### Unloading: waiting, segments in use, and the contract

2026-12-27, on three questions of the project owner about F63. **The solution was right in its place, but it did not guarantee any of the three.** Eleven more checks in S4; [*Red*](evidence/part-1/step-3d-red.txt), with S4 as it was: 25 of 31, all three gaps shown. [*Green*](evidence/part-1/step-3d-green.txt): **32 of 32, three runs** (the last check is only reached when the one before it holds). [Rules on the build machine](evidence/part-1/step-3d-host.txt): right, the six faults still found.

| Question | *Red* | Now |
| --- | --- | --- |
| **No new waiting under `Forbid()`** | an end that waits broke the caller's `Forbid()`, by `UnLoadSeg()` and by `RemLibrary()` | a client says whether its end may wait (`OCF_MAYWAIT`). If one does and the caller has a `Forbid()`, `EndTaskOwner()` does nothing and says so; the end then runs in a process of its own. *If none does, it is done at once*, so flushing memory gives it back at once |
| **No circle between `dos` and `lddemon`** | - | the daemon never runs an end itself: that might open a library from disk, and wait for the daemon. Ends run without a lock of ours; with several processors they had run inside the lock of the object, now after it. *Tested:* an end that waits and loads a library from disk |
| **Segments stay while they are used** | functions of the end: right already. **A thread of the module that still held it lost its code** | the segments have an entry of their own, *told last and released last*. They go when nobody works in the name of the module any more: at once, or through the daemon when its last thread has ended |
| **Unloading, or breaking the contract** | segments of a library in use were freed; `InternalUnLoadSeg()` went past us | the hook is at `InternalUnLoadSeg()`, which `UnLoadSeg()` calls too |

**What counts as unloading:**

| | |
| --- | --- |
| `CloseLibrary()`, `CloseDevice()`, `RemLibrary()`, `RemDevice()`; expunge and then `UnLoadSeg()` or `InternalUnLoadSeg()` | **legitimate:** the owner ends as usual |
| the same two for a module that is *still in the system's list* | **against the contract: refused**, `ERROR_OBJECT_IN_USE`, with a message |
| `FreeMem()` on segments, or anything else past `dos` | **against the contract, and cannot be made safe.** What was lost is said if the address comes back |

**Against our invariants:** each owner ends once (S4 a, c, e); nothing is used after its release (f); who holds delays the release, never the end (f: told at once, released later); no waiting for another task inside of a lock (g).

**Limits, stated and not accepted by that:**

- *A thread that never ends keeps the segments of its module for good.* Memory lost, instead of code pulled away. It belongs to QA-107, part 4.
- *A thread must hold its module to be protected.* That is what `libpthread` will do in step 4. A task made by hand that holds nothing is as unprotected as today.
- *An end that waits without saying so* breaks a `Forbid()`. The C library has to set the mark correctly, from step 4 on.
- An end that was put off gives its memory back later. For an allocation that flushes, that can be too late; to be measured when C libraries mark their entries, with P6 and part 5.
- `UnLoadSeg()` has always taken a semaphore of `dos` itself; that is not changed.
- No memory for the process: the daemon tries again. *Not tested.* Several processors: compiled, not run.

### `InitResident()`: the one place where a module becomes an owner

2026-12-27, on questions of the project owner. **A gap in the foundation, now closed.** Owners were begun by `lddemon` when *it* loaded something. `BindDrivers` and `pam.library` load segments and call `InitResident()` themselves. Such a module was *in the name of the program that called*: its end would have come with that program, with the module still in use.

**No special treatment for them.** exec's `InitResident()` is what everybody calls: `lddemon`, those two, `InitCode()` for modules in ROM. `lddemon` takes its vector, as it does with `OpenLibrary()` and `RemLibrary()`. Two of the three places in `lddemon` that began an owner went away; the third is for m68k code without a resident, which nobody sets up with `InitResident()`.

**Two rules, simpler than before:**

- *The segments are the owner.* A second resident in the same segments joins the first. (*Not tested.*)
- *A module that failed ends like any other: with its segments.* Whoever loaded them unloads them next. Only a module in ROM that failed ends at once, as nobody will unload it.

[*Red*](evidence/part-1/step-3e-red.txt), before S4's repair and this: S4 k and S5 a, b, c fail, then the guest crashes. [*Green*](evidence/part-1/step-3e-green.txt): **47 of 47, three runs**, with `runtest` 15 and `ownertest` 20.

| Question | Answer | Test |
| --- | --- | --- |
| **Set up before the hook is there** | hosted x86_64: 33 modules, 7 of them before `task.resource`; only 3 come later (console, RAM). They have no owner, and *belong to nobody by mistake*. They cannot need a C library while they are set up: it is on disk, `dos` comes last, and neither the hosted boot list nor the Amiga ROM has one. **Open, for step 4:** such a module may open one *later*, in the name of whoever calls it then | list printed by `loadtest`; lists read |
| **Libraries and devices** | the same: told when removed and before the segments go | S4, S5 a |
| **Resources** | no expunge. `RemResource()` only takes them off the list, so *it ends nothing*; the segments do. Refused while it is listed. In ROM: stays, as today | S5 b |
| **Circles in our own start** | none. `task.resource` needs exec only. `lddemon` makes its own owner directly, *before* it takes the vectors, and that owner never ends. The hook needs neither `dos` nor the daemon | by reading; the system starts |
| **`task.resource` missing or old** | no vector is taken; all as before. The C library then has to refuse (step 4) | *not tested with this version* |
| **One inside the other** | each its own owner, the outer context back | S5 c |
| **Fails; fails and leaves a context open** | ended once with its code there, context of the caller back, 0 bytes lost in 100 times | S5 c, d, e |
| **Fails under `Forbid()`, with an end that waits** | nothing waits; ended afterwards, segments kept until then | S5 f |
| **No memory, for each allocation** | refused as a whole, caller's context back | S5 g |

**What does not become an owner, on purpose:** code without a resident that a library loads and calls (printer drivers, `camd` drivers, AHI). It works in the name of whoever loads it, who is also the one to unload it. *If that is a library working for a program, the name is the program's.* The same question as "later" above; both go to step 4 as Red tests.

**Which ways of unloading are seen:** all that go through `dos`, as both functions pass one vector. Loading failures of `dos` itself pass there too and have no record. *Recursion:* the record is taken before the end runs, so the inner call finds none; an end that unloads another module is S4 i. *At the same time:* four tasks load and unload the same two modules, 175 to 187 starts, as many ends (S4 j).

### Cost on m68k, and what it consists of

2026-12-27, 68030 emulated, [numbers](evidence/part-1/step-3e-m68k-cost.txt). `costprobe` measures the parts in one guest, by turns.

| Part | m68k, least | Share |
| --- | --- | --- |
| **begin and end of an owner** | **535 µs** | |
| two allocations, cleared and freed | 375 µs | 70 % |
| locks: 4 to 6 pairs of `Forbid()`, 9 µs each | 35 to 55 µs | 7 to 10 % |
| the rest: calls, lists, the end itself | about 115 µs | 20 % |
| each client more | 83 µs | |

- **The cost is confirmed, and it is the allocator's.** The control's own allocations cost the same, 178 µs each; it is not ours to repair here.
- **No verdict on a whole program.** With and without part 1, built from one tree, running side by side: 2.28 and 2.59 ms, *the new one faster*. Earlier runs gave 0.3 to 2.7 ms for the same thing. The noise is larger than what we look for. A first control, the pair's own ROM, was no control: even `FindTask()` differed.
- x86_64: about 0.5 µs, allocations again half or more.

**What can be saved, not done now:** owner and context in *one* block saves one allocation, at most a third. It keeps the invariants, if the block lives as long as the owner. Keeping blocks for the next program saves more, but holds memory. Neither is needed for correctness. **Taken up** in the efficiency step of part 1, after step 4, when a program *with* a C library can be measured; done if it lowers the whole by more than the noise and costs no memory. **Looked at on 2026-12-27: not done,** [0.4 % of a start at most](evaluation-part-1.md#efficiency-step).

### Several processors: what the reference is

Decided by the project owner, 2026-12-27: *hosted SMP is not mature enough to be a reference, not even for compiling.* Two errors in `owner.c` came from a macro that only the hosted variant needs, so from the way of building and not from our code; an earlier sentence here that all files compile was written before that was seen. With the headers of the **native PC**, all four files compile. Running: [below](#other-targets); native PC in QEMU is being built. QEMU does not show faults that need a weak memory order.

### Other targets

2026-12-27, final version of steps 1 to 3.

| Target | `loadtest` | `runtest` | `ownertest` | |
| --- | --- | --- | --- | --- |
| x86_64, one processor | 47 of 47 | 15 of 15 | 20 of 20 | three runs; whole suite: [172 verdicts, none different](evidence/part-1/suite-steps-1-3.txt) |
| m68k, 68030 emulated | 47 of 47 | 15 of 15 | 20 of 20 | [one run](evidence/part-1/steps-1-3-m68k-final.txt), with a change of the test, below |
| **AArch64, four processors**, QEMU as a Raspberry Pi 3B | 47 of 47 | 15 of 15 | 20 of 20 | [run](evidence/part-1/steps-1-3-aarch64-smp.txt); `loadtest` three times |

*A first sign, no qualification for several processors:* few runs, an emulator, and `lddemon` still relies on `Forbid()` in places (F60).

**Changes of the tests, with their reasons:**

- m68k: S4 j first failed and the guest hung. **A deadlock of upstream's `lddemon`, shown on a ROM without our patches** (F64, [`loadrace`](evidence/part-1/loadrace.txt)). S4 j now uses two libraries there that do not need each other. *What it tested, one library opening another meanwhile, is not tested on m68k.*
- AArch64: `runtest` found a fourth allocation whose failure does not stop the program. It is the buffer in which `dos` hands over the arguments; `dos` has always gone on without it. The expectation was wrong: only what comes up to the stack has to refuse.
- `ownertest`: the limit of 2 µs is for real x86_64 only. With several processors the depth of `Forbid()` cannot be read by a program, so there S4 g and S5 f check only that nothing ended early.

**A correction:** above it says that no module needs a C library while the system starts. On AArch64 one does: the log says `Could not open ... "stdc.library"`, in upstream's image too. It is refused openly, and the system goes on without it.

## Step 4: genmodule and `libpthread`. Predictions

*2026-12-27, before any run. Tests: [`tests/part-1/step4`](../tests/part-1/step4). First what is there now (`5e07+close1`, `task.resource`, `dos` and `lddemon` of steps 1 to 3; genmodule and `libpthread` unchanged), then the change.*

**The change, in short.** `libpthread` remembers whose it is when it is initialised: in a program that is the run, in a library the module, *the same line for both*. A new thread enters that owner before any other code runs in it, and leaves it last. genmodule finds the base for each task by the owner as well, not only by task and `pr_ReturnAddr`.

| | Case | Now | After |
| --- | --- | --- | --- |
| **P8 a** | thread of a program, and a thread that this thread starts | no owner | **the run** |
| **P8 b** | thread of a library | no owner | **the library, not the program that called** |
| **P9** | ten commands of one Shell open `own.library` and leave by `Exit()`; an eleventh asks how many bases were made, and are there | **1 made, 1 there**: all share the first one's | **11 made**, each its own; 11 there |
| **K1** | *to be kept:* one run opens it twice | one base | the same |
| **K2** | *to be kept:* a nested command opens and closes it; the outer one opens it again | the outer base | the same |
| **K3** | *to be kept:* the nested command has a base of its own | yes | the same |
| **S1** | an end that may wait, in a process that sets up a library (F69), m68k | *Red still to be written* | goes to a process of its own |
| **S2** | a boot module, or a driver without a resident, opens a C library *later* | *Red still to be written* | to be decided from what is seen |

**Compatibility, by the [invariant](behavioural-compatibility.md):**

- *What differs in cases that work today.* A program that relies on finding the base of an *earlier* program that left by `Exit()`: that is the defect, one program's state in another. Nothing else is meant to differ; K1 to K3 are there to show it.
- *A regression in between, known beforehand* ([F72](../AI_context/findings.md); at first called a price here, which it is not). Today one base is left behind however many programs leave by `Exit()`. After the change **one for each**. That is new growth, in a case that is harmless today. [Part 2](#functions-of-a-client-while-its-library-is-unloaded) has to release them. **Until then step 4 must not go into a base by itself.**
- *Not known:* a program that hands its base to another task, which opens the library again and expects the same one. By task that fails today too; *to be tested with the change*.

### Step 4: first results

2026-12-27, hosted x86_64, one processor. [Evidence](evidence/part-1/step-4.txt), [patch 0004](../patches/part-1/0004-genmodule-and-libpthread-by-owner.patch).

| | Before | After |
| --- | --- | --- |
| **P8** thread of a program; one that this thread starts; thread of a library | no owner | **run; run; library** |
| **P9** | **10 programs, 9 bases**; the tenth and the one that asks share the ninth's | **11 programs, 11 bases**, also where the stack came back to the same address |
| **K1, K2, K3** *(to be kept)* | right | the same |
| **H** *(was not known)*: another process opens it itself, then closes our base for us; we open it again | right | the same |
| **L**: closed by a client while the run ends | closed, not left behind | the same |
| **F**: unloaded when nobody has it open, then loaded again | right | the same |
| `task.resource` without owners | - | library is not loaded; a program with threads does not start and **says why** |
| [`tests/libpthread`](../tests/libpthread) | F54 and F55 fail | the same; **with their [own corrections](../patches/libpthread) all 14 right** |

**My prediction for *before* was wrong.** I expected one base for all ten. They share one only if the stack of the command comes back to the same address, *so what a program finds depends on where memory was free*. *On x86_64* almost each such program leaves a base behind already. **On m68k the prediction was right:** the stack comes back to the same place, all share one base, and after the change there is one for each. *So the growth is real there, where memory is short,* and part 2 has to release them before any of this goes into a base.

**Three faults of my own test,** each corrected before anything was concluded: wrong widths in `VPrintf()` (*0 made*); a call through a base that had just been freed (*crash, after the change only: before, the memory had not been used again*); functions called that an old `task.resource` does not have.

**How it is done**

- The base carries its entry with the owner. Key: the library's own base and the **number** of the task, not its address. `OpenLib` counts and finds in one step; entered *before* the other libraries are opened, so a circle finds it as now.
- `libpthread` enters itself as *end only*, without a hold: a program that leaves by `Exit()` leaves nothing behind that names its code. A thread that is being made is held until it has joined.
- **A thread that cannot join** (no memory, or the owner is ending) runs no code of the user; `pthread_join()` gives `PTHREAD_CANCELED`. `pthread_create()` cannot report it, as it does not wait for the thread. *Making it wait would change who runs when, and would fail under `Forbid()`.* Limit, **not tested**.

**With the corrections of keys and `libpthread`:** three places conflict as text, not in what they do; both sides are kept.

### Step 4: real libraries, S1, S2, failing memory, other targets

2026-12-27. [Evidence](evidence/part-1/step-4b.txt).

| | Result |
| --- | --- |
| **Real libraries.** `posixc`, `z1`, `png`, `jfif`, `tiff`, `lzma`, `zstd`, `bz2`, `usergroup` linked again ([`libbuild.sh`](../tests/part-1/libbuild.sh)) | **P9 with `z1`: ten programs had 5 bases, now 10.** A file written and read through `z1` by a program, by its thread, and through a descriptor of the program: right before and after |
| *One base more of `z1` and `posixc` from the start on* | explained: a program of the start has `png` open. The *module* `png` and that *program* shared one by accident; now each has its own, as [designed](#libraries-as-owners). After a flush it is gone |
| **S1** an end that waits, while a library is set up | **right already, no code needed.** A library is always set up under `Forbid()`, so an end that says that it may wait goes to a process of its own. On m68k one that does *not* say so waits in vain: the test can fail (S7 of `loadtest`) |
| **S2** a library opens another one *later*, in the call of a program that then ends | the program's name, as foreseen; **what it opened goes on working** for later programs, memory and files, as before. *To be kept in part 2,* which releases contents: this test guards it |
| **Failing memory** | each allocation of `OpenLibrary()` fails once: refused, no base left over. A thread that cannot join does not run, `pthread_join()` says `PTHREAD_CANCELED`, the next one works |
| **m68k** (all but `z1`) | *Green*; before: P8 fails, P9 one base for all |
| **AArch64, four processors** | *Green*, with `z1` in its old form |
| `Avail FLUSH` | stops the guest now and then, also without part 1: F50, on record |

*Faults of my tests on the way, corrected:* the first function of a program without startup code is its entry; on m68k nobody promises `SysBase` in A6 at the entry of a program; the failing memory hit `dos`, and once the starting Wanderer, instead of the thread.

**Not done yet:** the whole suite with a control; cost; races on several processors made on purpose.

**Overlooked, found afterwards, corrected since: [F73](#the-parent-of-a-base-f73).** The *parent* of a base is still followed by address, also when it has been closed. Step 4 is not Green before that is corrected.

### The parent of a base (F73)

2026-12-27. *Design and predictions, before any run of the correction.*

**Origin.** Diagnosis and test are by **metaneutrons**, upstream [#2904](https://github.com/aros-development-team/AROS/pull/2904) (open). A task without a base opens under the base of its parent task. That address is written into the task's slot, stays there when the parent closes its base, and is followed by the next open. [The test, unchanged, with author and licence](../tests/upstream/pr-2904/README.md); [its result with step 4](evidence/part-1/pr-2904.txt).

**What it breaks, by our own measure.** Part 1 was approved on the condition that no reference is invalid and nobody reaches the resources of others. A closed parent is both. The proof is ours too: `pfiles stale` ends in a crash on the unchanged system.

**What our design asks of a correction.** *These requirements follow from part 1, not from a comparison with the pull request. That was not qualified, and need not be.*

| Requirement | From | So |
| --- | --- | --- |
| an address says nothing about whose a base is | precondition S1: addresses are used again | the owner is the *number* of a task |
| a base may go in any task, at the end of its owner | step 4 | the list needs a lock that holds with several processors: the one of `task.resource` |
| one place for each question | centralisation | `task.resource` has a record of each open base already. It gets one list of all of them, *also of those whose owner has gone*, and one private function: is this client still there, and for whom? |
| legitimate behaviour stays | [compatibility](behavioural-compatibility.md) | a process goes on using what it has from an *ancestor*, as long as that is open: C7 |

**Why not look the parent up by owner?** That would be narrower than today. A library's worker can have as parent a base that belongs to another owner than its creator's present one. Which base is the parent is a question of files, so of part 3. *Here only the validity changes, not the choice.*

**Rule.** An address from the task's slot counts if it is an open base of this library and belongs to this task (then it is restored at the close) or to an ancestor. Otherwise the parent's slot is asked, under the same rule. `__GM_GetBaseParent()` asks again each time.

| | Situation (`pfiles`, `pertaskparenttest`) | Today | Predicted |
| --- | --- | --- | --- |
| test of #2904 | parent open; closed; memory used again by others | 2 right, 3 wrong | **all right** |
| **C1** | a process without a CLI uses its parent's open files | yes | yes |
| **C2** | also after closing `posixc` and opening it again | yes | yes |
| **C3** | a process with a CLI has its own | yes | yes |
| **C6** | the child of that process uses them too | yes | yes |
| **C7** | the same, when that process has closed `posixc` meanwhile | yes, by the inherited address in its slot | **yes** |
| **C8** | the same, when it never opened `posixc` | no, its own | its own |
| **C9** | the parent closed and opened again, the child opens for the first time | the new files | the new files |
| **C4** | the parent closed, the child opens for the first time | its own, as the parent's slot is empty | its own |
| **C5** | the parent closed between two opens of the child | a freed base is used: wrong files or a crash | **its own** |

*Stays open, for part 3:* a parent that closes **while** the child uses its files. The author of #2904 names it too.

**Results.** [Output](evidence/part-1/step-4d.txt). All predictions held.

| | x86_64 | m68k | AArch64, four processors |
| --- | --- | --- | --- |
| **test of #2904** | right, 3 runs | right | right |
| **C1 to C3, C6 to C9**, legitimate behaviour | the same before and after | the same as predicted | the same |
| **C4, C5**, closed parent | before: C5 crashes, unchanged and with step 4. **After: right** | before: does not end at C5. **After: right** | after: right, with `posixc` linked again ([with step 5](evidence/part-1/step-5.txt)) |
| tests of step 4 (K, P8, H, L, R, M1 to M3) | right | right (*without L, M3*) | right (*without M3*) |

- The rules run on the build machine under two sanitizers; a seventh fault, *a released client is still taken for one*, is caught by all six cases.
- The parent *memory used again by a base* was never hit (SKIP); *used again by another task* was, on all three.
- *Cost:* 32 bytes for each base. The search is as long as the list of open bases, so orphans (F72) lengthen it: one reason more to have none.
- *Limit:* a parent found valid can go right afterwards, if a base is closed while its owner is ending: that release does not wait for `lddemon`. It is the same open question as a parent that closes while the child uses its files, and goes with it to part 3.
- *Limit:* an address that is used again by a new base of the same ancestor is accepted. It is then a valid base of the right task.
- **A failure of our own tests explained:** M1 and M2 failed whenever a program had left by `Exit()` before. They took for granted that the system has no other base. Orphans are now [judged apart](#bases-left-behind-a-regression-in-between-to-be-resolved-in-part-2), so nothing is hidden.

## Step 5: `errno`. Design and predictions

*2026-12-27, before any code.* Rules: [N1 to N5](task-life-contract.md#errno). They come from C11, POSIX and QA-010, not from the present code, which has one `errno` for each *task*. So a nested program begins with the value of the program around it (T10), and C says it begins with 0.

**Design.** `errno` is one word of the caller's [context](#where-the-context-lives) (`tcx_CData[0]`). Nothing else decides: not the base, not the opener, no slot. `stdc` asks `CurrentTaskContext(TRUE)` and returns the address.

| | |
| --- | --- |
| **What goes** | the storage slot, the task noted in each base, the block hung on `tc_MemEntry`, two functions at open and close |
| **No context yet** (a plain task that borrows a base) | one is made, and ends with the task. Now such a task gets a block of its own as well |
| **No memory for that** | the word in the base, as now |
| **`task.resource` without owners** | `stdc` refuses to load, as decided for part 1 |
| **`_errno` in the public base** | stays where it is. Already now it is not the `errno` of every opener |
| **Life of the bases of `stdc`, `stdcio`** | not touched. They have a base for each opener, and step 4 changed only bases for each task |

**Alternatives.** *The slot, put aside for each run:* can fail, and values come back in a number used again (F25). *`errno` in a base for each run:* a library's base and a program's base would have two, against N3.

**What can be seen to differ**, legitimate use included:

- A nested program begins with 0; the program around it finds its own again. *A caller that hoped to read the `errno` of a program it ran with `RunCommand()` reads its own.* No document promises the other; `system()` sets it itself.
- What a library does while it is loaded no longer changes the `errno` of the program that loads it.
- `&errno` stays the same for a whole run, not beyond it. Code that works for a client in a context on top has another one for that time.

| | Case (`etest`) | Now | Predicted |
| --- | --- | --- | --- |
| **E1** | a program run inside another begins with | the outer value | **0** |
| **E2** | afterwards the outer one finds value and address; the inner one ended by return, and by `Exit()` | address yes, value no | **both** |
| **E3** | a second base of `stdc` in the same program | the same `errno` | the same |
| **E4** | two threads and the program | three | three, each begins with 0 |
| **E5** | a context on top, and back | one for both | **its own, 0; then the old one** |
| **E6** | a plain task that calls through the program's base | its own | its own; nothing left of it afterwards |
| **E7** | a library sets `errno` while it is loaded | the program's changes | **unchanged** |
| **E8** | a library called by a program fails (T17) | the caller's | the caller's |
| **E9** | cost of one `errno` | | *not slower* |
| **P12** | suite: T10 *errno* | FAIL | **pass**, nothing else |

### Step 5: results

[Output](evidence/part-1/step-5.txt), [patch](../patches/part-1/0005-stdc-errno-of-a-run.patch). *Red* before the change as predicted: E1, E2, E5, E7. **All of `etest` is right on x86_64, m68k and AArch64 with four processors**, and the tests of step 4 as before. *On m68k E7 was right before as well:* there a library is set up in the process of `lddemon`. One `errno` there: 28 µs before, 19 now, other guests running.

**Opens and closes at once** (`ouse race`): six processes, 1500 rounds each, while the process that made them, their parent, opens and closes 3000 times. Each always had the right base, nothing left over: AArch64 with four processors 5 of 5, x86_64 2 of 2, m68k 1 of 1. *`lddemon` lets one open or close of a library run at a time, so this shows the whole, not genmodule alone.* The rules underneath are tried without that on the build machine.

| Cost, x86_64, alone on the machine, three guests each | `5e07+close1` | steps 1 to 3 | step 4 | **steps 4 and 5** | limit |
| --- | --- | --- | --- | --- | --- |
| one `errno` | 15 to 16 ns | 14 to 15 | 14 to 15 | **11 to 12** | not slower |
| `malloc()` and `free()` | 213 to 233 ns | 213 to 220 | 213 | **206 to 213** | |
| start and end of a C program | 108 to 116 µs | 108 to 116 | 112 to 116 | **112 to 116** | 118 |

*One tick of the clock is 4 µs in the last row*, so a smaller difference is not seen. Memory for a run: owner 80 bytes and context 64, **144 of the 256 allowed**, by size of the structures; none for a process without a C library.

### The whole suite on steps 4 and 5

Suite 2.7, x86_64, 2 runs each, 244 verdicts, against steps 1 to 3 (`P1-kz`), whose verdicts are all those of `5e07+close1`. [Differences and verdicts](evidence/part-1/suite-step-5.txt).

| | Fail to pass | For the worse |
| --- | --- | --- |
| **Step 4** | **14:** T01 *a*, T01c *a*, T02, T07 *cn* and *cs one* (isolation), T09 *d*, T10 *b*, T19 *a* `errno`, T25 *e* and *u* mask, T25 *l* directory, lock, data, file | **5, all F76:** T08 *a* and *d one*, T20 *l one*, T29 *c one* pass to fail; T23 *c one* failed before, now its must-pass control does too |
| **Step 5** | **5 more, all `errno`:** T10 *a*, T19 *n*, T23 *n*, T25 *e*, T25 *u* | **none** |

**P12 was too narrow, both ways.** It said *no change, except T10 `errno`*. Four more cases ask the same question, *does a program inside another begin with 0*, and we had not counted them; T07 and T25 follow from bases being found by run. And F76 was not foreseen. Two T07 records changed as well: a library's log now goes on after its first client has ended (`A1`, `L`).

### Creator, responsible, beneficiary

2026-12-27, on a question of the owner. **Kept apart by the implementation, now shown by a test; the words here were not clear enough.** *In the name of* was used for two things.

| Role | Who | Where it is |
| --- | --- | --- |
| **Creator** | the run in whose call the thread is made | nowhere, on purpose: `pthread_create()` does not ask who calls. It gives neither ownership nor a right to work |
| **Responsible** (ownership) | the program or library *that `libpthread` is linked with* | the lowest context of the thread, for all its life; the thread holds that owner |
| **Beneficiary** (context of execution) | the client of the present job | a context on top, begun with `BeginTaskContext(client, 0)` and ended with the job. It makes the thread responsible for nothing |

Test: `ouse work`, `ouse again` in [`step4`](../tests/part-1/step4). One thread of `own.library`, made in the call of run A, works for A, then for B, then is asked to work for A, which has ended.

| | Before | After |
| --- | --- | --- |
| **R1** the thread is the library's before and after each job | no | **yes** |
| **R2** during the job it works for the run that asked | yes, only as the test does it by hand | yes |
| **R3, R4** what it opens during the job is another base than its own; afterwards it finds its own again | no; yes | **yes; yes** |
| **R5** a thread that it makes *during* a job for a client is the library's | no | **yes** |
| **R7** the creator has ended: no more work in its name, the thread lives on | no | **yes** |
| **R6, R8** nothing is left open | yes | yes |

*Green* on x86_64, m68k, and AArch64 with four processors. [Evidence](evidence/part-1/step-4c.txt).

**Limits, not hidden:**

- *The library has to say for whom it works.* Nobody can guess it. A thread that says nothing works for the library, so what it opens is the library's. That is the safe side: nothing of a client is held without his knowledge.
- *The client must be held* (`HoldTaskOwner()`) from the request to the start of the job, or its record may be gone.
- **Changing the context does not change the base that is in use.** It decides what an *open* finds. Code that goes on with a base opened before works with that one. Whether `errno` and the like follow the context is the matter of the next step (P10), files that of part 3.

### Bases left behind: a regression in between, to be resolved in part 2

**[F72](../AI_context/findings.md). Not a cost of architecture M, and its removal is no optimisation.** Decision of the owner, [2026-12-27](contract-decisions.md#2026-12-27-threads-have-three-roles-abandoned-bases-are-a-regression).

`ouse grow`: 16 programs one after the other open a library and leave by `Exit()`. Control: the same, closing it.

| Left behind for each program | Before | **Step 4** | Control, both |
| --- | --- | --- | --- |
| m68k, `own.library` | 0 | **1 base, 168 bytes** | 0 |
| m68k, `posixc` | 0 | **1 base, 15 808 bytes** | 0 |
| x86_64, `own.library` | 0 | **1 base, 432 bytes** | 0 |
| x86_64, `posixc` | *not measured* | **1 base, 34 448 bytes** | 0 |
| x86_64, `z1` with `posixc` | 0 | **2 bases, 41 200 bytes** | 0 |

*Before is 0 only here*, where the stack comes back to the same address each time. From the Shell x86_64 leaves most of them behind today as well ([P9](#step-4-first-results)). **That does not excuse it.**

*x86_64 measured again after F73; before it 400, 34 448 and 41 168.*

**Why 34 KB and 41 KB: two programs, not two results.** 34 448 is `posixc` alone. 41 200 is a program with `z1`, which opens `posixc` below it: 34 448 + **6 752 for the base of `z1`**. `bsize` measures the bases one by one, while they are open, and gives the same:

| Opened | Takes | Of it, vectors and base |
| --- | --- | --- |
| `posixc` | 34 464 to 34 480 | 8 240 |
| `z1`, with `posixc` open already | 6 752 | 1 112 |
| `z1` alone, which opens `posixc` | 41 216 | |
| `stdc`; `stdcio`, opened by the program itself | 5 632; 7 088 | 5 584; 1 416 |

*To repeat:* system `5e07+close1` with `patches/part-1`, libraries linked again by `libbuild.sh`; one guest, one processor, `Wait 15` first (the system still frees some 320 KB after its start, which falsified two measurements); then `ouse grow`, `ouse grow z`, `ouse grow p`, `bsize p`, `bsize z`, `bsize`. [Output](evidence/part-1/step-4d.txt).

**Orphans are never part of a baseline.** `own.library` keeps a witness for each base, which is told when nobody works for that run any more. A base still open then is an orphan; one of a run that goes on, or of its thread, is not. `ouse memory` counts them apart and fails for them by a check of their own (M0), whatever M1 and M2 say. `ouse grow` fails if anything stays (G2). **M0 and G2 are Red now after `Exit()`, and are acceptance checks of part 2.** On a fresh system M0 passes.

**Not shown: `stdc`.** It was not linked again, and does not appear as growth of its own. *That says nothing about its life cycle:* a base can be shared, or one made earlier can be used again. To be checked in part 2, not before: who opens each base of `stdc` and `stdcio`, and when it goes.

**Part 2 is Green only if** the same measurement gives 0 bases and 0 bytes for each program, on x86_64 and m68k, *and* these stay right: what a library opened in the call of a program that has ended (S2), a base closed by another process (H), a base closed while the run ends (L). **Until then step 4 goes into no base.**

### `Exit()` on m68k writes to a foreign address (F71)

Found by the measurement, *not caused by part 1*. In m68k AROS, `Exit()` begins with `move.l %a1,%a2@(-168)`: an entry for BCPL code, where A2 is the global vector. In a C program A2 is anything. Here it was the base of `task.resource`, so the address of `AddOwnerClient()` was overwritten, and the next open jumped there.

- Three of three guests crashed. With A2 pointing to memory of its own before `Exit()`: **28 of 28 ends right.** The unchanged system crashes too, at the command after a program that does nothing but `Exit(0)`.
- *Not repaired:* an independent correction, for the owner to decide. The tests give `Exit()` a harmless place; `-DRAW_EXIT` takes that away. *Seen in passing, not changed:* if `OpenLib` fails, the slot of the current base goes on naming the freed one, as in the unchanged genmodule.

**Before anything is proposed for F71** (independent, not begun; taken up before the next campaign on m68k with programs that call `Exit()`):

1. What does `Exit()` of AmigaOS ask of its caller? By documentation, and by running a C program that calls it with A2 pointing elsewhere.
2. So whose fault is it: `BCPL_Exit()`, reached through a vector for C programs, or the path that calls C programs, if that has to keep A2?
3. Which programs and tests of our m68k campaigns call `Exit()`, and which earlier crash or damaged memory could come from it. *Until then a crash there after `Exit()` is no evidence for or against another change.*

### A library's client's file: a second regression in between (T08), to be resolved in part 3

The suite on step 4, before the correction of F73, twice each: **T08 *a one* and *d one* go from pass to fail.** A library with *one* base writes to a number that its client gives it. Now `write()` fails, and the text is missing.

**It can also go to the wrong file.** T29 *c one*, 2 of 2: client and library both have number 3, `write()` succeeds, and *the client's text is in the library's log*. (Said here first: nothing is written elsewhere. Wrong; the complement had not been compared.) T20 *l one*, the same from a thread of the library, and T23 *c one* for the client that loaded it, fail like T08. These are all of the suite's changes for the worse.

**Cause.** The library is an owner of its own since step 3, and since step 4 its `posixc` has a base of its own, with its own table of files. The client's number is not in it. Before, the library used the base of the program that happened to load it. So it worked for that first client; for the next one, *b* and *c*, it failed already.

| | |
| --- | --- |
| **Predicted?** | *d one*: yes, in the [second test set](second-test-set.md#predictions), for any correction of T01. ***a one*: no.** Our predictions for part 1 (P12: no change) were wrong here |
| **Legitimate?** | yes. QA-043 is a guarantee, and *a* worked. That it worked by accident does not make losing it acceptable |
| **Whose task** | part 3, files: the number of a client has to lead to the client's file ([F09](../AI_context/findings.md)). The prototype of M passes all of T08, so this is *not* a limit of M |
| **Rule** | **mandatory in part 3: T08 *a* to *d*, T20 *l*, T23 *c*, T29 *c*, all forms, with their must-pass cases. Step 4 goes into no base before.** The same rule as for F72 |

## `RemLibrary()`: what a caller may rely on (F66)

*Design written on 2026-12-27 before the correction; [results](#f66-results) below.*

exec calls the library's expunge function at once, in the caller's task. After the return the library has gone, or *it* has refused. Callers build on that: USB classes remove a device whose code is their own, and are unloaded next. That device is made with `MakeLibrary()`, so we have no record of it, and refusing its segments (`InternalUnLoadSeg()`) does not protect it either. **So the removal must not be put off, not even if the request is remembered.**

1. **The expunge function is always called, before the return**, with one exception:
2. *that very module* is being set up by **another** task. Who sets up the segments is who may free them, so this caller is not about to. It is as if the library had refused, which exec allows; the request is kept in `LIBF_DELEXP`.
3. "Is being set up" is noted by `InitResident()`, for the module, not for the name an opening asks for, and not guessed from an occupied lock. It is read under the short lock of the records, never a semaphore, so it can be read under `Forbid()` and on several processors.
4. No lock is held while the expunge function runs: it may remove others.

**Not solved by this:** with several processors, an opening on another processor at the same moment. `Forbid()` does not keep it out, today either (F60). And if an end may wait, the caller has a `Forbid()`, and then frees the code without `dos`: we can neither wait nor be asked.

*Red first:* a module with a device in its own segments, removed while another task holds the list of `lddemon`, with and without `Forbid()`, also from inside an expunge function; and a library that another task is setting up.

### F66: results

*2026-12-27. Red first: [run](evidence/part-1/step-3f.txt). Then the correction, in `patches/part-1/0003`.* `loadtest`, section S6; the module `l9.library` has a device in its own code, made with `MakeLibrary()`, removes it in its expunge function and is unloaded next, as the USB classes do.

`InitResident()` enters a record on its own stack for as long as the set-up lasts: task, list, name, and what had that name before. `RemLibrary()` leaves a library alone only if it is **the module itself** of such a record of **another** task; then it sets `LIBF_DELEXP`. When the set-up ends, well or badly, the record is gone, so an address that is used again cannot be mistaken.

**The first version went too far.** It spared everything whose code lay in the segments, so also a *device* of a module that was being set up. exec removes that at once, and a set-up may rely on it. All tests passed, since the test itself had taken the difference for right. It was found by asking [what differs from before](behavioural-compatibility.md), not by a failure.

| | Before | First version | Now |
|---|---|---|---|
| a: another task has the list of `lddemon`; module and device removed, with and without `Forbid()` | **stay** | gone at the return | gone at the return |
| b: only the device | **stays** | gone at the return | gone at the return |
| c: **another task sets the module up**, 12 times: its device, then the module; afterwards again | **wrong** | **device stays** | device gone at the return, module left and marked; afterwards gone at once |
| d: the same, and **the set-up fails** | **wrong** | **device stays** | as c; nothing left, the next one goes at once |
| e: **three tasks open** other libraries, also missing ones, 60 rounds | right, the window was not met | right | right |

The same final test was run against all three. **Addresses used again:** in d 23 of 24 loads came to the address of the one before, in c 11 of 12, in e 58 of 60 (x86_64); fewer on m68k.

**Failures on m68k while this was tested, explained:** c or d failed now and then, after a few rounds. *The instrument.* A set-up was held up by waiting for Ctrl-F; on m68k it runs in `lddemon`, whose port uses that very signal (`mp_SigBit = SIGBREAKB_CTRL_F`, in the unchanged base too). So any request for a library let the set-up go early. Seen: the signal was there before the test had sent one, and `Wait()` left none over. The test now waits for a condition of its own, and each round demands that the set-up is still running before *and* after the removal: stricter than before.

**Once, and given back, are two things** (S4 f). That an address is given back does not show that it was given back *once*: free memory is used again, and given back again by others (seen: 25 times). So allocations are followed too. Given back while allocated is right, whoever has it; given back while free is a second release. A control releases a block twice and has to be seen. Beside it, one end of the module and one of the client, read again after a delay.

*Not covered:* a library opened on another processor at the same moment (F60); the real USB classes were not run.

**The one difference that stays, [accepted by the owner](contract-decisions.md#2026-12-27-f66-the-difference-is-accepted):** while *another* task sets a module up, `RemLibrary()` of that very module is refused; before, the module was asked, and could be freed while its set-up was still running in it.
