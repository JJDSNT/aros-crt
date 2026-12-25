# Task: what happens, and does it meet the guarantee?

`COMPOSITIONS.md` defines six ways, on paper, to give state of the AROS C libraries an owner and a lifetime. `MODIFICATIONS.md` changes each of them in named points. You examine the **modified** ones, AC1′ to AC6′: the text of `COMPOSITIONS.md` with the changes of `MODIFICATIONS.md`, which go first, and nothing else. Where `COMPOSITIONS.md` says *open: N1* to *N3*, the modification is the answer. Nothing is implemented.

**Do not rank, total, recommend or choose. Do not complete a definition,** not even with what is obviously meant. No credit for a mechanism that the text does not have. The present behaviour that a definition declares unchanged is part of what is judged.

## Material (only this folder)

`SCENARIOS.md` and `CATALOGUE.md`: situations, expectations, origin. `RULES.md`: rules; **read them first**. `CONTRACT.md`: conditions and principles. `src/model-A`: source of the present system; use it to check facts that a definition relies on. Links were removed. Read only; build and run nothing.

## Step 1: courses, without any verdict

`results/courses.json`: list of objects `scenario`, `compositions` (list), `course`, `rows` (list, such as `AC2/6`, `N3`), `open`, `present`. What happens, in order, by the text? No *meets*, *violates*, good or bad. The same course by the same mechanism is written once. **Finish it before step 2 and do not change it afterwards.**

## Step 2: verdicts

`results/judgements.json`: list of **74** objects, values text:

| Field | |
| --- | --- |
| `id` | `CS1a.1`, `CS1a.2`, `CS1b.1`, `CS1b.2`, `CS3.1` (AC6 only); `CS2F.1`, `CS2F.2`, `CS2U.R`, `CS2U.N`, `CS7.1` to `CS7.4` (all six); `CS4T.1`, `CS4T.2` (AC2, AC5); `CS5.1`, `CS5.2` (AC1, AC2, AC5, AC6); `CS8.1` to `CS8.3` (AC1, AC3, AC4) |
| `composition` | `AC1` to `AC6`, meaning the modified one |
| `verdict` | `meets`, `violates`, `insufficient`, `scope undetermined`; for `CS2U.N` also `not supported` |
| `reason` | from the course; for *meets* a positive foundation and why the coverage suffices |
| `witness` | for *violates*: the concrete course |
| `scope` | which configurations you considered, and for each that fails: `legitimate and in scope`, `expressly unsupported`, or `scope undetermined`, with the ground |
| `open_part` | what is not covered by the verdict, or empty |
| `ground` | `existing evidence`, `consequence of the definition`, `prediction`, `undetermined` |
| `origin` | for all but *meets*: `composition`, `modification`, `common to all`, `present system`, `definition is silent`, `contract` |
| `depends_on` | the modifications on which the verdict rests, such as `N1, N1b`, or `none` |
| `same_as` | verdicts that rest on the same mechanism or weakness |
| `confidence` | `high`, `medium`, `low` |

**How a failing configuration counts**

1. *Legitimate and covered by the mandatory scope:* a violation, **also if another way would have worked.**
2. *Expressly unsupported:* a limit, but only with a ground **outside the composition**: contract, documentation, interface. That the definition itself declares it unsupported is not enough.
3. *Its legitimacy or scope depends on a decision that is still open:* say so in `scope` and `open_part`. Judge the settled part; if nothing settled is left, the verdict is *scope undetermined*.

**How a gap in the text counts.** Not every gap is *insufficient*. If every answer that the text admits fails in an in-scope case: *violates*. If the result depends on the missing answer: *insufficient*, naming the question. If it is unclear whether the case belongs to the guarantee: *scope undetermined*.

**`CS2U.N`.** That a composition does not work with modules not linked again excludes nothing. But where the definition *supports* them, isolation stays mandatory. Is that support stated? If it is not supported: `not supported`. If it is, judge.

Before finishing, check that expectations of equal structure got equal verdicts.

## Step 3: report

`results/report.md`, up to 1800 words: 1. for each modified composition: contradictions, what is founded, limits, what is undetermined; no comparison of merit; 2. **does a modification change the character of its composition, or disturb something outside these scenarios?** 3. new findings, each classed as *founded violation*, *insufficient evidence* or *scope undetermined*; 4. faults of definitions, modifications, scenarios, rules, and any loaded scenario; 5. what you did not examine, and which judgements you trust least.
