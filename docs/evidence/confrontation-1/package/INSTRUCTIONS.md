# Task: what happens, and does it meet the guarantee?

`COMPOSITIONS.md` defines six ways, on paper, to give state of the AROS C libraries an owner and a lifetime. Nothing in it is implemented. `SCENARIOS.md` has nine situations with 26 numbered expectations, all mandatory. Examine each of the six definitions in each situation.

**Do not rank, total, recommend or choose.** Do not complete a definition (rule M1). No definition gets credit for a mechanism that it does not have (R8). Judge the definition as written, not what its author may have meant.

**The definition is judged together with the present behaviour that it declares unchanged.** `origin` then says that a failure comes from the present system.

**Not judged,** because a definition waits for a decision there (`COMPOSITIONS.md`, section 6a): **CS7 for AC2** (N1) and **CS8 for AC4** (N2). Write neither course nor verdict for them. In **CS4, AC5 is judged only for a program linked in the ordinary way** (N3); say so in the reason.

## Material (only this folder)

| | |
| --- | --- |
| `COMPOSITIONS.md` | the definitions. Section 2 has what is the same for all; "Present behaviour" there describes the existing system |
| `SCENARIOS.md`, `CATALOGUE.md` | situations and expectations, with their origin |
| `RULES.md` | rules R1 to R8, D1, D2, M1, M2. **Read them first** |
| `CONTRACT.md` | conditions and principles |
| `src/model-A` | source of the present system. Use it where a definition relies on present behaviour |

Links were removed from the texts. Read only; build and run nothing.

## Step 1: courses, without any verdict

For each scenario and composition: what happens, in order, *by the definition*? Name the row you rely on, such as `AC3/9`. Mark where the definition is silent, postponed, or relies on present behaviour. Do not use *meets*, *violates*, good or bad. Where several compositions have the same course **by the same mechanism**, write it once and name them; name the difference if there is one.

`results/courses.json`: list of objects: `scenario`, `compositions` (list), `course`, `rows` (list), `open` (what is silent or postponed, or empty), `present` (behaviour of the present system that is relied on, with source, or empty).

**Finish step 1 for all scenarios before you begin step 2, and do not change it afterwards.** If you find a mistake, record it in the report.

## Step 2: verdicts

`results/judgements.json`: list of **149** objects (26 expectations for 6 compositions, without the 7 that are not judged), all values text:

| Field | |
| --- | --- |
| `id` | such as `CS2.3` |
| `composition` | `AC1` to `AC6` |
| `verdict` | `meets`, `violates`, `insufficient`, `scope undetermined` |
| `reason` | from the course; for *meets* a positive foundation and why the coverage suffices (D1) |
| `witness` | for *violates*: the concrete course, and why its preconditions are in scope (D2, R3). Otherwise empty |
| `ground` | `existing evidence` (source, documentation), `consequence of the definition`, `prediction`, `undetermined` |
| `origin` | for all but *meets*: `composition`, `common to all`, `present system`, `definition is silent`, `contract` |
| `same_as` | verdicts that rest on the same mechanism or weakness (R7), such as `AC1, AC4` |
| `extension` | what would have to be **added** to the definition to meet it, with its consequence, dependence and cost (R8); empty if nothing. It does not change the verdict |
| `confidence` | `high`, `medium`, `low` |

A *presupposition* or *limit* that the text states is part of the definition. A stated limit does not excuse the violation of a mandatory guarantee, and is not one by itself.

Before finishing, check that expectations of equal structure got equal verdicts (R7). Write the file after every few scenarios, so that nothing is lost.

## Step 3: report

`results/report.md`, up to 2500 words: 1. for each composition: contradictions, properties founded positively, limits, what is undetermined; no comparison of merit; 2. costs and adaptations that these scenarios brought out, described only; 3. faults of the definitions, the scenarios, the rules; **any scenario that you find loaded for or against a composition**; 4. what only a running system could show; 5. what you did not examine, and which of your judgements you trust least.
