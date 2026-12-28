# Independent evaluations: protocol

Written on 2026-12-28, before any evaluator was asked. Ordered by the owner: *four evaluators, architectural, historical, experimental, systemic; first blind, then confronted with our whole investigation; no shared context; not told to defend or refute an alternative. Do our conclusions arise independently? Are there alternatives that we have not considered? Does a premise that we share condition the investigation?* Contracts and implementations are not touched.

## Stages

| | They get | They give |
| --- | --- | --- |
| **1a, blind** | the sources of AROS at `5e0716c030`, a [task](package/TASK-1.md), a perspective. *No contract, no word of ours on findings or mechanisms* | their own understanding, what must be guaranteed, architectures |
| **1b, blind** | after 1a is kept: the [contract](package/CONTRACT.md) and [part 2](package/TASK-2.md) | its premises, whether it can be met, other ways, hard cases |
| **2, confronted** | after all eight reports are published: our whole repository | what they keep, withdraw, and hold against us |

Contract after 1a, because the contract is ours, too: *whoever reads it first may take over its premises.*

## Who

| Perspective | Model | Can |
| --- | --- | --- |
| architectural | Claude (`claude-opus-5-6`) | read, search |
| systemic | Claude (`claude-opus-5-6`) | read, search |
| historical | Codex (`gpt-6.1-sol`) | read, run commands; history up to that commit |
| experimental | Codex (`gpt-6.1-sol`) | read, compile, run |

Two families, as rule [R9](../../judgement-rules.md) asks. *Perspective and family are not independent of each other here:* a difference between, say, the historical and the systemic report may come from either.

## Isolation

- **Each in its own folder and session,** no knowledge of the others, no helpers.
- **Codex:** in a container that shows its folder and the system's programs, with an empty home. Commands have no network, web search is off.
- **Claude:** project instructions, memory, plugins and settings off; file tools confined to its folder by the program, *tried with our repository: refused*; no commands. It is told the account's e-mail address by its program.
- **Remaining, not to be removed:** one author of all tasks; the author's model family in two of four; *what the models know from their training about AmigaOS and AROS, and perhaps upstream's discussions;* the questions themselves lead. Part 2 asks about that.

## Fixed before the results

- Every report is published word for word, before any comparison. Only personal data and paths of the machine would be replaced, and marked.
- **Neither agreement nor majority is a criterion.** One founded objection outweighs four approvals. Agreement of two evaluators of one family is one voice.
- Every claim about sources that would change something is checked by us in the sources; every new design is put to the referee of [`loans.c`](../../../tests/part-2/model/loans.c) if it can be.
- Divergences stay on record as such, also where we think them wrong, with the reason.
- **The author's expectations** are fixed: sha256 `22589e5973aee4882fb514792e17a988203bd4efaa1a330fcf630beae1b9820c`; published with the reports.
