# The form of a library's memory: H5 and H9 on the present investigation

2026-12-29. Continues [memory that outlives a library](memory-after-a-library.md), which left H5 and H9 unmet *by the form of the memory, not by the division of duties*. H1 to H9 stay as approved, G3 stays open. **Hosted x86_64, one CPU.** Branch `small-memory`, on `loader-keeps`.

## In short

1. **H9 is met in what was run:** a forgetful library costs 1.4 to 1.5 KB beyond the forgotten bytes, instead of 33. The form is M.2's, taken over, not found again.
2. **H5 holds by the point at a loading:** the one allocation that the unchanged system does not have may fail, and the library is opened and works all the same.
3. **G1 and G2 are as before; G3 is untouched and open.**
4. **The price:** a library's `malloc()` with `free()` takes about 310 ns instead of 250; each block 16 bytes more.
5. A fault of our own test builds was found and repaired: the caller's words were lost when memory was short.

## 1. What was known already, and is used

| From M.2 and step 5 | Used |
| --- | --- |
| An empty pool costs 12 KB with TLSF, 8 of them its index. A library without a pool, its blocks one by one from the system and in a list: 16.7 KB became 2.0 KB, below the 5 KB ([limits](memory-within-limits.md)) | **yes, as it was found** |
| Without TLSF (m68k) a pool costs 104 bytes, and is the better form there ([design, 5](design-part-2.md)) | *noted, not built here* |
| Making the memory only at the first `malloc()` brings no new refusal at opening ([costs, 1](step-5-costs.md)) | **partly:** it is still made at opening where there is memory, and at the first `malloc()` where there was none. *So the usual case stays as it was* |
| A refusal can also come from what is put aside around the set-up (F93) | **looked at anew, see 2** |

## 2. A fault of our own test build, found on the way

`loader-keeps` puts the task's own words (task storage slots) aside with `SaveTaskStorage()` while a program or a library's set-up runs in the task. That asks for memory. **If there is none, the words of the caller are lost,** and nobody is told. The new test `words` makes each allocation fail in turn:

| Words of the caller lost | Unchanged | `loader-keeps` |
| --- | --- | --- |
| `RunCommand()` | 0 of 3 | **2 of 5** |
| a library is unloaded | 0 of 0 | **2 of 2** |
| a library is loaded | 0 of 12 | **the guest crashes in the memory allocator** |

*A means that may fail was used where nothing may fail.* Now the words lie in the frame of the one who puts them aside (64 places; above that the old way, *which can still fail: a limit of the test build*).

## 3. Expected, written before any run

| | | |
| --- | --- | --- |
| **F1** | `words` *r, u, l* | 0 lost, as unchanged |
| **F2** | `births`, loading | the four further allocations of `loader-keeps` (16, 128, 192 and 8152 bytes) are down to one, the record; **and that one may fail without a refusal** |
| **F3** | `growth` *b*, a library that forgets 45 000 bytes | 45 000, and below 5 KB beyond it |
| **F4** | what G1 and G2 gave, `lent`, `again`, `hand`; what comes back; `qgrow`, `qrace`, `reap`, `exits` | as `loader-keeps` |
| **F5** | G3 | lost, as unchanged. *Not touched by this step* |
| **F6** | `malloc()` in a library | near M.2's 297 ns, against 207 of the unchanged system. *Dearer for small blocks, by its form* |
| **F7** | the suite | no verdict worse |

## 4. Run

[Output](evidence/part-2/step-5-form.txt). One run each, unless said.

| | Unchanged | `loader-keeps` | **`small-memory`** | |
| --- | --- | --- | --- | --- |
| **F1** words of the caller lost: run, unload, load | 0, 0, 0 | 2, 2, crash | **0, 0, 0** | as expected |
| **F2** allocations to start a program; how many refuse | 3; 3 | 5; 2 *(the third lost the words instead)* | **3; 3** | |
| allocations to load `giveone`; how many refuse | 72; 4 | 76; - | **73; 4** | as expected. The base of `stdc` grew by 128 bytes, in an allocation that exists |
| the record fails (`scant`) | - | - | **opened, and the block whole after the unloading** | |
| **F3** a library forgets 40 000 bytes in each loading, `lent` *f* | - | - | **41 408** | 1408 beyond |
| and its user 5000 more, `lent` *n* | 48 742 | 78 016 | **46 528** | 1528 beyond; *below the unchanged system* |
| **F4** `lent` *m, t*; `again`; `hand`; `qgrow`, `qrace`; `growth`; `reap`; `exits` | | | **as `loader-keeps`** | but for sizes |
| **F5** `lent` *s* (G3) | LOST | LOST | **LOST** | as expected |
| **F6** 4 million `malloc()` and `free()` in a library, six times | | 48 to 51 ticks, 250 ns | **60 to 66 ticks, 310 ns** | as M.2 |

**F7, the suite 2.7,** one run, against `loader-keeps`: no verdict differs but one, `T26 d` (*reported*, no verdict of its own): the guest did not end. *Not passed over:* the crash is in `emul-handler` at offset 0x40E5, the place where unchanged AROS crashes in `Avail FLUSH`, and its cause has been [shown before](slots-repair.md#t26-d-the-crash): F50, the late `Flush()` of `posixc`. Repeated 8 times each: 2 crashes here, 1 with `loader-keeps`. **So the cause is not this step; whether the step makes it more frequent, 3 of 9 against 1 of 9 in all, is not decided by so few runs.**

**What the 1.4 KB are** (`stay`, which puts down every allocation; *open since M.2*): the record, 448 bytes, most of it the locale; 32 bytes for each of the two blocks; the rest, 896 bytes, is the system allocator's rounding of two blocks of 20 000.

## 5. What this does not say

- **An addition for each block.** 1000 forgotten blocks of 100 bytes take 144 bytes each (`qgrow`). H9 and M4 bound the addition for each *library*, and say nothing about many small blocks. *A header is needed in any form; 16 of the 32 bytes are ours.*
- **Two blocks need two allocations,** where the unchanged system finds the second one in the piece it has. `scant` shows it: the test library's second `malloc()` in its set-up can now fail by itself. *Every `malloc()` may fail in both systems, so H5 by the point is not touched; how often is another matter.* Under pressure this form asks for less at once (20 032 bytes instead of 69 632).
- **Long use:** what many single blocks do to the system's memory list ([P6](pending-matters.md)), and libraries that allocate in several threads. Not measured.
- **m68k:** there a pool is the better form, and a header has no room for where the block belongs. AArch64 and several CPUs not run.
- H5 for loadings was tried with two libraries and one allocation failing at a time, not with memory short throughout.
- With more than 64 words in a task the old way with its fault is used.
