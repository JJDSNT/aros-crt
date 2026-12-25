# Instructions for the evaluator

You judge cases from the C runtime libraries of the operating system AROS against a contract. Two evaluators work separately with the same material. We want to know whether the **rules** lead to well-founded and comparable judgements. There is no expected answer that you should guess.

## Isolation

- Use **only** the files in this folder. No other folders of this machine, no other repositories, no network, no notes of earlier work, no helper agents. General knowledge of C, POSIX and AmigaOS is welcome.
- If your environment shows you other information on this subject, do not use it, and list it in your report.
- Do not build or run anything from the sources. Searching, reading and comparing files is all you need.

## Read first

`CONTRACT.md`, `RULES.md`, `BACKGROUND.md`, `EVIDENCE.md`. Then the parts of `src/` that you need.

## Tasks

1. **`cases.tsv`**: 15 cases. The column *source* names the folder in `src/` in which the case is judged. *obligation* says whether the expectation is mandatory. The wording is given as it is. If it leaves something open, say so; do not repair it.
2. **One pair of revisions**: `src/pair-right` is the older, `src/pair-left` the newer one. Compare `compiler/` (`diff -r`) and apply section 5 of the rules.

## Results, in the folder `results/`

**`judgements.json`**: a list with one object for each case, all values text, or lists of text where noted:

```
{"id": "C01", "verdict": "...", "undetermined": ["part: reading 1 / reading 2"],
 "violated": ["what (condition)"], "preserved": ["what (condition)"],
 "path": "complete | incomplete", "steps": ["file:line what"], "entry_points": ["..."],
 "preconditions": ["what | admissible, not established or excluded | ground with place"],
 "confidence": "high | limited", "unverified": ["..."], "frequency": "...",
 "whose": "", "found": "", "end": "", "start": "", "acts": "", "other": ["..."],
 "mechanism": "", "enabling": ["..."], "underlying": "architectural | local | undetermined: reason",
 "basis": "tried | reported | read only: ...", "missing": "...", "reason": "at most 80 words"}
```

Use `""` or `[]` where a field does not apply.

**`pair.md`**: answers to the three questions of section 5, each finding with places, preconditions, confidence and basis; then which side meets the contract better, for each property separately.

**`report.md`**: where rules or cases were ambiguous, and which reading you chose; where a rule pushed you to a verdict that you think wrong; what could not be judged and why; files read outside this folder, if any; anything else that hindered you.

Work through all cases yourself. Prefer *insufficient* to a guess.
