# What of our work to preserve, simplify, replace

2026-12-28, asked for by the owner. **A proposal for deliberation, nothing is decided by it.** *No commitment to an implementation; a commitment to the guarantees.* Based on [one mechanism](one-mechanism.md), [rule Q in the CRT](rule-q-in-the-crt.md), [other systems](other-systems.md). All runs: x86_64, one CPU.

> **Equal verdicts are no equal architecture.** The suite sees one difference between the small build and part 2. Our own tests see three more. Threads, order and several CPUs are seen by neither.

## Preserve

| What | Why |
| --- | --- |
| **H1 to H9, the invariants, all own tests** | they, and not the suite, found every loss of the small builds |
| **four facts: R, M, E, C** (which program, whose set-up, its end, whose call) | each was taken away or left out in a build, and its failure came: R and M in the suite, E in `left`, C in F99 |
| **a block knows where it comes from** (step 1 of part 2) | without it a legitimate use crashes, 7 of 7 |
| **rule Q as a rule** | *h, i, j, l*; no growth |
| **parts 1 and 2 as they are, as reference** | the only build with H1, the end of a program, four processors and three architectures tried |

## Simplify

| What | To | Ground |
| --- | --- | --- |
| rule Q | kept by `stdc` alone, without counting blocks | [run](rule-q-in-the-crt.md#shown) |
| naming a run | one operation: put in, give back the former | R, M and C run |
| telling an end | the hooks that exist, outside the lock | model, F103 gone; FreeBSD, NetBSD and RTEMS do the same |
| the name of a module | the address of its code | no table, no memory |

## Replace, *if* the open points hold

| What | By | Before that it has to be shown |
| --- | --- | --- |
| the common owner object as the holder of all kinds (about 1100 lines) | told ends; each service keeps its own, as in Plan 9 | **order:** `posixc` before `stdio` before `stdc`. **Threads:** a run that has ended while one works |
| holders in `lddemon` (most of 1039 lines) | the fact "opened by" told, the policy in `stdc` | **H1 decided;** then H5, H6, H8 (no new refusal, exact without memory) with it. *These were the reason for most of these lines* |
| comparing return addresses in genmodule | the number of the run | nothing for binaries: what is not linked again goes on as today, *a consequence to record, [no requirement](contract-variants.md)* |

## Not to be concluded

- **That part 2 is ten times too large.** It carries H1, H5 to H8 and the end of a program; the small build has none of them. *A fair comparison comes when it has.*
- **That a shared infrastructure is refuted.** Shown is only: rule Q does not need it.
- That others do it so. *MorphOS needed three releases for the order at the end; FreeBSD broke the case of a hook taking itself out. Both are warnings about our open points.*

## Next, in this order

> **1 and 2 are done** (one CPU): [the end by statement](exit-by-statement.md), [who leaves last](who-leaves-last.md). Neither needed a common owner; 2 needed one word of `dos`. *The order of what follows is proposed anew in [which duty belongs to whom](responsibilities.md#6-alternatives-that-deserve-to-be-opened-again).*

1. **The end of a program on the small build** (E in the C library), *by a statement of the startup code and not by return addresses ([why](what-binaries-cost-us.md#the-end-after-exit-f72-f84), recommended):* F72 must not be worse than in unchanged AROS. With it the *order*, and the cases `keep` (code that stays, a child that goes on).
2. **A thread that outlives its program.** Does the C library manage by counting its own threads?
3. **H1 with the policy in `stdc`,** as a test of what it costs, *beside the examination of its ground.*
4. **Several CPUs:** exec takes the records away between "stopped" and "freed", as RTEMS does. Then m68k and AArch64.

If 1 or 2 fail without a common object, that is the evidence *for* one.
