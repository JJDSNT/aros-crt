# Is the roadmap still right?

Date: 2026-12-25. Asked for by the project owner after the R1 campaign. **An assessment.** The [roadmap](roadmap.md) is not changed by it: whether to keep, reorganise or redefine the gates is a joint decision. The gates date from 2026-12-21, before any experiment of ours.

## The premises, then and now

| Premise behind the gates | State | Evidence |
| --- | --- | --- |
| There are two independent contracts: isolation of runs, ownership by resident libraries | **Validated, but incomplete.** They are separate: `Exit()` breaks the first without a library; the foreign flush remains when the first is met. A third is missing: what a slot value means and until when | [R1](r1-results.md), [slot ownership](slot-ownership.md) |
| The core of R1 is a missing **identity** of a program run | **Contradicted.** Isolation was reached without a new identity. What was missing is a **boundary**: something that happens when a run ends | R1 |
| Storage and binding (R2) can follow after identity (R1) | **Contradicted.** The R1 measure is itself a storage operation and creates stale and lost values. It cannot be accepted without R2's questions | errno, `Exit()`, `keys` |
| The correction lies mainly in genmodule (R3) | **Partly contradicted.** genmodule alone (#2904 and the check) improves the late close and closed parents, and no isolation row. It is one user of slots among eight | R1 |
| Resident ownership (R4) is a subject of its own | **Validated** as separate. Its extent is open: we have built nothing for it | foreign flush 30 of 30 with every measure |
| pthread and TLS (R5) come late, as integration | **Contradicted** in its order: lost value tables become a cost of R1. **Open** in its other parts, transfer of workers and teardown | `keys` |
| pthread is the special client of the lower layers | **Too narrow.** errno, malloc, locale and relative bases have the same position | table of consumers |
| Qualification (R6) can come at the end | **Contradicted.** Each important side effect appeared only when measures were combined, or without the usual trigger | R1 |
| Upstream is a stable base | **Contradicted.** Six groups of slot users arrived between August and December 2026, and #2904 while we worked | history |
| R0's matrix measures success | **Insufficient.** R+L+C passes it completely and still has three open faults | R1 |

## The separation of the gates

- **R1 and the storage half of R2 cannot be separated** for acceptance. Whoever ends a run must say what happens to the values it leaves and to the copies that were saved.
- **The binding half of R2 and R3** (late close, closed parents) belong together and can be done independently, in genmodule. Upstream is already there with #2904.
- **R4 remains separate**, with good reason, and is needed whatever is chosen for the run.
- **R5 mixes two things:** values in slots, which belong to the run boundary, and the transfer of workers, for which we have no evidence that it must be a gate.
- **R6** should be a condition of each gate, with the rest (delivery) at the end.

Dependencies that we had not seen: R1 needs the pthread rework and #2904; `Exit()` ties isolation to releasing what is left; the resident library is only one of three ways to leave a base open.

## The exit criteria

Kept: evidence before and after, controls, no surprise in the public ABI. Missing today, from what we learned:

1. a case **without** a resident library in every isolation test;
2. memory lost per run, not only memory held until an expunge;
3. every kind of slot user, not only bases;
4. combinations with the measures that upstream is about to take;
5. an invariant, stated in words, that a passing test stands for.

## Three ways to go on

| | For | Against |
| --- | --- | --- |
| **Preserve** the gates, add the dependencies | continuity | the numbers would suggest an order that does not hold |
| **Reorganise** by contract: (a) the run boundary: R1, storage of R2, slot part of R5; (b) binding of bases: rest of R2, R3; (c) library ownership: R4; qualification in each | follows the causes; matches jonx's three fronts, with a wider (a) | references to R1 to R5 in existing documents need a table |
| **Redefine** now | - | too early: whether a slot value belongs to the task or the run is open, and upstream may answer it |

**We suggest reorganising, after the discussion on #2100**, because its answer can still move the border between (a) and (b). Until then the gates stay as they are, with this text as a correction. **Owner, 2026-12-25:** upstream's contributions are to be considered before the gates are reorganised, but our own investigation and architectural work do not depend on getting an answer. The roadmap is kept, marked as under review. The original table and its premises stay in the history and here.
