# What line M needs from the rest of AROS

2026-12-26, by reading (upstream `5e0716c030`, the patches of M.2) and from what was run already. Asked for by the owner after the [slots](slots-and-m.md): *are there other guarantees that the architecture rests on, and that nobody gives?* Nothing is chosen or repaired here.

**given**: a text or the code says so, and we saw nothing against it. **assumed**: M uses it, nobody promises it. **known not to hold**: shown.

| | M rests on | State | If it fails | Can it change the choice? |
| --- | --- | --- | --- | --- |
| **A1** | **A slot number that is handed out reads empty in every task** | **known not to hold** ([shown](slots-and-m.md)) | crash or silent mix-up | The line stays, *but no line that finds its run through a slot is sound without it*: R and M alike. **Prerequisite** |
| **A2** | Setting a slot does not fail | **assumed.** `SetTaskStorageSlot()` returns FALSE without memory for a longer array, and neither genmodule today nor M looks at it | the program goes on with its caller's state: the old contamination, silently, when memory is short | no; the code has to reserve the slot *before* the run begins, and refuse the start otherwise. To be written into the design |
| **A3** | **Somebody tells when a run begins and ends** | *given* for `RunCommand()` and for processes that `dos.library` starts, by our own hook. *Not* for `RemTask()`, a program that goes on in a process of its own after its command has returned, or main code called inside a library | state of the run stays until the library is unloaded, or is ended under a task that still uses it | **perhaps**: all lines need it, but M and R end memory at that moment, so a wrong end does more harm than today. T24 *b* (QA-014, crash today too) is the example; no answer is owed until the owner decides who owns such a task |
| **A4** | A run can be told from another in the same task | *assumed*: `pr_ReturnAddr`, a place on the stack, is compared. Two commands of one Shell have the same | a library's client base that was left open is found again by the next program. **Seen:** ten programs that left by `Exit()` with `z1` open share *one* base of `z1` | no: hooks give a better identity than the address, but the generated code of stock libraries still uses the address. Goes when they are linked again |
| **A5** | Disk modules are initialised only by `lddemon`, in the task that opens them | *given* on x86_64. On m68k `lddemon` initialises them in its **own** process. Code may also call `InitResident()` itself | the module gets a program's state, as today, or `lddemon`'s | no for M; it decides the *place* of the bracket. Must be tried on m68k early in stage 4 |
| **A6** | A module can be unloaded in any task, at any moment, also when memory is short | *given*, and it binds M: the sweep (`LDFlush`) holds `Forbid()`. M takes semaphores there, and **waiting for one breaks the `Forbid()`**. The base does the same in its own unloading code | on one processor only while another task is inside `malloc()`'s bookkeeping; the sweep then goes on with a list that may have changed | **not the line, but its structure**: see below. *Not tested*: QA-080 |
| **A7** | An address is not used again for another object while somebody still names the old one | *assumed* where M compares addresses of memory contexts | a run could be taken for another one | no; a number that is never used again instead of an address |
| **A8** | The parent task named by a child still exists | the lookup is protected by `Forbid()`; whether `et_Parent` is cleared when the parent goes was not followed | child finds nothing, or a foreign base | no; same in all lines |
| **A9** | Opening and closing are balanced, and a base is closed by the task that opened it | **known not to hold** ([ISSUE-0008](../AI_context/issues/ISSUE-0008.md), open upstream in #2904) | stale parent base | no; belongs to the new base. *Shown to stop m68k* |
| **A10** | Hooks are found by a name in the public list of semaphores | *assumed*: anybody can enter one, nobody checks | a wrong hook is called at each program start | no; interface of the final form, C-7 |
| **A11** | A library that needs a run of its own is linked with the changed genmodule | *known not to hold for binaries that exist* | it behaves as in R.1: no isolation, but no harm seen ([T08 *z1*](prototype-m-results.md)) | **touches the cost of the line**, not its possibility. `lddemon` could do it for all, an idea that was not tried |

## In exceptional conditions, on one processor too

Added at the owner's wish, 2026-12-26. All three can happen **without a second processor**: memory gets short, a library is unloaded while something else is under way, an address comes back. None was provoked in a test, so *nothing is known about how M behaves there*; what follows is read.

| | What happens in the prototype | What the definitive form owes | Way | Can be tested by |
| --- | --- | --- | --- | --- |
| **A2** registration fails | `SetTaskStorageSlot()` ignored; `leave_client()` without memory forgets to note the library, whose context is then nobody's; more than 4 hooks are left out silently | *a run starts with its own state, or it does not start*, and the caller hears why | **possible:** make room before the run begins; `RunCommand()` can already fail with `ERROR_NO_FREE_STORE`. For a library: loading fails | letting the n-th allocation fail, for each n, during start, opening, loading. The suite has nothing like it (QA-064, *none*) |
| **A6** unloading | semaphores under `Forbid()`: if another task holds one, exec switches tasks in the middle of the sweep | *the end of a library never waits*, and leaves lists that others walk intact | **possible, the least worked out:** take what is free, leave the rest in a list that the next ordinary call clears. Shown nowhere; whether everything can be put off (files have to be closed by somebody who may wait) is **open** | a task that is stopped inside `malloc()`'s bookkeeping while another one unloads (technique C10); QA-080, *none* |
| **A7** address used again | a context is recognised by its address | *a name of an ended run never fits a new one* | **possible, simple:** a counter as name. Width: 32 bits on m68k are enough for a run each second for 136 years | end and begin runs until the address comes back, with an old name kept |

**A6 is the one to watch.** The others are rules for code. A6 asks where the work at the end of a library is done, and in whose context, and that is a question of structure (entry 5 of the [sheet](proposals.md)). The base has the same weakness; *that does not excuse it*.

## What this says

- **One guarantee is missing outright and is a prerequisite: A1.** It concerns `task.resource`, not the C library.
- **A3 is the one that could still reach the architecture.** It asks for a decision about the contract (who owns a task that outlives its command, QA-014 and QA-070), not for an experiment.
- **A2, A6 and A7 are rules for the definitive code.** The prototype breaks each of them. They are a good reason not to promote its code.
- A5 needs m68k, and cannot be settled here.

*By reading, so incomplete by nature:* A1 was found by a run, not by reading. That no other guarantee is missing is **not** claimed.
