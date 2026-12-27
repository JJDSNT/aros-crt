# Four pull requests of upstream, seen from part 1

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
