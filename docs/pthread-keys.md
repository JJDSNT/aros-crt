# Thread-specific keys in libpthread

**Superseded in part, 2026-12-25:** the patches described here were replaced by a [rework](../AI_context/issues/ISSUE-0006.md#rework-2026-12-25). The analysis of the faults stands.

Investigation of [ISSUE-0006](../AI_context/issues/ISSUE-0006.md), 2026-12-24. The candidate patches are experiments: not submitted, not qualified beyond what is listed here.

Baseline: hosted x86_64, one CPU, guest of pair `2026-12-22-d02e9b6ff6-gcc10.5`; `compiler/pthread` from upstream `8ccf1f6826`, GCC 10.5. [Reproducer](../tests/reproducers/pthread-keys/README.md), [log](evidence/pthread-keys/results.log).

## Upstream first

- Between the R0 base `d02e9b6ff6` and `8ccf1f6826` libpthread has one change, `1f01ff6df6` (a new thread's record is cleared before others see it). It does not touch keys.
- Open PRs #2812, #2855, #2856 and #2857 do not correct any fault below. #2855 changes `GetThreadId()` and the exit function, next to the code of patch 0002: whichever comes second needs a rebase. Its own slot is safe after a reload by reading, because it checks the task before it trusts the value.
- [#1710](https://github.com/aros-development-team/AROS/pull/1710) introduced the table for foreign tasks, and #2355 the stored identifier.
- PomAROS `aros-core` `09c4333db4` has the same three key files as upstream, so it should have K1. It has no stored identifier, so K4 as described does not apply to it. Read, not run.

## Faults

"Foreign task": a task that this copy of libpthread did not create.

| # | Fault | Unchanged | 0001 | 0001 + 0002 |
| --- | --- | --- | --- | --- |
| K1 | A key created after a delete reads the old key's value, in the initial task, pthreads and foreign tasks | 3/3 | 0/3 | 0/3 |
| K1 | The **new** key's destructor is called with the **old** key's value when a pthread ends | 3/3 | 0/3 | 0/3 |
| K2 | Each foreign task that stores a value loses its table | 528 bytes | 1056 bytes | 0 |
| K3 | After a library is expunged and loaded again, a surviving task reads its value from the earlier load | 3/3 | 3/3 | 0/3 |
| K4 | The same, if the task had only called `pthread_self()`: **the guest crashes** | 3/3 | 3/3 | 0/3 |
| | Ordinary use (`basic`) and reload control fail | 0/3 | 0/3 | 0/3 |

K1's destructor call, K3 and K4 are new. ISSUE-0006 had K1 for foreign tasks only and K2.

**K1** is a defect against POSIX, which requires NULL in all threads for a new key. The destructor call is the serious part: one module's cleanup receives another's pointer.

**K3 and K4** share a cause in task.resource: `FreeTaskStorageSlot()` puts the number on a free list, last freed first, and leaves the value in every task that used it. libpthread frees the slot of its tables and then that of its identifiers. The reloaded library therefore gets the identifier's number for its tables, and takes a stored identifier for a pointer. In all six crashes the address register held `0x7e4`, the identifier printed earlier.

Not every slot user is exposed in the same way, but the hazard is general: genmodule's generated code already guards against "a dup of an earlier incarnation of this library that got the same slot id".

## Candidate patches

In [patches/pthread-keys](../patches/pthread-keys).

- **0001, a generation number for each key.** A value is stored with its key's number and counts only while the numbers match. Creating a key doesn't touch other threads' values and reading still takes no lock. A thread's record grows by 512 bytes on 64-bit.
- **0002, one record for each foreign task**, with its values and identifier, in one slot and on a list. `AddTaskNotifyHook()` frees it when the task ends; the exit function frees the rest. If other tasks still hold the slot at that time, its number is not given back, so nobody can be handed a stale address. The cost is one slot number for each such unload.

Alternatives:

| Alternative | Assessment |
| --- | --- |
| Clear the values of all threads when a key is created | writes into other threads' tables, a race on SMP. **Revised 2026-12-25:** the rework does this under the exclusive key semaphore; no fault seen on SMP in QEMU |
| `FreeTaskStorageSlot()` clears the slot in all tasks | **the general correction for K3 and K4**, for all slot users. Changes task.resource's cost and locking, and has to cover saved copies. To be proposed as a question upstream; 0002 would then give the number back |
| Run destructors for foreign tasks | would run library code in the context of whoever removes the task. Not attempted; the documented limitation stays |

## Relation to R1

If R1 restores task storage around `RunCommand()`, a record created during a command disappears from the slot when the command ends. The present code would then lose one table per command. With 0002 the task's record is found again through the list, so nothing is lost, but its values pass from one command to the next, as today. Not tested.

## Limitations

- Three runs per case, one architecture, one CPU. No m68k, no SMP, no LLVM build.
- Only libpthread was replaced, linked into the test programs. No existing consumer (Mesa, OpenAL, Inference) was rebuilt with it, and the upstream pthread tests were not run.
- 0002 depends on the hook being called for every kind of task end. Only processes that return from their entry function were tested, not removal by another task.
- Concurrent delete, create and use of a key stays undefined, as in POSIX.
- The first test round linked the SDK's library in all variants and is counted only as baseline.

## Cost on SMP (2026-12-25)

[Rework](../patches/pthread-keys/rework) against the unchanged library, raspi-aarch64 in QEMU with four CPUs, one guest at a time on a quiet host, 3 runs each. Median in ns, range in brackets.

| | Unchanged | Rework |
| --- | --- | --- |
| create and delete a key, nothing else running | 5163 (4530 to 10447) | 9784 (7342 to 14840) |
| the same with 32 other pthreads and foreign tasks | 5062 (5015 to 7793) | 8402 (8150 to 19347) |
| the same, called by a foreign task | 5153 (5146 to 6243) | 8230 (8129 to 9117) |
| `pthread_getspecific()`, initial task | 450 | 433 |
| `pthread_setspecific()`, initial task | 2819 | 2729 |
| `pthread_self()`, initial task | 434 (423 to 454) | 536 (507 to 545) |
| `pthread_getspecific()`, foreign task | 1027 (788 to 2365) | 717 (701 to 745) |

- Creating a key costs about 60 to 90 % more. It is the rare operation and now clears the key's old values. It did not grow with 32 other tasks. The ranges overlap in one pair of runs.
- Reading and writing values: no slowdown seen. `pthread_self()` is about 0.1 microseconds slower in the first group, not in the others.
- `race`, 8 tasks on all four CPUs while keys are created: a new key showed an old value for 32 of 36, 32 of 36 and 28 of 32 keys unchanged, and 0 of 36 in each of 3 runs with the rework. 8.5 to 8.8 million uses against 6.8 to 8.6 million. No error.

These are times in an emulator, valid for the comparison only. They say nothing about hardware with a weak memory order. [Log](evidence/pthread-keys-rework/smp-cost.log).

## Next

The list that stood here (test, then propose 0001 alone) is withdrawn. Results of the first patches on m68k and AArch64: [log](evidence/pthread-keys/results-m68k-raspi.log). State of the rework: [ISSUE-0006](../AI_context/issues/ISSUE-0006.md).
