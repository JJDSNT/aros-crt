# S2: who holds a block that a library gave

2026-12-26, stage 4B. *Predictions written before any run.* **Throw-away code, no proposal.**

**Question.** A block that a library caused for one client and hands to another (*h2*) has to stay while that client is there, also after the library has been unloaded. M.2 notes a program when the library *allocates* for it, and so misses the second client.

**Experiment, two steps, each a system of its own:**

1. [`s2`](../patches/prototype-m/faults/s2-noted-when-opened.patch): `lddemon` tells the C library which library a program has just **opened**, and the program is noted as a holder then. All libraries' openings pass there, *also of libraries that are not linked again*.
2. [`s2p`](../patches/prototype-m/faults/s2-small-pools.patch): the same, and a module's pool grows by 4 KB, not by 64 KB.

## Predictions

| | M.2-b | s2 | s2p |
| --- | --- | --- | --- |
| *h2*, one Shell; two processes; both forms | lost | **whole** | **whole** |
| *h2*, memory after the client's end | - | all back | all back |
| T30 *u, e, v* | pass | pass | pass |
| M4, *cycle*, for each round | 78 KB | 78 KB: **over the limit** | **within 5 KB** |
| M5, *aside* (never opened it) | 0 | **0** | **0** |
| M5, *opens* | 0 | as M4 | as M4; all back at its end |
| M6, first small block (T30 *e*) | 35 KB | 35 KB: over | within 8 KB |

**Not covered, by reading:** a program without the C library is no run that can be noted. A library that a program opened before its own C library was open is missed.

## Results

Two runs each ([evidence](evidence/s2/s2.txt)); one run, *one s2* part G, did not start for want of a display and is no result.

| | Predicted | Found |
| --- | --- | --- |
| *h2*, one Shell and two processes, both forms | M.2-b lost, s2 and s2p whole | **held**, 4 of 4 for each |
| memory after the client's end | all back | **held**: 48 bytes, the same as on M.2-b |
| T30 *v, u, e* | pass | **held**, 2 of 2 each |
| M5, *aside* | 0 | **held** with one base for all. With a base for each client 13 to 22 bytes a round, *on M.2-b as well*: not looked into |
| M4 and M5 *opens*, s2 | 78 KB | held |
| the same, s2p | within 5 KB | **refuted: 16.7 KB** |
| M6, form *one* | within 8 KB | **refuted: 30 KB**; s2 36 KB. Form *each* 2.5 KB |

**Why 16.7 KB.** The assumption "one page for a pool" was wrong. Measured by itself, an *empty* pool of `exec` costs 12 KB with puddles of 1 KB, 16 KB with 4 KB, 76 KB with 64 KB. So **no pool for each module can keep to the limit.** *(Corrected 2026-12-27: true with the memory manager TLSF only; on m68k an empty pool costs [104 bytes](design-part-2.md#found-while-preparing).)* The limit is not changed.

## What follows

- **Shown, on the prototype:** *who opened a library holds what it hands out, until the client's run ends.* `h2` is met, all comes back, and who never opened the library pays nothing. This replaces "noted when it allocates".
- **Not met: M4 and M6.** *What is missing:* module memory that costs what its blocks are: a pool shared by all modules with a list of blocks for each, not run. M6 would still need the rest of the fixed cost, about 14 KB, to be explained. **This is implementation and not the line:** ownership and holders stay as they are.
- **Not covered:** a client without the C library; a library opened before the client's C library is. The first is a limit of *where the note is kept* (in a structure of the C library), not of the model.
