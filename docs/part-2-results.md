# Part 2: results, step by step

> **Environment, added 2026-12-28.** "AArch64 with four processors" here means a guest with four virtual CPUs in QEMU. That the tasks ran on several was not shown, so these runs count as one CPU until they are repeated; none is a qualification on hardware. [What each environment can show](validation-environments.md)

By the [design](design-part-2.md) as corrected by [step 0](step-0-part-2.md). In no base. [Patches](../patches/part-2/README.md).

## Step 1: a block names its owner

2026-12-27. [Output](evidence/part-2/step-1.txt). x86_64 hosted with one processor, m68k (68030, Amiberry), AArch64 with four processors (QEMU). One run each unless said.

**What was changed.** The memory of `malloc()` was looked for by task and return address. It is now a client of the *owner* that part 1 introduced. Each block has a pointer to its memory, in what was padding; blocks are not larger. `free()` follows that pointer, whatever base it is called through. A library's memory outlives the library as long as a block of it is out.

| Test ([`mown`](../tests/part-2/mown.c)) | Part 1 | Step 1 |
| --- | --- | --- |
| *spill* (F77): a program ends as it should, after one that left by `Exit()` | **loses its 200 000 bytes**, 3 targets | 0 bytes, 3 targets |
| *nested*: blocks between a program and one that it runs, also grown and aligned | **crash**, 3 targets | right, 3 targets |
| *two*: two openings, two states, memory crosses | right | right |
| *fail*: each allocation of an opening fails in turn | x86_64: crash in exec (F78, below) | nothing lost: 11, 11 and 13 failures in turn |
| *wrong*: a loss on purpose is reported | reported | reported |
| `keep`: guards for F72 | right | right, 3 targets |
| `mrace`: 4 threads exchange blocks | not compared on AArch64 | none damaged; m68k 8 of 8, AArch64 2 of 2 |

> **Corrected on 2026-12-27.** Here stood that *no verdict of the suite differs from part 1*. **That was wrong.** Each file of verdicts holds both systems, and I had compared two whole files, which are always the same. Compared system by system, 7 cases differ, **and two of them are worse.**

**Suite 2.7 on x86_64, 184 cases for each system, against part 1.** Step 1 was run twice, with the same verdicts.

| | Part 1 | Step 1 |
| --- | --- | --- |
| T03a, T03b: memory of the programs that used a library | fail | **pass** |
| T25 *e* and *u*, locale of a library's program | fail | **pass** |
| T26 *d* | did not end | as expected |
| **T30 *e_one*:** a program forgets a block that a library gave it; comes back when the library goes | pass | **FAIL:** 28 700 bytes for each program |
| **T30 *u_one*:** the same, library loaded and unloaded each time | pass | **FAIL:** 78 300 bytes for each program |

**The two failures are a regression of ours, F79.** A library's memory now stays until its *last block* is released. If the program that has the block ended without `free()`, nobody will do that. Before, the memory went with the program, together with blocks that others still used: that was the fault repaired here. *Step 4 (holders) has to resolve it, and T30 u and e were its criterion from the start.* **Until then step 1 is not qualified.**

> **F79 is ended only if both hold at the same time** (owner, 2026-12-27):
> 1. *Recovery:* blocks that a program forgot come back when nobody holds them any more. T30 *e_one*, *u_one* pass, on three targets.
> 2. *Keeping:* no block goes that still has a legitimate user: T30 *v*, *h2*, blocks handed from program to program, from one library to another, and to a process that lives longer than the program.
>
> *Each one alone is easy, and was a state of our code already:* before step 1 the first held and the second not; since step 1 it is the reverse.

Programs of the suite were built before part 1. Not run on m68k and AArch64.

| Cost | Unchanged | Part 1 | Step 1 | Limit |
| --- | --- | --- | --- | --- |
| `malloc()` and `free()`, x86_64, median of 3 | 246 ns | 240 | **226** | 1.05 times |
| the same, m68k, one run | 520 µs | 533 | **507** | 1.05 times |
| start and end, x86_64, median of 3 | 124 µs | 124 | 124 | 118 µs: *the unchanged system itself does not meet it today* |
| start and end, m68k, one run | 48.0 ms | 37.4 | 48.8 | noise is larger than the difference |

### What got larger in between

| Left by each program that leaves by `Exit()`, with `posixc` | Part 1 | Step 1 |
| --- | --- | --- |
| x86_64 | 34 448 | **112 736** |
| m68k | 15 656 | 15 880 |

*Foreseen in step 0.* The pool was left before too, but later programs used it, which is F77. Now each has its own, and all of the loss is visible. **It has to go with F72, whose way depends on [question C](openings-and-responsibility.md).** Blocks that a library forgets stay until step 4. Each library that allocates has a pool of its own until step 5; on x86_64 that is 78 KB.

### A failure that had to be explained

After `mrace`, `Avail FLUSH` sometimes crashed in `emul-handler` or did not return. **It is F50, the late `Flush()` in `posixc`, and not this step:**

| Runs that did not end | |
| --- | --- |
| without parts 1 and 2 | 7 of 38 |
| part 1 | 7 of 78 |
| step 1 | 22 of 178 |
| **step 1 without the late `Flush()`** | **0 of 60** (by turns with it: 7 of 60) |

It belongs to part 3. *It is not repaired here, and stays a fault of the system as it is.*

### Found: F78, exec

`CreatePool()` with TLSF does not notice that there is no memory for the index of the new pool, and then uses it. Shown on x86_64 with `CreatePool()` alone, without the C library. The test of the C library refuses a pool as a whole instead. **An independent repair, by the owner's decision.** Not part of any patch of part 2.

| | |
| --- | --- |
| Accepted when | `CreatePool()` returns `NULL` if it has no memory for the index; whatever it had allocated is given back; `mown pool` right on x86_64 and AArch64; m68k, which has no TLSF, unchanged; pools that succeed are the same and cost the same; suite without new failures |
| Taken up | **before the tests under memory pressure of step 5,** which would otherwise run into it. Until then such a crash is told from ours by `mown pool` |
| Form | a patch of its own for `exec`; in the base or upstream only with the owner's approval |

### What can be observed to differ

| | Judged |
| --- | --- |
| a library's `setlocale()` and that of the program which loaded it are apart | they were shared by accident, and only with the *first* program |
| memory that a library allocates no longer goes with the program that loaded it | wanted |
| `free()` of a block from another program works | was damage or a crash |

### Not shown

An old `posixc` with the new `stdc`, or the reverse; suite on m68k and AArch64; weakly ordered memory; long use.

## Ledger of F72

[`left`](../tests/part-2/left.c) runs programs that leave by `Exit()`, and is told nothing about cleaning up. The first program counts too. *For F72-a:* [`cimp`](../tests/part-2/cimp.c), an ordinary C program that only its startup code opens anything for. *For F72-c:* the same, which also opens `stdc` and `posixc` itself and forgets them. *For F72-b:* `keep`.

| **`cimp`, bytes** | Unchanged | Part 1 | Step 1 |
| --- | --- | --- | --- |
| x86_64, **first** program | 124 960 | 125 216 | 125 488 |
| x86_64, each further one | **12 752** | 47 200 | 125 488 |
| m68k, first | 24 560 | 24 632 | 24 664 |
| m68k, each further one | 8 784 | 24 440 | 24 664 |
| bases left by the first | 4 `stdc`, 2 `stdcio`, 1 `posixc` | the same | the same |

**What was hidden, and what is ours.** The first program finds nothing to use again. It shows what one program really abandons, *on the unchanged system as well.*

| Each program, x86_64 | Bytes | |
| --- | --- | --- |
| seen on the unchanged system | 12 752 | |
| **hidden there:** the next program with the same stack address went on in the memory and the `posixc` of a dead one (F77) | 112 208 | not a cost of ours |
| **added by our code** | **528** | part 1: 256, step 1: 272 |
| together | 125 488 | |

*m68k: 8 784 seen, 15 776 hidden, 104 ours.* The 34 448 and 112 736 above are the same thing for a program without startup code that opens `posixc` alone.

| F72-c, `cexp`: more than `cimp`, step 1 | x86_64 | m68k |
| --- | --- | --- |
| each program | 5 648, 1 `stdc` | 3 888, 1 `stdc` |

*Its second opening of `posixc` makes no base of its own, and shows only in the count of openings. The counting for F72-c has to see it.*

## Step 2: one `stdc` and one `stdcio` for each owner

Predictions, before anything was run with it, 2026-12-27.

**Rule.** For each owner and task there is one base of `stdc` and one of `stdcio` that `posixc` and `stdcio` work with. The owner's first own opening gets that base. **Each further one gets a new base, as today.** Once given it is never given again.

**One exception, for compatibility.** A program linked with relative bases uses the base of `posixc` without opening `stdc` itself. If it then opens `stdc` by hand, it must not get the state in which it already runs. *So a base in which a program was started is not given either.*

| Predicted | |
| --- | --- |
| P1 | `cimp` leaves 1, 1 and 1 base instead of 4, 2 and 1 |
| P2 | bytes for each program: x86_64 106 700, m68k 12 000, each within 10 % |
| P3 | two explicit openings are two states, also in a program with startup code, and in one with relative bases |
| P4 | files and unwritten output at `return` and `exit()` as before, in the same order |
| P5 | start and end of a program are quicker, for five bases fewer are made and closed |
| P6 | old programs run as they are; old `posixc` with new `stdc`, and the reverse, work and save nothing |
| P7 | each allocation of a start fails in turn: nothing lost |
| P8 | suite: no verdict differs from step 1 |

### Results of step 2

2026-12-27. [Output](evidence/part-2/step-2.txt). Libraries `stdc` 0.56, `stdcio` 0.13, `posixc` 0.57.

| | Predicted | Found |
| --- | --- | --- |
| P1, bases left by `cimp` | 1, 1, 1 | **1, 1, 1** on x86_64, m68k, AArch64 (was 4, 2, 1) |
| P2, bytes for each | x86_64 106 700, m68k 12 000 | **107 344 and 12 112.** AArch64 105 984 |
| P3, two openings, two states | yes | yes, 3 targets, also with relative bases ([`ctwo`](../tests/part-2/ctwo.c)) |
| P4, order of the output at the end | as before | the same lines in the same order, 3 targets |
| P5, start and end quicker | yes | **x86_64 116 to 96 µs** (median of 3; limit 118: *met for the first time*). **m68k 41 to 24 ms** (one run; unchanged system 49) |
| P6, old and new together | works, saves nothing | works: old `posixc`; old `stdc` and `stdcio`; old `stdcio` alone. *The first saves a little* |
| P7, each allocation fails in turn | nothing lost | **not at first,** see below |
| P8, suite against step 1 | no verdict differs | **none of 177**, compared system by system |

`malloc()` and `free()`: x86_64 213 ns (unchanged 226), m68k 507 to 520 µs (520 to 547).

**A first measurement was void:** the build did not make `stdcio`, and the old one was tested. It showed 3, 2 and 1.

#### An opening that fails gives back what it took

P7 found an old loss, on the unchanged system as well: if memory runs out *in the middle* of opening `posixc`, its empty pool stays, 12 288 bytes. S4 had seen it, and the design asks part 2 for zero. Likewise a library that opens others for each client (`z1`) left those open: 107 KB. `OpenLib`, as genmodule writes it, undid nothing.

*Patch 0003:* genmodule closes what this opening opened, and `posixc` gives back its own. **My first version of it crashed on all three targets:** `close()` on a number that is only reserved set `errno`, before there was a `stdc`. Corrected.

| Allocations that fail in turn, nothing lost | x86_64 | m68k | AArch64 |
| --- | --- | --- | --- |
| `stdc` alone | 11 | 11 | 13 |
| `posixc`, `stdcio`, `stdc` | 31 | 30 | 47 |
| `z1` | 41 | 40 | 59 |

**One thing is open:** in one of nine m68k guests, 288 and 280 bytes were missing after the 12th failure. Not seen again in four more guests with the same commands. *Cause not known then; see below the table.*

| The 280 bytes | |
| --- | --- |
| **Taken up** | before the tests under memory pressure of step 5, together with F78; at once if it is seen again in any run |
| **How** | `mown fail` and `z1` in 40 m68k guests, the count after each failure written down, `AvailMem()` read twice with a pause between |
| **Closed when** | the cause is shown, and ended if it is ours; *or* 0 of 40. If the rate were 1 in 13 as seen, 40 clean guests would come by chance in 4 of 100 cases. *Then it is recorded as not seen again, not as explained* |
| **Until then** | F80 is repaired, but not qualified on m68k |

**2026-12-28: the cause is shown, and it is not an opening of ours.** *It did not come to 0 of 40:* 3 of 40 guests showed a difference, 4 times in all. Three times it was gone two seconds later; once it was *minus* 272, because the first reading had fallen into such a moment.

`NIPC`, a process of the network, wakes about once a second and asks `lddemon` for something. Between them they hold 6 to 8 small blocks for an instant. [`others`](../tests/part-2/others.c) opens nothing itself, notes the allocations of all other tasks and says who has what whenever the free memory differs:

| | 72 `NIPC`, 22 `NIPC`, 56 and 72 `lddemon`, and | Seen |
| --- | --- | --- |
| **272** | 23, 23 `lddemon` | unchanged system |
| **280** | 23, 28 `lddemon` | unchanged system |
| **288** | 23, 23, 16 `lddemon` | unchanged system and ours |

Each size rounded up to 8, they add up exactly. All of it is given back, on both systems, in the same numbers. *Shown by themselves:* 1 of 5 guests unchanged, 2 of 3 with ours; the chance of meeting the moment was not compared. *What `NIPC` asks for was not looked into.* **F80 has no open point on m68k any more.** `mown` still calls such a moment a loss, so that a real one is not excused: its line "two seconds later" has to be read. [Output](evidence/part-2/f80-280-bytes.txt).

**A library has to be linked again to have this repair,** as any change of genmodule. An old one loses as before.

#### Ledger after step 2

| `cimp`, each program, bytes | Unchanged, first | Step 1 | **Step 2** |
| --- | --- | --- | --- |
| x86_64 | 124 960 | 125 488 | **107 344** |
| m68k | 24 560 | 24 664 | **12 112** |

*F72-c, `cexp`:* 113 104 on x86_64 and 16 048 on m68k, with 2 `stdc`, 1 `stdcio`, 1 `posixc`. **F72-a is not zero yet: that is step 3.**

### What can be observed to differ

| | Judged |
| --- | --- |
| program, `posixc` and `stdcio` have the same `stdc` from the start | *old programs exchanged the bases themselves at their start, to the same end* |
| the first `OpenLibrary("stdc.library")` can give a base that `posixc` already uses | only if no program runs in it |
| if a program opens `posixc` itself and forgets it, its `stdcio` stays open too, until `posixc` goes | to be looked at with F72-c |

### The gains have to be confirmed

m68k start and end, 49 to 24 ms, is *one run in one guest*. Before it is quoted as a gain of the architecture: five guests for each system by turns, median and range, also with a program that uses only `stdc`, and with one that uses files. **Moment:** at the end of step 3, whose code runs in the same place, and again in step 7. *No later step may give the gain back without saying so:* limits are now those of step 2, 96 µs and 23.6 ms, each with 5 %.

*Done at the end of step 3: [confirmed, with the limit for m68k corrected](#cost-and-the-gains-confirmed).*

## Step 3: F72

Design and predictions, 2026-12-27, before anything was run.

### Rule, as approved

At the end of a run that was *left* (`Exit()`), and not ended (`return`, `exit()`, `abort()`), the system does what the startup code can no longer do: it closes what the startup code opened. Explicit openings stay. *It has a precedent in AROS:* `Exit()` closes `dos.library`, "because the program has opened it"; that is the startup code's opening.

### How

| Who | What |
| --- | --- |
| `task.resource` | the context of a run says whether its program is *starting*, *running*, has *ended*, or was *left* |
| `lddemon`, `OpenLibrary()` | notes openings with the place of the call, **only while a program is starting.** Afterwards one comparison |
| `stdc`, `__stdc_program_startup()` | *running*, with this base. `__stdc_program_end()`: *ended*, nothing is left to do |
| `dos`, end of a run | if it was *left*: finds the place in the program's code through which the base of the start was opened, and closes what was opened from that place, in the same order as the startup code |
| `posixc`, `stdcio` | files that are closed after *left* do not write what is still in their buffer |

> *2026-12-28:* the reason against the first of these two ways [no longer holds](what-binaries-cost-us.md#the-end-after-exit-f72-f84).

**Two ways that were rejected.** *The startup code registers its openings itself:* clean, but only for programs that are linked again; old ones would keep the loss, which step 1 made larger. *The C library decides alone:* it can not tell the opening of a constructor from that of the startup code.

**When in doubt nothing is closed:** the place is not in the program's code; the program took its code out of `cli_Module`; no program was started with the C library.

### Predictions

| | | Predicted |
| --- | --- | --- |
| **a** | `left cimp`: ordinary C program, 1 to 16 times | **0 bases, 0 bytes**, three targets |
| a2 | the same linked with relative bases; as a process without a shell; in a run inside another | 0 and 0 |
| **b** | `keep`, both forms | right, unchanged |
| b2 | a constructor opens `posixc` itself and hands it to a process that lives longer | kept, works |
| b3 | a program clears `cli_Module`, starts a process with its own code, and leaves | nothing closed; the process works with the C library of the program |
| **c** | `left cexp`: two explicit openings forgotten | 2 `stdc`, 1 `stdcio`, 1 `posixc`, bytes as after step 2 within 5 %. *Not recovered: the explicit `posixc` keeps its `stdc`, `stdcio` and memory* |
| d | file with text in its buffer, left by `Exit()` | file closed, can be deleted; the text written with `fflush()` is there, **the rest is not**. After `exit()` both. Text on the Shell's output as before |
| e | another program stands in front of `OpenLibrary()` (`SetFunction()`, as SnoopDos does) | nothing closed, as before step 3; nothing breaks. **A limit of the way, not a zero** |
| f | the process is removed with `RemTask()` | nothing closed, as before; nothing breaks |
| g | start and end of a program | within 5 % of step 2: 101 µs, 24.8 ms |
| h | suite against step 2, system by system | no verdict differs; T16 *a* (bytes after `Exit()`) smaller |

*Red:* a, a2 and d fail on step 2; b, b2, b3, c, e, f are right there and must stay so.

### Results of step 3

**No base that the startup code opened stays behind, on three targets. But the C library does not yet give back everything it answers for:** what its startup code takes besides libraries stays (F82, F83).

| | | Result |
| --- | --- | --- |
| **a** | bases | **as predicted: 0,** three targets; from a shell, as a process, from Workbench, in a run inside another |
| | bytes | **not as predicted for `cimp`: 16 to 45 for each program, not 0.** They do not come from libraries: [`cbare`](../tests/part-2/cimp.c), the same program without a copy of the command line and without a window, leaves **0 bytes, 0 bases**, three targets, three ways to start |
| a2 | relative bases | 0 more than a program that ends as it should. *But that one loses a whole set of bases* (F81). The prediction rested on a wrong assumption |
| **b, b2, b3** | handed over | as predicted, three targets |
| **c** | `cexp`, explicit and abandoned | as predicted: 2 `stdc`, 1 `stdcio`, 1 `posixc`; 113 088, m68k 16 040, AArch64 111 616 bytes. *Counted, not recovered* |
| d | files | as predicted, three targets |
| e | another program in front of `OpenLibrary()` | as predicted: nothing closed, nothing breaks. **F72-a is not met there:** [F84](#somebody-in-front-of-openlibrary-f84) |
| f | `RemTask()` | as predicted: nothing closed, nothing breaks |
| g | cost | x86_64 **as predicted**: 88 µs (step 2: 92, unchanged 108). m68k: **no loss against step 2, but the predicted limit of 24.8 ms is not met, by step 2 neither:** [below](#cost-and-the-gains-confirmed) |
| h | suite | **as predicted: 177 cases, no verdict differs,** neither from step 2 run beside it nor from its earlier run. T16 *a*: 107 348 to **52** bytes for each program |

*Steps 1 and 2 again:* the tests of owners, of the end of a program, of failing memory (each allocation fails in turn), of threads and of several programs are right as before, x86_64 and AArch64 with four processors, m68k.

**Ledger, `cimp`, each program:**

| Bytes | Unchanged | Step 1 | Step 2 | Step 3 |
| --- | --- | --- | --- | --- |
| x86_64, first | 124 928 | 125 488 | 107 344 | **32** |
| m68k, first | 24 560 | 24 664 | 12 104 | **16** |
| AArch64, first | | | 105 984 | **32** |
| bases | 4 `stdc`, 2 `stdcio`, 1 `posixc` | the same | 1, 1, 1 | **0, 0, 0** |

*The growth from 34 to 113 KB is ended for F72-a. For F72-c it stays by decision: counted, 113 KB.*

**A change on the way.** Unwritten text is dropped in one place, where `posixc` closes the files of a program at its end, not in `close()`.

**A run that did not end** was looked into: m68k, four commands in 100 s. It was the time limit. With 300 s step 2 needs 103 s and step 3 102 s, and all is right.

Everything as it was printed: [evidence](evidence/part-2/step-3.txt).

### Cost, and the gains confirmed

Start and end of a program, one guest at a time by turns on x86_64 (5 for each system), three at a time with the order turning on m68k (12 for each). Median, range:

| | Unchanged | Step 2 | Step 3 |
| --- | --- | --- | --- |
| x86_64, `ccost` | 108 µs, 108-112 | 92, 88-92 | **88**, 88-92 |
| x86_64, all of the C library | 115 | 95 | 95 |
| x86_64, a program that writes a file | 360 | 340 | 340 |
| x86_64, `stdc` alone | 15 | 15 | 15 |
| x86_64, `malloc()` and `free()` | 200 ns | 206 | 200 |
| m68k, `ccost` | 46.2 ms, 40.8-48.3 | 30.4, 24.2-38.3 | **26.7**, 24.6-38.8 |
| m68k, all of the C library | 47.5 ms, 41.7-49.6 | 31.7, 25.8-40.0 | **28.1**, 26.3-39.6 |
| m68k, `errno` | 29 µs | 19 | 18 |

- **The gain on m68k is real:** 12 guests each, and the slowest of ours is faster than the fastest of the unchanged system. About 40 %.
- **Step 3 costs nothing that can be seen.** In the same round, step 3 to step 2: median 0.95 and 0.99. *But single rounds go from 0.64 to 1.57, so a few per cent more or less could not be seen on m68k.*
- **The limit of 23.6 ms, with 5 % 24.8, was wrong as a limit:** one run in one guest, and near the fastest that step 2 ever does. Step 2 itself has a median of 30.4. *It is not raised to fit.* **It stays on record as a target that was not met.** *Proposed instead, not yet accepted by the owner:* a comparison: a later step is measured beside step 3, by turns, 12 guests each, and must not be slower in the median by more than 5 %; if it is, the cause is looked for. The absolute numbers stay in this table.

**Two series were not used.** In one the third system was always started last, and it showed step 3 slower with one program and faster with another of the same kind. In the other the time limit cut off the slowest guests; what was left would have looked too good.

### Three inherited losses that are not F72

*On the unchanged system too.* They are the C library's duty, and F72 must not be read as if it covered them.

| | F81 | F82 | F83 |
| --- | --- | --- | --- |
| **What** | a program linked with relative bases opens `posixc` in [`relbases.c`](https://github.com/aros-development-team/AROS/blob/5e0716c030/compiler/startup/relbases.c) and **never closes it, not even at a normal end** | after `Exit()`: the copy of the command line, and `argv` | after `Exit()`, started from Workbench: three channels of the console window; *by reading:* the lock of its directory, the message to Workbench unanswered |
| **How much** | x86_64 112 224 unchanged, 107 344 now; AArch64 105 984; m68k 12 104 | x86_64, AArch64 32 and more, m68k 16; grows with the command line | about 340, m68k 165, command line not included or not told apart |
| **Not known** | whether other tasks of the program that got a table lose one each | | hosted x86_64 loses 48 bytes for each program from Workbench *that ends as it should*, unchanged system too; AArch64 0; m68k 25 to 36, varying. Origin open |
| **Resolved when** | a normal end and `Exit()` leave 0 bases and 0 bytes, three targets; a program that hands its base over still works | `left cimp`, all ways to start: 0 bytes; somebody who still uses `argv` after `Exit()` (detached part, `cli_Module` cleared) keeps it | `left -w cimp` and `left -w cend`: 0 bytes, or a cause outside the C library is shown; message answered once; window as before |
| **Taken up** | with step 6, which looks at programs linked anew against old ones | after step 6, before the evaluation of step 7 | with F82 |

**Part 2 can not be reported as "0 bytes abandoned" before these three are resolved.**

### Somebody in front of `OpenLibrary()`: F84

*Asked by the owner, 2026-12-27. Neither accepted nor taken as a reason to change the architecture.*

**When it happens.** All three have to come together:

1. a program has put a function of its own in front of `OpenLibrary()`, with `SetFunction()`, and that function **calls** the old one and comes back to itself. One that only *jumps* on leaves the address of the caller as it is, and should do no harm (*read, not run*);
2. another program is **started** while it is there. Programs that were started before are not touched;
3. that program leaves by **`Exit()`**. Who returns from `main()` or calls `exit()` closes everything itself.

*Then `lddemon` sees the address of the tool as the place of every opening.* The openings of the startup code and explicit ones look the same.

**By reading, not run:** the same follows for a program whose code is not in the segments that `dos` knows, as one that unpacks itself.

**Protection or limit?** Two things, to be kept apart:

| | |
| --- | --- |
| *What is done then:* close nothing | **a protection, chosen.** To close would take explicit openings, which may have been handed over (F72-b) |
| *That it can not be told:* | **a limit of this way,** to know the opener by its return address. *Not of the architecture:* who opens for whom, the run and its end do not depend on it |

**Who does this.** The right to stand in front of a function is AmigaOS's own (`SetFunction()`).

| | |
| --- | --- |
| Snoopy, in the AROS tree | calls and comes back (`New_OpenLibrary`); a watching tool, on for as long as it is used |
| [LibraryInterceptor](https://aminet.net/package/dev/moni/liprgmsrc) | a window in front of each opening; for developers |
| [OpenLibPatch](https://aminet.net/package/util/libs/OpenLibPatch) | makes old versions pass; *made to stay for a whole session* |

They depend on **being able to stand there**, and that works. *Nobody was found who depends on bases being left behind.* Not finding one is no proof.

**How much.** `left cimp`, each program, x86_64:

| | Unchanged | With step 3 | With step 3 and somebody in front |
| --- | --- | --- | --- |
| first | 124 928 | 32 | 107 328 |
| each further one from the same shell | **12 752** | 32 | **107 328** |

- *For the first program it is less than before. For the further ones it looks worse than on the unchanged system,* which went on in the memory of a dead program (F77). So "as before" would be wrong: **in this case the growth of F72 is still there.** m68k 12 104, AArch64 106 000.
- Nothing is damaged and nothing is closed wrongly, three targets.
- *How often:* rare, as three things have to meet. In `workbench` and `developer` of the AROS tree two C files call `Exit()`, both tests. *How many programs of others do is not known.* On m68k with little memory and OpenLibPatch all day it can matter.

**Alternatives:**

| | Way | Recovers | Compatible | |
| --- | --- | --- | --- | --- |
| 1 | leave it | no | yes | today |
| 2 | **the startup code tells the system what it took,** besides the way by place | programs linked again: all, whoever stands in front. Old ones as today | yes: nobody else sees it | a candidate, *not the solution yet*. The same statement can hold the command line, `argv` and the window (F82, F83), and the bases of F81: *one mechanism in place of four repairs* |
| 3 | `lddemon` keeps an entry of its own in front of all others | old programs too | **doubtful:** the vector would no longer hold what `SetFunction()` was given. Programs that read the table exist: [PatchSetFunc](https://aminet.net/package/util/misc/PatchSetFunc) had to leave out GPFax for that | only with proof |
| 4 | look further up the stack for the program's code | often | yes | **rejected:** it guesses, and can close what was handed over |
| 5 | ask that such tools jump, and do not call | those | **no:** a tool has to see the result | rejected |

*2 was rejected as the only way, since old programs would keep the loss. As an addition it was not looked at then.*

| | |
| --- | --- |
| **Resolved when** | `cimp` linked again leaves 0 bases with somebody in front, three targets, with Snoopy as well as with `origins`; `cexp`, `keep`, `lctor` as today; a tool that jumps, and a program that unpacks itself, are run; for old programs either a compatible way is found, or the rest is laid before the owner with its size |
| **Taken up** | with F82 and F83, after step 6 and before the evaluation of step 7: the same place in the startup code. *Earlier if step 4 changes who notes openings* |
| **Until then** | F72-a counts as met **except in this case** |

**First the contract, then a solution** (owner, 2026-12-27). As with F64, F69 and #2632, in this order:

1. *Documentation:* what the RKRM, the autodocs of `SetFunction()` and `OpenLibrary()`, and AmigaMail promise to who stands in front of a function, and to who is called through it. May the system look at the return address, or keep an entry in front?
2. *The classic ROMs,* 1.3, 2.0 and 3.1: what `SetFunction()` writes into the vector, who in the ROM calls `OpenLibrary()` through it, and what `ramlib` does with it.
3. *Tests that are the same on AmigaOS and AROS:* a tool that calls, one that jumps, two at once, taken away in the wrong order, while a program starts, a reader of the vector; real tools where the licence permits.
4. *Then the alternatives,* with old programs as a question of their own: a statement by the startup code does nothing for them.

Nothing is consolidated before that. Not part of steps 4 to 6.

## Step 4: holders

Design and predictions, 2026-12-27, before any code or run. On the approved [choice c](design-part-2.md#2-how-long-does-it-live): who opened a library holds what it hands out.

### Rule

The memory of a *library* goes when the library has ended **and** one of these is true: no block is left; or nobody who opened the library is left. While the library is loaded nothing changes. The memory of a *program* goes with the program, as now.

| Who holds | |
| --- | --- |
| a run | from its first successful opening of the library until nobody works in its name, *threads too*; `CloseLibrary()` does not end it, for the block may stay in use |
| a library that opens another | the same, until it is unloaded |
| who left by `Exit()` or was removed | until then, no longer |

**Only the memory is held, not the library.** Its code goes at unloading as today. *To hold the module's owner itself would be simple and wrong:* the segments would wait for the longest program.

### How

- `stdc` makes one more owner for the memory of a library, *what it hands out*. Whoever holds that has a count in it; the last count releases the memory. `task.resource` can do this already.
- `lddemon` enters the count when `OpenLibrary()` succeeds: one record for each pair of run and library, only if that library has memory of its own. No work in `malloc()` or `free()`.
- *When in doubt nothing is released:* no memory for a record, or a library whose memory began only after somebody had opened it, means as today, the last block.

### The case that can not be told

A library gives a block to program A. A hands it to B, **which never opened the library**. A ends, and the library is unloaded.

- For the system this is the same as a block that A forgot. *Recovery asks for its release, keeping asks for the opposite.*
- The criterion of F79 names "blocks handed from program to program". **It is not made narrower here.** The case is run on the unchanged system and on ours, and what AmigaOS does with such a block is looked up. If no way is found, the choice is the owner's.
- *While the library stays loaded, or B has opened it, B keeps the block.*
- [What Plan 9 and classic AmigaOS say](f79-other-models.md): the form is confirmed; one addition had not been considered, a child holds what its parent held.

### Predictions

| | | Predicted |
| --- | --- | --- |
| **a** | T30 *u_one*, *e_one* | **pass**; *v*, *each*: pass as now |
| **b** | *h2*: B opened the library too; A ends, the library is unloaded | whole while B runs, back after it |
| b2 | the same, B closed the library before | whole |
| b3 | library Y opened X and has a block of X; X is unloaded | whole until Y is unloaded, then back |
| b4 | a thread that A started goes on after `main()` | whole until it ends |
| **c** | A hands to B, which never opened it; library stays loaded | whole |
| **c2** | the same, library unloaded | **lost for B: fails the criterion as it is written.** On the unchanged system, form *one*: lost as soon as A ends, if A loaded the library |
| d | A leaves by `Exit()`, or is removed with `RemTask()` | back, as at a normal end |
| e | unloading while a holder still runs | the library's code goes at once |
| f | M5, a program that never opened the library | 0 |
| **g** | M4, a program that opens, forgets and unloads again and again | **not met yet on x86_64: about 78 KB each round until it ends,** a pool for each. That is step 5. *The design's table asked it of step 4; that was too early* |
| h | no memory for the record | the opening succeeds, nothing is lost for a user |
| i | start and end of a program | within 5 % of step 3 |
| j | suite against step 3 | T30 *u_one*, *e_one* better, nothing else differs |

*Added the same day, before any run:* ***m0*,** a client's own `malloc()` block that a library keeps after the client's end. Predicted: whole on the unchanged system, **lost since step 1, and still after step 4.** That would be a regression of ours, [the mirror of c2](f79-other-models.md#inherited-or-ours).

*Red now:* a, and the return of memory in b, b3, d. *Right now, and to stay so:* the blocks in b to b4 and c, and e, f.

### Red, and what the unchanged system does

[`hand`](../tests/part-2/hand.c) with [two libraries](../tests/part-2/give.c); [all output](evidence/part-2/step-4-red.txt). The wrong case, a freed block, is reported lost on all.

| | Unchanged x86_64 | Unchanged m68k | Step 3, three targets |
| --- | --- | --- | --- |
| *u*, forgotten, library unloaded | comes back | **never comes back:** 12 programs, 269 KB | **stays:** 78 KB each, m68k 20 KB (F79) |
| *x*, *r*: A left or was removed | comes back; *r* 3.4 KB | never | stays |
| *h*: B had opened the library | **LOST** at unloading | whole | whole |
| *o*, *c*: library stays loaded | whole | whole | whole |
| **c2** (*k*): B never opened it, unloaded | **LOST** at unloading | **whole** | whole |
| *n*: held by another library | whole, comes back | whole, never comes back | whole, **stays** |
| *g*: again and again | 0 | 21 KB each round | 78 KB each round, m68k 20 |
| ***m0*** (*m*): library keeps a block of A's | **whole** if A loaded the library, **LOST** if somebody else had | **LOST** | **LOST** |

**What is behind it.** On the unchanged system a library's memory is that of *whoever loaded it*. On x86_64 that is the program. On m68k the library is set up in the process of `lddemon` (*read, F70*), which never ends: nothing is ever lost, and nothing ever comes back. **The unchanged system has no rule of its own here; it depends on the target, and on who came first.**

**Predictions looked at again.** *c2 on the unchanged system* was predicted "lost as soon as A ends": **refuted,** it is lost at unloading, and on m68k not at all. ***m0*:** lost with ours, as predicted; whole on the unchanged system only in one of three situations.

| By the rule set before the runs: *what the unchanged system keeps and ours loses goes to the owner* | |
| --- | --- |
| ***m0*, x86_64, A loaded the library** | **a regression of ours, since step 1 of part 2** (whole on parts 1 and before): **F85** |
| **c2 on m68k** | whole today. *Step 4 as designed will lose it.* The other side: today m68k recovers nothing at all |
| c2 on x86_64 | inherited: lost on the unchanged system too |
| *h*, x86_64 | better than the unchanged system since step 1 |

### Authorized as an experiment

By the owner, 2026-12-27: step 4 may be implemented on our branch, criteria unchanged, and its results are shown before anything is consolidated.

- **c2 on m68k is a potential regression, not an accepted limit,** until the legitimate contract of that behaviour is understood.
- **F85 has to be resolved or decided before any integration.**
- That the unchanged system differs by target is a reason to state ownership independently of who loaded the library.
- Optional extensions may add guarantees. *They do not justify a regression for old programs.* No new interface without deliberation.

### First version, and what was wrong with it

The first version freed what F79 asks for, and *grew by itself:* a program that lives on, opens a library and closes it, again and again, while the library is unloaded in between, lost 832 bytes each time (m68k 368) until its end. The unchanged system and step 3 lose none (*measured on x86_64*). The record of a holder stayed though no block was out. **Now holders let go as soon as no block is left.** `hand e` is the test.

**The second version grew too, in the other case:** the library *stays loaded* and programs come and go. Each program left 208 bytes for each library with memory of its own, until that library was unloaded (`posixc` and `stdcio` are such: about 420 bytes for an ordinary C program). `hand` did not see it, for it measured after the unloading; the tests of step 3 on AArch64 did. **Now whichever side ends first takes both records out.** `hand p` is the test, and `h4` on the build machine counts the records before the library ends.

**An owner that ends with its last hold.** For this, what a library handed out has to end from two sides: no holder, or no block. The first form of this changed `DropTaskOwner()` for *every* owner. No owner of part 1 can come there (*read*), but the contract became weaker: `OCP_END` could come from a function that does not look for `Forbid()`, to a client that may wait. **Decided by the owner, 2026-12-27:** a private kind, `TOK_HELD`, and nothing changes for the others.

| | `TOK_RUN`, `TOK_MODULE`, `TOK_TASK` | `TOK_HELD` |
| --- | --- | --- |
| Who ends it | who is responsible | the last hold, or before `EndTaskOwner()` |
| `HoldTaskOwner()` | does not delay the end | keeps it from ending |
| `DropTaskOwner()` | never brings `OCP_END` | the last one does |
| A client that may wait | enters; `EndTaskOwner()` refuses under `Forbid()` | **is refused when it enters** |
| A task that works in its name | yes | refused |

Should such an owner ever need an end that waits, that will be a deferred one, decided then. *Known limit, as with `EndTaskOwner()` before:* if the task that is telling the clients is removed in the middle, its hold is lost and the memory stays.

Tests: [on the build machine](../tests/part-1/host/run.sh) with threads, both sanitizers and twelve faults put in, all noticed; [in AROS](../tests/part-2/oheld.c), also under `Forbid()`.

### Results of step 4, so far

*Experiment, not accepted.* [All output](evidence/part-2/step-4.txt). The same on x86_64 and m68k, with one CPU, and on AArch64 in QEMU, in a guest with four, *where all ran on one: [corrected](handed-on-contracts.md#on-several-cpus)*.

| | Predicted | Found |
| --- | --- | --- |
| *a*, *u*: forgotten, library unloaded (F79) | comes back | **0 bytes** |
| *d*, *x*, *r*: A left or was removed | comes back | 0; *r* 2.2 to 3.3 KB, as on the unchanged x86_64 system: what `RemTask()` leaves of the process |
| *b*, *h*, *o*: B had opened it | whole, comes back when B ends | as predicted |
| *b3*, *n*: held by another library | whole, comes back at its unloading | as predicted |
| *b4*, *t*: somebody goes on in A's name | whole until he ends | as predicted |
| *c*: library stays loaded | whole | as predicted |
| **c2**, *k*: B never opened it, unloaded | **lost** | **lost.** *On m68k a potential regression, open* |
| ***m0*** (F85) | lost since step 1 | lost, *open* |
| *f*, M5: opened and unloaded again and again | 0 | 0 |
| *g*, M4: A lives on and forgets again and again | 78 KB each round | 79 KB each round, all back at A's end; *step 5* |
| *h*, *f*: no memory for a record | harmless | block stays, nothing lost |
| the last block is freed under `Forbid()`, library gone | *(added)* | comes back, `Forbid()` holds |
| programs come and go, library stays | *(added)* | 0 for each |

**Tests of steps 1 to 3:** as with step 3, on the three targets. **Of part 1:** 93 of 93 on the three targets. 

**Suite 2.7, x86_64, step 3 and step 4 in the same campaign:** 177 cases. [Two verdicts differ](evidence/part-2/suite-step-4.txt), T30 *u one* and *e one*, fail to pass: 78 300 and 28 700 bytes for each program are 0. Beside the unchanged system, worse only in what is registered as F76 (T08 *a*, *d*, T20 *l*, T29 *c one*, part 3).

**Cost,** start and end of a program, median, the order of the systems turning:

| | Unchanged | Step 3 | Step 4 |
| --- | --- | --- | --- |
| m68k, 12 guests each | 46.2 ms | 29.2 ms | 29.4 ms, +1 % |
| m68k, with `stdio` and `posixc` | 47.7 ms | 30.4 ms | 30.6 ms, +1 % |
| x86_64, 6 guests each | 108 us | 88 us | 92 us: one tick of the clock, *too coarse to say more* |
| `malloc()` and `free()`, x86_64 | 186 to 200 ns, no difference to be seen | | |

The target of 24.8 ms for m68k is *not met*, as before. The five per cent beside step 3 are proposed, not accepted.

**Not shown:** *on several CPUs* the tests above have run, but none of them makes the last block, the end of a holder and the unloading meet on purpose in AROS; only the test on the build machine does. *Read, not tested:* a library that closes `stdc` itself while it stays loaded, and then somebody opens it and there is no memory for his record: he is not noticed as unknown, and a block that the library still gives him could go too early.

**Since then, 2026-12-28:** the hole is shown and is [F87](handed-on-contracts.md#4-missing-memory-the-hypothesis-holds-a-defect-of-step-4-f87); the coincidence on several CPUs [has run](handed-on-contracts.md#on-several-cpus).

*c2* and F85 were [accepted](contract-decisions.md#2026-12-28-c2-and-f85-are-accepted-differences) on 2026-12-28. **[Closing report of step 4](closing-step-4.md).**

## Next

**Step 4,** the holders, which has to end F79. Then the order as agreed; F81 with step 6, F82, F83 and F84 after it.

**For step 6, short bases, the owner's condition holds:** old and new modules have to work together. It gets a table of its own: old and new program, old and new library, old and new C library, each with each.

> *2026-12-28:* read since as "together, or refused cleanly" ([decision](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only)).
