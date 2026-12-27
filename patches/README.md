# Candidate patches

Experiments, stored to be reproducible. **None is accepted**, one is qualified for a single target, none is submitted upstream, and none is submitted without the owner's explicit authorization. Overview: [register](../AI_context/register.md).

| Patch | Base | Subject | State |
| --- | --- | --- | --- |
| [pthread-keys/0001](pthread-keys/0001-key-generation.patch) | upstream `8ccf1f6826` | a new key does not show an old key's values | superseded: doubles the memory of every value table |
| [pthread-keys/0002](pthread-keys/0002-foreign-task-records.patch) ([after 0001](pthread-keys/0002-after-0001.patch)) | upstream `8ccf1f6826`, or 0001 | records of foreign tasks end with the task or the library | superseded: uses up one slot number per load of the library, and a slow destructor holds up `RemTask()` of other tasks (1980 ms measured) |
| [rework/0001](pthread-keys/rework/0001-foreign-task-list.patch) | upstream `8ccf1f6826`, also applies to `5e0716c030` | records of foreign tasks in a list of libpthread's own, no storage slot | experimental, qualification not finished |
| [rework/0002](pthread-keys/rework/0002-clear-on-create.patch) | rework/0001 | creating a key clears its values in all tasks, tables do not grow | experimental, qualification not finished |
| [posixc-close-race](posixc-close-race.patch) | posixc 0.57 of upstream `a6367f8b2c` | a number that is closed while another thread copies it: `close()`, `closedir()`, `dup()`, `dup2()`, `fcntl()`, `vfork()` | **qualified on hosted x86_64 with one CPU only**; not on other targets or SMP, not accepted. [Results and limits](../docs/qualification-6.md#the-repair-of-close) |

Rationale, results and limitations: [pthread keys](../docs/pthread-keys.md) for the superseded patches, [ISSUE-0006](../AI_context/issues/ISSUE-0006.md) for the rework. The patches change libpthread and stay under its license, stated at the top of `compiler/pthread/pthread.c`.

**`lddemon-deadlock/`**: F64, two libraries loaded at the same time can stop all loading, for `5e0716c030`, alone and on top of part 1. Candidate, qualification not finished: [README](lddemon-deadlock/README.md).

**`libpthread/`**: threads that a library makes, F54 and F55, for `5e0716c030`. Candidates: [README](libpthread/README.md).

## r1: experiment, not a proposed solution

| Patch | Applies to | State |
| --- | --- | --- |
| [r1/0001](r1/0001-runcommand-restore-slots.patch) | upstream `5e0716c030` | ends contamination between programs; **has regressions of its own** (errno in foreign memory after an expunge, more memory lost at `Exit()` and in libraries with libpthread). Reads a private field of the task |
| [r1/0002](r1/0002-closelib-late-close-check.patch) | the same plus PR #2904 | corrects the late close in the cases tested |

Results: [R1](../docs/r1-results.md).

**`prototype-r/`**: steps of the [experiment R.1](../docs/prototype-r.md), applied on `5e07+close1` by [`recipes.tsv`](../tests/qualification/recipes.tsv). Experimental; no candidate for upstream.

**`m68k-supervisor-stack/`**: the open upstream pull request #2632 by WDrijver, not ours, unchanged, kept to be tested (F67): [README](m68k-supervisor-stack/README.md).
