# Who owns what a storage slot names?

Date: 2026-12-25. Source read at upstream `5e0716c030`; history from the AROS repository; experiments in [R1 results](r1-results.md). Written to answer the project owner's questions before any solution is consolidated. It proposes no mechanism; the comparison of approaches is [separate](r1-alternatives.md).

Marks: **D** demonstrated by an experiment or by the code itself. **I** inference from the code, not run. **H** hypothesis.

> **Continued and corrected in the [architectural foundation](ownership-lifetime-foundation.md)** (2026-12-25). The table of consumers below lacks one: genmodule's current-base slot (`__GM_BaseSlot`), as old as its per-task slot. References also live in fields of the objects, not only in slots. That pthread values belong to the task describes the code, not a requirement.

## Short answer

It is a **combination**, with three parts of different age:

1. **A deficiency of the design, since 2011/2012.** A slot is a plain value. No contract that we found says who owns the object it names, how long it is valid, or who clears it (D for the autodocs). The weak points of restoration were therefore in the 2012 design too (I: not run on a system of that time).
2. **A regression, 2023.** `RunCommand()` no longer restores the slots. That removed the one rule that kept runs apart (D: putting it back ends contamination in every case tested).
3. **More depends on it, since August 2026.** Until 2023 genmodule was the **only** user of slots in the tree. All others (pthread, malloc, errno, locale, thread bases, relative bases) were written after the restoration was gone (D, from history). So putting it back is **not a return to a tested state**: these users never ran with it. At least one, the malloc context (#1809), was nevertheless [designed in the belief that it was active](roadmap-assessment.md#what-we-already-knew-and-did-not-use).

There is no single cause. Contamination, late close, lost last references, stale copies and library ownership are related but separable: each could be changed in the experiments, or stayed, on its own.

## 1. Ownership and life time

**Who is the owner during a run?** Nobody is defined. In practice the library that wrote the slot owns the object, `taskopencount` in a duplicated base counts its users, and the slot is only a way to find it (D, code).

**And after `Exit()`?** Nobody.
- The documentation of `Exit()` says that opened libraries are not closed and destructors not called. So by AmigaDOS convention what is left over is the program's fault, and memory lost there is accepted behaviour (D, text).
- But the base keeps an open count of 1 for a program that no longer exists, and the slot still names it. The **next program with the same return address adopts it**: umask and open streams included (D).
- With restoration nobody finds it any more. It is lost until the restart, about 125 KB each time, against 12.8 KB without restoration (D).

**Three life times, not tied to each other (D, code):**

| | Begins | Ends |
| --- | --- | --- |
| slot number | when its library is loaded | when the library is expunged; the values in all tasks stay ([ISSUE-0007](../AI_context/issues/ISSUE-0007.md)) |
| value in the slot | when it is set | when somebody overwrites it, or the task ends |
| object (base, errno, table) | when it is opened | when its last user closes it, from whatever run or task |

**Does restoration keep them consistent?** No. It copies values without asking whether their objects still live. After an expunge during the command, the restored slots named freed memory in every run (D).

**Can a base go away while a consumer still believes in it?** Yes, in two ways that occur **without** restoration as well: `CloseLib` puts back `oldpertaskbase` without knowing whether that base still exists, and another task's expunge closes it ([ISSUE-0008](../AI_context/issues/ISSUE-0008.md)) (D). The reverse is just as important: a base stays alive that no living program uses.

It is worth being exact about the direction. A lost last reference makes memory **leak**; it does not free it early. The use of freed memory comes from the opposite fault, a **copy that outlives its object**.

## 2. Isolation as an invariant

**Why does a resident library matter?** It does not, in principle. A program that ends normally closes its base, the count drops to zero, and `CloseLib` puts the slot back. **Isolation today is a by-product of complete cleanup.** A resident library that keeps the base open is only the most common way to make cleanup incomplete. `Exit()` and an unclosed `OpenLibrary()` do the same with no library involved (D, every run).

**Should it hold without that?** Yes. A program may legitimately leave a base open (through a library) and `Exit()` is documented. Correctness of the *next* program cannot depend on the good behaviour of the previous one. The source of this requirement is what `RunCommand()` promised in 2012, "to clean up after the child command has finished", and the rule in genmodule that a base belongs to one program.

**Architectural or local?** The missing step is local: one place, `RunCommand()`. The reason that it could be removed unnoticed is architectural: the invariant was never written down, and no test guarded it.

## 3. What are consumers promised?

Very little. The autodocs of the seven slot functions (read at `5e0716c030`) say that a value can be stored and read; that a *parent's* value may already be freed, so one should read it under `Forbid()`; that a slot number should be freed by the task that allocated it; and, since #2514, that a *saved copy* belongs to the task until it is restored. They do not say who owns the object that a value points to, how long it must stay valid, or what happens to values when a command ends (D, text). Unwritten intentions may exist; we have not found any stated. Each consumer made its own assumption:

| Consumer | Since | Slot holds | Checks before use? | Owner when a run ends without cleanup |
| --- | --- | --- | --- | --- |
| genmodule bases | 2011 | pointer to a base | task, name and return address, **read from the object itself**; #2904: list of living bases | nobody |
| malloc context | 2026-10-25 | pointer | yes, own list of living ones | the stdc base |
| errno | 2026-11-06 | pointer into a base | **no** | the stdc base |
| locale (reading) | 2026-12-01 | pointer | not when read; at open, an own list drops another program's | posixc's list |
| pthread values | 2026-10-19 | pointer to a table | no | **nobody** |
| pthread identifier | 2026-12-03 | number | not needed | - |
| thread base | 2026-08-31 | pointer | no; used only in the worker | the worker |
| relative bases | 2026 | pointer to a table | no | **nobody** |

**So errno is not a special case but the clearest one.** Three consumers built a list of their own to find out whether a value is still valid (malloc, locale, and now #2904). That is the same missing contract, solved three times. Those that did not are exposed.

One correction matters: **on today's system the errno pointer is sound** in our cases. The close clears the slot, and the control never showed the fault. It becomes wrong through a restored copy (D). It is a latent assumption, not a present fault.

## 4. What does "restore" mean?

**Original meaning** (messages and code of 2012): "remember a state of the TaskStorage and restore it to the previous state", so that the caller finds its slots as before. It was a statement about **values**. Ownership and life time were not mentioned. The tacit assumption is that everything a saved slot names outlives the command (I).

**When does the assumption fail?**

| Event during the command | Result |
| --- | --- |
| the command leaves something open | the new value is dropped, its object is orphaned |
| something closes an object named in the saved copy | the restored slot is stale |
| a base of an earlier run is closed late | not touched by restoration: `CloseLib` writes into the **current** slots |

**Is it sufficient, or are changes in genmodule necessary?** For "no state from another run", it is sufficient by itself (D). For "every slot names something that lives", it is not, and changes in genmodule are **necessary but not sufficient**: #2904 covers bases, not errno or the pthread table (D). For the late close a change in genmodule is needed and [one check is enough](r1-results.md) in our cases.

## 5. Did 2023 create the problem?

| | 2012 to 2023 | 2023 to August 2026 | now |
| --- | --- | --- | --- |
| Next program gets a left-over base | no (I) | yes (I) | yes (D) |
| Late close writes into the running program's slot | yes, **without any check of the task** (I) | yes | yes (D) |
| Restored slot may be stale | yes (I) | - | - ; returns with restoration (D) |
| Base orphaned after `Exit()` | yes (I) | adopted by the next program | adopted (D) |
| Consumers at risk | genmodule only | genmodule only | eight |

2023 **removed a protection** and so made an old weakness visible; it did not create the weakness. Returning to 2012 gives back isolation. It does not correct the design, and with today's consumers it costs more than it did then.

## 6. jonx's three fronts and #2904

| | Restores | Leaves open |
| --- | --- | --- |
| Front 1, restoration | runs are separate; the caller's slots come back; memory of later commands | staleness and orphans. jonx expected retention to need separate handling: true for the **first** base, not for the growth |
| Front 2, genmodule: late-close check | a late close changes no other run | values outside genmodule |
| #2904 (part of front 2) | a base is never taken for alive when it is closed; ends every ISSUE-0008 trap we could provoke | contamination: the left-over base **is** alive. Late close. errno, pthread |
| Front 3, library ownership | would remove the most common cause of left-over bases, and the foreign flush | `Exit()` and unclosed bases; not built |

The three fronts are the right division: none makes another unnecessary. What they do not name is the rule all of them need, **what a slot value means and until when**. We found it only because the experiments combined them.

## 7. Is the R × P × L design enough?

For the questions of this document, yes, with three additions that were made: the late-close check as a fourth factor, cases without any resident library, and a test in which the driver owns the memory that a stale slot names.

`expungecrt` is understood and was cleaned up. Its failures had **two unrelated causes**:
- a trap in `__init_fd()` that reads the flags of a closed parent base (ISSUE-0008). It depends on what the freed memory holds, therefore intermittent. Only in arms without #2904;
- a trap in the allocator, provoked by our own probe: `AllocAbs()` can create a free block of size 0 ([ISSUE-0010](../AI_context/issues/ISSUE-0010.md)). In all arms, also unchanged ones. These runs are **excluded**, they say nothing about the CRT.

Not covered, and to be said wherever the results are used: SMP, other targets, a system of 2012 to 2023, and slot consumers outside the AROS tree.

## Open questions

1. What is the contract of a slot, and is it the same for all? pthread treats a value as the task's, errno and malloc as the program's. Both are reasonable, so there need not be one answer; the interface cannot express the difference. How should users state what they need, and what should the system then guarantee? (For upstream, and for our own work.)
2. Must the system release what a program leaves behind at `Exit()`? By convention no. Is losing ten times more than today acceptable?
3. Does any program rely on slot changes that survive a command? None known. (H)
