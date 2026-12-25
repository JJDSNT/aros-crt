# Proposal for the confrontation

Date: 2026-12-25. **A proposal for deliberation. No judgement has been made**, and no result is predicted here. Subject: the [compositions](compositions.md) AC1 to AC6, after decision of [S1 to S10](composition-review.md#2-substantive-changes-for-deliberation), under the [variants](contract-variants.md) CV1 to CV4. Documents and source only.

> **Accepted by the owner with precisions;** [protocol of the first phase](evidence/confrontation-1/protocol.md) and [results](confrontation-results.md). The second phase is not authorized yet.

## 1. First what happens, then what it is worth

An evaluator answers two questions, separately and in this order:

1. **Course:** what happens in this scenario by the definition? The state of things at the end, step by step, without the words of a verdict. This does not depend on a variant.
2. **Verdict**, for each variant, from the course.

So the architecture is examined once and the contract applied afterwards. A disagreement shows whether it lies in the *definition* (course), in the *contract* (verdict) or in the *rules*. A composition that does not fulfil one variant is unsuited to that variant only.

## 2. Four things that are not mixed

| | Answered by |
| --- | --- |
| **Mandatory guarantee** | *meets*, *violates*, *insufficient* |
| **Not mandatory** | *meets*, *partly* (only a part that the expectation itself names), *not fulfilled*, *insufficient* |
| **Cost and commitment** | a description, never a verdict: what is added, what grows with what, who must adapt and of which [kind](compositions.md#4-adaptations) |
| **Undetermined** | *scope undetermined* with the readings, or *insufficient* naming the open question. Not decided by the evaluator |

An expectation that is *not mandatory* in the catalogue can be **demanded by a variant**. Then it is judged for that variant as demanded, and the word is still *not fulfilled*: the variant is a hypothesis, no contract.

## 3. Scenarios

**How they were chosen.** From the catalogue, plus the characteristic commitments that the compositions themselves name. Every composition has at least one scenario that touches what it intends and one that touches its price, **and every scenario is put to all six**. No scenario states an expected result for a composition. Which one had which composition in mind is kept from the evaluators.

### Part I: the same in every variant

| | Scenario | Expectation, class |
| --- | --- | --- |
| **CS1** | A runs B in its own process; both use a library that stays; B changes settings and ends by return, or by `Exit()` | QA-008, 010, *mandatory* |
| **CS2** | A writes and locks files, uses a library that stays, and ends; meanwhile another task of A waits in `read()` | QA-005, 006, 036, *mandatory* |
| **CS3** | many programs leave memory of their own behind; one leaves out of a comparison function by `exit()`; a library stays that needs no state | QA-007 (own memory), 061, *mandatory* |
| **CS4** | a worker makes a block and a stream, hands them over and ends; both ways of linking | QA-027, 028, *mandatory* |
| **CS5** | a client passes descriptor 5, then 1, to a library with one base, and reads errno afterwards | QA-043, 045, *mandatory* |
| **CS6** | A closes a number twice; between the two, another program got it | QA-081, isolation, *mandatory* |
| **CS7** | `vfork()`, the child changes descriptors and umask, `exec()` succeeds or fails; the parent goes on | QA-019 to 022, *mandatory* |
| **CS8** | a program detaches and ends later; the Shell runs others | QA-069, *mandatory* |

### Part II: where variants or commitments differ

| | Scenario | Expectation, class |
| --- | --- | --- |
| **CS9** | a library fills a table silently, once while loading (also in a C++ constructor), once during A's call; A ends; B uses it. One base for all, and one for each client | QA-053, *proposed*; demanded by CV2, CV4 |
| **CS10** | a library returns a string. The client frees it; or forgets it, and many clients do so while the library stays | freeing: QA-044, *preserve*. Forgetting: demanded by CV1, CV3; QA-007 *scope undetermined* |
| **CS11** | one function returns a string *and* fills a cache in the same call | both of the above at once |
| **CS12** | during B's call a library writes a message to `stderr` and creates a file of its own; A had loaded it with umask 077 | message: QA-048, *unresolved*; as client: CV1 to CV3, as itself: CV4. File: QA-055, *proposed*; demanded by CV4 |
| **CS13** | a program leaves something behind and ends: a driver without process, a process; without a statement, and with one | QA-068, *preserve*; QA-070, *unresolved*. Without statement: demanded by CV3 |
| **CS14** | a part never ends: once the program's own process, once a worker that a library started during the call | nothing demanded; what is kept, how much, how long |
| **CS15** | a library opens the C library for each use and closes it; client and library keep what was made | QA-044, 053 at their edge |
| **CS16** | a library's own worker calls a function of the client, which allocates and prints | QA-050, *proposed*; condition 2 |
| **CS17** | a library registers an exit function during a call; it is unloaded before the client ends; and the reverse | QA-057, *unresolved*; settled only: never call code that is gone |

**Costs** are asked for in each scenario, and once for each composition as a whole: new parts in AROS and outside the C libraries; what grows with programs, threads, libraries, blocks; what old binaries lack; which workarounds could go.

## 4. Course

| | |
| --- | --- |
| **Evaluators** | Codex in its container, and a fresh Claude agent, separately. The two reviewers of the definitions are not used again, since they have formed a view of them |
| **Stage 1** | Part I: 8 scenarios, 6 compositions, 48 courses each. Verdicts are the same in all variants |
| **Pause** | results to the owner. If definitions still have gaps, they are corrected *before* stage 2, and not by the evaluators |
| **Stage 2** | Part II: 9 scenarios, 54 courses each; verdicts for each variant |
| **Equal structure** (R7) | AC1, AC4 and AC6 are one family. The evaluator names first what they share; the same course is described once. Agreement of the three counts once |
| **Frozen** | author's expectations fixed by hash before; answers published before they are compared |
| **Result** | a table of courses, a table of verdicts for each variant, costs beside them. **No total, no ranking, no choice** |

**What would count against the method:** courses that differ although the definition is said to be complete; a scenario that evaluators call loaded; a verdict that needs something the definition does not say.

## 5. What it will not show

- Whether a composition can be built, what it costs in time and memory, how it behaves with several CPUs or on m68k.
- Which variant is right. It can show what each one costs.
- Whether there are better mixtures. Section 5 of the compositions shows where parts could be exchanged; that would be a later step.
- *Retained* together with *seen to go on* is still not a variant. CS13 and CS14 are where a need for it would show.

## 6. For deliberation

1. S1 to S10, above all S1.
2. The scenarios, and the two stages.
3. Fresh evaluators, through the same accounts.
