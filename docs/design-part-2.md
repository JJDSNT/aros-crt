# Design of part 2: whose memory, and when it goes

> **Environment, added 2026-12-28.** "AArch64 with four processors" here means a guest with four virtual CPUs in QEMU. That the tasks ran on several was not shown, so these runs count as one CPU until they are repeated; none is a qualification on hardware. [What each environment can show](validation-environments.md)

2026-12-27. **For the owner's deliberation. No code has been written.** Basis: [contracts](task-life-contract.md), [criteria for memory](retention-criteria.md), [efficiency](structural-efficiency.md), [pending matters](pending-matters.md), [part 1](evaluation-part-1.md). Marks: *measured*, *read* in the source, *predicted*.

> **Corrected by [step 0](step-0-part-2.md):** the principle for F72 (section 3) would have broken two things that work today; the rule for libraries with a base for each client (question B) was too narrow; **tables of functions need not be copied** (section 6). Where the two differ, step 0 holds. The text below is left as it was written.

## In short

| Question | Proposed |
| --- | --- |
| [1. Whose is a block?](#1-whose-is-a-block) | the owner of the C library base it was asked from. The block itself names him |
| [2. How long does it live?](#2-how-long-does-it-live) | until its owner has ended *and* nobody is left who may have been given it. Who that is, is noted when a library is *opened* |
| [3. Bases left behind (F72)](#3-bases-left-behind-f72) | an opening ends, at the latest, with the *code* that made it |
| [4. How many bases?](#4-how-many-bases) | one `stdc` and one `stdcio` for each owner, where today there are up to three and two |
| [5. Where do the bytes come from?](#5-where-do-the-bytes-come-from) | a pool where a pool is cheap, single blocks where it is not |
| [6. Can M6 be met?](#6-can-m6-be-met) | **with `stdc` alone yes, with `posixc` no.** The reason is the public interface together with M |

## Found while preparing

Three earlier statements have to be corrected. [Measured again](evidence/part-2/costs-before.txt), one run each.

1. **"An empty pool costs 12 KB" is not a property of pools.** It is one of the memory manager TLSF: each pool gets its own index of some 8 KB (*read*). Without TLSF, as on m68k, an empty pool costs **104 bytes**. [S2](s2-holders.md) concluded from x86_64 alone that no library can have a pool.
2. **The 34 448 bytes of one `posixc` are explained:**

| x86_64 | Bytes |
| --- | --- |
| `posixc`, table and base | 8 240 |
| `stdc`, opened by `posixc` | 5 568 |
| `stdcio`, opened by `posixc` | 1 416 |
| **a second `stdc`, opened by that `stdcio`** | 5 656 |
| the pool of `posixc`, used or not | 12 288 |
| other contents | 1 280 |

3. *Open:* a program's memory pool, 78 KB on x86_64, does **not** show in F72's numbers. Either it is released, or later programs share one that was left. **To be explained before the first change**, for the measurement of F72 may otherwise be too low.

## Who uses memory today that is not theirs?

Part 1 missed F73 and F76 because we asked who *opens* a base and not who *lives from it by accident*. So this question comes first. *Read, and from earlier results.*

| Who | Lives from | After part 2 |
| --- | --- | --- |
| a library with one base | the pool of the program that loaded it | own memory (since part 1 its base is its own) |
| a program that frees a block of a library, or the reverse | both having the same pool by chance | right always: the block names its owner |
| a second client that frees what the first was given | the same | the same |
| a plain process that uses the program's base | the program's pool | unchanged: same base, same owner |
| a library linked long ago that opens another one late | the running program | its base stays: [3](#3-bases-left-behind-f72) |
| **a library that keeps a client's plain block after the client** | the first client's pool, which the library keeps alive | **lost, question A** |
| **a library with a base for each client that keeps a block for all** | the pool of the client that loaded it | **lost with that client, question B** |

## 1. Whose is a block?

| | Way | For | Against |
| --- | --- | --- | --- |
| **a** | the running task's owner | nothing to store | **wrong:** a library's code runs in the client's task. It would allocate for the client |
| **b** | search all owners at `free()`, as the prototype | no change to blocks | slower with every library (E9); one lock for all (E11) |
| **c** | **the base says it at `malloc()`, the block at `free()`** | no search, a lock for each owner. **No byte more:** the header is padded for alignment, 8 bytes are unused on 64 bits and 4 on m68k (*read*) | a block overwritten in front leads to a wrong owner; today it leads to a wrong size |

**Proposed: c.** It answers E8, E9 and E11 at once.

*A library with a base for each client:* its blocks belong to the client, as today, where it shares the client's `posixc`. To give them to the library would need another `stdc` for each client, 5.6 KB, and could not be told apart from the program's own calls through the shared `posixc`.

## 2. How long does it live?

A block given to a client outlives the library (QA-044, U2). So a library's memory has *holders*.

| | Who holds | For | Against |
| --- | --- | --- | --- |
| **a** | nobody: all goes at unloading | simplest | **breaks** T30 *u*: crash in the client |
| **b** | each program for which the library *allocated* | exact in simple cases | misses the second client (*h2*); work at every `malloc()` |
| **c** | **each run that *opened* the library** | sees all of them, also with old binaries (tried in S2: right); costs at opening only | a long-lived client holds more than it was given |
| **d** | statement by the library | exact | no library makes one today |

**Proposed: c, with one addition: once the library has ended, its memory goes with its *last block*, and does not wait for the holders.** So only forgotten blocks can keep anything, which M4 and M5 ask for. A record for each pair of run and library, no matter how often it is opened.

*For a program:* its memory goes when no thread works in its name any more (contract, step 3).

## 3. Bases left behind (F72)

A program leaves by `Exit()`, or is removed, and does not close. Its base may be released, **but not a base that a *library* opened during a call of that program** (S2): others go on using it.

| | Way | Result |
| --- | --- | --- |
| **a** | release everything opened in the program's name | **breaks S2** |
| **b** | release contents, keep the shell of the base until it is closed (part 1's idea) | *not zero:* 8 to 15 KB stay. Fails F72, and S2 loses its contents |
| **c** | the program's startup code marks its openings | programs must be linked again; an own `OpenLibrary()` is not seen. Not zero |
| **d** | libraries state who they are when they open late | old ones do not: breaks S2 for them |
| **e** | **note whose code called `OpenLibrary()`** | zero for program code, old binaries too; S2 kept |

**Proposed: e.** *An opening ends, at the latest, with the code that made it: after that nobody is left who would close it.* At the end of a run:

| The opening came from | Then |
| --- | --- |
| code of the program | closed for it |
| code of a library | stays, and goes when *that* library is unloaded |
| not to be told (no known segment) | stays as today, and is *counted and shown* |

- *How:* `lddemon` stands in front of `OpenLibrary()` and can read the address it returns to; `dos` knows the program's segments. **Not tried.** It is the first thing to be shown, on x86_64, m68k and AArch64. If it cannot be had on one of them, the design comes back to you.
- *We rejected guessing from the caller for memory ([way 6](memory-handed-over.md#ways)).* Here it is another question: not for whom something is, but whether the caller still exists. If in doubt, nothing is released.
- **What can be observed to differ:** the files of a program that left by `Exit()` are closed; today they stay open for ever. **Its unwritten output must not appear**, for that belongs to `return` and `exit()` only (E5). Closing `posixc` writes out the standard streams today, so this needs a test of its own.
- *A program that hands its open base to another process and leaves without closing* loses it. No text allows or forbids it. The C library cannot see such a user (limit L2). A program that stays resident by keeping its code is not touched.
- `Exit()` leaves *other* libraries open, as on AmigaOS. **Unchanged:** only bases that belong to one program are meant.

## 4. How many bases?

| | Way | For | Against |
| --- | --- | --- | --- |
| **a** | as now | no risk | a program with `posixc` has three `stdc` and two `stdcio` |
| **b** | every opening of `stdc` by one owner gives the same base | fewest | **changes the interface:** two openings give two states today (`srand()`, `strtok()`, exit functions) |
| **c** | **`posixc` and `stdcio` use their owner's base instead of opening one; the owner's first own opening gets that same base, further ones a new one** | the same saving in ordinary programs; two openings stay two states | which opening is first has to be decided in one step, under the lock |

**Proposed: c.** Program and `posixc` then have the same `stdc` from the start. **The exchange of bases at the start and end of each program loses its reason**, both in `posixc` and in `stdcio`. *The code stays as long as old programs carry it; it then exchanges a base for itself.*

*Threads keep bases of their own as now, but the memory of their owner.* To save there is a matter of part 4. The child of `vfork()` works with its parent's memory, by joining the parent's owner; the private function that arranges this today keeps its place and does nothing more.

| Predicted, bytes | Now | After 4 | After 4 and 5 |
| --- | --- | --- | --- |
| one `posixc`, x86_64 | 34 448 | 28 800 | **16 500** |
| one `posixc`, m68k | 15 656 | 11 600 | **11 600** |
| ordinary program with all three, x86_64, without its pool | 47 100 | 28 800 | **16 500** |
| the same, m68k | 24 600 | 11 600 | **11 600** |

## 5. Where do the bytes come from?

For the blocks of *libraries*. Programs keep their pool.

| | Way | Small library | Busy library | Risk |
| --- | --- | --- | --- | --- |
| **a** | a pool each | x86_64 12 KB: **fails M4**. m68k 0.1 KB | good | none new |
| **b** | each block from the system, in a list | cheap | 16 bytes more for each block (8 on m68k); on m68k slow, and memory is cut in pieces | P6 |
| **c** | begin with b, change to a pool after so many blocks | cheap | good | two kinds of block in one library; a number that has to be found |
| **d** | an allocator of our own | cheap | good | a second memory manager to look after |
| **e** | **a pool without TLSF, single blocks with it** | cheap on both | m68k: pool; TLSF: single blocks, which it handles in constant time | two ways, each tested on its own platform only |

**Proposed: e, and c only if the measurements ask for it.** The danger of single blocks is a memory cut in pieces and a slow search, and that is the old list of m68k. *There a pool is cheap.* TLSF makes pools dear and single blocks harmless. It is decided at run time, for a PC can start with either. *That TLSF keeps memory whole in long use is its reputation; P6 a has to show it.*

**With it:** the pool of `posixc` is made when it is first needed (E4). The first piece of a program's pool, 78 KB on x86_64 for a program that needs 200 bytes (E5), *is left alone here*: a gain of its own, with its own measurement, after the rest is Green.

## 6. Can M6 be met?

The aim is 8 KB for a library in use. You asked whether tables of functions need to be copied (E1).

**With M and the present interface: yes, they do.** A function finds its state by the base it is called through, and the table lies directly in front of that base. So each separate state needs a table. One base for all would be possible only if the state were found by the *running task*, and that cannot tell a library's code from its client's: way *a* of question 1. *The base is what tells M whose something is.*

| Least possible, table and base only | x86_64 | m68k | 8 KB |
| --- | --- | --- | --- |
| `stdc` | 5 568 | 3 884 | **can be met** |
| `stdc`, `stdcio`, `posixc` | 15 224 | 10 440 | **cannot** |

Other ways: smaller tables would break the binary interface. Passing the owner with each call would need a new one, and every program linked again. **What does help:** a library that needs only `stdc` should not open `posixc`, and one whose root base uses nothing can say so ([`norootrellibs`](norootrellibs.md)).

**I do not propose to change M6 now.** I propose to measure when this part is Green, and to decide then with real numbers: 8 KB for `stdc`, and for `posixc` a limit of its own.

## Compatibility

By the [invariant](behavioural-compatibility.md).

| What differs | In cases that work today? | Judged |
| --- | --- | --- |
| a program's memory goes at its end, also when it loaded a library | yes, if a library keeps the block: **question A** | the autodoc of `malloc()`: *"the memory will be freed for you when the application exits"* |
| a library with a base for each client loses with the client what it kept for all | yes, for the loading client only, by accident: **question B** | open. *A first search of `png`, `jfif`, `lzma`, `zstd`, `tiff` found no such pointer; by words, no proof* |
| files of a program that left by `Exit()` are closed | they stay open for ever today | contract E2 |
| two openings of `stdc` are two states | kept | |
| pointers, offsets, size and alignment of blocks | kept | |
| old programs and old libraries | run as they are; *old libraries with one base profit without linking, for `stdc` does the work* (predicted) | to be shown |

## Order and qualification

*Red* first in each step, on x86_64, m68k and AArch64 with four processors. Each step is measured by itself.

| Step | | Green when |
| --- | --- | --- |
| **0** | probe for the caller's address; the unexplained pool; *Red* for all steps | address right on three targets |
| **1** | block names its owner; memory belongs to the owner | T30, T31, T27 *m one*; exchange in both directions; two clients |
| **2** | one `stdc` and `stdcio` for each owner | two openings stay two states; each base has a witness for *who opened it and when it went*; sizes as predicted, margin 10 % |
| **3** | **F72** | `ouse grow`: **0 bases, 0 bytes** on x86_64 and m68k; M0 and G2 right; S2, H, L right; unwritten output does not appear; `RemTask()` and a thread that lives on |
| **4** | holders by opening | *u, e, h2*; M4 ≤ 5 KB; M5 = 0 |
| **5** | form of the memory, P6 | table below |
| **6** | [root bases](norootrellibs.md#for-part-2), M6 as measured, evaluation | the whole suite, B1 |

F72 is third because its zero can only be reached when memory and bases have one owner. *It stays the condition of the whole part.* Until then the growth is measured after each step.

**In every step:** each allocation made to fail in turn, nothing lost (S4 lost 12 KB); nobody waits under a lock; no lock for all owners during an allocation; no new failure in the suite apart from F76, which part 3 resolves.

**Proposed as "significant"** (P6; to be fixed before anything is measured):

| | Limit against the unchanged base |
| --- | --- |
| `malloc()` and `free()` in a library | 1.2 times: 250 ns on x86_64 |
| the same in a program | 1.05 times |
| the same with 1, 10 and 50 libraries | no more than 5 % apart |
| start and end of a C program, x86_64 | 118 µs, as in part 1 |
| start and end, m68k | not slower than now, beyond the noise |
| 1000 blocks of 16 bytes in a library | 32 bytes more for each |
| largest free block after long use | 90 % of the base's; no growth of pieces between the middle and the end |

## Risks

| Risk | What then |
| --- | --- |
| the caller's address is not to be had on some target | F72 has no way to zero that keeps S2; back to you |
| the owner's base for `posixc` and `stdcio` changes an order at the end of a program | step 2 is a patch of its own, and can be taken out |
| two forms of memory hide a fault that shows on one platform only | both can be forced on both platforms in the tests |
| somebody else lives from memory that is not theirs, and the table above misses it | a test build fills released memory with a pattern, and the suite runs on it |
| several processors | rules 2 to 5 of the [design](smp-design.md#rules); AArch64 in QEMU does not show weak order |

**Not in this part:** files (F76), threads that do not end, `errno`, the order of unloading.

## For the owner

- **A. A library that keeps a client's plain `malloc()` block after the client has ended.** Proposed rule: *it must allocate, copy or reallocate it itself.* The autodoc is on that side, and no library was found that does otherwise. The alternative keeps all of a program's memory as long as any library it used is loaded, against QA-007.
- **B. A library with a base for each client that keeps a block for all clients.** Proposed: *it belongs to the client*, as the option says. Before the code, the libraries in the tree are read for it one by one. If one does it, it comes to you.
- **C. F72:** is "an opening ends with the code that made it" the right principle?
- **D. M6:** decide after measuring, with `stdc` and `posixc` apart?
- **E. The limits** for "significant".
