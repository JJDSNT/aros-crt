# First phase of the confrontation: protocol

Written on 2026-12-25, before any evaluator was asked. Authorized by the project owner. Documents and source only. No architecture is chosen; contract, catalogue and roadmap are unchanged. No result here is *Red* or *Green*: those words belong to executed tests.

**Judged:** AC1 to AC6 as in [package/COMPOSITIONS.md](package/COMPOSITIONS.md), a copy without links, after the [second reading](../composition-review/protocol.md#second-reading). [Task](package/INSTRUCTIONS.md), [scenarios](package/SCENARIOS.md), [rules](package/RULES.md).

**The scenarios** are those of the [proposal](../../confrontation-proposal.md), with CS1 divided: CS1a is a program *inside* another (QA-010), CS1b one *after* another (QA-002, 003, 008). They are eight scenarios with nine situations. All are mandatory, so the verdicts are the same in CV1 to CV4.

**149 verdicts each.** Not judged: CS7 for AC2 and CS8 for AC4, because [N1 and N2](../../compositions.md#6a-open-for-the-owner) wait for the owner; CS4 for AC5 only in the ordinary way of linking (N3).

**The definition is judged together with the present behaviour that it leaves unchanged.** The origin of a failure is recorded.

**Evaluators:** Codex (`gpt-6.1-sol`) in a container that shows only its folder, no network for its commands; a fresh Claude agent, isolated by instruction, checked by its log. Same files.

## Fixed before the results

**When a composition goes on to the second phase.** It is called into question only if it *violates* a mandatory guarantee under **every** answer that its definition admits.

- If a named extension would remove the violation, the composition can stay in the investigation. **That is no merit of the composition:** its verdict stays *violates*, and extension, consequences, dependences and costs are recorded. A composition changed in this way is another one, and has to be confronted as such (R8).
- *Insufficient* does not call a composition into question. It names a question.
- A weakness that all six have alike does not distinguish them. It is reported as a finding about the present system or the definitions.
- AC1, AC4 and AC6 are one family; a result that rests on what they share counts once.
- Staying in the investigation is no approval. **There is no order among those that stay.**

**After the evaluation**

1. Both sets are frozen by hash and published before they are compared.
2. The author's own expectations are fixed by hash before the start, and published with the results. sha256 `938b28709e8030a0d1ab55d40eb8dab0318282bedbca096c09c7b22a2ca82e13`.
3. Every difference is assigned: definition, contract, rules, reading of an evaluator, mistake; or left open. Agreements are examined by their *reasons* too. No majority decides.
4. Agreement shows that a judgement can be repeated, not that it is right.
5. The results go to the owner. **The second phase waits for the owner's authorization.**

**Limits.** The author wrote definitions, scenarios and task. The Codex evaluator is a new session of the same model that reviewed the definitions: new in its context, not independent of the reviewer. The Claude evaluator is of the author's model family; its environment may show it the project's instructions. Each evaluator judges once.
