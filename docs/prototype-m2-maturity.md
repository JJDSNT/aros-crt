# How mature is M.2?

> **Continued in the [evaluation at the end of 4B](evaluation-4b.md), 2026-12-27:** S2, S3 and S5 answered on the prototype, S4 open; G2, G3, G4 done.

2026-12-26. Second of three texts. Asked by the owner: *can the phase of architectural experiments end, and the definitive implementation begin?* This is a recommendation; **the owner decides.**

## Answer

| Question | Answer |
| --- | --- |
| Is there enough to choose a **line**? | **Yes, M as the direction, with named conditions under which the choice falls** |
| Is there enough to write the **definitive code**? | **Not yet.** Five questions can still change its structure. They are to be the first part of stage 4 |
| Can the **prototype** become that code? | **No.** It breaks rules that the definitive form must keep |

**Why M.** R loses a library's own files and memory by its definition (T07, T27 *m one*). O fails T08, T13 and T23 *c* by its definition; *that was read, and seen in a neighbour's implementation, not in one of ours*. M loses nothing by its definition that we know of. The failures found in M belong to the way it was built or to what it rests on, *as far as we can tell today*.

**What speaks against choosing now.** (1) In the *mandatory* scenarios R and M have the same number shown, 21; M's advantage there is one scenario, QA-105, and that is only partial. The rest of the advantage lies in proposed ones. (2) No real library has yet profited from M. (3) M touches more of the system than R. Whoever finds these weighty should have the first part of stage 4 done *before* the choice. The work is the same; only the name of what is decided differs.

## The 106 scenarios

[Table with reasons](qualification/confrontation-m2.tsv), by [rules](qualification/confront.py) fixed before the last results. *When* and *touches the architecture* are judged by hand.

| | Base | R.1 | M.2 | of these mandatory (M.2) |
| --- | --- | --- | --- | --- |
| **shown** | 12 | 21 | 21 | 21 |
| **partial evidence** | 20 | 28 | 30 | 18 |
| **known insufficiency** | 32 | 15 | 13 | 7 |
| **open** | 42 | 42 | 42 | 8 |

*Shown* means: on hosted x86_64 with one processor, mostly with our test library. **85 of 106 are not shown.** When each has to be settled:

| | Scenarios | of these mandatory |
| --- | --- | --- |
| **before the structure is fixed** | **11** | 6 |
| during stage 4 | 20 | 13 |
| before acceptance | 13 | 5 |
| independent of the architecture | 10 | 8 |
| the owner's decision about the contract | 30 | 1 |
| withdrawn | 1 | 0 |

## What can still compromise the architecture

The eleven are QA-014, 044, 051, 056, 058, 061, 066, 078, 080, 087 and 105. They come down to five questions:

| | Question | What is known | Way to it | **M falls if** |
| --- | --- | --- | --- | --- |
| **S1** | **Slots read empty** (QA-087) | [shown to fail](slots-and-m.md) | possible: options A, B; race open | it cannot be guaranteed. *Then R falls too* |
| **S2** | **Who holds a block of a library** (QA-044, 066) | *h2* lost. By the contract it is owed where the interface hands blocks to clients; *that the base fails too is no excuse* | possible: note a run when it opens | every rule that keeps *h2* holds back memory without a limit |
| **S3** | **Numbers of a library's files** (QA-105) | ownership shown (T07, T08, T29); `select()` not | possible, for code compiled anew: [one divided space with a larger set](m2-directed-checks.md#select-and-the-numbers-is-there-a-way-or-do-we-only-hope-for-one). **For old binaries no way is known** | neither the larger set nor the limit is acceptable |
| **S4** | **End of a library in all conditions** (QA-080; A2, A6, A7) | nothing run; by reading the prototype waits under `Forbid()` | A2, A7 possible and simple. **A6 the least worked out:** whether all work can be put off is open | closing files cannot be put off to somebody who may wait |
| **S5** | **Code that is nobody's program**: a library's threads after its client, groups of libraries, constructors, earliest code (QA-014, 051, 056, 058, 061, 078) | nothing run on M. *Mesa, OpenAL and Inference are of this kind* | not worked out | creator, responsible and beneficiary of a task cannot be kept apart by any means within M ([made precise](s5-tests.md#what-the-results-mean-for-m), 2026-12-26) |

**No way in this table is demonstrated.** For S1 to S3 there is a consistent design on paper; for S4 in part; for S5 there is none yet. S5 is therefore the largest unknown, and the one nearest to real software.

*Would another line answer them better?* S1 concerns every line that uses a slot. S2: R keeps less than M. S3 does not arise in R, because a library has no files of its own there. S4 and S5 were not compared.

## What can be passed on safely

| | Why it does not touch the choice |
| --- | --- |
| keys of `libpthread`, `exec()`, `rand()`, `pthread_sigmask()`, `rename()`, C++ exceptions | independent of who owns state |
| T05: end with blocked threads | the same in all lines; the contract is decided first |
| T20 *r* (C-6), cost of `malloc()`, residue of 50 bytes | core or implementation |
| start from Workbench, `Run`, `system()`, children; simultaneous use on one processor | during stage 4; *a surprise is possible, and would be reported as one* |
| m68k, AArch64 | stage 5, **but** where `lddemon` works on m68k is to be read and tried early (A5) |

*"Safely" means: to our knowledge.* A1 was found by a run after it had been read past.

## Real libraries

Linked again, and shown to run the new mechanism: `bz2`; `z1` and `png` together. **Shown to profit from it: none** ([states](real-libraries.md)). All three act for their client. So the model *"library with state of its own across clients"*, which is the reason for M, rests on our test library alone.

## Conditions of stage 3 that are not met

| | State | Proposed |
| --- | --- | --- |
| one observation with several processors | open. Hosted SMP does not count; look prepared, not run | **accepted by name by the owner**, or wait for a native platform. Known already: the prototype reads and counts in places that are not safe there. Definitive code has to be designed for several processors, qualified later |
| **G2**, end by signal or break | open. By reading, `dos` tells the end after the command has returned, however it returned; not run | build the case in the first part of stage 4, or accept by name |
| **G3**, a library's own memory *stays* after its client | [seen](evidence/prototype-m/m2-final/directed-checks.txt) once in check *h1*: client A ends, the library stays, 1.5 MB of other memory is written over, and the block is whole. The same check reports the loss on R.1, so it can fail. *Not in the suite, one run* | not yet: put *h1* into the suite, several runs, both forms |
| *beside G3:* a block given to a client is valid after the library was unloaded | shown, T30 *v*, five runs, both forms; M.1 failed it | - |
| **G4**, faults put in on purpose | **the tests** are shown to notice: T24 *a*, T27 *q*, T23 *c*, and since suite 2.3 its `errno` too ([R.1 with fault 1](evidence/suite-23/new-t23-on-four-systems.txt)). In suite 2.2 `errno` was blind. **Never put into M**, though the entry asks it of each prototype | not yet: the same faults once in M |

*Corrected 2026-12-26 after the owner's question. The first version gave T30 v as evidence for G3, which is the reverse case, and called `errno` in T23 c still blind, which was true of suite 2.2 only.*

## The prototype's code

It is evidence, not a draft: it ignores a slot that cannot be set, waits under `Forbid()`, names runs by addresses that come back, hands out numbers that `select()` cannot take. What is kept, rewritten or dropped is in the [proposal](stage-4-proposal.md#the-parts-of-the-prototype).
