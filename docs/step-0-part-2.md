# Step 0 of part 2: results and evaluation

> **Environment, added 2026-12-28.** "AArch64 with four processors" here means a guest with four virtual CPUs in QEMU. That the tasks ran on several was not shown, so these runs count as one CPU until they are repeated; none is a qualification on hardware. [What each environment can show](validation-environments.md)

2026-12-27. An investigation, by the owner's [reservations](contract-decisions.md#2026-12-27-step-0-of-part-2-as-an-investigation) on the [design](design-part-2.md). **Nothing in the system was changed;** all is done by [test programs](../tests/part-2) and by reading. [Output](evidence/part-2/step-0.txt). One run each unless said.

## In short

| Point | Before | Now |
| --- | --- | --- |
| **Ownership (B)** | a block belongs to the client of the base | **too narrow, withdrawn.** It belongs, *as a first assumption*, to whoever the base was *opened for*; the interface may hand it on |
| **F72 (C)** | an opening ends with the code that made it | **refuted as a rule.** Whose code it was can be found on all three targets, but does not decide alone |
| **M6, tables** | "must be copied; 8 KB cannot be met with `posixc`" | **my statement was wrong.** The table can be apart from the state. 8 KB comes within reach for libraries |
| **Speed and shortage** | one form with TLSF, one without | supported, *with a price in space on m68k*. Scaling cannot be shown on our platforms |
| **The missing pool** | not explained | explained, and **a second half of F72** |

## 1. Ownership

**Three roles, and none follows from another:** who *asks* for a block, who *uses* it, who has to *release* it.

A real case against my rule: `tiff.library` has a base for each client. It opens `zstd` and `lzma`, which have that too, **once, for itself, when it is loaded**, and uses them for all its clients. By my wording blocks from there would belong to "the client". They belong to `tiff`.

**The premise of B was tested** in the eight libraries of the tree with a base for each client, by the list of all their *writable variables*, not by words. Only by such a variable can one of them keep something for all clients.

| Library | Kept for all clients |
| --- | --- |
| `z1`, `zstd`, `lzma`, `png`, `jfif` | nothing but switches |
| `bz2` | pointers to the tables of `ctype`, taken from a base of the library's own |
| `usergroup` | system libraries, credentials |
| `tiff` | the same `ctype` pointers; its bases of `zstd` and `lzma`; **two error functions that a client may set** ([W2c](task-life-contract.md#whose-is-a-task), exists today) |

*None keeps a C library block of one client for the others. This says nothing about libraries outside the tree.*

**Proposed instead of B:**

| | What decides |
| --- | --- |
| first responsible | the owner *for whom the base was opened*: run or library |
| handing on | the interface of the library. Nothing in the C library may forbid or undo it |
| who may release | whoever the interface names, through *his* base, any program or library. It has to work in both directions |
| when the memory goes | after the end of the responsible, when no legitimate user is left |

| Kind of transfer | Works after part 2 by |
| --- | --- |
| library gives, client releases, also after unloading | the block names its owner; holders |
| client gives, library releases or grows while the client lives | the same |
| library gives A a block, and A passes it to B | B is a holder if B opened the library |
| **library X gives library Y a block; X is unloaded, the program ends, Y goes on** | **right only if Y itself opened X.** *Not covered* if Y got X through the program. A test is to be written |
| client gives, and the library keeps it beyond the client | decided: A |

**Compatibility:** no new duty for clients.

## 2. Who is responsible for an opening?

**The code can be found.** In front of `OpenLibrary()` the address of the caller was right on x86_64, m68k and AArch64. In 55 kinds of openings on x86_64 and 28 on m68k none was left unknown.

**It is not enough.** Four cases from the tree and two tests:

| Case | Code of | Responsible | "Code decides" would |
| --- | --- | --- | --- |
| **IntelGMA display driver:** a program that opens `stdc`, installs itself and ends; its code stays | program | the driver that stays | **crash the display driver** |
| `z1` opens `posixc` for its client's base | library | that base, so the client | keep it for ever, if the base did not close it itself |
| Mesa opens a `stdc` for each task and never closes it, on purpose: *"must outlive process exit"* (its comment) | library | Mesa | keep it. *A workaround for what M solves* |
| a plugin for disk images opens `z1` when an image is mounted | plugin | the mounted image | right |
| a function of the program, called by a library | program | depends on the interface | not certain |
| a program hands its open base to a process it made, and ends | program | that process | **crash the process** |

The first and the last were run as [`keep`](../tests/part-2/keep.c): **both work today**, on the unchanged system and with part 1, on x86_64 and m68k; with part 1 on AArch64. *My proposal would have broken both.* They are guards for F72 from now on.

> **Withdrawn the same day, on the owner's objection:** condition 4 uses the tree of processes, which says nothing certain about who uses a base. [New proposal](openings-and-responsibility.md).

**Proposed instead of C: release only if all the evidence agrees,** otherwise keep and count.

| Asked at the end of a run | Seen by |
| --- | --- |
| 1. Was the opening made *in the name of this run*? | context of part 1 |
| 2. Was it made by the *program's* code? | caller's address |
| 3. Does the program's code really go? | the Shell's `cli_Module`, Workbench's segment, the process's own: cleared by programs that stay |
| 4. Is a process gone that this run made, and that may have got the base? | children of the task. *If one lives, the release waits for its end* |

- What a base opened for itself is closed with it. So `z1`'s `posixc` goes too, without a rule of its own.
- *For ordinary programs that leave by `Exit()` all four agree:* **zero stays the criterion, and is not weakened.** An opening that a library made for itself counts as the library's, and is shown apart.
- **Remaining gap:** a base handed to a process that is *not* a child. The C library cannot see it (L2). *No case was found; I did not search for one systematically.*
- *Not shown:* that 3 can be asked at the right moment for each way of starting a program. **First test of the implementation.**

## 3. The missing pool: F72 is larger than measured

Programs in one process whose stack has the same address **share the pool that an ended one left behind**. On x86_64 and AArch64 all eight test programs did, on m68k some. My measurement uses the same address each time, and so counted the pool at most once and not for each program.

- **So the real loss is higher:** 78 KB for each *different* stack address on x86_64, on top of the 34 KB.
- **And it is not only a loss.** A new program allocates from a pool of a program that has ended. What it leaves there *never* comes back.
- The unchanged system has the same code. *Part 1 did not add this, but part 2 has to end it:* `mshare` becomes a second measurement for F72, with the same criterion of zero, and no two runs may have one pool.

## 4. Tables of functions

**Wrong in the design:** "each separate state needs a table". A function gets the *address of its base in a register*, from the calling stub. Only that *stub* looks into the table. So table and state can be apart.

**Shown** by [`lighttab`](../tests/part-2/lighttab.c) on all three targets, with the *unchanged* libraries: 12 kinds of calls to `stdc` and `posixc` through copies of the base **without any table**. Results right, each copy with a state of its own, nothing written where the table would be. *Not shown:* all functions; `stdcio`.

**RISC OS** separates the two as well. [Its manual](https://discmaster.textfiles.com/file/28361/Risc%20OS%20Programmer%27s%20Reference%20Manuals.iso/HTML/PRM/SHAREDCLIBRARY.HTML?html=true) describes shared code, a private copy of the static data for each client, found by an offset kept with the stack, and an entry vector in the client's stubs that is filled in at the start ([call](https://riscosopen.org/wiki/documentation/show/SharedCLibrary_LibInitAPCS_R)). *So its table is not shared either: each client has one.* What we can take over is the separation. Finding the state by the *stack* would not do for us: a library runs on its client's stack.

| Way | Who gains | Binary interface |
| --- | --- | --- |
| **a** full table for each base, as now | nobody | kept |
| **b** state by the running task, one base for all | all | **breaks M:** library and client look alike |
| **c** *short base:* only the few entries that `exec` and the C libraries call themselves; the stub takes the function from the library's one table | **who is linked with new stubs and asks for it** | kept: whoever does not ask gets a full table |

**Proposed: c, only for what a library opens for itself.** There all calls come from the library's own code, linked with the same stubs. A program gets full tables, also a new one, for it shares its `posixc` base with old libraries. The caller's own base holds two pointers, state and table. With an older C library the second points to the ordinary table, so new libraries go on working there.

| One set for a library, bytes | Now | One `stdc` each, no idle pool | **and short bases** |
| --- | --- | --- | --- |
| x86_64 | 34 448 | 16 500 | **5 200** |
| m68k | 15 656 | 11 600 | **3 100** |

*Predicted from measured parts.* **M6 stays 8 KB and is a requirement again, not a wish.** An old library that is not linked again keeps full tables and does not meet it.

*To be watched:* one more memory access for each call; a base with a short table must not be handed to foreign code; `SetFunction()` on the common table acts on all libraries that use it.

**More to gain than I had seen:** an ordinary C program opens `stdc` **four** times, not three; `minigzip` with `z1` six times.

## 5. Speed, scaling, pieces, shortage

[`mload`](../tests/part-2/mload.c): mixed sizes, the system allocating in between, 2 seconds each. *It compares two forms with each other. It is not `malloc()`.*

| One pair, by number of owners | 1 | 10 | 50 |
| --- | --- | --- | --- |
| x86_64, pool | 643 ns | 677 | 745 |
| x86_64, single blocks | 701 | 743 | 762 |
| m68k, pool | 495 µs | 419 | **452** |
| m68k, single blocks | 557 | 743 | **1 293** |

| | x86_64 | m68k |
| --- | --- | --- |
| an owner without blocks: pool, single | 16 384, 0 bytes | 104, 0 |
| 100 blocks of 100 bytes: pool, single | 16 384, 14 432 | 14 616, 12 000 |
| free pieces with 50 owners, middle and end: pool | *cannot be seen* | 289, 280 |
| the same: single | *cannot be seen* | 445, **535** |
| 600 KB left, blocks of 100 that fit: pool, single | 2 647, 3 372 | 3 509, **4 933** |

- **m68k needs the pool** for speed and for whole memory. **Its price is space:** 29 % fewer small blocks when memory is short. *On the smallest machines that counts.* Before the form is fixed, smaller pieces for the pool are tried, on a guest with 2 MB.
- **With TLSF single blocks** cost at most 10 % of time in this comparison, take less memory and grow no slower with the number of owners.
- **When every second block was free, no 4 KB fitted for the library** in either form on either target. The pool left room for the *system*, single blocks did not. A real advantage of pools, not seen before.

**Several processors, AArch64:** four tasks that share *one* owner reach 25 000 pairs a second; with an owner each, 184 000. So one lock for all, as in the prototype, is out. *But how well it scales is not shown:* the control **without any memory** also grows only 1.26 times from one task to four. QEMU cannot answer this; it needs real hardware. On record as [P5](pending-matters.md).

**Not shown:** hours of use; a real m68k machine; several processors as such.

## What I recommend

| Decision | |
| --- | --- |
| **B** | in the form of section 1 |
| **C** | in the form of section 2: four conditions, if in doubt keep |
| **M6** | 8 KB as a requirement for libraries linked again; short bases as a step of their own, *after* F72, so that both can be judged apart |
| **Pool** | with the memory manager: pool without TLSF, single blocks with it; the size of its pieces open until the test with 2 MB |

**Order:** 1. blocks name their owner, memory by owner (ends the shared pool) · 2. one `stdc` and `stdcio` for each owner · 3. F72 · 4. holders · 5. form of the memory · 6. short bases · 7. evaluation.

**New guards and criteria:** `keep` right in both forms; `mshare`: no pool shared by two runs, 0 bytes left; a transfer from library to library; a wrong case for each.

## What went wrong in this investigation

- `mshare` first called itself without end. `mload` printed wrong numbers on 64 bits, and first measured libraries that the system threw out. The check of the address first accepted other processes, then openings that `stdc` makes inside. *All corrected before anything was concluded.*
- The *Red* tests exist for F72 (`ouse grow`, M0, G2, `mshare`), and the guards. **Those of the other steps are not written:** they depend on B and C.
