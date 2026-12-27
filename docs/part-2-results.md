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

`CreatePool()` with TLSF does not notice that there is no memory for the index of the new pool, and then uses it. Shown on x86_64 with `CreatePool()` alone, without the C library. The test of the C library refuses a pool as a whole instead. *Independent of our work, not repaired; needs the owner's decision.*

### What can be observed to differ

| | Judged |
| --- | --- |
| a library's `setlocale()` and that of the program which loaded it are apart | they were shared by accident, and only with the *first* program |
| memory that a library allocates no longer goes with the program that loaded it | wanted |
| `free()` of a block from another program works | was damage or a crash |

### Not shown

An old `posixc` with the new `stdc`, or the reverse; suite on m68k and AArch64; weakly ordered memory; long use.

## Next

Step 2, one `stdc` and `stdcio` for each owner. It does not depend on C. **For step 6, short bases, the owner's condition holds:** old and new modules have to work together. It gets a table of its own: old and new program, old and new library, old and new C library, each with each.
