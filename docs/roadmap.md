# Roadmap

The initial objective is an upstream-compatible demonstrated correction of the independent program and resident-library lifetime defects. Gates are evidence-driven; no dates or implementation commitment yet.

| Gate | Scope | Exit criteria | Status |
| --- | --- | --- | --- |
| R0 | Baseline reproduction and upstream refresh | Original pair or available archived evidence; current matched SDK/image; relink #2587 clients; minimal probe, original Inference sequence and negative control; identify residual symptoms | **Closed 2026-12-22** by the owner; [results](r0-results.md) |
| R1 | Execution identity audit | Map DOS activation frames and generated base reuse, nested runs, vfork/exec and other callers; test candidate identity mechanism with zero public ABI surprises; run the isolated [slot restoration experiment](task-storage-restoration.md#proposed-r1-experiment), outside the SDK pairs and the R0 baseline | On hold: the AROS community is consulted first |
| R2 | Binding/storage lifecycle | Audit task.resource, offset tables and base restoration; validate old-context late close, nested restoration, slot failure and cleanup | Planned |
| R3 | genmodule candidate | Compare opt-in vs general corrections; qualify resident and ordinary duplicated bases, generated code, backward compatibility; upstream design feedback | Planned |
| R4 | Resident CRT ownership | Demonstrate owner lifetime, safe streams/allocations and effective scope across CRT wrappers; compare service process vs explicit owner context | Planned |
| R5 | pthread/TLS integration | Correct worker transfer, teardown and allocation scope; test synchronization and SMP; review related upstream PRs | Planned |
| R6 | Qualification/upstream delivery | Inference, Mesa/FreeType probes, targeted regression suite, architecture/endian matrix, licensing and small reviewable upstream patches | Planned |

R1–R5 are investigation subjects, not predetermined implementation dependencies. Split independent fixes when supported by evidence. R0 may reduce scope after existing upstream changes are applied. Stop at architectural decision points for maintainers/owner review; record accepted/rejected alternatives in ADRs.
