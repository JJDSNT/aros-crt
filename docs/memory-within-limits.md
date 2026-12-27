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
