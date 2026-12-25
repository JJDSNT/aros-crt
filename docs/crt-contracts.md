# Which layer owns what: contracts behind the CRT faults

Status: analysis, 2026-12-25. Nothing here is a decision, and no layer is presumed to be the right place for a fix. Source read at upstream `5e0716c030`. **F** = fact read in the source or measured, **H** = hypothesis, **Q** = open question.

## 1. One missing concept behind several faults

**Correction, 2026-12-25:** the first version of this text left out that `RunCommand()` saved and restored the storage slots until 2023, which did part of what is missing here. See [task storage restoration](task-storage-restoration.md).

AROS has a name for a task (`struct Task`, `et_UniqueID`) and for a module (its root base). It has none for *one run of a program*. Several programs run in one process, one after the other or nested (`RunCommand()`), so "the current program" is neither the task nor the module. Each layer guesses:

| Layer | What it takes for "this program" | Where the guess fails |
| --- | --- | --- |
| genmodule, per-task bases | same task and same `pr_ReturnAddr` (F: `OpenLib` in the generated start code) | the next program gets the same stack block: it inherits an ended program's base (R0: `hold-*`) |
| genmodule, closing | the closing task's slot goes back to the base before (F: `CloseLib`) | only right if bases close in reverse order; a retained base closed late rebinds the program that runs then (R0: `parent-binding`, `late-close`) |
| posixc, descriptors | parent base found in the slot, and whether `pr_CLI` is set | wrong parent, or a freed one ([ISSUE-0008](../AI_context/issues/ISSUE-0008.md)) |
| pthread | the task is a thread it created, or a "foreign" one | a foreign task has no end that pthread sees ([ISSUE-0006](../AI_context/issues/ISSUE-0006.md)) |

## 2. The contracts, layer by layer

### Exec

- **Has (F):** task life and a storage array per task, freed by `CleanupETask()`; `RemTask()` as the only end of a task.
- **Does not have (F):** any notion of the owner of a value in the array. The array is freed, what the values point to is not.
- **Must guarantee (proposed):** a notification that happens once per task, while the values can still be read. task.resource's hook gives this today; its cost is that it runs in the context of whoever calls `RemTask()`.

### task.resource

- **Has (F):** slot numbers, `AllocTaskStorageSlot()` / `FreeTaskStorageSlot()`; hooks for all tasks.
- **Documents (F):** nothing about the value a task reads from a slot just allocated. `FreeTaskStorageSlot()` says only that ownership is not checked.
- **Does (F):** gives a freed number out again first (`AddHead`) with the old values still in every task ([ISSUE-0007](../AI_context/issues/ISSUE-0007.md)). When it has no memory it loses the number, silently and safely.
- **Contract to choose (Q):** either "a new slot reads 0 in every task" (then alloc or free must clear all tasks, or slots need a generation), or "undefined until set" (then every user must validate, as genmodule does today by comparing the name pointer).

### genmodule (per-task bases)

- **Has (F):** one slot for the per-task base and one for the offset table; the open count per base; the chain `oldpertaskbase`.
- **Assumes (F):** the program ends by closing all it opened. A library that keeps `posixc.library` open breaks this without doing anything forbidden: no rule says that a library may not hold a base that it opened on a caller's task.
- **Unchecked (F):** the result of `SetTaskStorageSlot()` is ignored in `__GM_SetPerTaskBase()`. Without memory, the open succeeds but the task's slot does not name the base.
- **Reads freed memory (F):** the validity test looks at `dupbase->task` inside the base being tested. "Marked dead before it is freed" works only while nobody reuses the memory.
- **Must guarantee (proposed):** a base is given only to the run of a program that opened it; closing a base never changes what another run is bound to; validity is decided without reading the base.

### pthread

- **Has (F):** keys, values, destructors for its own threads.
- **Must guarantee (from POSIX, `pthread_key_create`):** on creation of a key, the value NULL is associated with it in all active threads.
- **Q:** is a task that pthread did not create a "thread"? POSIX does not say; if it is, its destructors should run at its end, but the hook runs in the caller of `RemTask()`, in the wrong task. Today: values are kept, destructors do not run.

### posixc / stdcio

- **Has (F):** the descriptor table, streams, umask, vfork state, all inside the per-task base. Their life is therefore the base's, not the program's.
- **Holds what is not its own (F):** descriptors 0 to 2 point at the process's `Input()`, `Output()` and `pr_CES` (`_FCB_DONTCLOSE_FH`), which the Shell closes when the program ends.
- **Must guarantee (proposed):** after the program's end, nothing reaches a handle it did not open.

### dos.library

- **Must guarantee (proposed):** one handler per device node however many tasks ask at once ([ISSUE-0009](../AI_context/issues/ISSUE-0009.md)).

## 3. Which fault belongs where

| Fault | Layer that breaks its own contract | Can be fixed there alone? |
| --- | --- | --- |
| New pthread key reads an old value | pthread | yes |
| Foreign task's record is never freed | pthread (nobody else knows the record) | yes, with a notification from below |
| New slot reads an old value | none: no contract exists | contract first |
| Stale per-task base used as parent | genmodule | yes (#2904 does) |
| Base passes to the next program | genmodule, for lack of a program identity | Q |
| Late close rebinds another program | genmodule | H: yes, by unlinking the base from the chain instead of restoring its predecessor |
| Closed `Output()` used after the program | posixc, only reachable through retention | the symptom, yes; the retention, no |
| Two handlers for one device | dos.library | yes |

So the pthread patches need no change in task.resource, and a change in task.resource would not remove the key fault: pthread reuses numbers of its own table.

## 4. Alternatives to compare

For slot reuse:

| | For | Against |
| --- | --- | --- |
| Clear in all tasks on free (task.resource) | one place, all users | every task's array written by another task: needs the task list and each array's lock; cost grows with tasks; a value set between free and reuse by a late user |
| Generation per slot (task.resource) | O(1) | array doubles, or changes layout that `SaveTaskStorage` and Exec know |
| Never reuse numbers | trivial | arrays grow for ever with load/expunge cycles |
| Each user validates (genmodule, pthread) | no change below | each user repeats it, and a test that reads the old object is itself a fault |

For the program's identity, the first to test is the one AROS had: save and restore the slots around `RunCommand()` (dos.library and task.resource; both ways it runs a command). Others: a counter that `RunCommand()` advances and restores (dos.library), a slot the CRT startup sets and restores (CRT), or detaching a base from the task's slot at the program's end whatever its open count (startup + genmodule). The counter also covers programs that do not use the CRT; the last changes no lower layer. Evaluated since: [R1 results](r1-results.md), [alternatives](r1-alternatives.md), [who owns what a slot names](slot-ownership.md).

## 5. Retained base and upstream's recent changes

`tests/reproducers/r0/heir.c` tests three effects of a retained base on things that are not its own. Results below are from single-CPU hosted x86_64.

| A retained base ... | pair `d02e9b6ff6` | C libraries of `5e0716c030` | control without retention, both |
| --- | --- | --- | --- |
| flushes a file that the driver opened afterwards, when the library is expunged | 0 of 3 | **2 of 2** | 0 of 5 |
| gives its umask (077) to the next program | 2 of 2 | 2 of 2 | 0 of 4 |
| ... and the next program's new file gets those permissions | 0 of 3 | **2 of 2** | 0 of 5 |
| `vfork()` and `_exit()` without exec | trap at PC 0, 1 of 1 | works, 5 of 5 | pair: trap, 1 of 1; new: works, 5 of 5 |

Log: [evidence/retained-base](evidence/retained-base/results.log).

- **F:** upstream's `Flush()` in `close()` is right for a live program: what it wrote to the Shell's output comes out in order. Through a retained base the handle is freed memory; here another file had taken the address, so its buffer was written early. What happens if the memory holds something else was not tested; by reading, `Flush()` then follows arbitrary pointers.
- **F:** upstream's umask in `open()` is right too. It turns an inherited umask from a wrong number into wrong permissions on another program's files.
- **F:** both changes make retention worse without being wrong. The contract that is broken is "a base is given only to the run of a program that opened it" (genmodule) and "nothing reaches a handle after the program's end" (posixc).
- **F:** the trap in `vfork()` does not depend on retention, and upstream's change ends it in this test.
- **F:** after `vfork()`, a umask that the child sets stays in the parent, also without retention (6 of 6). POSIX leaves undefined what a vfork child does besides `_exit()` and exec; BSD and Linux keep the parent's umask. Recorded, not judged.
- Not tested: a program that ends by `exec` from a retained base; `dup2()` onto a socket's number; other targets.

The whole R0 set with the C libraries of `5e0716c030` on the same pair (5 runs of each scenario, probes not relinked): retention is as before. A later program got an ended program's base in 50 of 50 runs where that could be judged (99 of 99 before), 16 of 85 runs were interrupted (37 of 170), and the four controls had no failure (0 of 20). [Verdicts](evidence/r0/libs-5e0716c030.json). The host was busy with builds during these runs, which can add to the interrupted ones.
