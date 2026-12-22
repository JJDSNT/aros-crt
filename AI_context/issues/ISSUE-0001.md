# ISSUE-0001 — Reproduce retained CRT context on current AROS

Status: closed 2026-12-22. The faults are present in upstream `d02e9b6ff6`, with #2587 and relinked programs; see [R0 results](../../docs/r0-results.md). The original hang was not reproduced.

## Original task

Re-run the original Inference sequence and minimal probe on a pinned current SDK/image with #2587 and freshly linked absolute startup clients. Compare controls with same Shell and separate process; capture program context, refcounts, base pointers, umask, stdio, dependent base binding and diagnostics. Compare archival baseline if available. No forced expunge except as an explicit control.

Done when residual faults and improvements are recorded, reproduction is bounded and evidence is sufficient to decide which root-cause contracts still fail. See [reproduction plan](../../tests/reproducers/README.md).
