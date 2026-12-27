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

### T26 *d*: origin of the crash

| Kernel and C library | Crashes |
| --- | --- |
| control | 0 of 2, 0 of 20, **3 of 20** |
| **repaired** | 1 of 2, **4 of 20** |
| control, but slot arrays as large as those of the repair (`TASKSTORAGEPUDDLE` 32), nothing else | 2 of 20 |
| repaired, with M.2-b, which does not have the fault of the directory | **0 of 20**, directory right in all |

*Every crash is at the same place,* `EmulHandlerMain` + 0x1345, where the handler takes the value 4 for a lock. **The repair is not its origin:** the control kernel crashes there too, and with M.2-b the repaired one does not. After the first two rounds (5 of 22 against 0 of 22) it looked otherwise.

*Read in the code:* `__exit_chdir()` runs in whichever process closes the base. It gives that process the directory of a program that is over, and unlocks the process's own. So T26 *d*'s known fault leaves a lock that nobody may use any more. *Not shown:* the way from there to the value 4. *Whether the repair makes the crash more frequent* (5 of 22 against 3 of 42) cannot be told from these numbers; it would follow from another layout of memory.
- B1: 131 and 131 tests ended the same way. Text differs in six, by addresses, and in `pthreadtest` by the order in which threads print.

**Two questions, kept apart** (owner, 2026-12-26):

1. *Origin.* Experiment: the control's C library with [one change](../patches/slots/controls/t26d-directory-of-own-process-only.patch), a base gives a directory back only in the process that changed it. **Predicted:** no crash, with either kernel.
2. *Frequency.* 60 more runs with the control and 60 with the repaired kernel, unchanged C library. **No prediction.** If they differ, the layout of memory is the candidate, and the kernel with larger arrays the comparison.

If a repair of its own is needed for the directory, it is qualified **alone, and together with the slots**; that change here is a control and no such repair.

**Still to do before it counts as qualified:** a wrong case for T22 *c* that stores under the new number; the cases of [slots and M](slots-and-m.md); a test of `task.resource` of its own.
