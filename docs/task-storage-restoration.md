# Task storage restoration around RunCommand()

> The experiment proposed here was run on 2026-12-25: [results](r1-results.md). The predictions in "Relation to the R0 defects" held. The risks "slots that own memory" and "saved copy naming a freed base" are real, and there are two more: errno and `Exit()`.

> **Continued on 2026-12-28:** [what the history teaches](task-storage-history.md), with the origin of F25 and the limits of the time.

Date: 2026-12-22. Source read at upstream master `d02e9b6ff6`. Nothing here was built or run: every statement about the effect of restoring the mechanism is a prediction for R1. Each section separates verified facts, hypotheses and open questions.

## Summary

- From 2012 to 2023 `RunCommand()` saved the task's storage slots before a command and put them back afterwards. The stated purpose was "to clean up after the child command has finished".
- In 2023 that code was removed from `RunCommand()`. Its replacement, a `NewStackSwap()` wrapper in task.resource, was added in the same commit inside `#if (0)`. It has never been active upstream.
- The reuse check in genmodule (`task` + `pr_ReturnAddr`) was written as half of a pair. It separates commands that are active at the same time. Separating commands that follow each other needed the slots to be put back.
- Restoring that half is the smallest known candidate for the isolation defects seen in R0. It would not fix late close, or give a resident library a runtime of its own.

## History (verified)

| Date | Change | What it established |
| --- | --- | --- |
| 2003-09-13 | [88cba43e74](https://github.com/aros-development-team/AROS/commit/88cba43e74) | arosc compares `pr_ReturnAddr` to decide whether a program needs new private data |
| 2008-09-07 | [2389705097](https://github.com/aros-development-team/AROS/commit/2389705097) | genmodule uses the same key, for programs that run in their caller's task |
| 2011-10-28 | [7fc8d77a02](https://github.com/aros-development-team/AROS/commit/7fc8d77a02), [1986205a86](https://github.com/aros-development-team/AROS/commit/1986205a86) | task storage slots; per-task bases move into them |
| 2012-02-04 | [b3614c029a](https://github.com/aros-development-team/AROS/commit/b3614c029a) | the motivating bug: `__exec_do()` runs the child with `RunCommand()` in the parent's task, the child overwrites the slot with its own base, and the parent then calls `_exit()` through a program that has ended |
| 2012-02-05 | [4ff74111c3](https://github.com/aros-development-team/AROS/commit/4ff74111c3), [c8079094cf](https://github.com/aros-development-team/AROS/commit/c8079094cf) | `SaveTaskStorage()` / `RestoreTaskStorage()`, called by `RunCommand()` |
| 2012-02-05 | [fc55136bca](https://github.com/aros-development-team/AROS/commit/fc55136bca) | `CloseLib` also puts back the previous base, for parent and child of a `RunCommand()` |
| 2012-02-11 | [6c4e147852](https://github.com/aros-development-team/AROS/commit/6c4e147852) | restore no longer copies ETask data, which had corrupted memory |
| 2012-07-16 to 20 | [a8b38b3e3f](https://github.com/aros-development-team/AROS/commit/a8b38b3e3f) | slots move to an array owned by the ETask, so restore can swap the array |
| 2014-08-01 | [850b898fba](https://github.com/aros-development-team/AROS/commit/850b898fba), [31d7fa9efb](https://github.com/aros-development-team/AROS/commit/31d7fa9efb) | child tasks stop inheriting copies; the parent's base is read explicitly |
| 2023-05-01 | [09c971dcac](https://github.com/aros-development-team/AROS/commit/09c971dcac) | slots move from Exec to task.resource; the calls leave `RunCommand()`; the wrapper is added disabled |
| 2026-10-25 | [#1809](https://github.com/aros-development-team/AROS/pull/1809) | the malloc pool uses the same key, and its design assumes the wrapper is active |
| 2026-12-10 | [#2514](https://github.com/aros-development-team/AROS/pull/2514) | saved copies belong to the task and are freed with it; notes that the wrapper is compiled out |

## The contract the mechanism provided

From the 2012 code and commit messages:

1. Whatever a command stores in the slots ends with the command.
2. The caller finds its own slots as it left them.
3. While a command runs it still sees its caller's values, because the slots are copied and not cleared. That is why the `pr_ReturnAddr` comparison is needed as well.

`pr_ReturnAddr` is the address of a `StackState` on the stack `RunCommand()` allocates ([exit.c](https://github.com/aros-development-team/AROS/blob/d02e9b6ff6/rom/dos/exit.c)). Two active commands cannot have the same one. Two consecutive commands can, whenever the allocator returns the same block. So the key is sound for nesting and unsound for sequence, and point 1 covered sequence.

Not provided, even in 2012: protection against a base closed after its program ended, or independent streams and memory for a resident library.

## Why it was disabled in 2023

**Verified.** The commit message gives no reason. The code carries no comment on the `#if (0)`. A search of upstream issues and PRs for `NewStackSwap`, `SaveTaskStorage` and `RestoreTaskStorage` found no discussion of it. The wrapper's comment says "Called from DOS:RunCommand", so it was meant to take over that job.

**Verified.** Later discussion treats it as active. In #1809 the author answers a review objection by citing the wrapper. In #2514 Kalamatee, who also wrote the 2023 commit, asks about a task removed "inside NewStackSwap()" between save and restore; metaneutrons replies that nothing reaches that path today.

**Hypothesis: unfinished migration.** The loss of the guarantee looks unintended. Only the 2023 author can confirm it.

**Hypothesis: the wrapper was the wrong place.** `NewStackSwap()` has other callers, where discarding slot changes would be wrong:

| Caller | Effect of wrapping it |
| --- | --- |
| `pthread_create()` with a caller-supplied stack | values the thread stores are lost before its leave hooks run |
| library init on a larger stack (openurl, the Zune classes; codesets in 2023) | bases opened by the init disappear from the slots while the library keeps them open |
| program startup with `__stack` ([#2150](https://github.com/aros-development-team/AROS/pull/2150), 2026) | slot changes made by the program are undone inside the same program |

It would also miss 68k programs run by m68kemu, which do not go through `NewStackSwap()` ([#1876](https://github.com/aros-development-team/AROS/pull/1876)). `RunCommand()` is where a command begins and ends.

**Supporting evidence.** The separately maintained [deadwood2/AROS](https://github.com/deadwood2/AROS) took the 2023 change on the same day ("Elements of: Move the AROS specific Task storage slot handling…") with the wrapper also disabled, but kept the save and restore in [`RunCommand()`](https://github.com/deadwood2/AROS/blob/master/rom/dos/runcommand.c). It is still there on `master`, `alt-abiv0` and `alt-runtime`. The mechanism therefore still ships in a maintained line. This does not show that it works with upstream's 2026 CRT.

**That line has a different ownership model (read 2026-12-25, not run).** In December 2021 it replaced stdc, stdcio and posixc by one `crt.library` with `peropenerbase`: each opener, program or library, gets a base of its own. [51b2569111](https://github.com/deadwood2/AROS/commit/51b2569111) then removed `pertaskbase` from genmodule, because "the task's code needs to open it and manage it explicitly rather" than rely "on a correct libbase being stored in task memory slot". The slot of `crt.library` holds only a program's own context (`atexit()` and the like), which the program creates and deletes. An experimental interface of 2023 ([7e33c68df6](https://github.com/deadwood2/AROS/commit/7e33c68df6)) lets a program share its base with a library explicitly. The author gave the reasons on #2100 on 2026-12-25: [discussion](community/issue-2100-discussion.md).

## #1809, #2514 and the wrapper

- **#1809 depends on it functionally, not at build time.** It never calls the save or restore functions. Its answer to review point 2 ("RunCommand() path zeroes the caller's slot") is that the wrapper returns the caller's slot. With the wrapper disabled that answer does not hold, and the objection stands from reading the source: a nested command's last close leaves the slot at 0, and the caller's next stdc base, or a worker inheriting from it, gets a separate pool. The test cited in the PR runs the program from a vfork child, which is a different task, so by its description it does not cover this case. Not reproduced here.
- **#2514 does not depend on it.** It repairs the two functions for any caller and removes one obstacle to using them: a task removed during a command no longer leaks the copy.
- **Active path today:** Shell → `RunCommand()` → Exec's `NewStackSwap()` → `CallEntry()`. `RunCommand()` puts back `pr_ReturnAddr` and `pr_Arguments`, not the slots. No code in the tree reaches `SaveTaskStorage()` except the disabled wrapper.
- `__exec.c` saves and restores its stdc and stdcio pointers around `RunCommand()` ([966097d4c0](https://github.com/aros-development-team/AROS/commit/966097d4c0), 2026-08-31), because the hosted program "rewires and then tears down the per-task base pointers". That compensates locally for part of what the general mechanism did.

## Relation to the R0 defects

The cause chain has three links, each necessary: a resident library keeps a base open; the slot still names that base after the command ends; the next command matches the key. Restoring the slots removes the second link. The predictions follow from the source and are what the R1 experiment has to test.

| R0 phenomenon | Prediction with slots restored in `RunCommand()` | Reason |
| --- | --- | --- |
| Next command receives an ended program's base (umask, streams, bindings) | fixed | the slot no longer names it |
| Parent loses its base after a nested command | fixed | the parent's slots come back |
| Retained memory grows with each command | growth stops; the first program's share stays until expunge | later commands get their own pool; the retained base still holds the first one |
| Late close invalidates the running command's base | **not fixed** | `CloseLib` writes `oldpertaskbase` into the current slot whenever the task matches |
| The library itself uses its first client's streams, descriptors and pool ([#1699](https://github.com/aros-development-team/AROS/issues/1699)) | **not fixed** | the library still owns that base |

The last two rows need separate changes. This matches the two contracts in [root-cause analysis](root-cause-analysis.md): restoration concerns isolation, not resident ownership.

## Compatibility with later changes

| Area | Assessment |
| --- | --- |
| Failure of `SaveTaskStorage()` | It returns NULL both for "no slots yet" and "no memory", and `RestoreTaskStorage(NULL)` clears the slots. After a failed allocation the caller would lose all its slots. Must be resolved first. Verified in source; the ambiguity already existed in 2012–2023. *More exactly (2026-12-28): it clears since a8b38b3e3f, 2012-07-20; before that a NULL was ignored.* |
| Slots that own memory | A slot has no destructor. libpthread allocates a value table for a task that is not a pthread and stores only its address in a slot. A resident library with its own libpthread would leave one table behind per command. Today the table is found again. The other slot users need the same audit. |
| Saved copy naming a freed base | If a command expunges a library whose base is in the caller's saved slots, the restored slot is stale. genmodule's check ([f83161c21e](https://github.com/aros-development-team/AROS/commit/f83161c21e)) reads the freed base to detect that. #1809 checks its list instead and is safe. |
| Slot freed and handed out again during a command | The restored value would belong to the previous user of that slot. |
| Parent lookup by child tasks | A child that outlives its command would read the caller's slots after the restore. |
| SMP | Since #2514 both functions use the task's slot lock. Not tested here. |
| Program removed or leaving through `Exit()` | `Exit()` returns through `CallEntry()`, so the restore runs. Removal is covered by #2514. |

## Evaluation

Restoration in `RunCommand()` is a strong candidate for the isolation half. It reuses existing private functions, changes no public structure or vector, applies to every program and library, and returns to the original design. It needs no new identity concept if the predictions hold. Enabling the `NewStackSwap()` wrapper as written is not recommended.

It is not a complete structural fix. Late close needs its own correction in the generated `CloseLib`, and resident ownership remains the subject of R4. No decision is made here.

## Proposed R1 experiment

Isolated reactivation, in a private build. It must not enter the candidate SDK pair or change the R0 baseline.

1. Start from the R0 "after" revision, with only `RunCommand()` changed to save and restore the slots. The wrapper stays disabled.
2. Run the R0 scenarios unmodified, with the same probes and analyser. Compare against the predictions above, including the two rows expected to stay failing.
3. Add cases for the risks: failed save, nested commands three deep, a non-CRT caller, a resident library with libpthread over many commands, expunge during a command, `Exit()`, and task removal during a command.
4. Test #1809's nested pool case before and after.
5. As a contrast, build a variant with the wrapper enabled instead, to test the placement hypothesis.
6. Repeat on SMP and on a second architecture before drawing general conclusions.

The idea is refuted as an isolation fix if any isolation row still fails, or if a risk case regresses without a contained correction.

## Open questions

1. Why was the wrapper disabled, and was removing the calls from `RunCommand()` intended? For Kalamatee; not asked yet.
2. Does #1809's nested pool problem occur in practice?
3. Which slot users keep memory that only the slot refers to?
4. Programs linked with the relative linklibs open posixc in [relbases.c](https://github.com/aros-development-team/AROS/blob/d02e9b6ff6/compiler/startup/relbases.c), and that file contains no matching close. If nothing else closes it, such a program would leave its own base behind with no resident library involved.
