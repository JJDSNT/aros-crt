# Where the record of an owner lives: a third way

2026-12-28. Asked by the owner after [part 1 was looked at again](part-1-revisited.md): *not only beside the stack or in an allocation of its own, but in a structure that has to be allocated anyway and lives as long as the owner.* **Models and reading only.** Marks as there. [Output](evidence/part-1/record-place.txt).

> **Continued, and corrected, in [refusals and lifetime](record-room-and-life.md)**, the same day. That the record is never the reason of a refusal is a property of the allocators of AROS and can be proved, *but it does not hold* with a handler for low memory that judges by size, nor with every foreign allocator. So the way out of section 4 can be reached, and **the recommendation of section 7 for runs is suspended** until the owner decides.

## In short

1. **The question was put wrongly by us.** Not *where* the record lies decides, but **who frees that memory, and whether he asks the owner first.** F95 is the case where he does not.
2. For threads, handed-out memory and tasks, a structure as asked for **exists**. For the run of a program it **does not**: the only allocation that each run must make is its stack.
3. But a record in a block of its own need not cost H5 anything, *if it is asked for before the larger thing that is needed anyway.* **Then it is never the reason of a refusal** (*model, with the allocator of AROS*).
4. So simplification, integrity and the *meaning* of H5 go together. Its *letter* does not, and that is for the owner to say.

## 1. What a place has to offer

| | |
| --- | --- |
| **R1** | exists before the owner begins to work |
| **R2** | one for each owner, also when runs lie inside runs, without limit |
| **R3** | is freed only by who asks the owner first. *Exec asks nobody when it removes a task* |
| **R4** | an ordinary error of the program does not reach it |
| **R5** | no refusal that the unchanged system does not have |

## 2. What is allocated anyway

| Structure | Freed by | For a run | For a task or process |
| --- | --- | --- | --- |
| **stack block of `RunCommand()`** | `RunCommand()` | R1, R2, R3, R5. *R4 is weak* | - |
| stack, `struct Process`, `tc_MemEntry` | exec, with the task | no, R3. *This is F95* | no, R3 |
| `IntETask` | exec, sometimes the parent, later | no, R2: one for each task | R3 only if exec is changed to ask. *Put aside too early, [looked at again](limits-of-aros.md)* |
| `TaskStorageSave`, a copy of the slots for each change of stack | exec and `task.resource` | *looked ideal, and is not there* ([nor would it be ideal](task-storage-history.md#4-against-our-present-hypotheses)): the call is switched off, `#if (0)` in `task_init.c`; and without memory it is silently left out | - |
| segments of the program | whoever loaded them | no, R2: a resident program runs several times at once | - |
| `struct CommandLineInterface` | the Shell's process | no, R2 | - |
| **entry of the task in `task.resource`** | **`task.resource`** | no, R2 | **all five**, with section 3. *It even has the means to stay longer than its task* |
| **`ThreadInfo`** | `libpthread`, after the thread has finished | - | **threads: all** |
| **record of the memory in `stdc`** | `stdc` | - | **`TOK_HELD`: all** |
| `lddemon`'s entry for a name | `lddemon` | - | modules: *nearly.* The same name can be loaded again while the old module still ends. Two entries would then let two tasks load at once |

**For a run there is no third structure**, as nothing else is allocated for each run. To divide the stack block afterwards does not work either: `FreeMem()` of a part frees the whole (*read*, `tlsf_freemem()` ignores the size).

## 3. The order

> **Ask for the small record first, then for the larger thing that is needed anyway.**

If there is not even room for the record, there is none for the larger thing, and the start would have failed today too. *It has four conditions:* the record is not larger; the same kind of memory; the larger thing has not been obtained yet; its failure has the same consequence.

[`order`](../tests/part-1/lean/order.c) asks the allocator of AROS (`tlsf.c`, compiled unchanged) and a classic first fit, in 60 000 random states of memory for each line:

| | Succeed today, AROS | **The record is refused** | Refused for the few bytes more: record first | record inside the larger block |
| --- | --- | --- | --- | --- |
| a program: 92 bytes, then a stack | 41 776 | **0** | 1 | 2591 |
| the same with 200 more, for openings and bits | 41 749 | **0** | 166 | 9368 |
| a task, m68k: 124, then its `ETask` of 140 | 43 540 | **0** | 3197 | 8813 |
| a task, 64 bit: 248, then 672 | 32 135 | **0** | 617 | 802 |
| *control:* 384, then 140 | 43 486 | 9982 | 10 286 | 10 796 |

First fit: the same picture, the record is refused 0 times. The states are chosen near the limit on purpose, so the shares say nothing about everyday use.

**The surprise:** the block of its own refuses *less often* than the grown one that we had preferred for H5. A small record finds a small gap; a larger block does not.

*Limit:* one task at a time. Another task can free memory between the two requests. Then the record was refused a moment too early, as can happen to any request today.

## 4. The three places for a run

| | At the end of the stack block | Own block, before the stack | The same, with a way out |
| --- | --- | --- | --- |
| allocations; m68k | 0; 112 to 116 µs | 1; 282 to 312 µs. *As it is: 2; 491 to 605* | as the second |
| reach of the program | next to its stack | like any other block | as the second |
| holder outlives the run | the whole stack stays, at least 40 KB | 92 bytes stay | as the second |
| task removes itself | 92 bytes lost each time, *new* | **nothing lost** | as the second |
| room not of fixed size (J) | stack may have to be allocated again | simple | as the second |
| **H5 by its meaning** | yes | **yes** | yes |
| **H5 by its letter,** *no allocation that can fail is added* | yes | **no** | yes |

*The way out:* if the record is refused, ask for it at the end of the stack block after all. Some ten lines in `RunCommand()`; the core does not notice, as the room is the maker's. **But by section 3 those lines never run,** except when a test lets one single allocation fail. *Corrected: there are [cases in use](record-room-and-life.md#2-where-it-does-not-hold).*

**What clients see is the same** in 72 000 random lives with a block of its own, compared with the present core, and 6000 more at the end of the stack: no difference. Planted: memory that goes with the task, as in F95. *Found.*

## 5. Tasks without an owner

*This helps with [problem (a) of step 5](step-5-investigation.md), our most difficult one.* `task.resource` already allocates an entry for each task, and frees it itself. Today it is asked for *after* the `ETask`, and if it fails the task runs without one.

- Asked for before, with room for owner and context, it is there for every task made from then on. A process that asks for a context late then needs no memory at all.
- *Exec stays as it is.* No allocation is added, one is moved forward.
- For a task that is removed by another, the entry must go *after* `owner_TaskGone()`. Today it goes before (*read*).

*Tight on m68k:* 124 of at most 140 bytes. Numbers and bits of J need some 20 to 24 more, which is too much as it stands. *Either the record gets smaller, or this place does not carry J there.* Open. So are tasks that were there before `task.resource`, and SMP.

## 6. Corrections to what we wrote

- *"Today a program that writes above its stack hits a stranger's memory, by chance."* **Wrong.** Just above the stack lies the allocator's own header of the next block, always (*model*: 16 bytes written there destroy its length). The place beside the stack is still worse than others, but today is not harmless.
- *"A block of its own has one reason to fail that H5 does not allow."* True by the letter only, section 3.
- *We recommended the place beside the stack.* **We withdraw that.**

## 7. Answers to the owner

**Our opinion of the direction:** right, and your doubt was justified. "Who begins gives the room" is only half of the rule. The other half is **"and only he, or the last holder, takes it back"**. Memory that exec frees with a task can not keep that, however convenient it is.

| Kept at once? | |
| --- | --- |
| simplification | yes: no allocation in the core, the same pieces go as in [part 1 looked at again](part-1-revisited.md#3-what-becomes-unnecessary) |
| integrity | yes: nobody else frees the record, and it is not next to the stack |
| H5 | by its meaning yes; by its letter only with the way out |
| compensating mechanisms | none in the second column. *Ten lines that never run* in the third |

**Recommended:** threads, `TOK_HELD` and tasks in the structures of section 2; runs in a block of their own, asked for before the stack, *without* the way out.

**For that the owner would have to say how H5 is read:** *an allocation may be added if it can be shown never to be the reason of a refusal.* That is not a relaxation of what H5 protects. It does change its wording, and so it is not ours to decide.

*Modules stay open.* The record would have to be asked for before the segments are loaded. For a module in ROM there is no larger allocation to follow for certain.
