# Can we begin to formulate alternatives?

Date: 2026-12-25, at the project owner's request, after the [binary interface](binary-interface.md) and the [quality attributes](quality-attributes.md). It continues the [assessment of maturity](foundation-maturity.md) and uses its test for a gap. It starts nothing; the [roadmap](roadmap-2026-12-26.md) and all suspensions stay.

> **Done the same day:** [alternatives](alternatives.md) and their [confrontation](alternatives-confrontation.md). It shortens the list of section 3.3 to four decisions.

## Answer

1. **Yes: alternatives can be formulated and confronted on paper.** No gap that we know prevents that.
2. **No: none can be chosen yet.** That needs decisions by the owner, evidence on other targets, and trial with real software.
3. **Some of what is missing is better found by confrontation than before it.** Several open questions have waited for a fact that does not exist. They ask for a choice, and a choice is easier when its consequences are visible in concrete designs.
4. **The largest risk is not a gap.** It is that one author has written conditions, expectations, constraints and this assessment.

## 1. Four steps, four thresholds

| Step | Needs | Reached? |
| --- | --- | --- |
| **Formulate** | the problem, what must be kept, what cannot be changed, the dimensions in which designs differ | **yes** |
| **Confront on paper** | expectations that do not depend on a design; a way to say "fails" and "unknown" | **yes, for 54 grounded expectations.** For the others the answers are compared, not judged |
| **Choose** | decisions on what is proposed or open, a baseline, evidence that the mechanism holds on several targets | **no** |
| **Implement and qualify** | a choice, tests, the owner's authorization | **no** |

## 2. What the foundation offers now

| Part | State | Weak point |
| --- | --- | --- |
| Causes and conditions | six conditions, in use on cases not chosen by us | condition 1 has a proposed addition |
| Owners | settled for state that a program creates | not for what a library allocates or reads |
| Expectations | 54 grounded, 23 assumptions, 26 open, one withdrawn | written and reviewed by the same hand |
| Constraints | what is in the binaries, what is only present implementation | two images of AROS itself |
| Quality | what to measure, and why | no baseline |
| Rules for a verdict | by class, without a score | never used |

**Did the second delivery contradict the first?** It corrected it in four places:

- AQ-07 and AQ-08 had been set aside for the binary interface to answer. It cannot. It shows that they are choices.
- "In whose hands is the end" was one idea with two meanings: [the right to end, and the work of ending](contract-review.md#14-responsibility-authority-carrying-out).
- The base had been treated as an object of the library. For existing programs it is shared memory.
- A new group of faults, predicted: a [callback changes the current base](binary-interface.md#7-a-new-predicted-fault).

No condition fell. By the levels of the maturity assessment these are findings of level 2, for wording, and 3.

## 3. The gaps, by what they prevent

### 3.1 Prevent formulation

**None.** The test: is there a gap without which one could not say what a design *is*, or what it has to answer? The former candidate was G-feasible, now [closed as a question of principle](binary-interface.md#5-the-families-seen-from-the-interface).

### 3.2 Do not prevent it, but every alternative must answer them

An alternative that leaves one of these blank is not complete. The answer is part of the design and is compared as such.

| Gap | The alternative says |
| --- | --- |
| AQ-07, AQ-08 | which rule holds for a library's memory, messages and variables in the ordinary case; what is wrong under this rule; how a caller can say otherwise |
| AQ-06, AQ-09, IntelGMA | what happens to a program that leaves something open, and to a group of modules |
| AQ-04 | when and where a library's exit functions and destructors run |
| AQ-12 | how a task is assigned to a program, and what it may do after the program's end |
| AQ-14 | what existing programs, and modules with one base for all clients, gain and lose without being linked again |
| AQ-15, AQ-22 | which remainder is left after `Exit()` and `RemTask()` |
| K5, K7, K8 | how cost grows, what it asks of a processor, what authors must know |

### 3.3 Must be closed before a choice

| Gap | How | By whom |
| --- | --- | --- |
| **14 proposed guarantees** (the 13 already submitted, and QA-101), D, E, the wording of condition 1 | decisions; the confrontation shows what each costs | owner |
| **AQ-01** may a C program change its Shell's variables? | decision between two uses | owner, then upstream |
| **G-arch** several CPUs, native systems, m68k | experiments with the surviving candidates | with authorization |
| **G-compat** software of others | cannot be closed; trial with real programs, and an assumption that is written down | with authorization |
| **Baseline for K1 to K4** | measurement of the unchanged system | with authorization |
| **AQ-13** limits | after the baseline, only where a need exists | owner |

### 3.4 Can wait, or be answered on the way

AQ-02, 03, 05, 10, 11, 17 to 21; predictions not yet run; frequency in daily use; other binary interfaces of AROS; printed documentation of AmigaOS. Each may change a detail of a design, none the choice between families, **as far as we can see now**. If a confrontation shows otherwise, the question moves up.

## 4. Could we be wrong in saying yes?

| Objection | Answer |
| --- | --- |
| **"23 assumptions and 26 open expectations are almost half."** | True, and it limits what the confrontation can decide. But they are not spread evenly: they concern what libraries do for themselves or for others. For programs, the original subject, most is grounded. A design that already fails there can be rejected |
| **"Two of the last three rounds changed our own wording."** | They changed wording, not conditions or owners. If a round contradicts a condition, we go back |
| **"Once designs exist, the expectations will be bent to fit."** | A real danger. The [procedure for revisions](architectural-tdd.md#when-an-expectation-is-revised) stands against it: another commit, a reason that is independent of the design, new judgement of all designs |
| **"Reading more would be cheap."** | The last two rounds gave corrections, but no fact that would have prevented a formulation. The dearest unknowns need decisions or experiments |
| **"We may formulate only what we already have in mind."** | Likely. Section 5 asks for designs that differ by dimension, and for the empty one |

**We would go back** if: two serious designs met all grounded expectations and were still plainly unfit (the expectations miss something); no design could meet them (they contradict each other, or a constraint is wrongly called fundamental); or a consumer appeared that contradicts a condition.

## 5. How to begin (proposal)

**Dimensions** in which designs can differ. They are independent questions, not solutions:

1. Where is it recorded which run a piece of code belongs to, and who records it?
2. Who notices the end, and who does the work?
3. What rule holds for calls from libraries?
4. When does state come into being?
5. What do programs and modules get without being linked again?

**Rules:**

- **At least three designs that differ in the first two dimensions,** and beside them two controls: *leave AROS as it is* with documented rules for libraries, and the *smallest corrections* of single faults. If a design is no better than these, it is not worth its cost.
- **Each is described before any is judged,** by the same form: answers to 3.2, constraints touched (by class), what it changes for whom.
- **Confrontation on paper against the catalogue:** *meets*, *fails*, *unknown*, with a reason. *Unknown* is not a pass. First the grounded ones, first for programs.
- **Each design gets a serious attempt at refutation**: the case most likely to break it is named by its author beforehand.
- **What earlier work knows about it is used** ([principle 9](../AGENTS.md#principle-of-investigation-and-development)): R1, [its alternatives](r1-alternatives.md), the survey, the proposals in #2100.
- **No combination of designs before each has been examined alone.** Otherwise every weakness is answered by adding a part.
- **No code.** The result is a comparison with open points, not a winner.

**Expected gain, beyond a comparison:** it shows which of the 14 proposed guarantees and open questions really separate the designs. Only those need the owner's decision early.

## 6. What we do not know about this assessment

- It is our judgement of our own work. The most useful single addition would be a reader who knows AROS and did not take part, before a choice at the latest.
- "None prevents formulation" means: none that we can name.
- The thresholds in section 1 were written together with their answers. They are the same in substance as decision D and its test in the earlier assessment, which was written before this reading.
