# ISSUE-0002 — Program activation identity and binding isolation

Status: open; waits for the community's answer on direction. R0 evidence: reuse by the next command, loss of a parent's base, late close.

Audit DOS/RunCommand, task.resource, genmodule, startup and related wrappers. Identify all uses of task + return-address assumptions, nested activation and deferred close. Compare opt-in and broader alternatives. Validate independent commands and nesting without leaking or corrupting older base references. No ABI or API change accepted yet. Depends on R0 evidence.

2026-12-24: more evidence in the [OpenAL findings](../../docs/openal-findings.md), F1 (minimal consumer of the defect) and F3 (a library that needs the caller's program).
