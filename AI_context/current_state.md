# Current state — 2026-12-24

**Gate R0: closed.** Scope is fixed in [docs/scope.md](../docs/scope.md).

- [R0 results](../docs/r0-results.md): the defect is present in upstream `d02e9b6ff6`, with #2587 and relinked programs, and does not come from the hosted file layers.
- [Upstream audit](../docs/upstream-audit.md); [history and evaluation of task storage restoration](../docs/task-storage-restoration.md).
- The new SDK pair `2026-12-22-d02e9b6ff6-gcc10.5` is `current` in aros-sdk since 2026-12-22.
- **R1 is on hold.** The owner consults the AROS community first, on the diagnosis and the direction. No fix has been implemented.

- **New evidence from the OpenAL port**, 2026-12-24: [findings](../docs/openal-findings.md) and [C++ in resident libraries](../docs/cxx-resident-libraries.md). Recorded for the resumption; nothing was implemented. New issues: [ISSUE-0005](issues/ISSUE-0005.md) (C++ life cycle), [ISSUE-0006](issues/ISSUE-0006.md) (pthread storage of foreign tasks).

- **ISSUE-0006 in progress**, 2026-12-24: [pthread keys](../docs/pthread-keys.md). Three faults confirmed, one of them a crash after a library is reloaded; two candidate patches tested on hosted x86_64. Nothing submitted.
- **R1:** a comment for upstream #2100 is drafted, not published. It is only on the owner's machine, in `.work/drafts/issue-2100-comment.md`, because it paraphrases private messages.
- **ISSUE-0005 (C++)** is an independent front in the roadmap, not started.
- Upstream PR #2904 (2026-12-24) changes the per-task base code of genmodule: see the [audit](../docs/upstream-audit.md#update-2026-12-24).

## Resuming

The owner plans to continue with this project next. Suggested reading: [roadmap](../docs/roadmap.md), [OpenAL findings](../docs/openal-findings.md), [C++ in resident libraries](../docs/cxx-resident-libraries.md). Decisions that are open:

1. Whether R1 starts, which depended on the community's answer.
2. Whether and when to publish the #2100 comment, and the consent of the PomAROS developer it cites.
3. Whether to propose pthread patch 0001 upstream after its remaining tests.

First experiments, if approved: the C++ reproducer on another GCC version and architecture; the six questions in the C++ analysis; the retained-library case with the base that fails traced. The OpenAL port keeps its own copies of the workarounds and can serve as a regression reference ([its resume point](https://github.com/JJDSNT/aros-openal/blob/claude/openal-1.24.3/docs/resume.md)).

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
