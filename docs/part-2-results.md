# Part 2: results, step by step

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

**Suite 2.7 on x86_64, 184 cases for each system, one run: no verdict differs from part 1,** for better or worse. *That the new libraries were in use was checked by checksum.* Its programs were built before part 1. Not run on m68k and AArch64.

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

## Next

**For step 6, short bases, the owner's condition holds:** old and new modules have to work together. It gets a table of its own: old and new program, old and new library, old and new C library, each with each.
