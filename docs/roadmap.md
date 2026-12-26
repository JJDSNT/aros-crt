# Roadmap

> **2026-12-26: a [proposal for a revision](roadmap-proposal.md) is before the owner.** Until it is decided, this text stays as it is.

> **Under review since 2026-12-25.** Experiments contradict some premises of these gates, above all the separation of R1 from storage (R2) and pthread values (R5): [assessment](roadmap-assessment.md). The table stays as it is.
>
> **Decision of the project owner, 2026-12-25.** The formal revision waits for the discussion on upstream #2100, which may clarify historical contracts, intentions, alternatives and constraints that we do not know yet. Until then the gates are neither redefined nor reorganised, and **R2 does not start automatically**. Technical reflection, recording new knowledge and conceptual work go on. The revision needs neither the issue to be closed nor full consensus: the owner and we decide together when the discussion has given enough, and then review the gates, their goals, dependencies and acceptance criteria.

The initial objective is an upstream-compatible demonstrated correction of the independent program and resident-library lifetime defects. Gates are evidence-driven; no dates or implementation commitment yet.

| Gate | Scope | Exit criteria | Status |
| --- | --- | --- | --- |
| R0 | Baseline reproduction and upstream refresh | Original pair or available archived evidence; current matched SDK/image; relink #2587 clients; minimal probe, original Inference sequence and negative control; identify residual symptoms | **Closed 2026-12-22** by the owner; [results](r0-results.md) |
| R1 | Execution identity audit | Map DOS activation frames and generated base reuse, nested runs, vfork/exec and other callers; test candidate identity mechanism with zero public ABI surprises; run the isolated [slot restoration experiment](task-storage-restoration.md#proposed-r1-experiment), outside the SDK pairs and the R0 baseline | **Experiment done 2026-12-25**: [results](r1-results.md). Restoration isolates runs, and is not sufficient alone. No solution chosen; the owner decides on the direction |
| R2 | Binding/storage lifecycle | Audit task.resource, offset tables and base restoration; validate old-context late close, nested restoration, slot failure and cleanup | Planned |
| R3 | genmodule candidate | Compare opt-in vs general corrections; qualify resident and ordinary duplicated bases, generated code, backward compatibility; upstream design feedback | Planned |
| R4 | Resident CRT ownership | Demonstrate owner lifetime, safe streams/allocations and effective scope across CRT wrappers; compare service process vs explicit owner context | Planned |
| R5 | pthread/TLS integration | Correct worker transfer, teardown and allocation scope; test synchronization and SMP; review related upstream PRs | Planned |
| R6 | Qualification/upstream delivery | Inference, Mesa/FreeType probes, targeted regression suite, architecture/endian matrix, licensing and small reviewable upstream patches | Planned |
| CXX | C++ life cycle in resident libraries: [analysis](cxx-resident-libraries.md), [ISSUE-0005](../AI_context/issues/ISSUE-0005.md). **Independent front**: does not wait for R1 to R5 and does not block them | The [acceptance list](cxx-resident-libraries.md#acceptance-for-a-future-correction) of the analysis, after its six questions are answered | Independent by the owner's decision, 2026-12-24; not started |

ISSUE-0006 was taken out of R5's order on 2026-12-24 and is being investigated while R1 waits: [pthread keys](pthread-keys.md). The [contracts by layer](crt-contracts.md) (2026-12-25) are input for R1 to R4: they do not choose a layer.

## Input recorded since R0

The [OpenAL findings](openal-findings.md) (2026-12-24) add evidence without changing any gate's status:

| Gate | Input |
| --- | --- |
| R1 | A second, minimal consumer of the R0 defect, 9 of 13 runs, with two controls. A library also needs to know which program calls it: the identity should be readable outside genmodule |
| R2 | The same minimal library is a candidate acceptance test; it is intermittent, so it needs repeated runs |
| R3 | For C++, the analysis points to `libautoinit` rather than to genmodule's generator |
| R4 | The owner-process technique works in a second library; `getenv()` shows that input and returned storage can have different owners |
| R5 | Storage of foreign tasks leaks, and reused keys show old values, and slots keep values after a library is unloaded ([ISSUE-0006](../AI_context/issues/ISSUE-0006.md), [results](pthread-keys.md)) |

R1–R5 are investigation subjects, not predetermined implementation dependencies. Split independent fixes when supported by evidence. R0 may reduce scope after existing upstream changes are applied. Stop at architectural decision points for maintainers/owner review; record accepted/rejected alternatives in ADRs.
