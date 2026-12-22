# ADR 0001 — Investigate upstream CRT ownership before selecting implementation

Status: Proposed working approach, 2026-12-21.

Context: Inference and multiple independently reported resident modules exhibit state retention across client commands. Existing upstream fixes mitigate specific cases (norootrellibs, binding restoration, storage lifetime), but are not established as a universal remedy.

Direction: reproduce on current CRT, map ownership and context contracts, then compare minimal isolation changes with explicit resident ownership and process-based isolation. Preserve compatibility and propose targeted upstream contributions. No replacement CRT, broad rewrite, fixed ABI, private library API or new runtime context contract is approved by this ADR.

Reconsider after R0/R1 evidence and upstream review.
