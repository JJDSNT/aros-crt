# Which questions must be decided first?

Date: 2026-12-25. Second delivery, step 3, on paper only. Based on [the space](responsibility-space.md), the [open questions](qualification/questions.md) and two evaluators. **Nothing is decided here**, and no answer is recommended.

> **Decided by the owner, 2026-12-25:** V1 and V2 are carried as variants, not decided. **V3 is withdrawn as a variant and as a precondition:** compatibility without linking again was never set as a requirement. M1 (with a precision) and M2 are accepted: [wording](judgement-rules.md#m1-and-m2). The variants are worked out in [Variants of the contract](contract-variants.md), which also corrects two statements below: *silent* is not the same as *not linked again*, and the known survivors do give a sign. The text is kept as delivered.

**Test for "first":** without an answer, the same composition both passes and fails, whatever is found out about it. A question that only changes the *price* can stay open and be carried along.

## 1. To be decided before a confrontation

Three questions. Each can also be **carried as variants**: every composition is then judged once for each answer. That avoids a premature decision, and multiplies the work.

### V1. What is owed to a library that does not say for whom it acts? (AQ-07, 08; first of the four decisions, now divided)

| Answer | What follows |
| --- | --- |
| **safety and timeliness** for client's and library's objects | no composition can satisfy it for unchanged binaries (S) |
| **safety**, with timeliness only where it is known | compositions that keep things longer pass; growth needs a limit |
| **timeliness** for the client; the library must speak up for its own | silent caches break; the number of such libraries is unknown |
| **no promise** without a statement | simplest contract; existing libraries lose what works today by accident |

Separately for *objects* and for *speaking* (`stderr`, umask, variables), where no safe answer exists.

### V2. When does a run end if parts of it live on? (AQ-06, 10, 12)

Both evaluators name it, without knowing our list. Our four decisions contained only parts of it: the act by which state outlives a program, and plain processes. Our definition of a run ("in whatever processes it uses") leaves it open.

| Answer | What follows |
| --- | --- |
| at the **command's return** or its exit | survivors need an act. Drivers of AROS that give no sign break |
| with the **last process** | processes must be attributed to runs; a permanent thread keeps everything |
| **by kind**: effects outside at the return, memory with the last process | two ends to describe; the driver's files are the hard case |
| at the return, **unless** a sign is given; existing signs count | which signs? Clearing `cli_Module` is one; leaving a base open looks like a fault (QA-009 and 068 are the same act) |

### V3. What is promised to binaries that are not linked again? (AQ-14)

| Answer | What follows |
| --- | --- |
| the **whole contract** | together with the first answer to V1 impossible (S) |
| **safety**, not timeliness | compositions with a cautious default stay |
| **as today**, the contract holds for new modules | statements and new interfaces become admissible everywhere; two classes of software |

**They interact.** *Last process*, *whole contract for old binaries* and *client pays* together leave few compositions, perhaps none. Deciding them one by one can exclude everything without anybody having intended it. **They should be decided together, or carried as variants.**

## 2. What a confrontation can clarify

| Question | What it can show | What it cannot |
| --- | --- | --- |
| **May AROS outside the C libraries know a run?** (third of the four decisions) | which compositions need it, for what, and what the others lose. **No longer a precondition:** it is a property to be recorded | whether upstream wants it |
| **AQ-15** `Exit()`: do the ended program's *own* locks and files go? | what it costs with and without help from outside. A clean start for the *next* program is settled (QA-008) | whether it is owed |
| **AQ-04** a library's exit functions | which moments are possible: client's end, close, unloading; who would run them | which one is right |
| **AQ-09, 11** groups; a state of one's own | whether *deviation* covers them without a further notion | whether to offer them |
| **memory across runs and modules** (QA-066) | the way solves the release; who cleans up stays with V1 | whether it is promised |
| **AQ-22** `RemTask()` | that an outside notice is needed (S) | whether it belongs to the contract |
| **AQ-13** cost | what grows with what | numbers: needs measurement |
| **one record for each party, or only agreement?** | which kinds of state need the same identity | - |

## 3. Independent of the choice

AQ-01 and AQ-02 (variables, directory: run or process) concern the beneficiary of two kinds of state and can be answered either way in every composition except one with a process for each program. They must be *stated* in a confrontation, not decided. AQ-03, 05, 17 to 21 separate nothing that we know of.

## 4. What changed against the four decisions

| [Earlier](alternatives-confrontation.md#5-what-follows) | Now |
| --- | --- |
| 1 silent library | V1, divided into safety and timeliness, objects and speaking |
| 2 an act that lets state outlive its program; 4 plain processes | both parts of V2 |
| 3 may AROS know a run? | moved: a confrontation can clarify what depends on it; it stays a decision before a *choice* |
| not named | V3. It was among the open questions, and we had said that it could wait |

## 5. Not answered

- How many existing libraries keep what they create during a client's call, and how many drivers survive without a sign. Both weigh on V1 and V2. Reading could narrow it; that would be a survey of its own and was not done.
- Whether three questions suffice. The evaluators list six to eight, because they count as prior also what we carry along (directory, `RemTask()`, exit functions, cost). We applied the test above; it is ours.

## 6. What a confrontation needs besides

Found in the [first judgements](evidence/alternatives-2/results/comparison.md). **Laid before the project owner; nothing is applied, and no further judgement was made.**

| | Deficiency | Possible answer |
| --- | --- | --- |
| **M1** | **definitions with gaps.** Judges fill them differently: 5 of 10 differences | a composition is judged only when it answers the [thirteen questions](responsibility-space.md#1-the-questions), "left open" being an answer. The level: *what* holds for each kind of state, not how it is built |
| **M2** | **no word for a failed expectation that is not mandatory.** 3 of 10 differences. Reported by both | a word of its own, such as *not fulfilled*, so that *violates* stays reserved for mandatory ones; and *partly* only if a part that the expectation *names* is fulfilled, not because some inputs do not show the fault |
| **M3** | **scope of single scenarios.** 2 of 10 | no rule: the reading is stated, as D2 demands. For scenarios used often, the catalogue could say it. That is a change of the catalogue and waits |

M1 concerns our material, not the method. M2 is a gap in the rules. Without both, a confrontation would again measure the wording.
