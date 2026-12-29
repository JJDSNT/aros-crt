# Is the roadmap still right?

Date: 2026-12-25. Asked for by the project owner after the R1 campaign. **An assessment.** The [roadmap](roadmap-2026-12-26.md) is not changed by it: whether to keep, reorganise or redefine the gates is a joint decision. The gates date from 2026-12-21, before any experiment of ours.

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

Our suggestion was to reorganise after the discussion on #2100, because its answers can still move the border between (a) and (b).

**Decision of the project owner, 2026-12-25:** the formal revision waits for the iterations on #2100; the conditions are in the [roadmap](roadmap-2026-12-26.md). Which of the three ways is taken stays open. Until then the original gates are kept, marked as under review, with this text as a commentary.

## What we already knew and did not use

Added 2026-12-25, after the owner asked why the consequences of deadwood2's line were missing. All of this was in our own documents or in pages that we had cited.

| Known | Since | What we did with it | What it means |
| --- | --- | --- | --- |
| deadwood2's line kept the restoration | 2026-12-22, after the gates were written (2026-12-21) | used as support for our hypothesis; only `runcommand.c` and `task_init.c` were read | nobody asked **who uses the slots there**. The answer, per-opener bases and no per-task bases since 2021, changes the meaning of the observation |
| Per-opener bases as a candidate | 2026-12-21, [architecture](architecture.md), candidate D | judged as an opt-in for single libraries, not as a model for the CRT; left out of the R1 comparison | now alternative I in the [comparison](r1-alternatives.md) |
| Owner context, owner process | 2026-12-21, candidates B and C there; C is in use in Inference | also left out of the comparison | both are forms of its G and belong to the ownership question |
| "Which slots are intended to be inherited, preserved, rebound or restored?" | 2026-12-21, [execution contexts](execution-contexts.md), question 2 | never answered before R1 was planned | this **is** the contract question that R1 led us back to |
| Detaching a base from the slot at the program's end, whatever its open count | 2026-12-25, [contracts](crt-contracts.md#4-alternatives-to-compare) | left out of the comparison | covers normal ends; by reading, not `Exit()`, which skips that code |
| **#1809 was designed on the assumption that the slots are restored** | 2026-12-22, [audit](upstream-audit.md) | listed for later | see below |
| `__exec.c` saves and restores its own C library pointers around `RunCommand()` | 2026-12-22 | noted in the history only | a second place that makes up for the missing guarantee locally |
| #2014 and #2855 add further slot users | 2026-12-22 | "coordinate" | any contract has to cover them |
| #1968 asks for a program identity | 2026-12-22 | "related need" | bears on alternative C |

**#1809 matters most.** In its review Kalamatee described the fault that we later measured: after an inner program ends, the caller's slot is empty. The author answered that task.resource restores the slots around `RunCommand()`. That wrapper is compiled out. In #2514 the same path was discussed as if active, until it was noted that it is not. So the guarantee was **still expected in 2026** by people who write and review this code. Our statement that newer slot users "never ran with the restoration" is true, but incomplete: the malloc context was **designed for it**, while errno and the pthread tables show faults when it returns.

**Why this happened.** We looked for evidence for a hypothesis instead of asking what each source says about the question. The roadmap came before the audit and was not reviewed after it, although ADR 0001 says "reconsider after R0/R1 evidence". The comparison of alternatives was written from the experiments, without going back to our own earlier list.

**Practice from now on.** Before a comparison or a decision: go through the earlier candidates, open questions and audit entries, and state for each whether it is used, rejected with a reason, or open. For another implementation: ask who depends on a mechanism, not only whether it exists.

Not checked again: closed upstream PRs and discussions before August 2026, and the other AROS lines apart from PomAROS and deadwood2's.
