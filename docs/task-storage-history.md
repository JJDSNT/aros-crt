# What the history of the saved slots teaches

2026-12-28. Asked for by the owner: motives, evolution, why `RunCommand()` no longer uses it, and what follows for *our* questions of ownership, lifetime and simplification. *Reading only, implementation untouched.* The owner added: weigh the means of the time, and keep limits **of the architecture** apart from limits **of circumstance**. History informs, it does not bind.

Continues [task storage restoration](task-storage-restoration.md) (2026-12-22), which has the table of commits and the analysis of the wrapper. This page adds what was not seen there. Marks: **D** documented (commit message, comment, pull request); **R** read in the code; **I** our inference.

## In short

1. **The motive was ours:** a program and its caller share one task, and the inner one destroyed what the outer one needed (D).
2. **It was not given up because it failed.** The call left `RunCommand()` on 2023-05-01, in a move of code between modules. No reason is recorded. *So its absence is no argument against it, and none for it.*
3. **What was given up for a technical reason** is something else: a block that has the record of the task *and* a growing table in it, and copies handed to children.
4. **F25 has a date of birth:** 2012-07-20. The code of 2011 did clear a number that was handed out again; a rewrite dropped that without a word.
5. For us: it **supports** the boundary (the run), the anchor outside the program, and H8. It **limits** two of our statements. It does **not** offer a mechanism to take over.

## 1. Five steps

| | What happened | Why |
| --- | --- | --- |
| **Before**, 2008 to 2011 | [cbb32e11ba](https://github.com/aros-development-team/AROS/commit/cbb32e11ba): `RunCommand()` keeps *one pointer*, `iet_startup`, in a local variable and puts it back. Gone with [5ac17fcd5d](https://github.com/aros-development-team/AROS/commit/5ac17fcd5d), when that pointer moved into the C library | crash after `exit()` in programs run by `RunCommand()` (D) |
| **1. Slots**, 2011-10/11 | [7fc8d77a02](https://github.com/aros-development-team/AROS/commit/7fc8d77a02), values for each task, copied to children. Then [05cf5d17fc](https://github.com/aros-development-team/AROS/commit/05cf5d17fc): **the `ETask` is put into the same block as the slots** | per-task bases. For the common block no reason is given; it saves one allocation (R) |
| **2. Save and restore**, 2012-02 | [4ff74111c3](https://github.com/aros-development-team/AROS/commit/4ff74111c3), [c8079094cf](https://github.com/aros-development-team/AROS/commit/c8079094cf), a day after [b3614c029a](https://github.com/aros-development-team/AROS/commit/b3614c029a) had named the bug as "quite complicated" and its first repair as partial | "to clean up after the child command has finished" (D) |
| **3. Rewrite**, 2012-07 | [a8b38b3e3f](https://github.com/aros-development-team/AROS/commit/a8b38b3e3f): table and `ETask` apart again; only the task itself enlarges its table | "inherently unsafe" to move `tc_ETask` of a task that is switched out: it may hold a copy in a register (D) |
| **4. Move**, 2023-05 | [09c971dcac](https://github.com/aros-development-team/AROS/commit/09c971dcac): slots from exec to `task.resource`. The calls leave `RunCommand()`; a wrapper of `NewStackSwap()` with the same content is added, *in the same commit*, inside `#if (0)` | the move: "AROS specific" (D). The `#if (0)`: **not recorded** |
| **5. Release**, 2026-11/12 | [#2438](https://github.com/aros-development-team/AROS/pull/2438), [#2514](https://github.com/aros-development-team/AROS/pull/2514): the table is freed by exec, after the task has stopped. After a remark in the review that *"nothing owns the outstanding handle"*, saved copies are chained to the task and freed with it | leak at each end of a thread, then a race on several CPUs (D) |

**When and why was it switched off?** *When* is certain: in one commit, on one day. *Why* is not, and we do not pretend to know. What can be said (I): the wrapper is complete and has its comment "Called from DOS:RunCommand", so it was meant to take over. That the fork deadwood2/AROS took the same commit and *kept* the calls in `RunCommand()` (R, seen again today) shows that nothing technical forced them out. Mailing lists and chats of the time we have not found; one web search gave the autodocs only.

## 2. What was not on record yet

**F25 is a regression of 2012.** Until 2012-07-20 `AllocTaskStorageSlot()` said *"Clean previous values in slot on all tasks"* and did it. Step 3 dropped those lines; the message does not mention it (R). For six weeks a freed number was not even taken off the list and could be handed out twice, until [d5d809a208](https://github.com/aros-development-team/AROS/commit/d5d809a208) (R). *This answers half of the open question of [ISSUE-0007](../AI_context/issues/ISSUE-0007.md):* that a new number reads NULL was the intention. **It does not make the old way right.** It walked only the ready and the waiting tasks, not the saved copies, and wrote into other tasks' tables without looking at their size (R). [Our repair](slots-repair.md) needs none of that.

**Missing memory changed its meaning in 2012 too.** At first `RestoreTaskStorage(NULL)` did nothing: the caller kept what the child had left. Since step 3 it *empties* the caller's slots (R). *Correction:* our earlier page dates the ambiguity to the whole of 2012 to 2023; the harmful form begins with step 3. Neither form told anybody.

**The common block of step 1 was a costly attempt at what we now ask.** Eight months, and four repairs of consequences: the PowerPC port no longer started ([dc28202bc4](https://github.com/aros-development-team/AROS/commit/dc28202bc4)); lists inside the moved `ETask` had to be mended ([11d5c1648f](https://github.com/aros-development-team/AROS/commit/11d5c1648f)); restoring the copy overwrote the list of children and corrupted memory ([6c4e147852](https://github.com/aros-development-team/AROS/commit/6c4e147852), D); then step 3.

**The release went once around:** exec, 2012; `task.resource`, *after* exec's `RemTask()`, which a task that removes itself never comes back from, 2023, a leak for three and a half years; `task.resource`, *before* it, November 2026, right for the task itself; exec, *after the stop*, December 2026, right for both.

## 3. Limits of the architecture, limits of circumstance

**What was available (counted in the repository).** 2012: 1867 commits by 23 names, Subversion, one CPU only: the first SMP code in exec is of 2015-04-28. The first configuration of automatic builds is of 2019. A test of the slots existed from the first day, but it *printed* values instead of judging them, and it handed a number out again without reading it: F25 was one line away. Step 3 names five targets that it was tried on, two of them in QEMU. **So this was not careless work,** and hindsight is cheap. *How much time people had we do not know and do not guess.*

| What was given up or went wrong | Of the architecture: holds today as well | Of circumstance: may be judged anew |
| --- | --- | --- |
| **record and table in one block** | a block to whose address others hold copies may not move; a part that is copied must not lie with a part that is linked | that the table grew *at all*, and from outside. **A record of fixed size in a block that never moves was not refuted** |
| **slots copied for each run** | a copy of a reference does not prolong what it names. [R1 showed it](r1-results.md#results): stale in every run after an expunge | two allocations, silent failure, NULL with two meanings, no judge in the tests |
| **values handed to children by copy**, ended 2014 | the child gets a reference that nobody counted | - |
| **wrapper around `NewStackSwap()`** | a change of stack is not a run: threads and libraries change stacks too | - |
| **call in `RunCommand()`**, ended 2023 | *nothing recorded, nothing found* | **everything we know of it** |
| **clearing a number in all tasks**, ended 2012 | who writes into the tables of running tasks needs a lock against them; copies are missed | that it went unnoticed for 14 years |
| **release after `RemTask()`** | a task can not clean up after its own end; a stranger must not begin before the stop | that it took 3.5 years to find: nobody counted memory over many threads |

**What has changed, and what has not.** We can compare 104 000 random lives with a second implementation, explore tens of millions of orders, ask an allocator 1.6 thousand million questions, and find the commit that dropped a line in minutes. That turns *"we did not see it"* into something that can be asked. It does **not** change what a register holds, what an allocation costs on a 68020, or who has to understand the code in ten years. And it produces errors of its own: our first explorer missed five of eight planted faults, and the place beside the stack was recommended by us and withdrawn the same day. *So two more questions for any mechanism:* can it be checked **without** these tools once it is there? And can it be explained on a page?

## 4. Against our present hypotheses

| Our hypothesis | History |
| --- | --- |
| the run is the unit, `RunCommand()` its boundary | **supports.** Found independently in 2008 and 2012; the wrapper shows the wrong boundary |
| *who begins gives the room* | **supports, by contrast.** 2008: a local variable, no allocation, could not fail. 2012: the general form allocated, and could fail silently. *But* a local variable goes with the task, F95: good for a value to put back, not for a record that others see |
| the record must be reachable without the program that made it | **supports strongly.** "Nothing owns the outstanding handle" is our F95 seen from the other side. The answer of #2514, a chain anchored in the task's own data, is our list of contexts |
| H8, possession does not depend on memory | **supports.** Fourteen years of a promise that was silently dropped without memory |
| slots are not the carrier of ownership | **supports.** Saving values never answered whose the objects are |
| "exec asks nobody when it removes a task" | **contradicts, in part.** Since #2514 exec frees something *registered with it*, after the stop, for both kinds of end. What exec does not do is ask about memory that it does not know. *A door that we had left out; opening it means changing exec* |
| the record of a task in its entry in `task.resource` | **warns.** The same place, the same wrapper as steps 4 and 5. See below |
| J: numbers and bits in the record of the owner | **warns.** What grows with the number of loaded libraries must not lie in a block of fixed size that others point to. *Fixed part inside, growing part apart* |
| `TaskStorageSave` "looked ideal, and is not there" | **corrects.** It would not have been ideal when switched on: two allocations, for each change of stack, left out silently without memory |

## 5. What follows

**Nothing is decided by this.** Consequences that hold whichever way is chosen:

1. **Four ways for a task to end belong into the red tests** of any record tied to a task, as in the probe of #2514: it ends itself; it is removed while waiting; it is removed while running on another CPU; it ends while somebody walks the list of tasks. Judged by free memory over many repetitions, not by one run.
2. **Restoring twice, out of order, or with a stranger's handle** must do nothing. Our `owner_Leave()` looks the context up first (R); it has no test for all three.
3. **An open question of our own** (R, not run): when a task removes itself, our wrapper ends its contexts first and *then* calls the hooks that others have registered for ends of tasks. If a hook runs code that begins a context, nobody ends it. The two hooks read, `security` and the `esys` audio driver, do not visibly do so. *To be tested before any integration.*
4. **Every request for memory has to say what its refusal does.** The history of NULL is the example.

**Is there something to reuse?** Not the mechanism: it answers *"what stood here before?"*, not *"whose is this, and until when?"*. As ideas: the anchor, looking up a handle before trusting it, and the release after the stop. Whether slots should *also* be put back after each run is a separate question, for the values of others in them. It stays where [the comparison of alternatives](r1-alternatives.md) left it, and is not closed by the removal of 2023.
