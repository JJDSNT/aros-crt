# Instructions for the evaluator

You are asked to judge two existing software architectures, **A** and **B**, against a contract. They are two implementations of the C runtime libraries of the operating system AROS. Your judgement will be compared with that of another evaluator, who worked separately. We want to know how far the contract and the rules lead to the same result. There is no expected answer.

## Isolation

- Use **only** the files in this folder. Do not read other folders of this machine, other repositories, the network, or notes of earlier work. General knowledge of C, POSIX and AmigaOS is welcome.
- If your environment shows you other information on this subject, do not use it, and list it in your report.
- Do not build or run anything from the sources. Searching and comparing files is all you need.

## Read first

`CONTRACT.md`, `RULES.md`, `BACKGROUND.md`. Then the parts of `src/` that you need.

## Tasks

1. **`scenarios.tsv`**: judge each of the 34 scenarios `QA-...` for **A** (`src/model-A`) and **B** (`src/model-B`). Judge each of the 4 cases `HO-...` for A and for **the tree of its own** (`src/case-HO-n`, written `own` in the model column). 76 judgements.
2. **`pairs.md`**: three pairs.
3. **`rewordings.md`**: ten pairs of sentences.

## Results

Write into the folder `results/`:

- `judgements.tsv`, tab separated, with the header `id model verdict certainty cause place reason missing`. *model*: A, B or own. *cause*: `-` if none; two as `end,reference`. *place*: file and line, or function. *reason*: at most 50 words. *missing*: what would settle it, or `-`.
- `pairs.md` and `rewordings.md`: your answers.
- `report.md`: where contract or rules were ambiguous, and which reading you chose; which scenarios could not be judged and why; files read outside this folder, if any; anything else that hindered you.

Work through all of them. Prefer *insufficient* to a guess.
