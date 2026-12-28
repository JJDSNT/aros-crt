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
