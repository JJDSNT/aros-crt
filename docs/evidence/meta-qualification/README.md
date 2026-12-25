# Evidence: can the method tell a good architecture from a bad one?

Paper work of 2026-12-25; nothing was built or run. Results: [meta-qualification](../../meta-qualification.md), [circularity](../../circularity.md).

| | Content |
| --- | --- |
| [protocol.md](protocol.md) | published before any judgement (`7a5e608`) |
| [sample.py](sample.py), [sample.tsv](sample.tsv), [make_scenarios.py](make_scenarios.py) | how the cases were drawn |
| [package/](package/) | everything the second evaluator was given. `build.sh` fetches the sources; they are not kept here |
| [results/commitment.md](results/commitment.md) | hash of the first evaluator's files, published before the second one started (`2c1b16c`) |
| [results/round-1/](results/round-1/) | both evaluators, frozen before evidence was given (`f26f9ce`) |
| [results/round-2/](results/round-2/) | both evaluators, after the evidence |
| [rules-proposal.md](rules-proposal.md) | proposed revision of the rules, not applied |
| [results/comparison.tsv](results/comparison.tsv) | every difference of verdict, with its origin |

**To repeat it** (another agent, another model, a person): run `package/build.sh DIR`, but give the evaluator `EVIDENCE.md` and `ROUND2.md` only after the first round is saved. The script does not copy these two. Do not show this folder's `results/` or `protocol.md`.

**What each evaluator had**

| | First | Second |
| --- | --- | --- |
| Round 1 | the package; knowledge of all earlier work, including the experiments on A; wrote catalogue, rules and protocol | the package. Shown by the environment without being asked: general working rules, this project's `AGENTS.md`, subjects of recent commits |
| Round 2 | the evidence, no new information. Had **read the second evaluator's first round** before writing the changes; used only the evidence for them. What was learned from the other is in the comparison instead | `EVIDENCE.md`, `ROUND2.md`; not the other's judgements |

The second evaluator's 122 tool calls were checked afterwards by script: no path of work outside the folder, no network, no build. This relies on the paths written in the commands.
