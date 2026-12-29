# Rule Q on the small build: how much infrastructure does it need?

2026-12-28. **Test build, branch `small-q`; the build before it stays as `names-alone-4`.** Hosted x86_64, *one CPU*. Continues [one mechanism](one-mechanism.md). The owner: *that a resource has to be preserved does not imply a shared infrastructure for it; accounting and policy can stay the CRT's own.*

**We had made that very step too quickly.** "Memory that outlives something" was shown to be needed, and we wrote that it "justifies a layer of ours". The first is a result; the second did not follow.

## In short

1. **Rule Q needs no shared layer.** `stdc.library` keeps it alone, in some 60 lines. From the system it needs one fact and one word: *which module is this,* and *its code goes now.*
2. **All predictions for the closing of a C library came true:** what names alone had lost is whole, and nothing grows.
3. **No block is counted, and `malloc()` knows nothing of the rule.** Our first form of Q counts each block.
4. **The 78 KB for each unloaded library (F98, H9) are the price of H1 as we built it, not of rule Q.**
5. **It is still no candidate.** H1 is open, and a program that leaves by `Exit()` now leaves *more* behind than in unchanged AROS.

## How

| Who | Does | Lines |
| --- | --- | --- |
| `lddemon` | the set-up of a module works under a number that is *the address of its code*. Before that code is freed, the end of the number is told by the hook that exists | about 50, with what was there |
| `task.resource` | numbers of programs are odd, those of modules even. *No table is needed* | 4 |
| `stdc` | one memory for each module's number. When the last base is closed it stays; when the number ends it goes. While there is one, `stdc` refuses to be unloaded | about 60 |

In all 338 lines added, 57 removed, names and hooks included; parts 1 and 2: 3172 and 312.

## Shown

[Output](evidence/part-2/step-5-small-q.txt), predictions first.

| [`again`](../tests/part-2/again.c), [`qgrow`](../tests/part-2/qgrow.c), [`growth`](../tests/part-2/growth.c) | Unchanged | names alone | **small Q** | part 2 with Q |
| --- | --- | --- | --- | --- |
| *h, i, j*: first block, library loaded | whole | GONE | **whole** | whole |
| *l*: the same, loaded by a program without `stdc` | GONE | GONE | **whole** | whole |
| *s, g*: bytes missing for each round | 0 | 0 | **0** | 0 |
| *h, u, x*: after unloading | whole, LOST, LOST | LOST | **LOST** | whole, LOST, whole |
| open and close 200 times, then unloaded | - | - | **0 missing** | 78 784 missing |
| a client that lives on and forgets a block of a library that is unloaded, each round | - | - | **0** | **78 776** |
| `qrace`, 22 000 turns, three times | - | - | right | right |

*The column "part 2 with Q" for `again` is from the [earlier run](closing-the-crt.md#rule-q-run).* One case with the library naming itself in a call (*x*) uses the same operation as the set-up: **C works too, if the library does it.**

**The whole suite,** 177 lines, one run each: as predicted all verdicts of the build without Q; against part 2 only T30 *v_one*, 2 lines (H1). **So the suite does not see whether rule Q is there or not.** *That equal verdicts mean little here is thereby shown, and not only a principle.* The cases of `again` belong into the next version of the suite.

## Not shown, or against it

| | |
| --- | --- |
| **H1: a block that was given away, after unloading** | LOST in `hand` *h, k, n*, `again` *h, u, x*, T30 *v_one*. **`hand` *n* and `again` *h* are whole in unchanged AROS** |
| **`Exit()` (F72)** | [`left`](../tests/part-2/left.c), 16 programs: **2 055 728 bytes** stay. Unchanged: 316 272, *because one program gets the base of another by mistake.* Part 2: 57 328. **A name without an end makes this worse** |
| a block of a program's own `malloc()` that a library keeps (`hand` *m*) | LOST; unchanged whole; part 2 LOST too |
| `stdc` refuses to go while a resting library has memory | **inconclusive:** in [`restq`](../tests/part-2/restq.c) it is open 23 times for others, so it was never put to the question. *By reading it refuses* |
| a library that is opened again *in a client's call* without naming itself | gets the client's memory, as everywhere (F99) |
| header of a block | room for the pool's address only where the header is 16 bytes. *m68k open* |
| several CPUs, m68k, AArch64 | **nothing** |
| threads | four threads with `malloc()` right (`mrace`). *A thread that outlives its program: not tried* |

## What it does to H1

Two things that we had held together can be seen apart now:

- **the fact:** *who has opened this library.* Only `lddemon` can know.
- **the policy:** *what is kept for him, how long, and at what price.* That is the C library's own.

In part 2 `lddemon` has 1039 lines, the owner in `task.resource` about 1100. **Most of it serves H1, none of it rule Q.** Whether H1 can be had with the fact told and the policy in `stdc` is a hypothesis; *it is not tried, and H1 itself is not decided.*
