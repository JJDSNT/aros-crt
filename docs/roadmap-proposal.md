# Proposal for a new roadmap

2026-12-26. Prepared at the owner's request. **A proposal: the [roadmap](roadmap.md) is unchanged, and nothing here is authorized by being written down.** Basis: [coverage review](coverage-review.md), [roadmap assessment](roadmap-assessment.md), five qualification reports.

## Why the old gates do not fit

They were drawn before any experiment and order the work by *mechanism*: identity, storage, genmodule, ownership, pthread. The [assessment](roadmap-assessment.md) showed that these cannot be separated, and that qualification at the end comes too late. The new stages follow **what is known and decided**, and name no mechanism.

*One condition has to be lifted by the owner:* on 2026-12-25 the revision was made to wait for the discussion on #2100. The proposal needs nothing from it. Its answers can still enter at stage 2.

## Stages

| | Goal | Begins when | **Done when** | Does not decide |
| --- | --- | --- | --- | --- |
| **0** First set | T01 to T19 | - | **done**, 2026-12-26, with recorded gaps | whether that is enough |
| **1** Complementary round | T20 to T27, baseline B1 | owner authorizes | the four [criteria of sufficiency](coverage-review.md#7-when-it-is-enough) hold. **One round only** | |
| **2** Proposals on paper | one sheet for each line | at the same time as 1 | each sheet has the six entries below; predictions for *every* test are published; owner has chosen which are tried | the solution |
| **3** Experiments | the smallest prototype of each chosen line | 1 done, sheet accepted | whole set run on each, compared with its own predictions; causes of each failure sorted into *the line* or *this implementation*; owner has chosen a direction, or none | acceptance |
| **4** Development | the chosen direction, x86_64, one CPU | 3 decided | **Green:** every mandatory scenario of the catalogue that applies is shown, no regression against B1, *during* gaps closed, each open point accepted by name | other targets |
| **5** Targets and existing software | SMP, m68k, AArch64; real programs | first findings already in 3; in full after 4 | the same guarantees on every target; *before acceptance* gaps closed; interface compared; costs reported and accepted | |
| **6** Upstream | separate, small, explained changes | 5 done, **and the owner's explicit authorization for each step** | decided there | |

### The sheet of a proposal (stage 2)

1. Whose is a new object: by default, and how is something else said?
2. **How are a library's own resources and those of its clients reconciled?** For descriptors, memory and errno separately. No line has an answer for a bare number yet.
3. What is a run, what is a thread of it, and what tells two runs in one task apart?
4. What notices each way of ending, and what happens to parts that live on?
5. Where a lock or a wait is needed, and in whose context work is done.
6. Expected result of every test, known limits, undetermined points, what authors of libraries have to change.

### Rules during experiments (stage 3)

- Local branches, never upstream; base, tests and expectations stay fixed.
- Expected failures are allowed. They are **no acceptance**, and an unexpected *pass* is examined like an unexpected failure.
- **No score.** The comparison names what each line keeps, loses and demands.
- **A line ends** when a mandatory guarantee fails for a reason that belongs to the line itself. It does not end because of a fault of the prototype, but that has to be shown.
- **Stop and return** to the contract if two lines fail at the same guarantee for the same reason: then the expectation or our understanding is the first suspect.
- At least one run of the simultaneous cases with several CPUs before a direction is chosen, as an observation.

## Independent repairs

They do not need the architecture. **Not started; each waits for the owner.** Each has its own Red and controls already, or a named one to write.

| Subject | Red |
| --- | --- |
| `close()` leaves the number in the table until the handle is closed | T06, cause shown. *The most serious: ordinary threaded use can crash the system* |
| end of a program with blocked threads | T05 |
| `exec()`: marked descriptors without `vfork()`; ignored signals | T09 |
| thread keys that are used again (ISSUE-0006, patches exist, not qualified) | T22 |
| `rand()` without `srand()`; `pthread_sigmask()` | to be written |
| C++ in libraries (ISSUE-0005) | its own front, as decided |

**They must not disturb the comparison.** Either a repair goes into the common base before stage 3 begins, for all lines and under a new name for the base, or it waits until stage 3 has ended.

*Recommendation:* consider `close()` before stage 3. Its crashes would otherwise hide results of tests with threads (T20, T21).

## What becomes of the old gates

| Old | Where it goes |
| --- | --- |
| **R0** | closed, unchanged |
| **R1** | experiment done; its open question (identity or boundary) is entry 3 and 4 of the sheet |
| **R2, R3, R4** | no stages of their own. Storage, generated code and library ownership are parts of each line in 2 to 4 |
| **R5** | shared state and end of threads: T20, T21; keys: independent repair |
| **R6** | split: qualification runs through 1, 3, 4 and 5; delivery is 6 |
| **CXX** | independent, unchanged |

## Recommendation

**Before any experiment:** stage 1 as proposed, and the sheets. **Not** needed before: scenarios of simultaneous use, other targets, real programs, the open questions of the contract. A sheet has to say how it stands to them.

**What can advance at once, in parallel:** the sheets, on paper; the decision on [QA-044](qualification-5.md#a-question-for-the-owner); the decision whether `close()` is repaired first.

**What could make this plan wrong:**

- *Stage 1 shows something that changes the lines.* Then stage 2 is corrected, not extended without end.
- *Prototypes are much more expensive than thought.* Then fewer lines, chosen by the owner by their sheets.
- *The complementary round turns out to be another list that ends nowhere.* That is what "one round" and the four criteria are for. What is not closed by then is recorded and decided by name.
