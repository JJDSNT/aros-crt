# Task: review six definitions

You review the text `COMPOSITIONS.md`. It defines six ways, on paper, to give state of the AROS C libraries an owner and a lifetime. Nothing in it is implemented. **You do not judge which is good, do not rank, and do not say whether one meets a contract variant.** You examine whether the *definitions* are fit to be judged later by somebody who may not add anything to them.

Be critical. The author suspects omissions of their own. Do not repair the text silently: where you had to guess something in order to understand it, that guess is a finding. If something is sound, say so briefly; do not invent findings.

## Material (only this folder)

| | |
| --- | --- |
| `COMPOSITIONS.md` | the text under review |
| `VARIANTS.md` | the contract variants for which the compositions will later be judged |
| `CONTRACT.md`, `CATALOGUE.md` | conditions, principles; scenarios with their class (*mandatory*, *preserve*, *proposed*, *unresolved*) |
| `FACTS.md` | facts about the present system |
| `QUESTIONS.md` | the thirteen questions, and the rules M1 and M2 |
| `src/model-A` | source of the present system, for checking statements of fact |

Links were removed from the texts.

## Part 1: the definitions

For each of AC1 to AC6, and for the shared answers W1 to W8:

1. **Completeness:** is each of the thirteen questions answered, for every kind of state where the answers differ? Are *postponed*, *not applicable*, *dependent* used where due?
2. **Ambiguity, contradiction, implicit presuppositions.**
3. **Coherence** of responsibilities, mechanisms and life cycles. Walk through at least: ordinary start and end; a nested program; `Exit()`; a program in a process of its own; a library that stays loaded; a library's own worker; a part that goes on after its program; unloading; a callback; failure in the middle.
4. **Interactions** between mechanisms, also between shared answers and those of the composition.
5. **Correspondence:** does a mechanism that is really defined stand behind each property that the text claims or intends?

## Part 2: the common base

All six use **W1** (each memory block names its account) and **W2** (a register for the whole system leads from a descriptor number to its table).

1. For each of the two, and where it matters for each composition: is it
   - **(a)** a *necessary consequence* of founded guarantees. Then name the guarantee and show why nothing else would do;
   - **(b)** a *justified but replaceable* choice. Then name what is needed in truth, and at least one replacement that provides it, with its price;
   - **(c)** a presupposition that is *not sufficiently founded*?
   That all six use it is no argument.
2. The same question, more briefly, for the other shared answers.
3. **Did the common base materially narrow the diversity of the six?** Which differences did it remove or hide? Would a composition look substantially different without it? This is a critical examination of a possible premature convergence, **not** a new exploration of the whole space.

## Output

In `results/`:

**`findings.json`**: a list of objects, all values text:
`id` (F1, F2, ...), `place` (such as "AC3/6" or "W7"), `kind` (gap | ambiguity | contradiction | presupposition | lifecycle | interaction | mismatch | fact), `finding`, `witness` (a concrete course of events, or the two readings), `source` (file and place in the source or a text of the folder, or empty), `consequence` (what a later judge could not decide, or would decide wrongly), `remedy` (what kind of answer is missing; do not design it), `change` (wording | explicit presupposition | substantive), `weight` (blocks judgement | limits judgement | minor).

**`review.md`** (up to 3500 words): Part 1 in short, by composition, with what is sound; Part 2 in full; what you had to guess; what you did not examine.

Read only. Do not build or run anything from the source.
