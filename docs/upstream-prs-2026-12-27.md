# Pull requests of upstream, seen from M

**The inventory serves the roadmap; it does not set it.** Direction of the owner, 2026-12-27: a finding can matter to us without the solution of the pull request mattering. We take knowledge, evidence, tests and fitting solutions, with their origin. We do not qualify a proposal that our architecture may replace, and need not show it to be worse. Entries below are looked at again only when the part they belong to begins.

Two readings of the same day: [four that part 1 rests on](#four-seen-from-part-1), and [29 open ones](#29-open-ones-second-reading), against the design of M and the [rule of compatibility](behavioural-compatibility.md).

## Four, seen from part 1

*Asked for by the project owner, 2026-12-27. Read: descriptions, diffs, reviews. Nothing taken over, nothing said upstream.*

| | Merged | In our base `5e0716c030` | Invariants of part 1 | Conduct |
| --- | --- | --- | --- | --- |
| [#2514](https://github.com/aros-development-team/AROS/pull/2514) slot storage freed after the task has stopped | 2026-12-09 | yes | kept | dependency we already use |
| [#2683](https://github.com/aros-development-team/AROS/pull/2683) three failure paths when a task is created | 2026-12-13 | yes | kept | dependency; one path is left, F68 |
| [#2719](https://github.com/aros-development-team/AROS/pull/2719) m68kemu runs tasks of a 68k program | 2026-12-18 | yes | no conflict found by reading | no dependency; a case for part 2 |
| [#2632](https://github.com/aros-development-team/AROS/pull/2632) m68k supervisor stack | **open** | **no, and the fault is there** | the fault can break all of them | F67, independent correction |

## #2514

**Right.** The table is taken away after the task has stopped on its processor, under the lock that children use to read it. Order with part 1: a task that ends by itself first ends what it is responsible for (`owner_LeaveAll()`), in its own context, slots still there; exec frees the slots afterwards. The other way round our end functions would find empty slots.

*It frees the table, not what the values point to.* That is our subject. Saved copies are copies of values: restoring one can bring back a value whose slot was given away since. Known, [slot ownership](slot-ownership.md).

**Tests:** good for what is claimed: four processors, four kinds of end, on RISC-V and x86_64, memory unchanged. Reported for the first commit; for the saved copies the author reports a probe. 32-bit big-endian was not run by them.

**Simplification:** none now. `CleanupETask()` is the one place where every task ends, but it runs under `Forbid()`; our ends may wait. For a task removed by another one it could replace our `owner_TaskGone()`. To be looked at in the efficiency step, not before.

## #2683

**Right**, by reading. Part 1 creates processes for ends and relies on `NULL` meaning *nothing was created*. **Tests:** only a build is reported. The three paths are not shown to have been run. Our test that lets allocations fail runs through a part of them.

**Left over (F68):** with several processors, if the task cannot be started on its processor, `TaskLaunch()` cleans up (with a "TODO") but only clears its own copy of the pointer. `NewAddTask()` returns the address as if the task ran. Read, not reproduced.

## #2719

A runner is a native process of its own, so part 1 sees a task like any other. The emulator keeps its own records and holds. Two things are done as we would: a record is held by who waits for it, not found again by address; the address may be used again at once.

**After 50 ticks `RemTask()` returns although the native call still runs.** Declared in the text: buffers must stay until then, and the program cannot learn when. So "removed" does not mean "ended" there. That is no fault in our model, but nobody may later treat such a runner as ended: its context goes when the native process ends.

**Tests:** many, with races, but against stubs on the host. No run in a guest is reported in the part read. The conclusions about the logic are supported, those about a running system less so. *About 8000 lines: I read the task part, not all.*

## #2632

**The fault is in our base, and measured:** 1200 bytes for 200 ended processes, twice, exactly 6 each ([run](evidence/m68k-supervisor-stack.txt), [probe](../tests/reproducers/m68k-supervisor-stack/sspprobe.c)). The stack has 8192 bytes: after about 1340 ended tasks, fewer with nested interrupts, it runs into the memory below.

**The correction is right for the 68010 and later by reading**, and the author measured it on a 68080. For the 68000 it follows from the frame, not run. The reviewer asked for a copyright note, a test in the tree, and runs on a 68000 and a 68020 or 68030. That is fair.

**Does it explain our m68k anomalies?**

| | |
| --- | --- |
| **F53**, memory lists damaged after *fetchgone* | **probably not alone.** It came within 2 to 12 rounds, by estimate some dozens of ended tasks, a few hundred bytes. *Not excluded:* nobody counted, and nobody looked at the stack pointer |
| **F44**, reloads that stop | the same; the attributed stops have another cause (ISSUE-0008) |
| 24 to 96 bytes missing in R8 | **no.** This stack is not in what `AvailMem()` counts |
| long m68k runs | **a risk.** `loadtest` ends several hundred tasks. So such a run needs a fresh guest, and a count |

*What decides it:* repeat F53 with the probe before and after, then with the correction.

# 29 open ones, second reading

*Asked for by the owner, 2026-12-27.* Read: descriptions, reviews and diffs (#2922: before; #2025: its changes to the descriptor code; **#2015: description, reviews and header files only**; tests mostly by description). **Nothing taken into our code, no base changed, nothing said upstream.** All 29 are open. Only [#2904](https://github.com/aros-development-team/AROS/pull/2904) was run, because step 4 changes the same functions. "Applies" means: to our base `5e0716c030`.

## In short

- **Three touch the work at hand.** [#2904](https://github.com/aros-development-team/AROS/pull/2904): its fault is also in step 4, [shown](#2904-against-step-4). [#2871](https://github.com/aros-development-team/AROS/pull/2871): does not hit us now, checked. [#2929](https://github.com/aros-development-team/AROS/pull/2929): same lines, known fault, stays in part 4.
- **bsek's work does not compete with ours.** It is about speed and correctness *inside* `libpthread`. Nobody there asks whose a thread is. Two effects have to be cleared first: `timer.device` and `Exit()` (#2856), and locks set up by older copies (#2812).
- **danilos has one of these, [#2335](https://github.com/aros-development-team/AROS/pull/2335).** *It guesses by the kind of process who may share descriptors; M knows it from the owner. That competes.* It is a draft, never built.
- **The work on the life of descriptors is by tomaszstaniak** (#2014, [#2025](https://github.com/aros-development-team/AROS/pull/2025), [#2015](https://github.com/aros-development-team/AROS/pull/2015)). **It goes our way**, and does twice what our `close()` candidate does. *Only its way to name the parent, one more storage slot, competes with the contexts.*
- **Version numbers collide:** [#2898](https://github.com/aros-development-team/AROS/pull/2898), [#2922](https://github.com/aros-development-team/AROS/pull/2922) and [#2940](https://github.com/aros-development-team/AROS/pull/2940) all make `posixc` 0.58; [#2898](https://github.com/aros-development-team/AROS/pull/2898) and [#2925](https://github.com/aros-development-team/AROS/pull/2925) make `stdc` 0.56. Conflicts of one line each.
- Our step 4 is why [#2904](https://github.com/aros-development-team/AROS/pull/2904), [#2855](https://github.com/aros-development-team/AROS/pull/2855), [#2856](https://github.com/aros-development-team/AROS/pull/2856), [#2812](https://github.com/aros-development-team/AROS/pull/2812) and [#2929](https://github.com/aros-development-team/AROS/pull/2929) no longer apply there; on the base all five do.

## Genmodule and calls

| PR, author | Against our findings and decisions | Saves us work? | Invariants, side effects | Evidence | When |
| --- | --- | --- | --- | --- | --- |
| **[#2904](https://github.com/aros-development-team/AROS/pull/2904)** metaneutrons, 12-24 | **Same functions as our step 4.** We find a base by owner and need no list for that. *But the fault it repairs is still in step 4*: **F73**, [shown below](#2904-against-step-4) | its diagnosis and its test: **yes**. Its principle too, the code not: [reasons](design-part-1.md#the-parent-of-a-base-f73). *(First said here: no list needed. Wrong.)* | returns no parent instead of a freed one: right. *A parent that closes while the child uses its files stays unsolved,* as the author says | **strong:** 5 of 5 boots before, 0 of 5 after; four processors. x86_64 only | **now**, step 4 |
| **[#2871](https://github.com/aros-development-team/AROS/pull/2871)** JJDSNT (the owner), 12-22, one review answered | a floating-point argument is lost if `task.resource` uses a vector register on a first call. *Part 1 rewrites that code, step 5 calls more of it* | no | no change of interface. 128 bytes of stack and 16 moves for each call | measured on a build of its own; **not seen on master**. The second stub was not run | **checked now:** none of the 24 objects of our `task.resource` uses such a register. Repeat for each base and compiler; take over before several processors on x86_64 |

## Threads: identity, locks, life

| PR, author | Against our findings and decisions | Saves us work? | Invariants, side effects | Evidence | When |
| --- | --- | --- | --- | --- | --- |
| **[#2335](https://github.com/aros-development-team/AROS/pull/2335)** danilos, 11-20, **draft**, conflicts | who may borrow a table of descriptors: F08, C7 | no: with bases by owner the question goes away | **narrows more than the defect:** *every* process without a CLI that is no pthread loses its parent's descriptors, also one that a program made on purpose. By our compatibility rule that needs a decision | **none**, not even built. Drafts are not reviewed upstream | part 3, as a question, not as code |
| **[#2855](https://github.com/aros-development-team/AROS/pull/2855)** bsek, 12-20 | index of a thread in a storage slot. *Identity inside `libpthread`; not whose the thread is* | no; faster | the value is checked against the task before use, so a slot given away again (K3) does no harm | one figure from use (42 s to 2 s); no test, no target named | part 4, with keys |
| **[#2856](https://github.com/aros-development-team/AROS/pull/2856)** bsek, 12-20 | none | no | **opens `timer.device` for every module linked with `libpthread`, used or not, and closes it at its end.** By reading: a program that leaves by `Exit()` leaves it open. If the one opening fails, all timed waits fail | one figure (29 to 24 microseconds) | part 4; *only with an answer for `Exit()`* |
| **[#2857](https://github.com/aros-development-team/AROS/pull/2857)** bsek, 12-20 | a timed lock on a free mutex takes it twice, or fails though it holds it. *New here:* **F74**, confirmed in our source | a correction we need not write | right by POSIX. A program that unlocked twice to compensate gets `EPERM` for some kinds of mutex | **good:** a test that fails before and passes after | part 4; independent, could go earlier |
| **[#2812](https://github.com/aros-development-team/AROS/pull/2812)** bsek, 12-18, three rounds of review answered | two tasks set up the same static mutex at once. *New here:* **F75**; counts for several processors | a correction we need not write | **1.** the lock is one for each *copy* of `libpthread`: two modules can still meet. **2.** by reading: a mutex set up by an *older* copy has no mark, so a newer copy sets it up again, *perhaps while it is held*. Old binaries are our invariant | the alert was seen in use; the early case reproduced after a hint from jonx. **No test in the tree** | part 4, before several processors are qualified |
| **[#2929](https://github.com/aros-development-team/AROS/pull/2929)** jonx, 12-26 | **F45**. *Step 4 changes the same lines and still has the fault* | its host test, C10 | right. `*thread` is still written late, as the author says | good for the logic, on the host; not provoked in a guest | **part 4**; the text conflict is small |

## Descriptors: whose, how long

| PR, author | Against our findings and decisions | Saves us work? | Invariants, side effects | Evidence | When |
| --- | --- | --- | --- | --- | --- |
| **[#2014](https://github.com/aros-development-team/AROS/pull/2014)** tomaszstaniak, 11-01, **draft**, conflicts | F07 and life of descriptors, C7. **Does what [our candidate](../patches/README.md) does:** one count for each open file, taken from the table first and closed after | one of the two is enough. It adds two things we lack: numbers are held for each table (`FD_Retain`), and `vfork()` names its true parent (**F07**) | the parent goes through *one more storage slot*; in M it belongs into the context of the new run. Written before the flush at `close()` came, so F50 is not in it | three tests in a guest, one processor. *Excluded by the author:* `close()` during input or output of the same number (F05) | **part 3: compare with our candidate before code is written** |
| **[#2025](https://github.com/aros-development-team/AROS/pull/2025)** tomaszstaniak, **draft**, conflicts, needs [#2014](https://github.com/aros-development-team/AROS/pull/2014) | two tables choose the same free number; `F_DUPFD_CLOEXEC` in one step | yes, the second try after `EBUSY` | none found by reading | a test in a guest, and a host test of interleavings | part 3, with [#2014](https://github.com/aros-development-team/AROS/pull/2014) |
| **[#2015](https://github.com/aros-development-team/AROS/pull/2015)** tomaszstaniak, **draft**, conflicts, contains [#2014](https://github.com/aros-development-team/AROS/pull/2014) | input and output without waiting on pipes | no | a new protocol of the pipe handler, after PomAROS: an interface, for upstream to agree on | **good:** the test found a fault of its own | after part 3 |
| **[#2940](https://github.com/aros-development-team/AROS/pull/2940)** metaneutrons, 12-26 | **F50**, [measured by us](slots-repair.md#f50-a-flush-that-is-right-must-stay) | until bases end with their run; *takes away the crash, not the reason* | the order of output changes in one case, named by the author | **strong**, with a control; our own runs agree | part 3; a candidate for the next base |
| **[#2922](https://github.com/aros-development-team/AROS/pull/2922)** jonx, 12-26 | [read before](upstream-prs-2026-12-26.md): F46, widens F06 | the functions | writes into open files without a reference | a test in a guest | part 3, together with F06 |
| **[#2928](https://github.com/aros-development-team/AROS/pull/2928)** jonx, 12-26 | **F48**; and F05 | yes | programs that took a pipe for a terminal change: colours, pagers. A terminal stays one | run on a machine; no test in the tree. `tcgetattr()` disagrees, stated | part 3, *moved from 5:* same functions |

## Corrections of functions

| PR, author | Against our findings and decisions | Saves us work? | Invariants, side effects | Evidence | When |
| --- | --- | --- | --- | --- | --- |
| **[#2898](https://github.com/aros-development-team/AROS/pull/2898)** metaneutrons, 12-23 | none | no | **visible, and right by the C standard:** a failed write gives a negative number, not a count. The kernel uses the same code | **good:** new cases fail before, pass after | next base |
| **[#2892](https://github.com/aros-development-team/AROS/pull/2892)** metaneutrons, 12-23 | none | no | none; a type for clang | good | next base |
| **[#2939](https://github.com/aros-development-team/AROS/pull/2939)** tomaszstaniak, 12-26 | none | no | none: less is read, the same is printed | good, with times | next base |
| **[#2944](https://github.com/aros-development-team/AROS/pull/2944)** metaneutrons, 12-27 | none | no | header only; a program with its *own* `fdopen()` of another type no longer compiles, if it asks for POSIX | good | next base |
| **[#2921](https://github.com/aros-development-team/AROS/pull/2921)** jonx, 12-26 | near step 5, but the *text* of an error, not where `errno` lives | no | none | not run, as the author says | next base |
| **[#2923](https://github.com/aros-development-team/AROS/pull/2923)** jonx, 12-26 | the same | no | none for 0 and above | run on a machine; no test | next base |
| **[#2924](https://github.com/aros-development-team/AROS/pull/2924)** jonx, 12-26 | **F47** | yes | none with a base; without one it crashed | host test with the fault put back | next base, before acceptance |
| **[#2925](https://github.com/aros-development-team/AROS/pull/2925)** jonx, 12-26 | none | no | fills a reserved place, no other moves | host and a machine; no test in the tree | next base |
| **[#2464](https://github.com/aros-development-team/AROS/pull/2464)** JJDSNT (the owner), 12-01 | state for each base, so in M *for each run*. Shares `__stdc_intbase.h` with step 5 | no | 20 bytes for each base, a semaphore more with several processors: **count it in M4 to M6** | good, m68k and x86_64. *No review yet* | part 2, for the memory count |

*None of these touches the architecture. Taken together with a new base they cost least; one by one each would need its own campaign.*

## What we stand on

| PR, author | Against our findings and decisions | Saves us work? | Invariants, side effects | Evidence | When |
| --- | --- | --- | --- | --- | --- |
| **[#2930](https://github.com/aros-development-team/AROS/pull/2930)** metaneutrons, 12-26 | the lock of an assign is freed while somebody uses it. *Same rule as ours: who uses a thing holds it* | no | a program that never calls `FreeDeviceProc()` keeps a lock; in M that would be an end of its run. **Contains the case of [#2910](https://github.com/aros-development-team/AROS/pull/2910)** | **strong**, with controls and two builds; x86_64 only | next base; before tests of part 3 that change assigns |
| **[#2910](https://github.com/aros-development-team/AROS/pull/2910)** lubomyr, 12-24 | none | no | none. *Not needed if [#2930](https://github.com/aros-development-team/AROS/pull/2930) comes* | a test that crashes before; AArch64 | only if [#2930](https://github.com/aros-development-team/AROS/pull/2930) does not come |
| **[#2895](https://github.com/aros-development-team/AROS/pull/2895)** metaneutrons, 12-23 | **F41**, [ISSUE-0010](../AI_context/issues/ISSUE-0010.md) | yes, ends that issue | `AllocAbs()` can give a block that begins earlier. Not run on 32 bits | **strong:** host with sanitizer, guest, four processors | **before the measurements of part 2:** damaged free lists would falsify them |
| **[#2901](https://github.com/aros-development-team/AROS/pull/2901)** JJDSNT (the owner), 12-24 | m68k: `__sync_` operations for the 68000 never return | no | the pair we use has the *old* libgcc. **So our code for m68k uses none of them**; checked: `libpthread` has its own, part 1 none | good; 7 of 9 compilers only built | with the next m68k pair |
| **[#2474](https://github.com/aros-development-team/AROS/pull/2474)** warpdesign, 12-01, conflicts | none. `task.resource` takes semaphores, but never in an interrupt; *this is no permission to do so* | no | **gives back a behaviour of classic AmigaOS.** A semaphore that is *taken* now waits there instead of raising an alert | good: ROM, host, one real program | none needed; watch |
| **[#2549](https://github.com/aros-development-team/AROS/pull/2549)** WDrijver, 12-06, **changes requested 12-07, not answered** | stack size from the program. Our numbers for runs do not depend on addresses; *the old base does*, so comparisons with it can shift (F72) | no | every start reads the whole program: **counts against our limit for the start** | one m68k machine, of another tree; here only compiled | when merged: measure the start again |

## #2904 against step 4

Its own test, `pertaskparenttest`, with `pertask.library` made by three versions of genmodule; x86_64, one processor, two runs each. [Output](evidence/part-1/pr-2904.txt).

| The parent of a new base, when | Unchanged | [#2904](https://github.com/aros-development-team/AROS/pull/2904) | **Step 4** |
| --- | --- | --- | --- |
| the parent's base is open | right | right | right |
| **it has been closed** | the closed one | none | **the closed one** |
| its memory belongs to another task by now | the other's (1 of 1) | none (1 of 1) | **the other's (1 of 1)** |

**F73.** Step 4 finds *the base of the caller* by its owner, but the *parent* still by the address in a slot. `posixc` reads that parent when it is opened. So a reference can be invalid, which our conditions for part 1 rule out. *Inherited, not made by us; overlooked by our predictions and tests all the same.* **Corrected since, by our own means:** [design, reasons, results](design-part-1.md#the-parent-of-a-base-f73). What we owe the pull request is the diagnosis and the test. It was not qualified, and need not be.

## Two ways to come together, for later

- **Descriptors (part 3):** before the design, compare [#2014](https://github.com/aros-development-team/AROS/pull/2014) with [#2025](https://github.com/aros-development-team/AROS/pull/2025) and our candidate, case by case. The candidate has the later state of `close()`; they have the numbers held for each table and the parent of `vfork()`.
- **`libpthread` (part 4):** corrections first (#2857, [#2812](https://github.com/aros-development-team/AROS/pull/2812), [#2929](https://github.com/aros-development-team/AROS/pull/2929)), then speed (#2855, [#2856](https://github.com/aros-development-team/AROS/pull/2856)), then ours on top, each with its test.

*Limits:* read once, by one reader. No build of a pull request, no look at automatic checks. "By reading" means not reproduced. States as of 2026-12-27.
