# Second phase: protocol

Written on 2026-12-25, before any evaluator was asked. Authorized by the project owner. Documents and source only; nothing here is *Red* or *Green*. No architecture and no variant is chosen. Contract, catalogue and roadmap are unchanged. **This phase ends the conceptual exploration;** what remains open is recorded, without another round.

**Judged:** the [modified compositions](../../compositions-modified.md) with the correction in N1b, in the scenarios CS9 to CS17 of the [proposal](../../confrontation-proposal.md), under CV1 to CV4. [Task](package/INSTRUCTIONS.md), [scenarios](package/SCENARIOS.md), [rules](package/RULES.md).

**Changes against the proposal:** CS12 is widened, as decided by the owner, by references that a library keeps while different clients use it; property, permission, validity and context of resolution are told apart. The course is variant-neutral, and so is a first `outcome`; verdicts for each variant follow from it.

**The rules in the package** now carry their labels. An evaluator reported before that R8 was missing: its substance was there (section 4a), its name was not.

**Left out of the package on purpose:** earlier results; the author's statement which composition was aimed at which variant; the author's predictions on what a variant demands of a composition.

## Independence

| | |
| --- | --- |
| **Codex** (`gpt-6.1-sol`) | container that shows only its folder; no network for its commands; keeps no session |
| **Claude** (`claude-opus-5-6`) | **new:** a session of its own, started in its folder, with project instructions, memory, plugins and settings switched off, without tools that run commands; reading outside the folder is refused by the program. Tried before with a harmless question. It sees no commit titles and no messages of the owner. It is told the account's e-mail address by its program |

Until the evaluation is over, titles of commits carry no results. *Remaining:* one author of all texts; the Claude evaluator is of the author's model family; the Codex evaluator is the model of the earlier rounds.

## Fixed before the results

- Freeze and publish before comparing. Each difference is assigned; reasons are compared, not only verdicts.
- Criterion for staying in the investigation as in the [first phase](../confrontation-1/protocol.md#fixed-before-the-results): in question only for the violation of a *mandatory* guarantee under every answer that the definition admits. *Not fulfilled* under a variant means unsuited to that variant. Staying is no approval; no order.
- A weakness that all have alike distinguishes none.
- Then an integrated assessment for the owner: differences found; guarantees and commitments of each variant; what stays viable; what can be decided by reasoning; what needs experiments; criteria for beginning the executable suite.
- **The author's expectations** were fixed before the start: sha256 `ba3b6663788d3a4e0dead9308bf529e1986245c16b02ef5260f73e955dfa3714`.
