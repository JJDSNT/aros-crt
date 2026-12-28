# Step 5: relation, records and their cost

2026-12-28. Follows the [contract H1 to H9](step-5-contract.md), approved the same day. **Models and reading only. J is a hypothesis, not chosen; nothing of it is in AROS.** Marks: *shown* in AROS; *model*: on the build machine, or as a program beside the system; *read*; *open*.

*Continued in [the late pool and the third form](step-5-costs.md): who opens nothing pays 40 µs and not 215.*

**In short:** J can be made exact, bounded under the lock and cheap for programs that open libraries. It makes a program that opens none dearer. Where its records live, and who gives an owner to every task, is not solved. F91 and F93 are three problems, not one, and can be solved apart.

## 1. The bound, and what it takes in memory

| | |
| --- | --- |
| **Bound of information** | one bit for each pair of a living owner and a library, *if every combination of openings is possible*. It speaks of what must be told apart, not of bytes |
| **What was really opened** is less: *k* openings among *mn* pairs need about log2 of (*mn* over *k*) bits | *no help:* an opening has no memory to grow into (H6), so the room has to be there for the worst case |
| **It is lower than it looked** | the pair needs room only while it can still be opened: owner alive **and library loaded**. What is unloaded and only kept needs what is set, and no room for newcomers |
| **Physical** | numbers, links, place, count and rounding. The bits are the smallest part: 4 bytes in most records, against 50 (m68k) or 72 (x86_64) for the model's record, which repeats things an owner has already |

*Room in the model, 40 owners and 10 libraries, 400 pairs:* 1600 to 1920 bits set aside, by order of birth, because of rounding to 32. The same after 20 000 ends and new starts: *no growth.* **Worst case found:** 1000 owners at a time, all but the last end, then 10 libraries are loaded: 10 pairs, 10 272 bits. It is bounded by the highest number of owners that lived *at the same time*, and goes with the libraries.

## 2. What is special in this relation

| Property | Ground | Used for |
| --- | --- | --- |
| A bit is only ever set, and goes once, at the owner's end | H1: closing does not count | no order of events to be kept |
| **Only a loaded library can be opened** | an opening goes through the list of libraries | the place of a library is free when it is *unloaded*, not when its memory goes. *One owner that keeps 500 memories costs newcomers nothing: 32 bits* |
| **An owner can hold only what was unloaded in its time** | follows | the kept ones lie in the order of unloading; an end looks from the last one backwards and stops |
| Only libraries that hand out memory count | read, *shown* by the census | 8 of 109 on m68k |
| Several openings by one owner are one | H1 | 1 bit |
| Runs of one process are nested, only the innermost works | read | *nothing:* the outer ones still hold |
| Few libraries for each owner | not measured | *nothing under H6:* a short list has a limit |

## 3. Identity, use of places again, duration

- **Identity** is a number given at birth and never again, 64 bits. *A place is no identity.* Not asking for the number loses blocks (548 in the model).
- **Use again** is safe by three questions: which of the two is younger; was the library loaded in the owner's time; was the bit cleared. Each one left out was found by a test.
- **Duration.** A record must last as long as what it describes. *Read:*

| Record | Allocation that is made anyway | Lasts long enough? |
| --- | --- | --- |
| **run of a program** | its stack, in `RunCommand()` | *mostly.* Only threads made with `pthread_create()` hold the owner beyond (`HoldTaskOwner()` has no other caller for runs). Then the whole stack block would have to wait for them. *Without a stack of its own, on the 68k emulation, there is none* |
| **task, or process that was not run by `RunCommand()`** | `IntETask` | *not always:* its threads join its owner and can be there when it is gone. **Open** |
| **loaded module** | the entry `lddemon` makes to load it; it exists during all of the loading | freed at the end of the call today; it could *stay as the record.* Does not rest on F90: a loading needs it in any case |
| **memory handed out** | *not* the base of `stdc`: that goes at the unloading, before the blocks. Keeping it costs 5.6 KB on x86_64 and breaks H9 | the module's entry, if it stays |

## 4. Time and room

*o*: living owners, *l*: loaded libraries that hand out memory, *u*: those unloaded in the owner's time.

| | Today | J | Worst case of J |
| --- | --- | --- | --- |
| owner is made | 2 allocations | the same, or none (section 6), and a search for a place: *o* | all owners in one row |
| opening, first | 2 allocations, 2 entries | 1 bit | the same |
| owner ends | each of its records | *l + u*, also if it opened nothing | a long life in which many were unloaded |
| library is loaded | reserve, 1 allocation | search for a place: *l*; room *o* bits | highest number of owners at one time |
| room for each pair | 208 bytes, x86_64 | 1 bit | see section 1 |

**How many are there?** *Shown* by [`census`](../tests/part-2/census.c), one CPU:

| | Tasks | Libraries in the system | Owners: runs, modules | Hand out memory |
| --- | --- | --- | --- | --- |
| m68k, idle | 31 | 109 | 7, 15 | at most 8 |
| m68k, 85 libraries of `LIBS:` opened | 33 | 157 | 7, 35 | at most 28 |
| x86_64 hosted, idle | 24 | 53 | 6, 11 | at most 9 |

*Predicted were 40 to 70 tasks: wrong, fewer.* No system with a desktop and many programs was counted.

### m68k

[`ycost`](../tests/part-2/ycost.c): the model runs as a program, on the same machine and beside today's functions. 22 owners, two guests, in microseconds; Amiberry, *so good for comparing, not as times of a real Amiga.*

| | |
| --- | --- |
| `AllocMem()` and `FreeMem()` | 199 to 203 |
| **today:** an owner made and ended | 536 to 547 |
| **today:** the first opening by an owner, for its two records | **633 to 756** |
| **J:** what an owner costs more, 0 / 8 / 24 libraries | **153 / 215 / 350 to 358** |
| J: the same with 3 openings, 8 libraries | 306 to 312 |
| J: 40 owners and 200 libraries | 1910 |

- **A program that opens three such libraries:** some 310 with J in place of 1900 to 2270 for the records.
- **A program that opens none pays 215 more.** *That is a regression against step 4.* J is even when about one program in three opens one such library.
- `RunCommand()` of an empty program gave 2.4, 4.5 and 5.7 ms in three guests. *Too unsteady to say whether 215 is within the limit of 5 %; at 2.4 ms it is 9 % and is not.* The limit stays.
- The search for a place is the larger part. A better one was not tried.

## 5. Several at the same time, and H7

| H7 asks | Model | Not shown |
| --- | --- | --- |
| **once** | 8 threads, 8 s: 1.09 million owners, 1.68 million libraries, 2.57 million openings: none early, none twice, none left. Again under the address and the thread sanitizer | on AROS SMP: *nothing* |
| **no waiting** | short locks only; what goes is freed outside of them | under `Forbid()` on one CPU all steps of an end come in one piece |
| **time under the lock** | **at most 16 entries**, whatever the numbers. *Calculated for m68k: some 0.14 ms* | under load on real CPUs |
| **an end that is broken off** by `RemTask()` | 21 929 ends broken off between two holds and finished by somebody else: exact | removed *while* memory is being freed; an unloading broken off; other things going on between break and finish |
| **memory order** | everything lies under one lock | no reading without it was tried |

*A birth may have to try again,* if so many others came meanwhile that its room is too small: 672 in 2.8 million. No highest number of tries is shown.

## 6. F91 and F93: three problems

*F93 is corrected here.* 648 and 8152 bytes, the pool of `stdc`, are no allocations that the unchanged system never has: there each *process* gets such a pool, so the first loading by `lddemon` has them and later ones do not (*read*). Ours has them for every library.

| | What is missing | Could be solved by | Needs J? |
| --- | --- | --- | --- |
| **a. births** (F93; and F91 for a task without an owner) | context and owner of a run; record of a module; owner of a task | records inside the allocations of section 3 | **no** |
| **b. the pool** (F93) | 648 and 8152 bytes for each library | the pool only with the first `malloc()`, or [the form of the memory](step-5-contract.md#7-the-form-of-the-memory-h9) | **no** |
| **c. the pair** (F91) | two records at an opening | J, or another exact way | - |

- **c without a** leaves F93, and F91 for tasks without an owner. **a without c** leaves F91. Neither solves the other.
- *One link:* if J is chosen, its bits have to lie in the records of **a**, whose size then differs with the number of libraries. For `IntETask` that means that exec asks `task.resource` for a size. *Not looked into.*
- **b** moves a failure from the loading to the first `malloc()`. That call can fail there on the unchanged system too, if the pool has to grow. *By our reading H5 by the point is kept; for the owner to confirm.*

### What it would cost in structures that exist

*Calculated for x86_64, not measured; to be accepted by the owner before anything is built.*

| | Bytes |
| --- | --- |
| stack block of each `RunCommand()` | + 192, moved there from two allocations, and some 50 for J |
| `IntETask` of **each** task, also of one that never opens anything | + some 130: 3 KB for 24 tasks |
| entry of a loaded module | stays: 296, in place of 384 and 192 allocated today |
| saved | 208 for each pair, 96 for each library |

## 7. Refuted

| Hypothesis | By |
| --- | --- |
| Batches of 16 bound the time under the lock (first form of J) | up to 142 entries in one hold: the search began at the front each time |
| A reservation can lie on the stack of the one who makes an owner | a task removed at that moment leaves the list pointing to dead memory (*read*; no longer in the second form) |
| **A search in steps is the same as a search in one piece** | **the model crashed with 8 threads.** A lower place taken meanwhile behind the mark looked like the end of a gap; two owners got the same place. 32 000 random steps with one thread had not shown it. Kept as fault 6 |
| An end has to look at all that is kept | 20 495 ns with 5000 kept; 188 ns with the order of unloading |
| The library's record can lie in the base of `stdc` | it goes before the blocks |
| Everything of a library can wait for the first `malloc()` | who opened it before would not be noted: H2. *Only the pool can wait* |
| F91 and F93 need one mechanism | section 6 |
| 648 and 8152 bytes are never asked for by the unchanged system | above |

## 8. Limits of all this

- A model shows that a rule can be right. It is no evidence for code in AROS, and none at all for AROS SMP.
- The referee assumes that opening and unloading of the same library exclude each other, as `lddemon` does it (*read*), and that nobody works in the name of an owner that ends.
- Random plays, no proof. Fault 6 shows what such plays with one thread can miss.
- J was compared with today's records, not with another exact way: none other is known to us. *That is no reason for it.*

## 9. Next, without code in AROS

1. An owner for every task: who makes it, how long it lasts when threads outlive the task, what exec would have to know.
2. The search for a place, and with it the price for programs that open nothing.
3. A steady measurement of a program's start on m68k.
4. The model with breaks and other events mixed, and all short orders of events tried one by one in place of random ones.

[Output of all runs](evidence/part-2/step-5-investigation.txt). Models: [`younger.h`](../tests/part-2/host/younger.h), [`younger.c`](../tests/part-2/host/younger.c).

**Found beside it, F94:** opening `camd.library` crashes on m68k, on the unchanged system too. `gl.library` does not come back in the hosted system without a display, on both. Both were left out of the census.
