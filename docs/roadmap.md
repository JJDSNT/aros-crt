# Roadmap

**In force since 2026-12-26, by the owner's decision.** It replaces the [roadmap of 2026-12-21](roadmap-2026-12-21.md) with its gates R0 to R6, which is kept unchanged; [where each of its responsibilities went](#what-becomes-of-the-old-gates). A stage that is described here is not thereby authorized. Basis: [coverage review](coverage-review.md), [roadmap assessment](roadmap-assessment.md), five qualification reports.

## Why the old gates do not fit

They were drawn before any experiment and order the work by *mechanism*: identity, storage, genmodule, ownership, pthread. The [assessment](roadmap-assessment.md) showed that these cannot be separated, and that qualification at the end comes too late. The new stages follow **what is known and decided**, and name no mechanism.

The discussion on #2100 no longer holds up our internal work (owner, 2026-12-26). Its answers can still enter at stage 2. **This authorizes no action towards upstream.**

## Stages

| | Goal | Begins when | **Done when** | Does not decide |
| --- | --- | --- | --- | --- |
| **0** First set | T01 to T19 | - | **done**, 2026-12-26, with recorded gaps | whether that is enough |
| **1** Complementary round | T20 to T27, baseline B1; design ([T20 to T27](complementary-test-set.md)), tests and controls read by an independent reviewer *before* the first run of a subject | **done, 2026-12-26** ([results](qualification-6.md)); accepted; four gaps [accepted provisionally](../AI_context/findings.md#gaps-accepted-provisionally) | the four [criteria of sufficiency](coverage-review.md#7-when-it-is-enough) hold. **One round only** | |
| **2** Proposals on paper | one sheet for each line; no implementation | **sheets done, 2026-12-26** ([proposals](proposals.md)); the owner chose the smallest form of R first, M stays an alternative, O a reference | each sheet has the six entries below; predictions for *every* test are published; owner has chosen which are tried | the solution |
| **3** Experiments | the smallest prototype of each chosen line | 1 done, sheet accepted. **[Design of R.1 with predictions](prototype-r.md) done; done, [results](prototype-r-results.md), 2026-12-26; owner lets it go on: suite 2.4, then [M.1](prototype-m.md), done, [results](prototype-m-results.md)**; M.2 done, 2026-12-26: [results](prototype-m2-results.md), [maturity](prototype-m2-maturity.md). **Accepted; M is the provisional direction** | whole set run on each, compared with its own predictions; causes of each failure sorted into *the line* or *this implementation*; owner has chosen a direction, or none | acceptance |
| **4** Development | M, the chosen direction, x86_64, one CPU. [Parts and their state](#stage-4-in-parts) | 3 decided: **yes, [M confirmed](contract-decisions.md#2026-12-27-m-confirmed-as-the-direction)** | **Green:** every mandatory scenario of the catalogue that applies is shown, no regression against B1, *during* gaps closed, each open point accepted by name | other targets |
| **5** Targets and existing software | SMP, m68k, AArch64; real programs | first findings already in 3; in full after 4 | the same guarantees on every target; *before acceptance* gaps closed; interface compared; costs reported and accepted | |
| **6** Upstream | separate, small, explained changes | 5 done, **and the owner's explicit authorization for each step** | decided there | |

### Stage 4 in parts

*State of 2026-12-27. Order and contents [accepted by the owner](contract-decisions.md#2026-12-27-the-evaluation-is-accepted).*

| Part | | State |
| --- | --- | --- |
| **4A** ground | slots, keys, `libpthread`, each by itself; then a new base | qualification going on; **base unchanged, `5e07+close1`**, until the owner decides |
| **4B** structure | the open questions of M | **done**, [evaluation](evaluation-4b.md), [what was uncertain](evaluation-m-uncertainties.md), [three verifications](evaluation-before-4c.md) |
| **4C-1** who runs, whose is it | identity, start and end of a program, interface between the components | **[design](design-part-1.md) approved, being implemented**: `task.resource`, `dos`, `lddemon` done on x86_64; genmodule and `libpthread` next |
| **4C-2** memory | E1, E2, E8, E9, E11; M4 to M6; P6 | after the design of 4C-1 |
| **4C-3** files, directory, processes | F52, F56, S9 to S11 | - |
| **4C-4** threads, ends held up by others | F54, F55, S12, S16, QA-107 | - |
| **4C-5** loading, unloading, C++ | S13, S14, P1 | - |
| **4D** acceptance | [criteria](stage-4-proposal.md#4d-accepted-when) | - |

Each part: design with predictions → the owner → *Red* → code written anew → *Green* → efficiency looked at.

### The sheet of a proposal (stage 2)

1. Whose is a new object: by default, and how is something else said?
2. **How are a library's own resources and those of its clients reconciled?** For descriptors, memory and errno separately. No line has an answer for a bare number yet.
3. What is a run, what is a thread of it, and what tells two runs in one task apart?
4. What notices each way of ending, and what happens to parts that live on?
5. Where a lock or a wait is needed, and in whose context work is done.
6. Expected result of every test, known limits, undetermined points, what authors of libraries have to change.

### Rules during experiments (stage 3)

- Local branches, never upstream; base, tests and expectations stay fixed.
- Full coverage is not required before an experiment. Partial coverage is no guarantee shown.
- Expected failures are allowed. They are **no acceptance**, and an unexpected *pass* is examined like an unexpected failure.
- **No score.** The comparison names what each line keeps, loses and demands.
- **A line ends** when a mandatory guarantee fails for a reason that belongs to the line itself. It does not end because of a fault of the prototype, but that has to be shown.
- **Two lines that fail at the same guarantee** are a reason to look closer, not a verdict on the expectation. They may share a deficiency of the architecture. Expectation, understanding and lines are examined without a preferred suspect; the guarantee stands meanwhile.
- At least one run of the simultaneous cases with several CPUs before a direction is chosen, as an observation. *Hosted SMP does not count* (owner, 2026-12-26): [exploratory only](smp-observation.md). **Open.**

## Independent repairs

They do not need the architecture. **Authorized for local work: `close()` since 2026-12-26; slots, keys and `libpthread` since 2026-12-27. The others wait for the owner.** Each has its own Red and controls already, or a named one to write.

| Subject | Red |
| --- | --- |
| `close()` leaves the number in the table until the handle is closed | T06, cause shown. *The most serious: ordinary threaded use can crash the system* |
| end of a program with blocked threads | T05 |
| `exec()`: marked descriptors without `vfork()`; ignored signals | T09 |
| thread keys that are used again (ISSUE-0006); *qualification going on* | T22 |
| threads that a library makes, [`libpthread`](libpthread-in-libraries.md) (F54, F55), and the keys with them; *[together as predicted](libpthread-in-libraries.md#results-1); other targets and real libraries missing* | `tests/libpthread` |
| storage slots that are used again (F25), [repair](slots-repair.md); *[all points met on x86_64 with one processor](slots-repair.md#results-of-the-three-points); prerequisite of M; other targets open* | T22 *b, c* |
| `rand()` without `srand()` | to be written |
| `pthread_sigmask()` is missing: QA-100 is a guarantee **not met today**, for want of the function, not of the architecture | returns ENOSYS |
| C++ in libraries (ISSUE-0005) | its own front, as decided |

**They must not disturb the comparison.** Either a repair goes into the common base before stage 3 begins, for all lines and under a new name for the base, or it waits until stage 3 has ended.

**`close()`:** [qualified for x86_64 with one CPU](qualification-6.md#the-repair-of-close), and since 2026-12-26 part of the common base of our experiments, `5e07+close1`. The original stays the reference. Other targets and several processors are missing.

## Compatibility of behaviour

*Added 2026-12-27, set by the owner.* An [invariant across all stages](behavioural-compatibility.md): no correction and no new structure may cost a legitimate behaviour of AmigaOS or AROS. It adds no stage. The design of each part of stage 4, and each independent correction before it enters a base, brings its short sheet of differences and unknowns; stage 5 looks at them again with real programs.

## Pending matters

*Added 2026-12-27 at the owner's wish.* C++, m68k, processes that are not pthreads, QA-107, several processors, and **what memory without pools may make worse** (fragmentation, cost of each block, speed of `malloc()` and `free()`, waiting for the allocator with several processors, behaviour when memory is short) stand in [one list](pending-matters.md), each with the moment when it is taken up again and what has to be shown.

**A condition of stages 4 and 5:** no moment passes without an outcome. **The limits of memory are not met at the price of a significant regression in the other respects;** the form of the memory is not final before that is measured.

## Efficiency of the structure

*Added 2026-12-27 by the owner's directive* ([decision](contract-decisions.md#2026-12-27-efficiency-of-the-structure)). A front of its own beside correctness: **memory, speed, fragmentation, and waiting for each other, above all with several processors.** The opportunities that are known, with measurements, are [one list](structural-efficiency.md).

| Stage | What it asks |
| --- | --- |
| **4, design of each part** | go through the list: which entries does this part touch? Each is taken in, or put off with a reason. *"The base does it too" is no reason* |
| **4, before a part is called ready** | an optimisation has its own patch, measurement before and after, and the same guarantees shown as without it |
| **5** | the same measurements on the other targets and with real programs; several processors on a qualified platform |
| **before acceptance** | every entry has an outcome: done, rejected by measurement, or put before the owner by name |

## Review of findings

*Added 2026-12-26 at the owner's wish.* Defects and possible corrections that are not dealt with now are kept in one [list of findings](../AI_context/findings.md), suspicions included.

| When | What |
| --- | --- |
| **always** | a new finding enters the list in the same commit as its evidence |
| **each new base** | state of the pull requests named in the list; what was merged is entered |
| **beginning of 3** | every entry marked **3** is read before a prototype is designed, limits and choices (K) included |
| **end of 3** | for the chosen direction: is the column *Expected* still right? Which findings must the implementation not inherit? |
| **end of 4, a condition for leaving it** | **every entry, F, C and K, is gone through and gets an outcome**, by a run where one is possible: resolved by the architecture; still relevant, own correction; no longer applies; correction taken over or examined again; needs investigation. *"Resolved" needs a test that failed before* |
| **end of 5, before final acceptance** | what was left open is decided by the owner, entry by entry; findings that concern other targets are looked at again |

This starts no repair. An entry without an outcome holds up acceptance, not development.

## What becomes of the old gates

The responsibilities are those of the old table, word for word in substance; none is dropped.

| Old | Its responsibilities | Now |
| --- | --- | --- |
| **R0** | baseline reproduction, refresh from upstream | closed, unchanged. A refresh belongs to each new base |
| **R1** | identity of a run; nested runs, `vfork()`, `exec()`; restoration experiment | experiment done. Open question: entries 3 and 4 of the sheet. Tests: T10, T09, T23, T25 |
| **R2** | storage and offset tables; late close; failure of a slot | part of each line (2 to 4). Tests: T18, T22, T26. Failure of a slot: QA-064, before acceptance |
| **R3** | genmodule: opt-in or general; generated code; compatibility; feedback of upstream | part of each line; interface compared with B1 in 5; feedback only in 6, with authorization |
| **R4** | owner of the C library in resident modules; streams, allocations; service process or stated owner | entries 1 and 2 of the sheet. Tests: T04, T07, T08, T13, T27 |
| **R5** | pthread values: transfer, end, scope; synchronisation; SMP | T11, T17, T20, T21; keys: independent repair; SMP in 3 (observation) and 5 |
| **R6** | Inference, Mesa, FreeType; regression suite; architectures; licences; small patches | regression suite: 1; real software and architectures: 5; licences and delivery: 6 |
| **CXX** | C++ in resident libraries | independent, unchanged |

## Why this can still be wrong

- *Stage 1 shows something that changes the lines.* Then stage 2 is corrected, not extended without end.
- *Prototypes are much more expensive than thought.* Then fewer lines, chosen by the owner by their sheets.
- *The complementary round becomes another list that ends nowhere.* That is what "one round" and the four criteria are for. What is not closed by then is recorded and decided by name.
