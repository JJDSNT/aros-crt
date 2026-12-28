# F79: what Plan 9 and classic AmigaOS say about memory that is handed on

2026-12-27, asked by the owner. **Reading only; nothing was run, and the approved design does not change.** The question is [the case that can not be told](part-2-results.md#the-case-that-can-not-be-told): a library gives a block to A, A hands it to B, B never opened the library, A ends, the library is unloaded.

## Plan 9

[`segment(3)`](https://www.typewritten.org/Manual/Bell/Plan9/4ed_20150110/man3/segment.html): after the name is removed, a segment "will continue to exist until all processes using it either exit or segdetach it". [`segattach(2)`](https://9p.io/magic/man2html/2/segattach): shared segments are inherited by the children of the process.

- **It is the model of step 4.** Removing the name is our unloading; a process that is attached is our holder; memory and name end apart. An independent confirmation of the *form*.
- **Why it has no such case.** To use the segment, B *must* attach, and then the system knows. In AROS a pointer is enough: one address space, and a use leaves no trace. *So the part that would answer our question can not be carried over.*
- By segment and page, not by block. Not for small blocks of `malloc()`.
- **What we had not considered: inheritance.** A child holds what its parent held.

## Classic AmigaOS

[`AllocEntry()`](https://developer.amigaos3.net/autodocs/exec.library/AllocEntry.html), [`RemTask()`](https://developer.amigaos3.net/autodocs/exec.library/RemTask.html): a `MemList` in `tc_MemEntry` is freed with the *task*. AROS does the same (`rom/exec/remtask.c`).

- **One owner, stated.** To hand a list on is to move it, and both sides know. The system guesses nothing.
- *Not usable for blocks of `malloc()`:* `RemTask()` frees the memory itself, and can not count or call anybody. A block of a pool is no entry of its own. And it goes by task, while many programs run one after another in the process of one shell: too late for them.
- A library may allocate that way itself. Then the block is not the C library's, and F79 does not touch it. *What such programs do today must stay as it is, and does.*
- **Messages** are, by the usual contract, *lent*: the receiver may use one until it replies, and the sender has to be there for the reply. *(From memory of the RKRM; the text is to be cited when the case is run.)* Then A lives and holds, and **the design covers it already.** Only a block given *for good*, after which A ends, remains.

## What could tell the case

Something has to be known about B. There are three sources, and no fourth was found:

| | Source | New | Old programs | Price | |
| --- | --- | --- | --- | --- | --- |
| **1** | **B was started by A:** B holds what A held (Plan 9) | **yes** | work as they are | one count for each process that is started; what A forgot stays until B ends too | **worth a test.** The creator is known: `task.resource` is told at `NewAddTask()` in the creator's context. *Covers only children* |
| 2 | **B, A or the library says so** (`segattach()`, moving a `MemList`) | no, [way 4](memory-handed-over.md#ways) | not helped | a new function | exact; an addition for new code |
| 3 | the system sees the block pass, in `PutMsg()` | yes | would work | work at every message, also in interrupts; sees the message and not the pointers in it | **rejected:** dear, and still incomplete |

**After 1 and 2 one case is left:** an old program B, *already running*, is given a block for good by A, which ends. *No model that was looked at solves this one.* Plan 9 and AmigaOS both avoid it, by asking for a statement.

For that rest there are only two answers, and both have a price: release (B loses its block), or keep to the last block (what A forgot is never recovered, F79 as it is). It is the owner's to decide, with the size measured.

## What follows

- The design of step 4 stays, and gets a confirmation of its form.
- *Inheritance* is noted as a possible addition, with a prediction to be written before it is tried: a child of A keeps the block after A's end and the unloading; T30 *u*, *e* still pass; M5 stays 0. **Not implemented without the owner's word.**
- What the unchanged system and AmigaOS do with the case is run first, as planned.

---

# What is inherent, what is inherited, what would be ours

2026-12-27, asked by the owner. **By reading and from earlier runs; no new run, no change of the design or of the criterion of F79.**

## Inherent, but only half of it

*That nobody can see a pointer change hands* is inherent to one shared address space. **That a block is lost by it is not.** It takes a second thing: somebody who frees memory without being asked.

- `AllocMem()` has no owner. A block stays until somebody frees it, whoever ended. Handing it on is safe, and forgetting it is for ever. *Exec does not solve the question; it always decides for keeping.*
- The C library promises more: what a program forgot comes back. **The conflict begins with that promise.** It is older than M: AROS's C library makes it today.

So: *not seeing* is inherent, *recovering* is a choice of the C library, and **how the two are combined is our design, and our responsibility.**

## Guarantees

| | Classic AmigaOS | AROS today |
| --- | --- | --- |
| `AllocMem()` | valid until freed, by anybody; nothing comes back by itself | the same. *M does not touch it* |
| `tc_MemEntry` | goes with the task, by statement | the same |
| message | [lent](https://scratch.grimore.org/Libraries_Manual_guide/node02EA.html): "a temporary license for the receiving task to use a portion of the memory space of the sending task"; it stays "part of the task A context" until the reply | the same |
| message without a reply port | `NT_FREEMSG`, ["use this feature only with extreme care"](https://amigadev.grimore.org/Includes_and_Autodocs_3._guide/node0235.html): given for good | the same |
| `malloc()` | no text of the system; each compiler's library decides | goes with whoever the memory was opened for. *No text says who that is if a library allocates* |

## Inherited, or ours

| Case | Unchanged | With our parts | |
| --- | --- | --- | --- |
| a transfer can not be seen | yes | yes | **inherent** |
| library's block, A gone, library loaded, used by B | not run in this form | should be whole | an improvement if the unchanged system loses it; *to be run* |
| library's block, A gone, library **unloaded**, B never opened it (c2) | **not run** | step 1 to 3: whole. Step 4: lost | **decides the class:** lost there too: inherited. *Whole there: a regression of ours* |
| block forgotten, library unloaded (T30 *u*) | comes back | **stays** (F79) | **a regression of ours,** mandatory |
| **mirror case, *m0*:** a client's plain `malloc()` block that a *library* keeps after the client's end | **whole,** as everything the client forgot is kept too | prototype of M: **lost.** Our parts: not run, *expected lost since step 1* | **possibly a regression of ours.** No interface that asks for it was found, by a search by words. D4 and E3 ask for it where an interface provides for it |

*The rows that say "not run" are as published on 2026-12-27. They have run since: [step 4](part-2-results.md#results-of-step-4-so-far), and [before and after #1809](handed-on-contracts.md#results).*

**The mirror case has to be on the table with F79.** It is the same question in the other direction. That the unchanged system keeps the block by accident does not take the compatibility question away.

## A model, from contracts that exist

| | Means | Exists already as |
| --- | --- | --- |
| **own** | one responsible, who frees, or whose end frees | program, library; `tc_MemEntry` |
| **lend** | the owner has to outlast the use | messages until the reply; arguments of a call |
| **share** | stays while one holder is left | `OpenLibrary()`; step 4 |
| **give** | the responsible changes, by an act of the present one | clearing `cli_Module`; `NP_CloseInput` and its like in `CreateNewProc()`; moving a `MemList` |
| **let go** | no owner: stays until freed | `AllocMem()` |

*The first three can be had for old programs from what they do anyway.* The last two need a statement. **Without one, old programs get the rule of the C library, and the system does not guess.**

## Optional, for new programs

*Names are only examples; nothing is proposed for implementation.*

| | Gives | Note |
| --- | --- | --- |
| **let go** a block of `malloc()` | behaves as from `AllocMem()`: survives A and the library, ends with `free()` | **the smallest and strongest.** Solves c2 and *m0* if A or the library says so. B may be an old program |
| **give** to a run or a library | recovery is kept: it goes with the new owner | the receiver has to be named |
| **hold** by B | stays while B lives | as `segattach()` |
| **report** what was forgotten or freed with its library, by whom | finds such cases in old programs | a tool, no guarantee |

- *Works today, everywhere, without anything new:* memory that is to be handed on comes from `AllocVec()`. That can be written down as advice at once.
- **Who never calls them sees no difference,** and pays nothing if the information is in the header that each block has.
- **It touches step 5.** With a pool a block can not leave its neighbours, and letting one go keeps the whole pool. With a list of blocks for each owner it is moved by changing links. *So step 5 should not choose a form that rules this out.* No more than that is asked of it.

## What stays, whatever we do

1. An old A gives for good to an old B that already runs, without any call that could be seen. **Release or keep: one of the two is wrong in some case.** The unchanged system decides what a regression is.
2. A statement can be wrong, or missing. Without memory protection nobody can enforce it.
3. After `free()` a second pointer is a stale one, as ever.
4. Children of A can be covered by inheritance, others not.

## Added to the runs of step 4

On the unchanged system first, then on step 3 and step 4: **c, c2, and *m0*.** If the unchanged system keeps a block that ours loses, it is a regression and goes to the owner, whatever the reason was for which it was kept.
