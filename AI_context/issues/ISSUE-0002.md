# ISSUE-0002 — Program activation identity and binding isolation

Status: open; research planned.

Audit DOS/RunCommand, task.resource, genmodule, startup and related wrappers. Identify all uses of task + return-address assumptions, nested activation and deferred close. Compare opt-in and broader alternatives. Validate independent commands and nesting without leaking or corrupting older base references. No ABI or API change accepted yet. Depends on R0 evidence.
