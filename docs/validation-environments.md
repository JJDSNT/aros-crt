# What each test environment can show

2026-12-28. **A permanent criterion of qualification, set by the project owner** ([principle 15](../AGENTS.md#principle-of-investigation-and-development)). Results from emulation keep their full value *for what they show*. They get no guarantee that the environment can not give.

## Four classes

Each result names its class. No class stands in for another.

| Class | Ours | Can show | Can not show |
| --- | --- | --- | --- |
| **H: on the build machine** | rules of `owner_core.c` with threads, address and thread sanitizers, faults put in | the logic of our rules, data races *in that code as built there* | AROS: its scheduler, `Forbid()`, interrupts, memory, life cycle |
| **U: AROS, one CPU** | x86_64 hosted on Linux (primary reference); m68k in Amiberry | behaviour, life cycle, bytes that stay, changes of task at any point | anything about two CPUs at the same time |
| **E: AROS SMP, emulated** | AArch64 (`raspi3b`) and native `pc-x86_64-smp` in QEMU, four virtual CPUs | code of AROS and ours really running at the same time on several host threads; missing exclusion; wrong order of *ends* | see below |
| **P: AROS SMP, physical** | **none yet** | what E leaves open | that no race exists; other models of CPU |

Hosted SMP stays [exploratory only](architecture-roles.md): no class. *m68k in Amiberry is emulated as well:* big-endian, 32 bits and the ROM build are shown, times and caches are not those of a real machine.

**For E and P a result counts only if the run shows that it was one:** which CPUs the tasks were on, and for a race how often the actions overlapped. A guest with four CPUs is not enough: a process gets the CPUs of who starts it, and the first shell has one. `spread`, `run_on_any_cpu()` or `NP_Affinity` change that.

## Four kinds of statement

| Kind | Meaning |
| --- | --- |
| **Shown in emulation** | it ran in class E, with overlap measured, a control without overlap, and a wrong case that is noticed |
| **Read** | a guarantee of locking or order concluded from the code only. *Never written as shown* |
| **Limit of the emulation** | the run could not have failed there, or fails for reasons of its own |
| **Needs hardware** | open until class P |

## How our emulation works, and what follows

QEMU 8.2.2, TCG (no KVM). `thread=multi` is asked for on the PC; on AArch64 it is QEMU's default for this pair, and overlap was measured. Host: x86_64 laptop CPU with four cores and eight threads, itself in a virtual machine (WSL2), often with two or three guests at once: *more virtual CPUs than real ones.*

| | In our runs | Consequence |
| --- | --- | --- |
| **Order of memory** | AArch64 is translated to x86_64, whose order is stronger: of the reorderings of a weakly ordered CPU at most a later load before an earlier store can appear | **a missing barrier or acquire/release on AArch64 can stay unseen for ever.** The PC guest has the order of x86; it says nothing about weak order |
| **Barriers** | carried out for the host | that one is *there* or *missing*, or the wrong one, is not shown by a run that passes |
| **Atomic operations** | load/store exclusive is emulated by comparing the value | an exclusive store can succeed where hardware refuses it (same value written again), and does not fail for no reason. Retry loops are hardly tested |
| **Caches** | not modelled: data is always coherent, and QEMU itself notices changed code | missing cleaning of caches after loading or patching code, DMA, false sharing: not shown |
| **Interrupts, scheduling** | taken between blocks of translated code; the host may stop a virtual CPU anywhere, also while it holds a spin lock | some windows are never hit, others are far wider than on hardware. *How often* a race occurs says nothing about hardware |
| **Time** | counters follow the clock of the host; instructions have no true cost | see performance |
| **CPU, devices** | a model without the faults of real chips, few devices | errata, real drivers, start-up of real boards |

So: **a failure in class E is evidence** and has to be explained, *with one exception to be shown and not assumed: a fault of the emulator.* **A pass in class E is evidence for exclusion and order of ends,** on the paths that did overlap, and for nothing else.

## Where we stand

| | State |
| --- | --- |
| **Shown in emulation, AArch64 and PC** | last block, end of holder and unloading at the same time: nothing lost ([numbers](handed-on-contracts.md#on-several-cpus)); an opening during an unloading fails in AROS itself (F86) |
| **Shown in emulation, AArch64 only** | keys of `libpthread` on all four CPUs; `mrace` and `oheld` again on all CPUs (2026-12-28) |
| **Ran in a guest with four CPUs, spread not shown** | the tests of part 1 and of part 2, steps 1 to 4, before 2026-12-28. *They count as class U until repeated.* Repeated with step 4 since: `ownertest`, `runtest` and `loadtest` on all CPUs, AArch64 and PC, right (one guest on the PC, with others beside it, did not end `ownertest` in its time; repeated alone it did) but for S4 *j* ([F86](smp-design.md#s13-and-what-the-runs-say)) and O8, a limit of 2 us that has no meaning in the emulator |
| **Read only** | `task.resource`: every access to the table of owners under one spin lock, with interrupts off (`owner_place.h`); blocks under the semaphore of their owner; the [rules](smp-design.md#rules) for a flag that another task reads. *A systematic list of each shared field with its lock is not made*, among them `og_AllKnown` and `ldh_HasLetGo` of step 4 |
| **Read only, of AROS** | that `KrnSpinLock()` and the semaphores of Exec order memory as they must on AArch64. *We rely on it and have not verified it* |
| **Needs hardware** | weak order; caches after loading code (`InitResident()`, unloading and loading again at the same address); atomic operations under real contention; frequency of races; every number of the next section |

## Performance and scaling

A number names class, target, emulator or host, number of CPUs *used*, guests at the same time, repetitions and spread.

| Campaign | Class and configuration | May be used for | Not for |
| --- | --- | --- | --- |
| cost of a start, x86_64 (P6, step 4) | U, hosted, real instructions of the host, WSL2 | comparing systems in one campaign | absolute times on a native system |
| cost of a start, m68k (46.2 to 29.4 ms) | U, Amiberry, 68030, `cpu_speed=max` | comparing systems in one campaign, order of magnitude | times of a real 68030: caches and slow memory are missing |
| memory in bytes, any target | U | **valid as it is:** counts do not depend on time | |
| [owners shared by four tasks, AArch64](step-0-part-2.md) (25 000 and 184 000 pairs a second) | E guest, *CPUs used not recorded; the program did not spread itself* | nothing about scaling. That one lock for all is worse stands on design, no longer on this number | contention, scaling |
| [keys of `libpthread`](pthread-keys.md), AArch64 | E, all four CPUs | comparing two forms in one campaign | cost of barriers, contention |
| overlaps in `hrace` | E | that a race was tried | probability on hardware |

**Contention and scaling are open for M as a whole** ([P5](pending-matters.md)). Class E can show that a design *stops* scaling because everybody waits for one lock; it can not show how well it scales.

## For the final evaluation of M

This reservation goes into it word for word: *until class P has run, M is at most "shown in emulation" on several CPUs, on none "qualified on hardware".* It does not stop the present steps by itself. Smallest set for class P: the tests of owners, loading and holders, `hrace`, `mrace`, the keys, a scaling series, with CPUs shown, on one AArch64 board and one PC.
