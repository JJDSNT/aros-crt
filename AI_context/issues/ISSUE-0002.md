# ISSUE-0002 — Program activation identity and binding isolation

Status: open; waits for the community's answer on direction. R0 evidence: reuse by the next command, loss of a parent's base, late close.

Audit DOS/RunCommand, task.resource, genmodule, startup and related wrappers. Identify all uses of task + return-address assumptions, nested activation and deferred close. Compare opt-in and broader alternatives. Validate independent commands and nesting without leaking or corrupting older base references. No ABI or API change accepted yet. Depends on R0 evidence.

2026-12-24: more evidence in the [OpenAL findings](../../docs/openal-findings.md), F1 (minimal consumer of the defect) and F3 (a library that needs the caller's program).

**Result, 2026-12-25: all five predictions below held.** Restoration also has costs that we had not all foreseen: [R1 results](../../docs/r1-results.md). No solution chosen.

## The experiment (as proposed and run on 2026-12-25)

Local only: restore the task storage slots around `RunCommand()`, with the `NewStackSwap()` wrapper left disabled, then repeat R0 and `heir`. Use the libraries of #2904, because a restored slot may name a base that was closed meanwhile. Details and known risks: [task storage restoration](../../docs/task-storage-restoration.md).

| Phenomenon | Prediction |
| --- | --- |
| The next program inherits the base and the umask | gone |
| A parent loses its base after a nested command | gone |
| Memory kept by each later command | gone |
| A late close changes another program's base | stays (R2) |
| A foreign file's buffer is flushed | stays (R4, [ISSUE-0003](ISSUE-0003.md)) |

If one of the first three stays, our model of the isolation fault is wrong and the roadmap is reviewed. If all come out as predicted, isolation and ownership are separated by experiment. Regression checks: `vfork`, `mempool`, the four controls.
