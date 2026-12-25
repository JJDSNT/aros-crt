# Architectural test-driven development

Method, set by the project owner on 2026-12-25 and kept as [principle 11](../AGENTS.md#principle-of-investigation-and-development). It says how contract, architecture and [qualification](qualification-suite.md) work on each other. It authorizes no test, no implementation and no mechanism.

## 1. The unit is the contract

**The unit of evolution is the coherence of the whole contract, not a single test.** A change that satisfies one scenario and damages another guarantee is not progress. The aim is not a green suite reached by local corrections, but a coherent architecture whose fitness the suite shows step by step.

We have an example. Restoring the slots ended contamination between programs, and turned the same state into lost memory (R1). By one scenario it was green.

## 2. Four things that must not be confused

| | What it is | What it may be used for |
| --- | --- | --- |
| **Grounded expectation** | states what must happen, with a foundation outside our own conditions | to judge |
| **Prediction** | says what the present system probably does, from the source | to choose what to examine |
| **Open question** | nobody can say yet what must happen | to be answered, never to be passed |
| **Experimental result** | what was observed, with its conditions | as evidence about the present system |

The catalogue keeps them in separate fields: `status` for the expectation, `today` for predictions and observations, `questions` for what is open. Between grounded and open stands the **assumption**: useful, consistent, weakly founded. It guides and does not decide.

## 3. The cycle

| Step | Content | Done when |
| --- | --- | --- |
| **0. Ground** | origin, need, foundation; what would refute it | the expectation is grounded, or recorded as open |
| **0b. Formalize** | an observable situation and result, without mechanism; validity of the test | somebody else could write the test from it |
| **Red** | an executed, valid test shows that a **grounded** expectation is violated | the violation is reproduced, and the test is known to pass where the guarantee holds |
| **Judge the Red** | is the system wrong, or the expectation? | the answer has a reason |
| **Green** | **all** applicable guarantees are shown, on the primary reference and then on every target | no guarantee was lost; open points are declared |
| **Refactor** | the architecture is simplified or made coherent, guarantees unchanged | the same guarantees are shown again |

- **Not Red:** a prediction, a failing experiment that looks inside, a crash of unknown origin, a deviation from an assumption or an open question.
- **Not Green:** the scenario that started the work passes; or the rest was not run.
- **Legitimate present behaviour starts green.** It has to stay so. Its tests need a deliberately broken variant to show that they can fail.
- **Refactor may not change a guarantee.** Who wants to change one goes back to step 0.

**Confrontation runs across all steps.** New evidence can lead from any point back to step 0, also after Green.

### When an expectation is revised

1. The reason comes from a text, a need or evidence, not from the difficulty of meeting it.
2. It is recorded: old wording, new wording, reason, scenarios, conditions and questions concerned.
3. **It is separate from the change that would profit from it:** another commit, before that change is judged, approved by the owner. Afterwards all solutions are judged by the new wording, also earlier ones.
4. A test may be corrected if it does not measure its expectation. That is not a revision of the expectation, and is recorded as well.

## 4. What a green suite does not show

[Principle 7](../AGENTS.md#principle-of-investigation-and-development) stays: passing everything is favourable evidence. It shows neither that the architecture is correct nor that the contract is complete. The suite contains the needs that we know. Its scenarios were written by those who wrote the conditions. It cannot show whether a solution is simple, understandable or right for AROS.

So a decision needs, beside the suite: a comparison of alternatives, cases unknown to the authors, and a judgement by people.

## 5. Where we stand

- **There is no formal Red and no formal Green.** No qualification test exists.
- 54 expectations are grounded. For 14 of them an experiment or an observed port has already shown a failure. They are the nearest candidates for a Red.
- 23 are assumptions, 26 are open.
- The first work of the method was step 0, and it changed the foundation: see the [review of the expectations](evidence/expectation-review/README.md) and the [review of the contract](contract-review.md).

## 6. Risks of the method

| Risk | Safeguard |
| --- | --- |
| Corrections grow scenario by scenario | Green is judged on the whole; no order of work follows from the list of scenarios |
| The suite becomes the contract | conditions and principles are the contract; scenarios illustrate it. A behaviour is not permitted because no scenario forbids it |
| Expectations are bent to fit a solution | section 3, revision |
| Open questions are settled by whoever implements first | declaring is not acceptance ([rules](qualification-suite.md#32-a-solution)) |
| What is easy to test gets the attention | roles and classes are shown together with missing coverage |
