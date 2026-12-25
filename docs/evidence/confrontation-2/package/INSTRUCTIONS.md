# Task: what happens, and what is it worth under each contract variant?

`COMPOSITIONS.md` defines six ways, on paper, to give state of the AROS C libraries an owner and a lifetime. `MODIFICATIONS.md` changes them in named points and goes first. You examine the modified ones, AC1′ to AC6′. `VARIANTS.md` has four variants of a contract, CV1 to CV4; none is adopted or preferred. Nothing is implemented.

**Do not rank, total, recommend or choose, neither compositions nor variants. Do not complete a definition** (M1). No credit for what the text does not have (R8). A shared mechanism counts once (R7). A composition that does not fulfil one variant is unsuited to that variant, and nothing more.

## Material (only this folder)

`RULES.md`: **read it first**. `SCENARIOS.md`, `CATALOGUE.md`, `CONTRACT.md`. `src/model-A`: source of the present system, to check facts that a definition relies on. Links were removed. Read only; build and run nothing.

## Step 1: courses, without variants and without any verdict

`results/courses.json`: list of objects, values text unless noted: `scenario` (`CS9` to `CS17`), `compositions` (list), `course`, `rows` (list, such as `AC2/6`, `N3`), `open`, `present`; for CS12 also `property`, `permission`, `validity`, `resolution`. What happens, in order, by the text, silent and adapted. No *meets*, *fails*, good or bad. One course for all that share the mechanism. Include CS14 and the described part of CS17. **Finish it before step 2 and do not change it afterwards.**

## Step 2: outcomes, then verdicts

One file for each scenario, `results/judgements-CS9.json`, `-CS10`, `-CS11`, `-CS12`, `-CS13`, `-CS15`, `-CS16`, `-CS17`: lists of objects, one for each id and composition, **150 in all** (25 ids, 6 compositions), all values text:

| Field | |
| --- | --- |
| `id`, `composition` | `CS9.1`; `AC1` to `AC6`, meaning the modified one |
| `outcome` | the answer to the question, **independent of any variant**: `yes`, `no`, `depends`, `not defined`; for CS12.1 and CS12.2 `client`, `library`, `depends`, `not defined`. For CS12.3, CS12.4, CS12.7 and CS17.1 the question is whether harm *can* happen: `yes` means harm |
| `reason` | from the course, with rows; for a good result a positive foundation and why the coverage suffices |
| `witness` | the concrete course, where something fails or does harm |
| `adapted` | the outcome if the module uses what the composition offers for this case; `same`, or `nothing offered` |
| `adaptation` | what the module's author has to do, and its kind: `expresses a legitimate responsibility`, `removes a workaround`, `compensates a deficiency`, `shifts responsibility`; or empty |
| `CV1`, `CV2`, `CV3`, `CV4` | verdict on the **silent** case (CS13.4 and CS13.5: on the case as described): `meets`, `violates` (only mandatory), `not fulfilled` (not mandatory), `partly`, `insufficient`, `scope undetermined`, `not demanded` |
| `scope` | for a failing use: legitimate and in scope, expressly unsupported, or undetermined, with the ground |
| `ground` | `existing evidence`, `consequence of the definition`, `prediction`, `undetermined` |
| `same_as` | outcomes that rest on the same mechanism |
| `confidence` | `high`, `medium`, `low` |

The column *Demanded in* of `SCENARIOS.md` tells which variant asks for what; elsewhere the verdict is `not demanded`. If you think that the column is wrong, follow it and say so in the report.

Before finishing, check that outcomes of equal structure are equal (R7), and that every file is valid JSON.

## Step 3: report

`results/report.md`, up to 2500 words: 1. for each composition: what it provides without any word from the module, what only with adaptation, what not at all; costs and commitments, described; 2. **for each variant:** what it obtains and what it gives up, across the compositions; which demands conflict; 3. CS12: what the four notions show, and whether a weakness is one of a composition or of descriptor numbers as such; 4. CS14; 5. which questions could be decided by reasoning alone, and which only a running system can answer; 6. faults of definitions, scenarios, variants, rules; loaded scenarios; 7. new findings, classed as *founded violation*, *insufficient evidence* or *scope undetermined*; 8. what you did not examine, and which judgements you trust least.
