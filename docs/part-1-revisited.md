# Part 1 looked at again, with what step 5 taught

2026-12-28. [Authorized](contract-decisions.md#2026-12-28-part-1-may-be-looked-at-again) by the owner as a study, *in models and by reading only.* **The implementation is untouched, nothing is decided.** Marks: *shown* (earlier, in AROS), *model*, *read*, *open*. [Output](evidence/part-1/revisited.txt).

> **Continued, and corrected, in [where the record lives](where-the-record-lives.md)**, the same day: who frees the memory decides, not where it lies. The recommendation below for a place beside the stack is withdrawn, and the first objection of section 5 was wrong about today's state.

## In short

Part 1 holds up: owners, contexts and the rules of an end stay as they are. **What can go is the way their memory is found.** One rule replaces it:

> **Who begins gives the room. The core never allocates, never frees and never fails for memory.**

| | As it is | With the rule, *model* |
| --- | --- | --- |
| allocations for a run, a program | 2, and each can refuse the start | **0**; the stack block grows by 92 bytes on m68k |
| for loading a library | 3 | **1.** *Not 0: still open* |
| for the memory that a library hands out | 2; *if they fail, H8 is broken* | **0** |
| for a thread | 1, *after `pthread_create()` has said yes* | **0**, *by reading only* |
| begin and end of a run, m68k | 484 to 525 µs | **111 to 112** |
| what clients see of 104 000 random lives | | **the same calls in the same order** |

*Speed is not the reason.* We turned down a smaller form of this on 2026-12-27 because it saved 0.4 % of the start of a C program, and that was right for the question then asked. **What is new is the approved H5:** each of these allocations is a reason to fail that the unchanged system does not have ([F93](step-5-contract.md#what-our-own-code-does-today-f93)).

## 1. Why the room was apart, and when that is needed

An owner can outlive the task that made it, so it got a block of its own. *Read:* who makes that happen?

- Only `libpthread` holds the owner of a program. And at a normal end its exit function **waits for all threads** before the program ends.
- So the owner of a program outlives it only after `Exit()`, after `RemTask()`, or when its code stays resident.

**Every program pays for a case that few have.** With the rule the common case costs nothing: the maker gets his room back at once. In the rare case the last holder gives it back. *The price there:* the whole stack block stays until then, at least 40 KB and not 144 bytes.

## 2. The rule in detail

- `Leave` answers one question: *is the room yours again?* TRUE: nobody else has the owner. FALSE: the last one will call a function that the maker has given.
- A context never outlives its task's work, so it lies in the same block.

| Who begins | Where the room is | |
| --- | --- | --- |
| `RunCommand()` | at the end of the stack block, *above* the stack. The program's stack keeps its size | *model* |
| boot shell | in one of the blocks it asks for anyway | *read* |
| `lddemon`, a library | in its own record: three blocks become one | *model* |
| `stdc`, `TOK_HELD` | in the record of the memory. Today it begins a context only to get at an owner | *model* |
| a thread | in `ThreadInfo`, which the creator allocates | *read* |
| 68k program in the emulator | there is no stack block here | *open* |
| a process or task that asks for a context late | one block instead of two. None at all needs room in the task: [problem (a) of step 5](step-5-investigation.md) | *open* |

## 3. What becomes unnecessary

| Piece | Why it is there | Without it |
| --- | --- | --- |
| failure for lack of memory in the core, and the ways back out of it | it allocates | gone, with the callers' handling for runs |
| a context made only to get an owner | no other way to make a `TOK_HELD` | an owner is made as such |
| `OCF_LAST`, `ldo_Last`, `LDLastEnds()` | the module must know when everything is over | that *is* the function of the room |
| `LDEnder`, a client on the stack of who unloads | tells whether the last release came inside the call | that *is* the answer of `Leave` |
| list of all owners, their number | meant for test builds | **nobody reads them** (*read*). *J would need both: decide there* |
| first block of noted openings, 8 entries | noted for `Exit()`. Without memory: silently not noted | *possible:* inside the room of the run. Costs every run its bytes. *Not in the model* |

*Only if J or something like it is taken:* holders, notes and the record for unknown ones in `lddemon`, 149 lines, and the kind `TOK_HELD` with its three special rules. **That is the larger simplification, and it does not belong to part 1.**

**Looked at and to be kept:**

- *Context and owner as two things.* Threads need it.
- *The list of contexts.* It serves only `RemTask()` of another task. To read the word in that task before exec stops it would be a race with several processors.
- *Three phases of an end.* `OCP_GONE` has one real user, the holders. It would go with them, not before.
- *`OCF_MAYWAIT`, and the process that ends a module for the daemon.* No client sets the flag today (*read*). It is there for the files of part 3. **Unused is not unneeded; to be asked again after part 3.**

## 4. How it was tested

[`lean.h`](../tests/part-1/lean/lean.h) is the model. [`lean_test`](../tests/part-1/lean/lean_test.c) plays one random script to it and to `owner_core.c` *as it is*, compiled unchanged: runs, nested runs, threads that join, holds, `TOK_HELD`, clients opened and closed, contexts left behind, a task that removes itself or is removed.

| | |
| --- | --- |
| the same calls of clients, in the same order, the same answers | 104 000 lives, 2.27 million calls: **none differs**; 24 000 of them under the address sanitizer |
| 8 threads: each room given back once, after its last use | 4.3 million runs, a third given back by another task: **no error**; also under both sanitizers |
| planted: says "yours" too early; last holder gives nothing back; frees the block on which the task stands; room goes while still in a list | **all four found** |

**m68k, emulated, two guests**, both cores inside one test program, middle of 7, in µs. Predicted: at most 200 for a run, a third for `TOK_HELD`. Held.

| | As it is | Model |
| --- | --- | --- |
| a run | 484, 525 | 111, 116 |
| with one client | 565, 605 | 182, 182 |
| a library loaded, without its files | 686, 831 | 301, 310 |
| `TOK_HELD` | 565, 605 | 122, 122 |
| with the stack block | 1871, 1869 | 546, 1455. *Too unsteady to use* |

About 0.4 ms less of the 2.3 to 3.9 ms of [an empty program](step-5-costs.md#time), below 1 % of a C program.

## 5. Against it

- **The room lies next to the stack of the program.** A program that writes above its stack hits our lists, and with them other programs. Today it hits a stranger's memory, by chance. *The most serious point. A gap and a check would be a remedy, not a cure.*
- **A task that removes itself stands on its own block.** It cannot free it. The stack is lost there today as well, *and now 92 bytes more each time.* A growth, small, that is new.
- **The caller has a duty more:** to ask whether the room is his, and to give a function. Forgetting it was fault 2.
- **If J is taken, an owner's room is not of fixed size.** Its bits must be counted before the stack is allocated, and that may have to be tried again.
- **It touches code that has been qualified.** Everything of part 1 would have to be run again: `ownertest`, `runtest`, `loadtest`, suite, three targets.

**Alternatives looked at**

| | |
| --- | --- |
| owner and context in one block of their own | simple and safe from the stack; *still one new reason to fail.* The way back if the first objection weighs too much |
| owner made only when somebody asks | the border is needed anyway, or a program inside another counts for the outer one; and it only moves the failure |
| owner moves into a block of its own when a thread is made | no stack is kept; but every pointer to it changes, under the lock |
| a store of used records | faster; keeps memory, and may be empty when needed |
| context on the stack of the caller | freed under our lists when another task removes him |

## 6. Two defects of our own, found by reading

*Neither is tested. Both are ours, not upstream's.*

- **[F95](../AI_context/findings.md): records on the stack in lists of all.** `LDSetup` and `LDEnder` lie on the stack of who loads or unloads, and stand in lists of `lddemon`. If that task is removed meanwhile, exec frees the stack and the lists point into it. *Our own design had ruled this out ([S8](smp-design.md#the-places)).* One record for each module repairs both.
- **[F96](../AI_context/findings.md): two more reasons to fail, of the kind of F93.** A thread gets its context when it runs: without memory it ends as if cancelled, *though `pthread_create()` had reported success.* And without memory for its `TOK_HELD` a library's blocks stay until `free()`, which H8 forbids.

## 7. Not shown

- Nothing of this has run in AROS. SMP, real hardware, 68k programs in the emulator, BCPL programs on such a stack block.
- `ThreadInfo` as room for the context: by the order of steps it is unlinked before `finished` is set.
- Loading without any new allocation. An idea: `lddemon`'s entry for the name, which exists during each loading, could be the record. *Open:* the same name loaded again while the old module still ends, and modules that do not come by a name.

## 8. For the owner

**We recommend it, for H5 and for fewer pieces, not for speed.** In this order:

1. *First* decide J or another form for the relation, as it fixes what an owner's room holds.
2. Then one change, with red tests before it: room from the caller for runs, `TOK_HELD` and threads, one record for a module. That would repair F95, F96 and the part of F93 that concerns runs.
3. Openings inside the room, and loading without an allocation: each for itself, later.

**The one question of principle** is where the room of a run lies: beside the stack, with no new reason to fail and the first objection of section 5; or in a block of its own, protected, with one reason to fail that H5 does not allow.
