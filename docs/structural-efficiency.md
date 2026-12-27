# Efficiency of the structure: known opportunities

2026-12-27, by the owner's [directive](contract-decisions.md#2026-12-27-efficiency-of-the-structure). **A list for the design of the definitive implementation; nothing here is decided or being worked on.** Measured on hosted x86_64, one CPU, by [`mfix`](memory-within-limits.md#what-a-library-costs-measured-again), or read in the source. *Whose:* **U** in the unchanged system, **M** added by the prototype.

## Memory

| | What | Known | Whose | Directions, not examined |
| --- | --- | --- | --- | --- |
| **E1** | **Each base copies the whole table of functions.** Of a set of bases (`posixc`, `stdc`, `stdcio`; 15 160 bytes) **11 392 are function tables, 75 %**, the same in every copy | measured | U, and M opens more bases | fewer bases for one owner (E2); state reached through one pointer instead of a copied base. *The table before the base belongs to the public interface: a way must keep it.* **[Shown](step-0-part-2.md#4-tables-of-functions): table and state can be apart** |
| **E2** | **`stdc` is opened again by `stdcio` and by `posixc`** for the same owner: 5.6 KB each time | read; fits the measured 35.5 KB | U, M | one base for each owner, handed on to the others. *The errno and memory of an owner are one thing already* |
| **E3** | **A library with a base for each client costs 117.5 KB for each client** in the base; 6.3 KB in the prototype | measured | U, **much better in M** | keep it; the 6.3 KB are mostly E1 |
| **E4** | Pools that nobody uses: `posixc` makes one for each base, used or not (at least 12 KB with TLSF; [104 bytes on m68k](design-part-2.md#found-while-preparing)) | measured with [`p`](memory-within-limits.md) | U | made when first needed; `p` has none |
| **E5** | A program's pool is taken in pieces of 64 KB, also by a program that needs 200 bytes | read | U | first piece small. *Speed and fragmentation have to be weighed* |
| **E6** | `libpthread` is linked into each module: 9 to 12 KB of code and **18.7 KB of tables** each time, used or not | measured (size of the object) | U | table of threads that grows; table made with the first thread |
| **E7** | A process that waits for libraries to unload: 25 KB, always | measured | M | made when it is needed |
| **E14** | the root base of a library holds a `posixc` of its own, used or not; `norootrellibs` avoids it where the author says so | [assessed](norootrellibs.md), cost derived | U; M makes it a base of its own | part 2, with E2: one `stdc` for each owner may also end the exchange of bases in `posixc_startup.c` |

## Speed

| | What | Known | Whose | Directions |
| --- | --- | --- | --- | --- |
| **E8** | `malloc()` and `free()` in a library: base 207 ns, prototype before `p` 365, with `p` 297 | measured | M | note the holder once for each call into the library and not for each block; the block names its owner instead of a search |
| **E9** | `free()` searches the list of all owners; the end of a run goes through all of them | read, [S3, S5](smp-design.md#the-places) | M | the same; a list of holdings on the run's side |
| **E10** | start and end of a program: base 108 µs, prototype 118 | measured, one series | M | look where the time goes before anything is changed |

## Several processors, and fragmentation

| | What | Known | Whose | Directions |
| --- | --- | --- | --- | --- |
| **E11** | one lock for the memory of all libraries and programs | read | M | a lock for each owner, [rule 4](smp-design.md#rules) |
| **E12** | files are closed while the lock of all runs is held | read, S9 | M | decide under the lock, close outside |
| **E13** | small blocks of libraries between large ones of the system | *a risk of `p`, nothing run* | M | [P6 a](pending-matters.md#p6-what-may-get-worse-without-pools); a pool from a certain number of blocks on |

## How an entry is taken up

1. *Reason:* which cost, for whom, how often. 2. *Prediction in numbers, before.* 3. A change of its own, apart from corrections. 4. The same guarantees shown as before it, and the interface compared. 5. Measured again; an improvement in one respect that costs significantly in another goes to the owner.

**Order that suggests itself:** E2 before E1, since fewer bases may make E1 small. E8, E9 and E11 are one question, *how a block knows its owner*, and belong to the design of the memory part from the beginning, not to a later round.
