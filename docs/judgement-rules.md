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
| **R7** | Equal structure of weaknesses, equal judgement, unless a relevant difference is founded explicitly | accepted | **consolidated, not qualified** |
| **R8** | No alternative gets credit for what depends on a mechanism that its definition does not have. Every extension, further assumption or complementary mechanism that a guarantee needs is named | accepted with changes | **consolidated, not qualified** |
| **R9** | Two separate judgements, if possible by different model families | accepted | a precaution; nothing to qualify |

**Wording of R1 to R6:** [RULES.md of the check](evidence/rules-check/package/RULES.md). It is the only valid one.

**Open, waiting for the owner:** the deficiencies [D1 and D2](rules-check.md#4-deficiencies-laid-before-the-project-owner). The wording is unchanged until then.

**R7 and R8** concern conceptual alternatives, so they can only be tried in the second delivery. R8 deliberately does **not** treat every completion as a combination of architectures, and does not make our present division into principles final: the nature of the alternatives is itself a subject of the second delivery.

**R9** does not show that two evaluators are enough, or that one never is. Different model families are no guarantee of full independence.

**Not decided here:** the questions C1 to C6 about the contract, and the two proposed scenarios (thread data in a new thread; a `vfork()` child that writes). They stay [proposals](evidence/meta-qualification/rules-proposal.md#3-gaps-in-the-catalogue).
