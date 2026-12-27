# Can the prototype keep to the limits of memory?

2026-12-27. Third verification that the owner set for [M](contract-decisions.md#2026-12-27-m-confirmed-as-the-direction). *Predictions written before any run.* **Throw-away code; a way that works is no decision for it.**

**Limits** ([criteria](retention-criteria.md)): M4, 5 KB for each library that was unloaded with something forgotten; M5, 0; M6, 8 KB for a library in use, both forms. *Before:* 16.7 KB, 0, 30 KB.

## The experiment

Known: an *empty* pool of `exec` costs 12 KB at least ([S2](s2-holders.md)). So no owner may have a pool of its own only to be an owner. [`p`](../patches/prototype-m/faults/p-blocks-without-a-pool.patch), on top of all changes so far:

- **A library's blocks are taken from the system one by one** and put in a list of the library's. Who holds them, and when they go, does not change.
- **The descriptors of files** likewise. `posixc` made a pool for each base, also for programs, *used or not*.

*Rejected without a run:* one pool shared by all libraries. It is cheap too, but one forgotten block then keeps a piece of the pool that belongs to nobody, and the libraries wait for each other. *Price of p:* 16 bytes more for each block, the memory of the system is cut in smaller pieces, and `malloc()` depends on the speed of `AllocMem()`.

## Predictions

| | Now | **p** |
| --- | --- | --- |
| M4, *cycle*, *opens* | 16.7 KB | **under 1 KB** |
| M5, *aside* | 0 | 0 |
| M6, form *one* | 30 KB | **8 KB or less, less sure:** 14 KB of the 30 were never explained; the pool of descriptors should be 12 of them |
| M6, form *each* | 2.5 KB | the same |
| *tidy*, T30, *h2* | right | right |
| a program with the C library | - | about 12 KB less |
| `malloc()` in a library | 1.75 times the base | less than now, *a guess* |

## The rule for processes, tried at the same time

[`n`](../patches/prototype-m/faults/n-thread-is-stated.patch), on top of p: only what `pthread_create()` made borrows its creator's files. Predicted: T24 *b* without a CLI no longer crashes, the threads' cases stay as they are, and the suite gives the same verdicts.

## Results

### M4 and M5

| | Before | **p** | Limit |
| --- | --- | --- | --- |
| M4, *cycle*, for each round, two forgotten blocks | 16.7 KB | **2.0 KB** (*one*), **1.4 KB** (*each*) | 5 KB: **met** |
| M4, *opens* | 16.7 KB | **2.0 KB**, 1.4 KB | **met** |
| M5, *aside* | 0, *each* 13 to 22 bytes | 0, *each* **13 bytes** | 0: *see below* |
| *tidy* | right | right | |

- **"Under 1 KB" was wrong.** Each library that has gone but whose block is still out keeps its whole record. *What the 1.4 to 2 KB are made of was not looked at.*
- **The 13 bytes for each round in form *each* are not M's:** the base has the same number (272 bytes in 20 rounds, base, M.2-b and p). In form *one* it is 0. *What they are is not known.* By the letter the limit 0 is not met there; M adds nothing.

### M6: the limit was set with a wrong measurement

**My mistake.** The numbers for M6, 35 KB, 30 KB, 2.5 KB, come from a line in T30 *e*: memory missing after ten programs, divided by ten. In it are a block of 20 000 bytes that each program leaves on purpose, and a *tenth* of what the library costs. **It is not the cost of a library, for the base neither.** "14 KB never explained" is explained by this. The limit of 8 KB rests on it.

### What a library costs, measured again

By the owner's wish in four separate parts, one instrument for all systems: [`mfix`](../tests/prototype-m/mfix.c), eight libraries, eight clients, code taken off. The wrong case, 5000 bytes lost each time, shows in every column.

| Bytes, each | Base *one* | M.2-b | **p** *one* | Base *each* | M.2-b | **p** *each* |
| --- | --- | --- | --- | --- | --- | --- |
| **fixed:** loaded, one client | 13 058 | 124 586 | **35 548** | 20 514 | 118 172 | **29 100** |
| **for a further client** | 0 | 0 | **0** | **117 502** | 6 344 | **6 336** |
| **in use:** a block of 1000 bytes | 0, from the pool | 0 | 1 056 | 0 | 0 | 1 056 |
| nobody has it open | 13 058 | 124 586 | 36 604 | 426 | 112 092 | 24 076 |
| **left after unloading** | 0 | 0 | 48 | 46 | 80 | 136 |

- **M6 is not met: 35.5 and 29.1 KB against 8 KB.** *The unchanged base does not meet it either:* 13.1 and 20.5 KB.
- **p takes away 70 to 75 % of the prototype's cost** (124.6 to 35.5 KB; state u, in between, 63.5).
- **What M costs more than the base:** 22.5 KB for a library in form *one*, 8.6 KB in form *each*. **What it saves:** 111 KB for *each further client* in form *each*.
- **What the rest is:** one set of bases is 15.2 KB, 11.4 KB of it tables of functions. A library has `stdc` more than once. *By reading and sum, not by taking it away.* These are E1 and E2 of the [opportunities](structural-efficiency.md).
- **In form *each* memory stays while nobody has the library open** (24 KB): M keeps the library's own context, that is the purpose.
- *The 48 to 136 bytes left after unloading are not explained.* M1's margin is 256 bytes.

**The limit is the owner's.** It is neither met nor changed here.

### Time

Least of five series, one run, nothing else running: `malloc()` in a library with `free()` in the program, base 207 ns, u 365, **p 297**. In a program 192, 202, 202. *So here p is faster than its predecessor, against the worry that `AllocMem()` is slow; but with a memory list that is hardly cut in pieces.* What that says for long use: nothing. [P6](pending-matters.md#p6-what-may-get-worse-without-pools).

### Suite

One run of the 75 cases used for u, both forms: **p, and p with n, give the same verdict as u in all 60 lines.** T30: right, with one run and without a reported wrong case there, so *no full statement*. [Verdicts](evidence/s4/memory-and-files-suite.txt), [measurements](evidence/s4/memory-cost.txt).
