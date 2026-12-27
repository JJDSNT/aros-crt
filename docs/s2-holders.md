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
