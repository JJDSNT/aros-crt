# Rules for judgements, consolidated

Decided by the project owner on 2026-12-25 on the basis of the [proposal](evidence/meta-qualification/rules-proposal.md). They are rules of the method. They change neither the contract nor the catalogue.

| | Rule | Decision | State |
| --- | --- | --- | --- |
| **R1** | Show that a mechanism is in use and applies to the case | accepted | [checked](rules-check.md): works for *violates*; gap for *meets* (D1) |
| **R2** | A violation in any configuration of the mandatory scope is a violation; its extent is recorded apart. *Partly* only for expectations that are not mandatory. Missing evidence (*insufficient*) and missing decision (*scope undetermined*) are two things | accepted with changes | checked: works |
| **R3** | Path, admissibility of preconditions, confidence and frequency are four statements. Admissibility needs a ground | accepted with changes | checked: works; gap between *admissible* and *in scope* (D2) |
| **R4** | Five questions about the cause, open to others, with *undetermined*; mechanism, enabling conditions and underlying insufficiency kept apart. A local correction does not show that nothing is architectural | accepted with changes | checked, reported only: the underlying insufficiency is comparable, single answers are not |
| **R5** | For a change: which known insufficiencies does it make visible, which does it **bring**, which legitimate properties does it **lose** | accepted with changes | checked: works |
| **R6** | Beside the verdict: tried, reported, or read only. Kind of evidence is not validity | accepted | checked in part: *tried* was never due |
| **R7** | Equal structure of weaknesses, equal judgement, unless a relevant difference is founded explicitly | accepted | **tried once** on designs ([comparison](evidence/alternatives-2/results/comparison.md)): each evaluator consistent; **not qualified** |
| **R8** | No alternative gets credit for what depends on a mechanism that its definition does not have. Every extension, further assumption or complementary mechanism that a guarantee needs is named | accepted with changes | **tried once**, worked there; **not qualified** |
| **R9** | Two separate judgements, if possible by different model families | accepted | a precaution; nothing to qualify |
| **D1** | Scope of the guarantee, coverage of the investigation and reach of the judgement are three things. *Meets* needs a positive foundation and a reason why the coverage suffices; partial coverage gives a partial result. *Insufficient* names a concrete question, and whether it is prudence, incomplete investigation or lacking evidence | accepted with changes | in use; observed in the second delivery |
| **D2** | A possible configuration is not thereby in the mandatory scope; the lack of known examples does not exclude it. The scope follows from expectation, contract, interfaces and evidence, or is recorded as undetermined | accepted with a precision | the same |

**Valid wording of all rules:** [RULES.md](evidence/alternatives-2/package/RULES.md), since the owner's decision on D1 and D2 of 2026-12-25, **together with M1 and M2 below**. The [earlier wording](evidence/rules-check/package/RULES.md) is kept as the one that was checked.

## M1 and M2

Accepted by the owner on 2026-12-25 after the [second delivery](evidence/alternatives-2/results/comparison.md), M1 with a precision. Consolidated. M1 was used in the [compositions](compositions.md) by their author, and [two readers](composition-review.md) found many gaps: it needs a foreign reader. M2 **not yet used**. Earlier judgements keep their words.

**M1. Complete definitions.** A composition answers each of the [thirteen questions](responsibility-space.md#1-the-questions) explicitly, for each kind of state where the answers differ. Every answer is one of:

| | Meaning | States |
| --- | --- | --- |
| **defined** | the composition says what holds | the answer |
| **postponed** | open on purpose | the possible answers known so far |
| **not applicable** | the responsibility does not arise here | why not |
| **dependent** | follows from another decision | which one, and what follows from each answer |

- An open question does **not** prevent a judgement on properties that do not depend on it. It **does** prevent a conclusive judgement on those that do: *insufficient*, naming the question. If all possible answers give the same result, the property does not depend on it.
- **Evaluators do not complete a definition, not even with what is obviously meant.** A question without any answer is a fault of the definition: it goes back to its author, and is not judged.

**M2. A word for what is not mandatory.** ***Not fulfilled:*** an expectation that is not mandatory is not satisfied. *Violates* stays reserved for mandatory guarantees. *Partly* is used only when a part is fulfilled that can be **identified in the expectation itself**. Evaluators do not introduce subdivisions of their own, such as the inputs for which a fault happens not to show. (Second sentence decided later the same day.)

## State of the method

**The meta-qualification is concluded for one purpose: exploring and confronting alternatives conceptually** (owner's decision, 2026-12-25). There is no further round of it.

- The method is **not** fully qualified, and **not** founded well enough for a definitive choice of architecture.
- Known limits stay on record: one of six criteria of the [check](rules-check.md) was not met; a reference was wrong (C14); independence is limited; *meets* was the weak side.
- The origins assigned to the differences in C03, C05 and C06 are **not final** and stay open to review.

**Gap found in use,** no word for a failed expectation that is not mandatory: closed by M2 below.

**R7 and R8** concern conceptual alternatives. R8 deliberately does **not** treat every completion as a combination of architectures, and does not make our present division into principles final: the nature of the alternatives is itself a subject of the second delivery.

**R9** does not show that two evaluators are enough, or that one never is. Different model families are no guarantee of full independence.

**Not decided here:** the questions C1 to C6 about the contract, and the two proposed scenarios (thread data in a new thread; a `vfork()` child that writes). They stay [proposals](evidence/meta-qualification/rules-proposal.md#3-gaps-in-the-catalogue).
