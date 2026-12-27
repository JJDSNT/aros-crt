# Repair A-1: a slot number that is handed out reads empty

2026-12-26, stage 4A. **Design and predictions, before the code.** Cause and cases: [slots that are used again](task-storage-slots.md), [slots and M](slots-and-m.md), F25, ISSUE-0007. Local; nothing goes upstream.

**Guarantee.** `GetTaskStorageSlot()` documents *"NULL if the slot was never used"*. So: *a number that `AllocTaskStorageSlot()` returns reads NULL in every task until this task sets it.*

## The form

Earlier options: A, clear the slot in all tasks when it is given back; B, a count for each number, in a table; C, each user checks; D, never use a number again.

**F, chosen: the number itself carries the count.** Low 16 bits: the place in a task's array. Bits 16 to 30: how often the place was given back. The array keeps, beside each value, the number under which it was stored; reading compares.

| | |
| --- | --- |
| **Why it holds for every task and every copy** | No number is ever handed out twice: when the count of a place is used up, the place is retired. A value can be read only with the number it was stored under. So an old value cannot be read, *wherever* it lies: in a running or a waiting task, one that is just being made, in the copies that `NewStackSwap()` keeps. **No task has to be found, so none can be missed.** That is what A cannot argue |
| **Against B** | no common table, so no lock for reading |
| **An old number** (its owner is gone) | reads NULL, and cannot replace a newer value |
| **A child reads its parent** | two words now belong together. Where the number changes, the writer takes the lock that such a reader already takes; the same number again is one word, as before |
| **Interface** | no function, vector or type changes. The first use of a place gives the same number as today. *A number is no longer small*; by reading, all users in the tree treat it as opaque |
| **Cost** | 16 bytes for a slot instead of 8 (128 bytes more for each task with slots); one more comparison |
| **Limit** | 65535 places, and 32768 uses of each. Then `AllocTaskStorageSlot()` returns 0, as it does without an ETask |

**Not covered:** a user that ignores that a slot could not be set (A2, in the C library and genmodule); numbers that are never given back (F26, T4 and T5); values that a user reads with the *right* number but whose object is gone (F27).

## Predictions

| | Case | Now | With the repair |
| --- | --- | --- | --- |
| 1 | `contract` of `slotprobe`: freed, handed out again, in this and another task | old value | **NULL** |
| 2 | T22 *c* | crash | **survives** |
| 3 | `mslot` P1, integer in the place of the task's base | crash | **survives** |
| 4 | P3 on M: a foreign value in the slot *in a run* | read as set | **NULL** |
| 5 | T22 *a* | fails | **still fails**: `libpthread`'s own table of keys, repair A-2 |
| 6 | T22 *b* | fails | *less sure:* passes, if the survivor's table is found by slot only |
| 7 | upstream's `taskstorage` | - | passes; prints a large number after a number was given back |
| 8 | T4, T5: places used up | 1 each time | the same |
| 9 | everything else in suite and B1 | - | no change |

**Own test, new:** a value saved by `NewStackSwap()`, the number given back and handed out inside, then restored: NULL. *Wrong case:* a kernel with the comparison left out must fail 1 and this one.

**A test may assume the old mechanism.** Some cases arrange that a library gets *the same number*. If one says "not reached", it is changed to compare the place, with a note, before its verdict counts.

## Two kernels, one difference

`task.resource` is linked into the kernel, so the comparison needs two kernels: `5e07+close1+k`, unchanged, and `5e07+close1+slots1`. Same revision `5e0716c030`, same tree, compiler and options; libraries, programs and image are the same files. **Shown, not assumed:** after the patch was taken out again and the kernel rebuilt, it was *byte for byte* the control kernel. So the patch is the only difference. The kernel that all earlier results were made with (the pair's, `d02e9b6ff6`) is a third one; the control is compared with the stored results first.

## First results

2026-12-26, two runs of T22, one of `slotprobe` ([record](evidence/slots-repair/first-values.txt)); [patch](../patches/slots/0001-task-a-slot-id-is-not-handed-out-twice.patch). **Not qualified yet:** see [regression](#regression) for what has been done since.

| | Case | Control kernel | Repaired | |
| --- | --- | --- | --- | --- |
| 1 | `contract`, this task and another | old values | NULL, NULL | as predicted |
| - | `saved`: copy of `NewStackSwap()` | old value | NULL; wrong case is noticed | as predicted |
| 2 | T22 *c* | crash | survives, **verdict inconclusive** | behaviour as predicted; see below |
| 5 | T22 *a* | fails | fails | as predicted, A-2 |
| 6 | T22 *b*, another task | fails | passes | as predicted (*less sure*) |
| 8 | places used up by 20 loads | 20 | 20 | as predicted |

**T22 *c* has lost its wrong case.** Its wrong case plants a value in the same way as the defect does, so the repair makes it harmless too, and the judge rightly calls the test inconclusive. That the test can fail is shown by the control kernel only. Before it counts, it needs a wrong case that does not rest on the defect: a value stored under the *new* number.

`slotprobe` compared numbers where it meant places; changed, with the same meaning on the unchanged kernel. `contract` and T22 *c* are its controls: they still fail there.

## Regression

2026-12-26, control kernel against repaired kernel, base `5e07+close1`, programs of 2.6: whole suite, two runs each, and upstream's own tests (B1), one run each. [Verdicts](evidence/slots-repair/suite-verdicts.txt).

- **246 lines of verdicts compared. Those that changed are the ones expected:** T22 *b*, another task: fails, now passes. T22 *c*: failed, now *inconclusive*, as above.
- T16 *a* differs by 1 byte, which is noise.
- **T26 *d*: one of two runs crashed with the repair, none of two without.** In the file handler (`emul-handler`), after a library was unloaded by another process. The same case crashed in the file handler in [3 of 40 runs](qualification-6.md) without the repair. Followed up, see below.

### T26 *d*: the crash

> **Corrected the same day.** An earlier version of this section named the directory that `__exit_chdir()` gives to the wrong process as the origin. *That was a conclusion from 20 runs without a crash on M.2-b, and it was wrong:* the experiment made to confirm it refuted it.

| Kernel | C library | Crashes |
| --- | --- | --- |
| control | of the base | 4 of 102 |
| **repaired** | of the base | **14 of 82** |
| control, slot arrays as large as those of the repair | of the base | 2 of 20 |
| control | directory only in the own process | 2 of 40 |
| repaired | the same | 4 of 40 |
| repaired | M.2-b | 0 of 20 |

**Origin: F50, shown.** An earlier experiment had excluded the directory and the repair. *(Corrected: a first reading said "making a link". It had looked at the wrong file; the guests use the handler of the pair, not ours.)* A handler that reports what it is given shows, in 3 of 3 crashes: **a `Seek()` to the end, on a file handle that is empty, sent by the process that unloads the library.** `Flush()` of `dos.library` does that for a handle in append mode. A late `Flush()` on the output of an ended program is **F50**, known and isolated before in [other tests](evidence/late-flush/README.md), with crashes at the same place of the same handler. *Experiment, prediction made before it ran:* with F50's [diagnostic](../patches/slots/controls/t26d-no-late-flush.patch) (no `Flush()` by another task than the opener) **no crash with either kernel**, 60 runs each. The same is predicted for upstream's open [#2940](https://github.com/aros-development-team/AROS/pull/2940) by metaneutrons, which repairs this fault and reports the same request ("action 1008"); [tested here](../patches/slots/controls/upstream-2940-on-close1.patch) on our base, not judged as a repair. 0 of 20 on M.2-b says little: at the rate of the repaired kernel that happens about once in ten times.

| C library | Control kernel | Repaired kernel |
| --- | --- | --- |
| of the base | 4 of 102 | 14 of 82 |
| without the late `Flush()` (F50's diagnostic) | **0 of 60** | **0 of 60** |
| with upstream's #2940 | **0 of 60** | **0 of 60** |

*As predicted.* All 240 runs ended. So the failure in the tests of the slot repair has an origin, and it is not the repair.

**Frequency: higher with the repair.** 14 of 82 against 4 of 102 (Fisher, two-sided, p = 0.005); with the runs of the changed directory p = 0.004. The rounds were added one after the other while looking, so this is an indication and no proof. *Why* is **not shown**. A late `Flush()` reads memory that was given back, so what lies there decides, and the repair changes the layout; larger arrays alone gave 2 of 20, which fits either view. With F50 gone the difference is gone too.

**This failure no longer stands against the repair.** It is not qualified for the other points below. If a repair of its own is needed, it is qualified alone, and together with the slots (owner, 2026-12-26).

### F50: a flush that is right must stay

*Owner, 2026-12-26:* that the crash is gone is half of it. **What a program printed has to be complete, and before what the owner of its output writes next.** Cases ([test](../tests/reproducers/late-flush/order/run.sh)): the program ends by `return`, by `exit()`, with another `Output()` selected, or with a library that stays; the owner goes on with `Write()` or with `FPuts()`. Wrong case: a program that leaves its text in the buffer of `dos.library`; with `Write()` the order must be wrong.

| Predicted | `5e07+close1` | diagnostic of F50 | #2940 | M.2-b |
| --- | --- | --- | --- | --- |
| `return`, `exit()` | right | right | right | right |
| another `Output()` | right | right | **`Write()`: wrong order**, as its author says | right |
| a library stays | **`Write()`: wrong order** | the same | the same | right |

*Seen* ([table](evidence/late-flush/order.txt), four guests each; the cases with a library that stays: one each, `printf()` with `Write()` in three more):

| | `5e07+close1` | diagnostic of F50 | #2940 | M.2-b |
| --- | --- | --- | --- | --- |
| `return`, `exit()`; text of `printf()` or left in the buffer of `dos` | right | right | right | right |
| another `Output()`, text left in the buffer, `Write()` | right | right | **wrong order** | right |
| **a library stays**, text left in the buffer, `Write()` | **wrong order** | **wrong order** | **wrong order** | **right** |
| the same with `FPuts()` | right | right | right | right |
| wrong case, `Write()` | reported | reported | reported | reported |

As predicted, with one precision: `printf()` leaves nothing in the buffer, so only text that the program puts there itself shows a difference. The first wrong case was none: the C library flushed it, *rightly*.

- **#2940 keeps the flushes of a usual end.** It loses one, which its author names: the program has selected another `Output()`. No text is lost, the order changes.
- **It takes away the crash, not the reason.** With a library that stays, the program's text is not flushed at its end on the base, with or without #2940. The base is closed too late: that is the retained base (#2100), as its author says as well.
- **M.2-b is right in all cases**, for there the end of the run flushes. *One processor, a few runs, a prototype.*
- *Not run:* upstream's own tests with #2940; the error output; more than one program on the same output.

**Still to do before it counts as qualified** (2026-12-26): a wrong case for T22 *c* that stores under the new number; the cases of [slots and M](slots-and-m.md); a test of `task.resource` of its own. *All three [done](#results-of-the-three-points) on 2026-12-27.*

## The three points that were missing

2026-12-27. **Predictions, written before the runs.** *k*: the control kernel, built like the repaired one without the repair.

1. **`task.resource` by itself:** [`slottest`](../tests/reproducers/task-slots/slottest.c). New numbers read here, in a task that lives on, in a new one, and after `NewStackSwap()`; old numbers cannot write; a longer array; invalid numbers; one place used 40 000 times. *Wrong case:* a value is stored under each new number just before it is read.
2. **A wrong case for T22 *c*** that does not rest on the defect: once the library is loaded, the task stores the integer under the number that the library *now* has. [Suite 2.7](suite-versions.md); no other case changes.
3. **The cases of [slots and M](slots-and-m.md#runs-and-predictions)** with the repaired kernel, with the same wrong case (*new*).

| | k | repaired | repaired, M.2-b |
| --- | --- | --- | --- |
| `slottest` | new numbers read old values, in all four places; the 40 000 uses give one number again and again | **all right**; after 32 768 uses another place, once | the same |
| `slottest wrong` | not right | **not right**, in the same four places and the last | the same |
| T22 *c*; *wrong c* | crash; crash | **survives; crash** | the same |
| P1 integer, number of the task's base | crash | **survives, reads NULL** | **survives** |
| P2 to P5, positions 1 and 2 | survive | survive, *read NULL before the opening* | the same |
| *new*, position 0 | crash | crash | crash |
| P7 in the natural order; P9 bytes of 20 commands | survives; 0 | the same | the same |
| P8 numbers used up by 20 loads | 20 | 20: F26 is another fault | 20 |

*Least sure:* P1 on M.2-b, where every call into `posixc` asks the slot.

**Correction of the test, the same day, after its first run.** It expected that `NewStackSwap()` puts the slots aside. *In `5e0716c030` that code exists but is switched off* ([`#if (0)`](task-storage-restoration.md)), so the expectation was wrong for every kernel, and it failed on all three alike. The test now calls `SaveTaskStorage()` and `RestoreTaskStorage()` itself. The predictions stand.

### Results of the three points

2026-12-27. [`slottest`](evidence/slots-repair/slottest.txt), one guest each; [T22 *c* and the cases of slots and M](evidence/slots-repair/missing-points.txt), four guests and one.

| | k | repaired | repaired, M.2-b |
| --- | --- | --- | --- |
| `slottest` | 8 of 13 | **16 of 16** | **16 of 16** |
| `slottest wrong` | 7 of 13 | 11 of 16 | 11 of 16 |
| T22 *c* | crash, 4 of 4 | **survives, 4 of 4** | **survives, 4 of 4** |
| T22 *wrong c* | crash, 4 of 4 | crash, 4 of 4 | crash, 4 of 4 |
| integer in the number of the task's base | crash | **survives** | **survives** |
| *new*, the same place | crash | crash | crash |
| natural order; numbers used up by 20 loads | survives; 20 | the same | the same |

**The repair does what it promises, and each test can fail without the defect.** Three details of the predictions were wrong:

- The number of the task's base is at *position 1*, not 0. The verdicts are those foreseen for it.
- *"Read NULL before the opening"* was thought wrongly. The program reads with the **old** number, and that finds the old value until something is stored in the place under a newer one. The guarantee concerns new numbers. The line *an old number reads NULL* [above](#the-form) holds only from then on. Harmless: an old number has no owner who may use it.
- *P9, 0 bytes* was meant for `libpthread` and holds. The other loop, programs that leave by `Exit()`, loses 255 KB in 20 commands on both kernels and 1 KB on M.2-b: the retained bases, nothing of the slots.

**State: on hosted x86_64 with one processor, all points set for its qualification are met.** *Open:* m68k and AArch64, where the size of a slot and the lock differ; several processors; cost in time of reading a slot. **Not a new base:** that is for the owner to decide.
