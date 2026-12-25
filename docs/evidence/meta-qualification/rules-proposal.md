# Proposed revision of the rules

Date: 2026-12-25. **Proposal, waiting for the project owner. Nothing is applied:** [rules](package/RULES.md), contract, catalogue and roadmap are unchanged. It replaces the short list in [section 7 of the results](../../meta-qualification.md#7-limitations-and-proposed-revisions), which mixed three categories and in one case would not have worked.

**Categories.** **A** correction of an ambiguity: the same demand, said so that two readers read it alike. **M** new methodological requirement: the judge has to do more than before. **C** decision about the contract: what AROS should guarantee. **K** completion of the catalogue: a guarantee already founded, but without a scenario. A and M can be tested on the method. C cannot: no test of a method answers it.

## 1. Rules

| | Rule | Category |
| --- | --- | --- |
| **R1** | Show that the path is in use | M |
| **R2** | *Partly* against *violates* | A |
| **R3** | Paths that depend on a condition | A, with a small M |
| **R4** | Cause as answers to questions | A |
| **R5** | What a change makes visible | M |
| **R6** | Say whether it was tried | M |
| **R7** | Same weakness, same mark | M |
| **R8** | A borrowed principle is a combination | A |
| **R9** | Two separate judgements | M, precaution |

### R1. Show that the path is in use
- **Before:** "*Meets* with S needs the absence of a path that breaks it, not only one path that works." Nothing on whether the path is active.
- **Proposed:** "A judgement with certainty S names the path from a caller that is in use to the effect, including the place that installs, enables or selects each mechanism on it. This holds for *meets* and for *violates*. Without that place: at most P. A comment is no such place."
- **Deficiency:** a function that exists was taken for one that acts.
- **Evidence:** QA-001, 003, 010 of A (second evaluator): `NewStackSwap()` in task.resource, installed only inside `#if (0)`. The reverse error: QA-087 of B (first evaluator) judged `FreeTaskStorageSlot()` by its content, though no module of B calls it for a slot in use.
- **Consequences and limits:** more work for each S, and more P. It would not have found the first evaluator's error in QA-010 of B, where a *second* entry point (constructors) was overlooked. Vectors replaced at run time and code outside the package stay invisible.

### R2. *Partly* against *violates*
- **Before:** "*violates*: a path in the source leads to a different result in the situation described"; "*partly*: both, for parts that you name".
- **In section 7:** "*violates* if the ordinary case fails; *partly* only if the ordinary case holds". **Insufficient:** in most of the disputed cases not a variant fails but one of several demanded things.
- **Proposed:** "(a) If the expectation demands several things and one of them fails in the ordinary case: *violates*; name what fails **and what holds**. (b) *Partly* only if everything holds in the ordinary case and something fails in another way of building, linking or loading that the scenario includes; name it. (c) The scenario says which case is ordinary. If it does not, say which you assumed."
- **Deficiency:** the same finding received two names.
- **Evidence:** QA-019 B, 060 A, 086 A and B, and after round 2 QA-003 A are of kind (a). QA-028 A and 037 A are of kind (b). **QA-047 A and 051 B are not decided by the rule alone:** their scenarios do not name the ordinary case.
- **Consequences and limits:** *violates* becomes broader and says less by itself: a model that fails one of six demands gets the same word as one that fails all. Therefore the list of what holds is obligatory and verdicts must not be counted. Splitting scenarios would be more exact, but changes the catalogue.

### R3. Paths that depend on a condition
- **Before:** *insufficient* if "neither can be shown from the material"; "Timing between tasks, reuse of memory addresses ... can rarely be settled by reading"; P is "probable".
- **Proposed:** "If the source shows a complete path to a different result that needs a condition (order of tasks, reuse of an address or number, content of a register), write *violates*, certainty P, and name the condition and the place where it would have to arise. *Insufficient* is for the case in which no complete path is known, or the source gives reason to doubt that the condition can arise. P does not say how often."
- **Deficiency:** one path, two verdicts. The text of the rules supports both.
- **Evidence:** QA-014 B, 079 A and B. In contrast HO-1 and HO-4 were given *violates P* by both.
- **Consequences and limits:** the meaning of P moves from "probable" to "possible, condition named"; that is the M in it. Risk: any race that one can imagine becomes a violation. The demand for a *complete* path with places is the brake, and may be too weak.

### R4. Cause as answers to questions
- **Before:** one word of seven (owner, reach, end, reference, execution, contents, single), a second if needed.
- **In section 7:** three questions. **Insufficient:** wrong initial values and acts of the wrong task would have no place.
- **Proposed:** "For each finding answer: (1) *whose* is the state, and does the model attach it to that party? (2) *how is it found*, and does that lead to the right and ready state? (3) *what ends it*, and at the right time? (4) *what value* does it begin with? (5) *who acts*, protected against others? Mark each *right*, *wrong* or *not concerned*. Then name the one without which the finding would vanish, or say that you cannot tell. Say in addition whether the fault could be removed in one place without touching (1) to (5)."
- **Deficiency:** owner, reach and end describe one mechanism from three sides, so readers chose different words.
- **Evidence:** main cause different in 6 of 20 common findings, then 8 of 23. QA-084: *owner* and *end* for the same missing record. QA-059: *single* and *reach* for the same missing registration.
- **Consequences and limits:** more to write; agreement can be compared for each question. **Not shown to help:** the disagreement could move into the choice of the decisive question.

### R5. What a change makes visible
- **Before:** the question "is there a situation in which the better side does more harm?" was asked for pairs, without a way to find it.
- **Proposed:** "For each change, take the insufficiencies that you found in the older side and that the change leaves in place. Ask for each whether the change makes its effect new, larger or more frequent."
- **Deficiency:** harm by a right correction is seen only by those who know it already.
- **Evidence:** pair 2: the second evaluator named the harm of umask and flush only after E-A3 and E-A4; the first knew it beforehand.
- **Consequences and limits:** depends on the judge's own findings on the older side: who misses the retained base misses the harm. A list supplied from outside would help more, but would end the independence.

### R6. Say whether it was tried
- **Before:** nothing. The evidence was given in round 2, but not recorded for each *meets*.
- **Proposed:** "Beside each verdict: *tried* (by whom, revision, target), *reported in use*, or *read only*. When models are compared, say where one was tried and the other not."
- **Deficiency:** an untested model looks better than a tested one.
- **Evidence:** all five verdicts changed in round 2 concern A, the only model with experiments. Three of the first evaluator's six errors concern B, which was not tested; no evidence could show them.
- **Consequences and limits:** additional record, changes no verdict. "Tried" is not "right": it holds for the case, target and revision tried. Designs on paper are always *read only*, which is what the reader should see.

### R7. Same weakness, same mark
- **Before:** "The same objection is put to every alternative" ([first protocol](../alternatives/protocol.md)). It speaks of objections, not of marks.
- **Proposed:** "Weaknesses with the same structure are listed side by side for all alternatives before marks are given. They get the same mark, or the difference is explained."
- **Deficiency and evidence:** the first confrontation gave *on condition* to RUN (QA-053, 054) and *contradicts* to DECLARED and OPENER (QA-046, 047) for the two halves of one problem ([circularity](../../circularity.md#4-unequal-treatment-in-the-first-confrontation)).
- **Consequences and limits:** whether two weaknesses have the same structure is itself a judgement, and can be bent. The original marks stay.

### R8. A borrowed principle is a combination
- **Before:** *on condition* is a judgement "with a named completion"; combinations were not examined. When a completion becomes a combination was not said.
- **Proposed:** "A completion that answers the question *who determines the responsible* or *who notices the end* by the principle of another alternative is a combination. It is named as such for every alternative and does not count for the pure one."
- **Deficiency and evidence:** "the library declares its own execution" was accepted as a completion of RUN; "ask who is running" was refused to DECLARED because it "is RUN".
- **Consequences and limits:** all pure alternatives become weaker, RUN most of all, and combinations become the real objects of the second delivery. The rule leans on our own division into principles.

### R9. Two separate judgements
- **Before:** none in the first confrontation; two evaluators in this work.
- **Proposed:** "Judgements that later decisions rest on are made separately by two evaluators, the second without the first one's judgements and preferences. Differences are examined and recorded. This is a **precaution**, not a proof."
- **Deficiency and evidence:** nine clear errors of evaluators were noticed by comparison or evidence: three of the second, six of the first.
- **What this does not show** (the owner's reservation, adopted): neither that two are enough nor that one never is. Errors that both made were not noticed and cannot be counted. There was one pair of evaluators, one of them the author.
- **Consequences and limits:** about double the work; two evaluators of one model family share blind spots. Agreement can give false confidence.

## 2. Wording of scenarios

Section 7 put these into one line. They do not belong together.

| Scenario | Change | Category |
| --- | --- | --- |
| QA-001, 003 | say that both commands run from one Shell and that the library opened its C library while A ran it | **A**. It narrows what is tested: libraries that open otherwise need a line of their own |
| QA-003 | separate results for locale, errno, signals, exit functions, `strtok()` | **A**; the demand stays |
| QA-044 | "a library that this program opens": say whether a library already loaded by another program is included | **C** if it is to be included: whose is memory allocated in a library ([AQ-07](../../qualification/questions.md))? |
| QA-047 | say whether a library with one base for all is meant | **A**: the title suggests it. What it must do for the later client's *streams* is AQ-08, **C** |
| QA-010 | "and what A opens afterwards" | **C**: today the text lists only state that A already has. We think it follows from the title; that is an interpretation |
| QA-051 | "at the end": of the program, or of the last library | **C**: decides whether a library may prolong a program's state |
| QA-055 | "creates a file", or everything a library creates, streams included | **C**, AQ-08 |

## 3. Gaps in the catalogue

| | State |
| --- | --- |
| Thread data in a **new thread** (from HO-3): created detached; detached before and after its end; never joined | **K**, founded in POSIX. QA-038 asks for new keys only |
| `vfork()` child that writes and leaves (from HO-4) | **K**, founded in the autodoc of `vfork()`. QA-022 has no output |
| umask of a new program | **no gap.** The published results say so, wrongly: [QA-002](../../qualification/catalogue.md) covers it, and QA-008 covers a program that leaves by `Exit()`. Neither was in the evaluator's sample, and the first evaluator adopted the remark without checking |

## 4. Decisions about the contract

Not rules for judging. They are **not** needed for a check of the method. Listed so that they do not enter by way of the wording.

| | Question | From |
| --- | --- | --- |
| **C1** | Does "own state after a nested program" include what the caller opens afterwards? | QA-010 |
| **C2** | May a library prolong the state of a program that ended? | QA-051; related to condition 3 |
| **C3** | Memory between a program and a library that another program loaded | QA-044, AQ-07 |
| **C4** | Streams, variables and files of a library that serves several clients | QA-047, 055, AQ-08 |
| **C5** | A word for a library's own work, equal in rank to *run*; condition 3 for libraries too | [circularity](../../circularity.md#6-what-this-means-for-our-work) |
| **C6** | Which ends are covered: `abort()`, `_exit()`, `Exit()`, removal | the same |

C3 and C4 belong to the first of the four decisions already named in the [confrontation](../../alternatives-confrontation.md#5-what-follows).

## 5. If the rules are accepted: how a check could be limited

An outline, not started.

- **Question:** do R1 to R4 remove the differences for which they are made, without new ones? R5 and R6 can be tried along with them. R7 and R8 concern alternatives and can only be tried in the second delivery. R9 is a precaution and is used, not tested.
- **Cases:** at most 16. Eight old ones, to see whether the rules *decide* (their results are known, so they show nothing about finding faults). Eight new ones, not judged before, among them at least one mechanism that is present but not in use.
- **Evaluators:** two fresh ones, both without the earlier judgements; if possible one from outside this model family. The author writes no judgement.
- **One round, criteria fixed beforehand.** Successful if no difference comes from a reading that R1 to R4 are meant to exclude, no S rests on an unused path, and no new ambiguity affects more than two cases.
- **End:** after this one check, whatever the result. A rule that fails is withdrawn or kept with its limitation; no second repair loop.
