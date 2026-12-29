# Step 5: the contract of F91

2026-12-28, second version. **H1 to H9 are approved by the owner, H5 by the point of failure** ([decision](contract-decisions.md#2026-12-28-h1-to-h9-are-approved)). Nothing is implemented in AROS and no mechanism is chosen. *Continued in the [investigation](step-5-investigation.md), which corrects some of sections 3 to 5.* The first version offered room in H8; [the owner has refused that](contract-decisions.md#2026-12-28-h8-is-strict). Marks: *shown*, *read*, *model* (on the build machine only), *open*.

> **H4 was corrected by the owner on 2026-12-28:** it had lost the condition of M2 and M3. [Both wordings, reasons, consequences, results judged again](h4-corrected.md). H3 and H9 are untouched.
>
> **Under examination, not changed:** the ground of "Closing the library does not end it" in H1. [Is H1 a need, or a premise of ours?](ground-of-h1.md) [Three guarantees in one](memory-after-a-library.md)

## 1. The question, without a mechanism

A library hands out a block. The system does not see to whom; it knows only who *opened* the library. So each block has a set of owners who **may** have it. If one is missing from the set, a block in use is lost. If the set never becomes empty, memory stays for good: F91.

## 2. The contract, complete

| | Guarantee | Ground |
| --- | --- | --- |
| **H1** | **Who may hold.** Every owner in whose name the library was opened, from that opening until nobody works in that name any more. Closing the library does not end it. Who never opened it does not count | U2, E3, QA-044; *c2* accepted; M5 |
| **H2** | **Safety.** A block stays whole and in place as long as one of H1 lives and it has not been freed, whatever could not be allocated | owner, criterion 1 |
| **H3** | **Everything comes back** when the library is unloaded and the last of H1 has ended, or with the last block, whichever is first. Also what the keeping of accounts took | owner, criterion 2; M1, F79 |
| **H4** | **Growth.** (a) While client and library give back what they took, nothing grows: neither with the number of runs, nor of openings, nor of loadings, with memory or without. *That includes the system's own records.* (b) What was forgotten costs what it is, and a bounded addition for each library that was unloaded (H9). That includes the records kept for it. (c) Nothing stays for which there is neither a block nor an opening. (d) What stays by (b) goes with its last holder (H3). *[Corrected](h4-corrected.md), with the former wording* | owner, criterion 3; M2, M3, M4 |
| **H5** | **No new reason for a refusal.** What succeeds on the unchanged system succeeds with ours under equal conditions | owner, criterion 4. *By the point:* no allocation can fail that the unchanged system does not have. Allocations it has may grow; what they cost is measured and accepted by the owner |
| **H6** | **Neither an opening of a loaded library nor any end depends on memory that has yet to be found** for these accounts | follows from H2 and H5 |
| **H7** | **An end comes once,** does not wait, may come under `Forbid()` and on any CPU, also when several end at the same time | part 1, `TOK_HELD` |
| **H8** | **Possession does not depend on memory.** The set of H1 is exact at all times. Missing memory may change the mechanism, never who holds or for how long. No block stays because of an owner who did not open that library, not even for a time | owner; M5 |
| **H9** | **What a forgotten block costs** while it rightly stays is bounded: at most 5 KB beyond it | M4 |

**Not promised, because the classic model does not tell:** which of its holders really has a block; that a forgotten block goes before its possible holder ends; blocks passed on to somebody who never opened the library (*c2*).

## 3. Can all nine be had together? What can be shown

**Every exact way has to remember one bit for each pair of living owner and library.** Take two different histories of openings. They differ in some pair: owner *o* opened library *l* in one of them only. Let all libraries be unloaded and all owners but *o* end. Now *l*'s memory has to be there in one case and gone in the other (H2, H3, H8). So no two histories may be mixed up, and *m* owners with *n* libraries need *m* times *n* bits. *Model:* `holders bound` tries all pairs of histories up to 4 owners and 3 libraries, and finds none that could be.

From that:

1. **What exists does not hold the relation.** AROS and classic AmigaOS keep a *count* of openings. No search through existing structures can bring back what nobody wrote down. *New information is unavoidable. A new allocation at the opening is not.*
2. **The room has to be there before the opening,** if that is to succeed without free memory. So it is set aside when the owner or the library comes into being. A fixed reserve does not do: the number of pairs has no limit.
3. **So H5 has two readings, and they part here:**

| Reading of H5 | Openings of a loaded library | Loading, start of a program or task |
| --- | --- | --- |
| **by the point:** no allocation can fail that the unchanged system does not have | can be met | can be met, if the room is part of an allocation that is made anyway |
| **by the byte:** if it succeeds with *k* bytes free unchanged, it does with ours | can be met | **can not be met in general.** The start of a program without the C library asks for its stack and nothing we could make smaller. Its bits, and its record, come on top, or out of the stack that it was promised |

**This is the one incompatibility found.** *(Not so: H2 against the former H4 was a second, [corrected since](h4-corrected.md#5-earlier-results-that-rested-on-h4-judged-again).)* It is small, 1 byte for 8 libraries, and it is one of principle: H1 to H4 and H8 *or* H5 by the byte for every start. For loading it need not come to that, as other parts of the same loading can get smaller; *not shown.* *The owner has chosen the reading by the point.*

### What our own code does today: F93

*New nonconformity, ours, not of upstream.* [`births`](../tests/part-2/births.c) lets each allocation fail in turn. x86_64, one CPU:

| | Unchanged | Part 2 as it is |
| --- | --- | --- |
| **start a program**, `RunCommand()` | 3 allocations | 6. **Two new ones refuse the start:** 112 bytes, the context, and 80, the owner |
| **load `giveone`** | - | **Refused if the first of 384, 112, 80, 648 or 8152 bytes fails.** The unchanged system had none of these in this run. *Corrected: the last two, the pool, it has at the first loading* |
| **open it again** | 2, both refuse (F90) | the same 2 |

So H5 fails by the point already, in what part 1 (starts) and part 2 brought. The first version of this page did not see that. *It has to be repaired with F91 and before any integration.*

## 4. What is there already

| Exists today | When its memory is found | Could it carry the relation? |
| --- | --- | --- |
| `lib_OpenCnt` | - | a number, no names. **No** |
| `lddemon`'s entry for each opening | at the opening | only during the call, and only because of F90. Building on it ties us to a defect. **No** |
| base of its own for each opener | at the opening | only libraries built so; an ordinary one has a single base. **No** |
| slots of a task (`SetTaskStorageSlot()`) | grow when written to | fails just when it is needed. **No** |
| entry of a task in `task.resource` | when the task is made; *a failure is ignored* | may be missing, and nobody hears of it. **Not alone** |
| **`IntETask`**, exec's own record of a task | when the task is made; *without it there is no task, on the unchanged system too* | **yes, for a task and a process:** the owner could be part of it, and no task would be without. *Open:* it can go before the threads that joined the owner |
| **stack of a program**, and the frame of `RunCommand()` | with the start; refused without it, unchanged too | **yes in place, for a run.** *Open:* takes from a stack; and an owner can outlive both |
| **`stdc`'s base for the library** | with the loading; refused without it, unchanged too | **yes, for the library's side:** record and bits could be part of it. *Open:* its end comes before that of the blocks |

**Answer to the owner's question:** the relation is nowhere, *but there is an allocation on each side that is made anyway, and whose failure refuses the same thing on the unchanged system.* No further structure is needed for a place. What is missing is a rule on which side a bit lies.

## 5. The alternatives, against the contract

*Model:* [`holders`](../tests/part-2/host/holders.c) plays random lives of owners and libraries, 10 seeds of 4000 steps, against an exact referee. [Output](evidence/part-2/step-5-model.txt). None lost a block. "Kept" means longer than the contract allows.

| | One opening in ten without memory | None with memory | Three owners live to the end | More than 64 owners | Verdict |
| --- | --- | --- | --- | --- | --- |
| **step 4** | kept 200, *never back* 117 | 806, *409* | 171, *111* | 104, *95* | **fails H3, H4, H8** |
| **A** refuse | refused 260 | all refused | refused 288 | refused 190 | **fails H5** |
| **D** mark in the owner | kept 126 | 692 | 100 | 26 | **fails H8. Excluded by the owner** |
| **G** wait for all who live | kept 1218 | 1218 | 874 | 726 | **fails H1, H8**, with memory too |
| **H** 64 places, then refuse | 0 | 0 | 0 | *refused 1403* | **fails H5 above its limit** |
| **I** 64 places, others share | 0 | 0 | 0 | *kept 116* | **fails H8 above its limit** |
| **J** the younger carries the bit | 0 | 0 | 0 | 0 | exact in the model, *no limit* |

**B** (in `lddemon`'s entry) rests on F90. **C** (room for some records) and **E** (try again later) have a limit or a gap, and section 3 says why any fixed reserve has. **F** (never unload) fails H3.

### J: the younger of the two carries the bit

*New, a candidate and no more.* Each owner and each library gets a number at birth that is never used again, and the lowest free place among its kind. When one is made, it is known how many of the other kind there are, and it gets one bit for each. Those that come later bring the room themselves. So for each pair there is exactly one bit, with the younger, and it was there before the first opening.

- **No highest number, no table that has to grow.** Places are used again without cleaning up: who gets an old place is younger than whoever still has a bit for it, so that bit is never asked.
- It would take the *place* of the two records and the reserve of step 4 (`LDHolder`, `LDHolderNote`, `LDUnknown`), not come on top.
- *Model, 8 threads, 5 s:* 290 638 owners, 502 857 libraries, 719 063 openings, two owners that stay long: none gone early, none twice, none left. Also under the address and thread sanitizers.
- *Faults put in are found:* not asking who is younger (405 lost), always with the library (no room 183 times), bits forgotten (346 never back), place given back too early (*only with threads:* crash).
- *Cost in the model, 40 owners:* an owner made and ended 91 ns with no library, 124 with 10, 401 with 50, 2031 with 200; an opening some 10 ns.

**What speaks against it, or is not known:**

| | State |
| --- | --- |
| an owner must exist from the birth of **every** task, also of one that never opens anything | *open.* Without it a task without an owner has no place, and F91 comes back through that door |
| both records have to lie in allocations that are made anyway (section 4), and to outlive them | *open; the hardest point.* Until then F93 stays |
| time under one lock grows with the number of libraries and owners. Batches of 16 did not bound it: up to 142 looked at in one hold, as the search for the place to go on starts at the front | **not met in the model.** To be bounded, or shown to be small on real systems |
| m68k: cost for each start and end of a program | *not measured* |
| memory order on several CPUs | the model has a lock and the host's memory order; *no evidence for AROS SMP* |
| the model takes opening and unloading of the same library as excluding each other | `lddemon`'s semaphore gives that today (*read*); to be shown |

## 6. Red tests in AROS

[`hand` *s*, *d*](../tests/part-2/hand.c), [output](evidence/part-2/step-5-red.txt), x86_64, one CPU:

| | Asked | Step 4 | Unchanged |
| --- | --- | --- | --- |
| *s3* to *s6*: ten rounds, that allocation of the opening fails, A forgets a block and ends | 0 each | **78 672 each. Red** | *does not have these allocations;* with all memory its blocks are lost |
| *d3*, *d5*, *d6*: P is not noted and lives on, ten others forget a block each | after P's end 0 | **78 672. Red** | P's block lost |
| *d9*: nothing fails | after P's end 0 | 0 | P's block **lost** |
| `births` *r*, *x* | no refusal that unchanged does not have | **2 and 5. Red** | - |

*Still to be written, for any way:* P and the ten all without memory; a task without an owner; ends of holder, block and library together under missing memory, on several CPUs.

## 7. The form of the memory (H9)

Apart from F91: that says how long something stays, this how much. 78 KB today for 20 000 forgotten bytes. [M4, M6](retention-criteria.md) stay as they are; one block has to be able to change its owner alone. *One thing joins them:* the pool's index of 8152 bytes is one of the refusals of F93.

## 8. Decided

Both questions, [on 2026-12-28](contract-decisions.md#2026-12-28-h1-to-h9-are-approved).
