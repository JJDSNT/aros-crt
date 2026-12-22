# Current state — 2026-12-22

**Gate R0, in progress.** Scope is fixed in [docs/scope.md](../docs/scope.md).

- Done: probes, scenarios, controls and analyser; preliminary runs on pair `2026-12-12-37ec9a91d0-image` (without #2587); [upstream audit](../docs/upstream-audit.md); [history and evaluation of task storage restoration](../docs/task-storage-restoration.md).
- The original Inference sequence runs on that pair, with Inference `a0983c6` (no workaround). In one run each, all sequences completed with status 0, while the probe variant showed a later command inheriting the umask of the one before it. A completed run is therefore not evidence of isolation. The original hang has not been reproduced here.
- Pending: candidate SDK pair at `d02e9b6ff6` (building), its qualification, definitive runs on both pairs without heavy builds, the before/after matrix, and confirmation of pool ownership.
- No fix has been implemented. The R1 experiment is described, not run.

Infrastructure notes, separate from the CRT findings:

- The hosted file handler opens files `O_RDWR`; on an overlay the resulting copy-up of files of several MB can stall forever under the 5 ms host timer. `run-guest.sh` takes such files through `R0_UPPER`. Same cause as Passarela BUG-0002.
- The local and published aros-sdk histories have diverged; the published policy is followed.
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
