# Two blocks that change hands: whose contract is it?

2026-12-28, asked by the owner before step 5. The two cases that step 4 leaves open:

- ***c2*:** a library's block goes from A to B, B never opened the library, A ends, the library is unloaded, B uses the block.
- **F85:** a library keeps a client's block, and the client ends.

**Contracts first. No code and no interface changes here, and no alternative is taken as decided.** What a ROM does is evidence about Exec, *not* about `malloc()`.

## What is written

| Layer | Source | Says |
| --- | --- | --- |
| **Exec** | RKRM *Libraries*, 3rd ed., ch. on memory | the system "has no idea what memory has been allocated by any task"; a block not returned "will be lost until the Amiga is reset" |
| | the same, on `tc_MemEntry` | "The RemTask() function automatically frees all memory found on tc_MemEntry": by *statement* only |
| | the same, `EXPUNGE` | a library gives back "memory resources that were reserved during initialization" when it is removed |
| | the same, general | "check your development language manual and startup code; some items may be closed or deallocated automatically for you": **it sends us to the C library** |
| **DOS** | the same, general | "When your program exits, you must give everything back ... the system will not do it for you automatically" |
| **ISO C** | 7.22.3 | an allocated object lives from the allocation until the deallocation. It speaks of *one program*; of libraries that are loaded, and of other programs, nothing |
| **AROS** | autodoc of `malloc()`, `calloc()`, `realloc()` | if you do not free it, "the memory will be freed for you **when the application exits**". *Nothing about a library that allocates* |
| | `fdb65cc756`, 2001, message of the author | another process may free a block, "with the limitation that the other process must be still alive when its memory get freed" |

## What C libraries do (*read*, not run)

| | Whose memory | Goes when |
| --- | --- | --- |
| libnix (`e7bfc56`) | a list in the data of *each program and each library* | the exit function: end of the program, expunge of the library |
| clib2 (`c026659`) | the same, a pool | the same |
| ixemul (`0d45445`) | a list for each process | end of the process |
| clib4 (`103c95f`) | for each process; before that one for the system, "accumulating ... until the last clib4 process terminated", which was given up | end of the process |
| AROS, 2013-09-08 to 2026-10-25 | a pool for each opening of `stdc.library` | that opening is closed: end of the program, expunge of the library |
| **AROS since `5e23fd2970`, 2026-10-25** (#1809) | a pool for each "program", found by the *task* | the last base on that pool is closed |

#1809 names its aim: the bases *of one program* shall share. What a library gets that is set up in the task of a client, or in that of `lddemon`, is not mentioned. **Hypothesis: that m68k keeps the block of c2, and that x86_64 sometimes keeps the one of F85, are side effects of #1809, two months old, and no contract.** To be tested, not assumed.

## Runs and predictions, before running

1. **`hand` on the same base with only the pool of before #1809**, x86_64 and m68k, and on an old published m68k system if one runs.
   *k* (c2): whole while loaded, **lost at unloading, on both**. *m* (F85): **lost, on both**, whoever loaded the library. *u*: 0.
2. **Exec on AmigaOS 2.0 and 3.1, and AROS m68k, the same binary**, no C library. The library's `AllocMem()` block after A's end and the unloading: whole. The client's: whole. A block on A's `tc_MemEntry`: gone with A.
3. **A classic C library, the same places:** the source of libnix's `malloc()` in library and client. Library's block: whole while loaded, lost at unloading, *also if B had opened the library and closed it*. Client's block: lost at its end.
   *This shows what one implementation does, and nothing about a contract.*
4. **The hypothesis on missing memory** (`hand q`). A library closes its `stdc` itself after its set-up and stays loaded; a client opens it, the record of the holder can not be allocated; the library gives him a block it has; it is unloaded while he lives.
   With the record: whole. **Without: lost, while the client is alive.** *If so, a defect of step 4.* Unchanged and before #1809: lost earlier, when the library closes `stdc`.
5. **On several CPUs, in AROS** (AArch64, four): the last block is freed, the last holder ends and the library is unloaded, at the same moment, several hundred rounds, with times taken so that the overlap is *shown*. Nothing lost, nothing crashes, 0 bytes stay.

If a prediction fails, it stays here and the result is set beside it.

## Results

[Output](evidence/part-2/handed-on.txt). Programs: [`hand.c`](../tests/part-2/hand.c), [`hand68.c`](../tests/reproducers/classic-hand/hand68.c), [`hrace.c`](../tests/part-2/hrace.c), [`spread.c`](../tests/part-2/spread.c).

### 1. The pool of before #1809: as predicted

The same base; only `malloc.c` has the earlier pools. *K*, *M*: the library was loaded by somebody who lives on.

| | Unchanged x86_64 | Unchanged m68k | **Before #1809, both** | Step 4, both |
| --- | --- | --- | --- | --- |
| *u*, forgotten: bytes that stay | 0 | **40 240** | 0 | 0 |
| *c*, library stays loaded | whole | whole | whole | whole |
| *k*, c2 | lost | **whole** | lost | lost |
| *K* | whole | whole | **lost** | whole |
| *m*, F85 | **whole** | lost | lost | lost |
| *M* | lost | lost | lost | lost |

**So what c2 and F85 lose came with #1809, two months ago, and never on both targets.** On m68k one mechanism keeps the block of *k* and loses the memory of *u*.

A published system of May 2026 (`stdc.library` 0.39) was to confirm this and did not run in our guest, neither whole nor with only its library in the control image. **Not shown there.**

### 2, 3. The classic system: as predicted

AmigaOS 3.1 (exec 40.10), 2.0 (37.132) and AROS m68k, the same binaries.

| | A ended | Library unloaded |
| --- | --- | --- |
| Exec: the library's `AllocMem()` | whole | whole, *20 KB stay for good* |
| Exec: the client's, kept by the library | whole | whole, the same |
| Exec: on the client's `tc_MemEntry` | **lost** | |
| libnix: the library's `malloc()` | whole | **lost** |
| libnix: the same, B opened the library and closed it | whole | **lost**; *step 4 keeps it as long as B lives* |
| libnix: the client's `malloc()`, kept by the library | **lost** | |

Only `malloc.c` and `free.c` of libnix ran, begun and ended by us where its start-up code does it. The other C libraries were read. 1.3 was not tried.

### 4. Missing memory: the hypothesis holds. A defect of step 4 (F87)

A library closed its `stdc` and stays loaded. A opens it, gets a block that the library had, lives on, and the library is unloaded. With each allocation of the opening failing in turn, on x86_64 and m68k: 1 and 2, not opened; **3 to 6, opened, and the block is lost while A lives**; none fails: whole.

Unchanged m68k keeps the block. Unchanged x86_64, and both before #1809, lose it earlier, when the library closes `stdc`. *Cause, read:* the sign "not all holders are known" is a client of the library's owner that `stdc` takes away when it is closed.

**Repair, authorized 2026-12-28; predictions, before any run.** `lddemon` makes one record when the library is loaded. When somebody who opens it cannot be noted, that record holds what was handed out, without needing memory, until no block is left. It hangs on the memory and no longer on the library's `stdc`.

| `hand` | Step 4 so far | Prediction |
| --- | --- | --- |
| *q*, allocations 3 to 6 | LOST | whole; after A's end the block stays, for A was never known |
| *q*, 1 and 2; none | not opened; whole | the same |
| *y* (new): A frees that block after the unloading | not run | whole, and 0 bytes stay, at every allocation |
| *z* (new): each allocation of the loading fails | not run | never LOST once the library is loaded |
| all others | | as before |

`hrace` *v*, *q*: the window becomes shorter with step 4; `CurrentTaskContext()` is no longer in it. How near it comes to the unchanged system is not predicted.

**Result, 2026-12-28** ([outputs](evidence/part-2/step-4-f87.txt), patch `0006`):

| | x86_64, one CPU | m68k |
| --- | --- | --- |
| *q*, allocations 3 to 6 | whole, 4 of 4; before the repair LOST, 4 of 4 | the same |
| *y* | whole, 0 bytes stay | whole, 0 bytes stay |
| *z* | 0 LOST; whole in 13 cases; not from the first allocations, which crash the unchanged system too ([F89](../AI_context/findings.md)) | 0 LOST; whole in 13 cases |
| all others | as before | as before; *r*, *e*, *t*, *l*, *p*, *f* and *x* of the last build not compared case by case |

**One prediction failed, by a fault of ours:** in the first version 96 to 112 bytes stayed in *y* (m68k 56). The record never gave up its own count. Repaired, 0 since. *q* would not have shown it.

**Two holders without a record at the same time**, while the library is unloaded (`hrace` *u*, class E): PC two runs of 250 rounds, AArch64 two of 400, 2 760 openings that could not be noted, all actors at the same time in 1 163 of 1 300 rounds; *nothing lost, 0 bytes stay, no crash.* A first pair of runs denied a wrong allocation and is not valid.

**What is held, by the repair:** the record is a client of what was handed out, of the kind `TOK_HELD`, whose rules are unchanged: it ends once, with the last count, and its end does not wait. Holders that are known are not touched. Cost: one allocation for each library that hands out memory, when it is loaded.

### The reserve of F87: three guarantees and their evidence

Asked for by the owner on 2026-12-28. The *reserve* is the record that `lddemon` allocates when it loads a library that hands out memory. *Read:* it has three ends, and no other: `LDEndGiver()` frees it at the unloading if it was not used; `LDBeginGiver()` frees it if the library cannot be registered; if used, it goes with the last block.

**1. Not needed: it is freed.** Shown.

| Evidence | |
| --- | --- |
| `hand` *e*: a program loads and unloads ten times | 0 bytes for each round after the second, twice in turn, x86_64 |
| `hrace` *a*, *v*, *n*: loaded and unloaded in each round, four CPUs | 0 bytes after 250 or 400 rounds; the 128 bytes of *n* and one *a* are [something else](smp-design.md#what-our-parts-change), for the one *a* by its size only |

**2. Used: no permanent hold and no growth, as long as blocks are freed.** Shown, *with one limit.*

| Evidence | |
| --- | --- |
| *v* (new): used, and there is no block | 0 bytes, for each of the four allocations |
| *y*: used, and the block is freed after the unloading | 0 bytes, x86_64 and m68k |
| `hrace` *u*: 540 and 840 openings that could not be noted, twice each, while the library is unloaded | nothing lost, 0 bytes, class E |
| *q*, *z*: used, and **the block is never freed** | **it stays for good**, 78 KB on x86_64, 20 KB on m68k |

*The limit:* where memory for a record was missing **and** a block is forgotten, that block and its pool stay, once for each loading in which both happen. If that happens again and again, it adds up. Whoever is not known may still have the block, so giving it back would be F87 again. Without missing memory nothing of this happens: F79 stays closed. The other way would be to refuse the opening, as already happens when its first two allocations fail; *not chosen*, for openings that succeed today would fail.

**3. The reserve itself cannot be allocated.** Shown on x86_64. Each allocation of the loading fails in turn, from the eighth on (*z*: A forgets the block; *j*, new: A frees it):

| Failing | What | Library | Block while A lives | A frees it | A forgets it |
| --- | --- | --- | --- | --- | --- |
| 8, 9 | the owner of what is handed out, in `stdc` | loaded | whole | 0 bytes | 78 KB stay |
| 10 to 15 | names and list entries of nested openings | loaded | whole | 0 | 0 |
| **16** | **the reserve** | **loaded, usable** | **whole** | **0** | 78 KB stay |
| 17 to 20 | who loads it cannot be noted; the reserve is used | loaded | whole | 0 | 78 KB stay |

*What each allocation is:* 16 is the first of the reserve's size, 96 bytes, and the loading has one allocation more than before the repair, 20 for 19. The others are told by size and order. Without the reserve the library is not registered: nobody is noted, nothing refers to a record that is not there, and blocks stay until `free()`, the rule that step 4 had for this from the beginning. The library's own setup is over by then, so it cannot be left half done. Before the eighth: 1 to 4 refuse the opening; 5, and beginning with 6 or 7, the guest crashes in the two places of [F89](../AI_context/findings.md), where the unchanged system crashes when `stdc.library` is opened. So *those three are not shown to keep a block*. All are before the reserve.

*Not shown:* 1 on m68k with the last build, and 3 there allocation by allocation. Its *z* found nothing lost in 13 cases, but the figure of bytes in that output is wrong, by a comparison without sign in the test, since corrected. Both run when the suite has ended.

### What follows, as an assessment

- **Inherent:** a block that is forgotten and one that is given to somebody unknown look the same to the system. Without more information no rule gives back the one and keeps the other.
- **c2 and F85:** no contract was found that promises what is lost. `malloc()`'s own text says the contrary for F85. *That no program relies on it is not shown.* The decision is the owner's.
- **F87** has to be repaired in step 4, whatever is decided on the two.
- **For step 5:** the form of memory must allow one block to change its owner, or to be let go, alone and without a copy.

## On several CPUs

**A correction.** Our tests on AArch64 "with four CPUs" ran in a guest that has four. A process gets the CPUs of who starts it, and the first shell has only the boot CPU: in `hrace d` all actors ran on CPU 0. *What was recorded as shown on several CPUs before 2026-12-28 with processes and threads is not shown until it is repeated.* `spread` gives a program and all that it starts all CPUs.

**The native PC runs with four CPUs in QEMU** since 2026-12-28 (`pc-x86_64-smp`, the same revision, with and without step 4). Hosted x86_64 with one CPU says nothing about this and is not counted.

### Last block, last holder and unloading at the same moment

Class E ([what that can show](validation-environments.md)): QEMU, TCG, four virtual CPUs, A, C and D each on one of its own. Step 4.

| `hrace` | AArch64 | native PC |
| --- | --- | --- |
| *a*, *f*: all three at the same time | 2 399 of 2 500 rounds, *nothing lost, 0 bytes* | 289 of 400, the same |
| *n*: and a new holder comes; opening and unloading exclude each other | 988 and 998 of 1 250, 501 of 600; nothing lost; 128 bytes stay in two of three runs: [explained, no leak](smp-design.md#what-our-parts-change) | 310 of 400, nothing lost, 0 bytes |
| *s*, control, one after another | 0 | 0 |
| *w*, wrong case | 50 of 50 reported | 50 of 50 reported |

### An opening during an unloading (F86)

[F86 and S13](smp-design.md#s13-and-what-the-runs-say). Unchanged system and step 4, both targets.
