# Evidence: check of the revised rules

2026-12-25, nothing was built or run. Results: [rules-check.md](../../rules-check.md).

| | Content |
| --- | --- |
| [protocol.md](protocol.md), [select.py](select.py), [selection.tsv](selection.tsv), [key.tsv](key.tsv) | published before any judgement (`25c7357`) |
| [package/](package/) | everything the evaluators were given; `build.sh` fetches the sources |
| [results/codex/](results/codex/), [results/claude/](results/claude/) | as delivered, committed before the comparison |
| [results/comparison.tsv](results/comparison.tsv) | every case, with the origin of differences |

Codex: `gpt-6.1-sol`, reasoning effort *high*, codex-cli 0.179.0, in a `bwrap` container that showed the system, the program, its login and its folder; web search off, no helper agents. Claude: a fresh agent of the author's model. Same prompt, except that Claude's names its folder and what not to read. The package was unchanged afterwards, compared by checksums. The full logs stay on the working machine.
