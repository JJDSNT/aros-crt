# Confrontation of architectural alternatives: protocol

Written on 2026-12-25 and committed **before** the alternatives are described. Conceptual work only: nothing is built or run, no alternative is chosen. Order of work, each step its own commit: this protocol; the descriptions of all alternatives; the confrontation.

## 1. What counts as an alternative

- **Two references**, set by the project owner: (0) the present architecture with its contract written down; (1) the present architecture with minimal corrections.
- **Designs** differ from the references and from each other in the answer to: *what determines who is responsible for a piece of state?* and *who notices its end?* Two proposals with the same answers to both are one design in two forms.
- Three designs are aimed at, not required. A design is not invented to reach a number.
- Every earlier proposition of ours (candidates A to E in [architecture](../../architecture.md), A to J in [the comparison of R1](../../r1-alternatives.md), the positions of [the basis](../../architectural-basis.md#31-possibilities-that-emerge), the families of [the interface](../../binary-interface.md#5-the-families-seen-from-the-interface)) is assigned to an alternative, or left out with a reason.
- **Direction of the project:** keep the present model, define ownership and lifetime; no conversion of the C libraries to a base for each opener. A design in conflict with it may be examined as a means of knowledge. The conflict is stated in its description.

## 2. Equal treatment

1. One form for all: principle; what determines the responsible; beginning; end and who does the work; calls from libraries; tasks; when state arises; what existing binaries get; what is new in the system; relation to the direction; **the case most likely to break it**, named before the confrontation.
2. No names of functions, fields or data structures of a future implementation. Existing ones may be named as facts.
3. A design may be **completed** with what it needs in order to be coherent. Each completion is named as an additional concept. Reference 1 gets no new concept: that is what makes it the reference.
4. Something that is not said is *undetermined*, not a fault. It becomes a fault only if every possible answer fails.
5. Combinations are not formed. If two designs seem to need each other, that is recorded as an observation.

## 3. Criteria

| | Criterion | Question | A fundamental fault is |
| --- | --- | --- | --- |
| **1** | coherence of the model | do its own rules contradict each other, or does it need its opposite? | a rule that cannot hold together with another rule of the same design |
| **2** | grounded guarantees | mandatory and conditional scenarios, by group | a contradiction that no completion within the principle removes |
| **3** | legitimate behaviour | `keep` and `preserve` scenarios | the same |
| **4** | open questions | which answer does it give, forced or free; what follows? | none: answers are compared, not judged |
| **5** | compatibility | restrictions of the [interface](../../binary-interface.md#4-kinds-of-restriction), by class | a fundamental restriction or public commitment is violated |
| **6** | qualities K1 to K8 | which steps, objects, locks are added or removed, how do they grow? | none without a limit |
| **7** | structure | number of concepts, places that must agree, what authors must know | none; described |
| **8** | transition | can it be introduced in steps, what is broken in between, can it be taken back? | none; described |

A contradiction in criteria 1, 2, 3 or 5 is a **limitation of the pure design**. Before it is recorded, the strongest completion that we can think of is tried.

## 4. Marks

**Judgement:** *by design* (follows from the principle), *on condition* (with a named completion), *contradicts*, *unchanged* (as in the present system: the design does not touch it), *undetermined*.

**Certainty:**

| | Meaning |
| --- | --- |
| **S** | can be shown by static analysis: from the source, the interface, or by logic from the principle |
| **P** | predicted: plausible from the source, could be wrong in detail |
| **H** | hypothesis that needs an experiment |
| **U** | not determined |

- **Red and Green are not used.** Nothing is executed. "By design" is no pass.
- Results of earlier experiments (R0, R1) are named as such. They concern the references, not the designs.
- Judgements per scenario are kept in a table for traceability. **They are not counted or added up.** The text argues by groups and by coherence.

## 5. Rules against our own preferences

- Expectations, conditions and classes are not changed in this work. If one appears to be wrong, it is recorded as a finding and left as it is.
- For each design: at least one serious attempt to defend it, and one to refute it.
- The same objection is put to every alternative. An objection that hits all of them says nothing about any.
- We have a history with some: restoration (tested by us), a run identifier and slots per run (proposed by us). They get no credit for it.

## 6. Predictions

1. Both references contradict at least one mandatory guarantee, whatever is written into a contract.
2. No pure design meets all grounded guarantees without a completion.
3. Every design comes to need some notion of a *run*, also those that set out to avoid it.
4. No design answers AQ-07 and AQ-08 without an explicit act by some libraries.
5. The differences that analysis alone can establish concern the *end* and *existing binaries* more than ordinary operation.

## 7. Limits

Author of the foundation, of the designs, of the criteria and of the judgement are the same. An independent assessment is needed before any choice; this work does not replace it.
