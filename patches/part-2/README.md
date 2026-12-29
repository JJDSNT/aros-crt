# Part 2 of stage 4C: whose memory, and when it goes

*In work.* On top of [part 1](../part-1). **In no base, and not for upstream, without the owner's authorization.**

| | | State |
| --- | --- | --- |
| `0001` | `stdc`: a block names the memory it came from; the memory belongs to an owner, not to a task and an address. `task.resource`: a context says what kind of owner it has. `posixc`: threads need no arrangement any more | step 1. [Own tests right on three targets](../../docs/part-2-results.md), **but not qualified:** regression F79, to be ended by step 4 |
| `0002` | one `stdc` and one `stdcio` for each owner and task. genmodule: option `ownerbase` | step 2, [as predicted on three targets](../../docs/part-2-results.md#results-of-step-2) |
| `0003` | genmodule, `posixc`: an opening that fails gives back what it took (F80) | step 2; libraries have to be linked again |
| `0004` | `task.resource`, `lddemon`, `dos`, `stdc`, `posixc`, `stdcio`: libraries that the startup code opened are closed when a program leaves by `Exit()` (F72-a) | step 3, [results](../../docs/part-2-results.md#results-of-step-3); not everything of the startup code comes back (F81 to F83) |
| `0005` | `task.resource`, `lddemon`, `stdc`: what a library hands out is held by all who opened it, and goes with the last of them or with the last block (F79) | step 4, closed 2026-12-28 with [one open nonconformity](../../docs/closing-step-4.md), branch only: [results](../../docs/part-2-results.md#red-and-what-the-unchanged-system-does); open: a block handed on to a program that never opened the library, and F85 |

Tests: [`tests/part-2`](../../tests/part-2).

`experiment-before-1809.diff`: no candidate. A control: `stdc.library` of `5e0716c030` with the `malloc()` pools of before #1809 ([use](../../docs/handed-on-contracts.md#results)).

`0006-who-cannot-be-noted-still-holds.patch`: completes `0005`: F87, and our call out of the opening window. State: *experimental*, on the branch of step 4 only ([result](../../docs/handed-on-contracts.md#4-missing-memory-the-hypothesis-holds-a-defect-of-step-4-f87)).

`0007-a-loaded-library-keeps-one-memory.patch`: rule Q, [approved for this branch only](../../docs/contract-decisions.md#2026-12-28-rule-q-on-the-experimental-branch-first-the-convergence). Ends F98; [results](../../docs/closing-the-crt.md#rule-q-run). *H9 is not met, several CPUs are not shown.*

[`experiments/`](experiments): test builds of step 5, no candidates.
