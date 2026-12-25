# Slot numbers of task.resource that are used again

Investigation of [ISSUE-0007](../AI_context/issues/ISSUE-0007.md), 2026-12-24, split from the [pthread keys](pthread-keys.md): what the reuse of slot numbers means for users other than libpthread. No change is proposed as a patch.

Source: upstream `8ccf1f6826`. Runs: hosted x86_64 with one CPU, unmodified system libraries of pair `2026-12-22-d02e9b6ff6-gcc10.5`; the same on 8 CPUs with the project owner's SMP port of the hosted kernel, which is not upstream and counts as supporting evidence only. [Reproducer](../tests/reproducers/task-slots/README.md), [log](evidence/task-slots/results.log).

## Behaviour

`FreeTaskStorageSlot()` puts the number at the head of a free list and touches no task. `AllocTaskStorageSlot()` takes the head. So the number freed last is handed out next, and each task that used it still has the old value there. `GetTaskStorageSlot()` documents "NULL if the slot was never used", and its users read NULL as "this task has nothing yet".

Observed on both kernels, on upstream's AArch64 SMP system in QEMU and on m68k: a number is given back and allocated again; it reads the old value in the task that freed it and in another task (`contract`).

## Observed consequences

| # | Case | Result | Control |
| --- | --- | --- | --- |
| T1 | A task called `pthread_self()` in a library with unchanged libpthread. That library is expunged, `bz2.library` is loaded and gets the number, the task opens it | **the guest crashes in the `OpenLib` that genmodule generated for `bz2.library`**, one CPU and SMP port | number arranged for the other slot of `bz2.library`: no crash. With pthread patch 0002: no crash, the identifier is in no slot |
| T2 | An integer is left in the slots that `bz2`, `lzma` or `zstd.library` then get | the same crash | slots cleared first: no crash. `expat.library`, without per-task bases: no crash |
| T3 | The same with a library that has libpthread, unchanged **or patched** | crash in `pthread_getspecific()` | slots cleared first: no crash |
| T4 | Load and expunge `bz2` or `z1.library` | **one slot number used up each time** (20 of 20) | `expat.library`: 0 |
| T5 | Run a program linked with the relbase C libraries | **one slot number used up each run** (5 of 5) | the same program with the ordinary libraries: 0 |

On AArch64 SMP and m68k, `contract` gives the same, T4 too (10 of 10 with `bz2.library`), and T5 on m68k (5 of 5). T1 did **not** crash there. H: the identifier, a small number, is a readable address on these systems; the wrong value is used all the same.

In T1 the value is what libpthread really leaves. Only which number `bz2.library` gets was arranged, by holding the other free ones; how often this happens in normal use was not measured. In T2 and T3 the value was planted too.

T1 connects two components that have nothing to do with each other: the faulty value is libpthread's, the crash is in a compression library.

T4 and T5 matter because each task's array is as long as the highest number it uses.

## Users of slots

By reading, except where a case above is named. "Value checked" means: before it is used, against something that another user's value would not pass.

| User | Number given back | Value checked | Exposure |
| --- | --- | --- | --- |
| genmodule, per-task base (`posixc`, `bz2`, `lzma`, `z1`, `png`, `zstd` and others) | at expunge | **after dereferencing it**: `dupbase->task`, then the name | T1, T2. Also through the parent's slot |
| genmodule, `__GM_BaseSlot` (per-opener and per-task libraries) | never | not needed | T4 |
| `compiler/startup/relbases.c` | never | no | T5; receives other users' values |
| stdc, `errno` of a thread | at expunge | no | would write `errno` to an old address |
| stdc, locale of a thread | at expunge | partly | stdc's `uselocale()` value used as it is |
| stdc, `malloc()` pool | at expunge | against the list of live pools | low |
| posixc, base of a worker | at expunge | set by the worker before use | low |
| libpthread | at exit | no | T3; [ISSUE-0006](../AI_context/issues/ISSUE-0006.md) |

stdc and posixc are in use nearly all the time, so their expunge is rare. The per-task compression and image libraries are the realistic case.

The comment in genmodule shows that the hazard is known: it names "a dup of an earlier incarnation of this library that got the same slot id". The check covers that case while the old memory is readable, but it reads through the pointer first, so it does not cover a value that is no pointer. A second gap, a closed base that stays recorded as the parent, is [ISSUE-0008](../AI_context/issues/ISSUE-0008.md). Open PR [#2904](https://github.com/aros-development-team/AROS/pull/2904) compares the address with a list of known bases. By reading, that would prevent T1 and T2 in genmodule's code; not run, and T3 to T5 stay.

## Where to correct it

| Option | Covers | Cost and risk |
| --- | --- | --- |
| A. `FreeTaskStorageSlot()` clears the slot in every task and in saved copies | all users, T1 to T3 | walks all tasks. Needs a rule against `SetTaskStorageSlot()` of another task, which copies its array when it grows; a race on SMP as the code is now |
| B. A generation for each number, stored with the value | all users, T1 to T3, no walk | larger arrays and one more comparison per read; the format of saved copies changes |
| C. Each user validates its value | that user | genmodule by #2904; every new user must remember |
| D. Numbers are given back only when no task holds a value | that user | what the superseded pthread patch 0002 did; uses up numbers. The rework uses no slot |
| E. Generated code and `relbases.c` give their numbers back | T4, T5 | **makes the reuse more frequent: only after A or B** |

Recommendation: discuss A or B with upstream as the contract question "does a new slot number read NULL in all tasks?". The answer decides whether E is safe. C is useful in any case and is under way for genmodule.

## Limitations

- m68k and AArch64: T1, T4, T5 and `contract` only (T5 not on AArch64).
- `errno`, locale, `malloc()` and worker slots: read, not demonstrated.
- The effect of `RunCommand()` keeping a shell's values between commands ([R1](task-storage-restoration.md)) was not combined with these cases.
