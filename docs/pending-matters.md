# Pending matters

2026-12-27, by the owner's wish. **On record is not accepted.** Each entry says when it is taken up again and what has to be shown. None may pass its moment without an outcome: resolved, or put before the owner by name.

*Moments:* **before 4C**, the definitive implementation; **in 4C**, with the part named; **end of 4**; **5**, other targets and real programs; **before acceptance**, the final one.

| | Matter | Known today | Taken up again | Accepted when |
| --- | --- | --- | --- | --- |
| **P1** | **C++ in libraries** (ISSUE-0005, M-6) | constructors of the C++ library need a program. *Nothing run on the prototype* | **in 4C, before the start and end of libraries are called ready** | a C++ library with constructors, destructors and an exception inside it, both forms: loaded by A, used by B after A has ended, unloaded; each destructor once and before the memory goes; the same with a wrong case that is reported |
| **P2** | **m68k: memory lists damaged** (F53) | after rounds of *fetchgone*, *with the unchanged system too*. Origin undetermined | **the origin: before any result of m68k counts, at the latest at the beginning of 5** | origin shown by a run in which it alone is removed; then the own tests of M and the suite on m68k without damage in repeated runs. *"The base does it too" does not close it* |
| **P3** | **Processes that are not pthreads** (F52) | `__init_fd()` takes each process without a CLI for a thread | search of the sources: *now* ([result](processes-without-a-cli.md)); the rule: **in 4C, with the files** | T24 *b* without a CLI: no crash in 20 runs, base as control; a program that lives from the present rule is named or shown not to exist in what was searched; authors have a stated way to share on purpose |
| **P4** | **QA-107**, the end of a program while one of its threads computes and never waits | *not met, limit not accepted* ([contract](task-life-contract.md)) | **in 4C with the ends; decided at the evaluation of acceptance** | the expectation as it stands, in both forms, with its wrong case. If a part cannot be had, it goes to the owner as an open guarantee, *not as a limitation of the tests* |
| **P5** | **Several processors** | design on paper ([document](smp-design.md)); *no platform is qualified; hosted SMP is exploratory only* | the design: before 4C; the platform: **before the first part of 4C that depends on order is called ready** | the simultaneous cases on a native system with two processors or more, hardware preferred, that passes tests of its own for locks and signals first |
| **P6** | **Memory for each module without a pool**: what it costs elsewhere | [below](#p6-what-may-get-worse-without-pools) | below | below |

## P6: what may get worse without pools

Asked for by the owner, 2026-12-27. **The limits M4 to M6 are not to be bought with a significant regression elsewhere.** The form [`p`](memory-within-limits.md) takes each block of a library from `AllocMem()`. *Programs keep their pool; this is about blocks that a library allocates.* So `p` shows that the limits can be met. **It is not chosen for the definitive form until this table is worked through.**

| | Risk | Known by reading or by a run | Taken up again | What is judged |
| --- | --- | --- | --- | --- |
| **a** | **Fragmentation in long use** | nothing run. Small blocks of libraries lie between large ones of the system, which a pool kept apart | **in 4C, before the form of the memory is fixed** | thousands of rounds of mixed sizes and lives in several libraries: *largest free block* and number of free pieces against the base, at the beginning, in the middle, at the end. A level that is reached and kept is fine, growth without end is not |
| **b** | **Cost of each block** | 16 bytes more for the list on 64 bits, 8 on 32, and rounding by `exec`. *It weighs most with many small blocks* | the same | bytes held for 10, 100 and 1000 blocks of 16, 100 and 1000 bytes, against the base. There is a number of blocks from which a pool is cheaper: it has to be known |
| **c** | **Speed of `malloc()` and `free()`** | in a library ~1.75 times the base before `p`. `free()` searches the list of owners for each block, so *it gets slower with the number of libraries* | the same | time for one pair with 1, 10 and 50 libraries loaded, and with a memory list cut in many pieces; real load: zstd and one graphical library |
| **d** | **Waiting for each other with several processors** | **one lock for all libraries and programs** guards all lists, and `AllocMem()` has a lock of its own | design: [now](smp-design.md); measured: with P5's platform | no lock held for all modules during an allocation; time with 1, 2 and 4 processors that allocate in *different* libraries |
| **e** | **When memory is short** | nothing run for `p`. A pool may still have room where `AllocMem()` fails, and the other way round. A pool gives memory back only when its puddle is empty | in 4C, with the ends | each allocation made to fail once in turn: `NULL` and `ENOMEM`, nothing lost, no crash; memory comes back after the shortage; the library can be flushed under low memory |

**Significant** is to be fixed as numbers *before* the measurement and put before the owner, as was done for M4 to M6.

**A way between the two, not run:** a library begins without a pool and gets one of its own from a certain number of blocks. Small libraries then cost what their blocks are, and busy ones keep the speed and the order of a pool. *It is the first candidate if* a *to* d *speak against* `p`.
