# Current state — 2026-12-25

**Gate R0: closed.** Scope is fixed in [docs/scope.md](../docs/scope.md).

- [R0 results](../docs/r0-results.md): the defect is present in upstream `d02e9b6ff6`, with #2587 and relinked programs, and does not come from the hosted file layers.
- [Upstream audit](../docs/upstream-audit.md); [history and evaluation of task storage restoration](../docs/task-storage-restoration.md).
- The new SDK pair `2026-12-22-d02e9b6ff6-gcc10.5` is `current` in aros-sdk since 2026-12-22.
- **R1 is on hold.** The owner consults the AROS community first, on the diagnosis and the direction. No fix has been implemented.

- **New evidence from the OpenAL port**, 2026-12-24: [findings](../docs/openal-findings.md) and [C++ in resident libraries](../docs/cxx-resident-libraries.md). Recorded for the resumption; nothing was implemented. New issues: [ISSUE-0005](issues/ISSUE-0005.md) (C++ life cycle), [ISSUE-0006](issues/ISSUE-0006.md) (pthread storage of foreign tasks).

- **ISSUE-0006 in progress**, 2026-12-25: the first patches are superseded by a [rework](issues/ISSUE-0006.md), experimental and not qualified. The order of submission is suspended; no pull request is authorized.
- **[Contracts by layer](../docs/crt-contracts.md)**, 2026-12-25: what Exec, task.resource, genmodule, pthread, posixc and dos.library each guarantee, assume or lack. No layer is chosen yet. Retention became more harmful with upstream `5e0716c030`: a retained base now flushes foreign files and gives wrong permissions to other programs' files.
- **New:** [ISSUE-0007](issues/ISSUE-0007.md) (reused storage slots), [ISSUE-0008](issues/ISSUE-0008.md) (stale parent base; #2904 confirmed on m68k), [ISSUE-0009](issues/ISSUE-0009.md) (two handlers for one device; explains `fd_concurrent` on AArch64).
- **R1:** a comment for upstream #2100 is [drafted](../docs/community/issue-2100-comment-draft.md), not published; it needs the owner's authorization. It takes up the [assessment by jonx of PomAROS](../docs/community/jonx-pomaros-2026-12-24.md), who agrees with the direction and recommends starting with `RunCommand()`.
- **ISSUE-0005 (C++)** is an independent front in the roadmap, not started.
- Upstream PR #2904 (2026-12-24) changes the per-task base code of genmodule: see the [audit](../docs/upstream-audit.md#update-2026-12-24).

## Resuming

Start with the [register](register.md): every item with its maturity. Then the [roadmap](../docs/roadmap.md) and [ISSUE-0002](issues/ISSUE-0002.md).

**Assessment, 2026-12-25.** The findings since R0 reinforce the original diagnosis and complete it: isolation between programs and ownership by resident libraries are two contracts. None of the recent work has improved a row of the R0 matrix yet. The pthread, slot and DOS handler faults are real but do not cause the retention.

Proposed to the owner, **not decided**:

1. Close the pthread front with two bounded measurements (m68k sample, SMP cost).
2. Suspend ISSUE-0005, 0007 and 0009 with their evidence.
3. Resume R1 with the local experiment in ISSUE-0002, without waiting for the community for that part.
4. Rules for a new finding: it enters the critical path only if it blocks the correction, invalidates its validation or changes the choice between alternatives; prediction, refutation and limit are written before the experiments; a fault shown to lie outside a patch, and not made worse by it, stops blocking it; at each gate, ask which row of the R0 matrix improved.

The owner's guidance behind this (2026-12-25): relate each finding causally to the original problems; do not assume every fault must be corrected now; define when an investigation ends; keep independent problems resumable; review regularly whether the work approaches the original goal.

Working data on the owner's machine, not needed to read the results: `.work/pthread-keys` (source branches, builds, full guest logs), `.work/wt-x64-5e07` and `b-x64-5e07` (C libraries of `5e0716c030`; the full build was stopped in Mesa), `.work/wt-m68k-2904` and `b-m68k-2904`.

Infrastructure notes, separate from the CRT findings:

- Hosted guests stall on large files in an overlay: [ISSUE-0004](issues/ISSUE-0004.md).
- AROS `configure` rewrites `crosstools/x86_64-aros-uname` inside a pair it is configured against.

## Earlier state, 2026-12-21


Project initialized with source-based diagnosis and upstream references. No upstream changes or implementation, build, or runtime qualification performed in this repository.

Original failure documented in [Inference ISSUE-0029](https://github.com/JJDSNT/aros-inference/blob/e2-model-query/AI_context/issues/ISSUE-0029.md). Independent upstream reports #1699 and #2100 support the mechanism. #2587 merged after the original test pair: first retest priority, not evidence of full resolution.

Next: R0, reproduce on current paired SDK/image and freshly linked clients; compare original behavior, capture identities and resource ownership; update issue evidence. Owner's direction is root-cause correction upstream rather than a competing CRT. Exact architecture remains open.

Open investigation items:
- [ISSUE-0001](issues/ISSUE-0001.md): baseline and residual fault.
- [ISSUE-0002](issues/ISSUE-0002.md): program execution identity and bindings.
- [ISSUE-0003](issues/ISSUE-0003.md): resident CRT ownership and workers.

Use [roadmap](../docs/roadmap.md) as gate tracker.
