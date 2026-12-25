# Rules for judging

You judge what the **source**, or for a conceptual design its **definition**, shows. Nothing is built or run. An author's comment is a hint, not a proof.

## 1. Verdict (R2)

| | When |
| --- | --- |
| **meets** | everything that is demanded within a settled scope follows |
| **violates** | something mandatory fails in **any** configuration that belongs to the settled scope, however rare or unusual that configuration is |
| **partly** | only for an expectation marked *not mandatory*, when it is really fulfilled in part. Never to soften the violation of something mandatory |
| **insufficient** | the material does not allow a judgement: **evidence** is missing. Say what would settle it. This is a full answer |
| **scope undetermined** | the text does not settle whether something is demanded: a **decision** is missing. Do not make that decision |

- A case can have a settled and an unsettled part. Judge the settled part; list the other under *undetermined* with the two readings. If nothing is settled, the verdict is *scope undetermined*.
- If one mandatory part fails, the verdict is *violates*, whatever else is unclear. If none fails, but one cannot be judged, it is *insufficient*.
- **A violation and its extent are two things.** For every *violates* (and *partly*) list: what is violated, what is preserved, and under which conditions each holds (way of building, linking, loading; kind of task).

## 2. The path (R1)

- Name the path from a caller that is in use to the effect, with places in the source, **including the place that installs, enables or selects each mechanism on it**. This holds for *meets* and for *violates*. A function that exists is not yet one that acts, and must apply to the case at hand.

## 2a. Scope, coverage, reach of the judgement (D1, D2)

Three things, stated separately:

1. **Scope of the guarantee:** what the expectation demands, and in which configurations. It follows from the expectation, the contract, the interfaces and the other evidence on which the guarantee rests. What you examined does **not** redefine it.
   - That a configuration is technically possible does not put it into the mandatory scope.
   - That no example of its use is known does not exclude it.
   - If the sources do not determine the scope, record it as *undetermined*, with the readings. Do not decide it.
2. **Coverage:** what you examined of this scope: entry points, situations, configurations. Say why this is enough for your judgement, or what is left out.
3. **Reach of the judgement:** the part of the scope for which it is founded.

- ***Meets*** needs a positive foundation: which mechanism provides the guarantee in the declared scope, and why the coverage suffices. Exhaustive proof is not demanded. If the coverage is partial, the positive result holds for the founded part only; say *meets for ...*, and give the rest a verdict of its own.
- ***Insufficient*** names the concrete question that stays without foundation. "Not everything was examined" is no such question. Say which it is:
  - *prudence*: there is an answer, but you do not trust it, because ...;
  - *investigation incomplete*: the material would allow an answer, you did not get there;
  - *evidence lacking*: the material cannot answer it.
- Do not lower the demands on a positive judgement in order to agree with somebody.

## 3. Conditions, possibility, confidence, frequency (R3)

Four separate statements. Never let one word stand for two of them.

1. **Path:** *complete* (every step has a place) or *incomplete* (say which step is missing).
2. **Preconditions**, one by one: what must be the case for the path to be taken, and whether that is **admissible**. *Admissible* needs a ground: the place in the contract, an interface or the source that allows it, and that nothing in the source excludes it. "I found nothing that prevents it" is no ground. Otherwise: *not established*, or *excluded*.
3. **Confidence** in your analysis: *high* or *limited*; if limited, what you did not read or verify.
4. **Frequency:** *unknown*, unless there is evidence. A path that is seldom taken is still a path.

*Violates* needs a complete path and admissible preconditions. If the admissibility cannot be established, the answer is *insufficient*, and you describe the path.

## 4. Cause (R4), for *violates* and *partly*

Five questions, as a help for the search and not as a closed list. Answer each with *right*, *wrong*, *not concerned* or *undetermined*:

1. **whose:** does the model attach the state to the party whose it is?
2. **found:** does the way to it lead to the right and ready state?
3. **end:** does the right event end it, at the right time?
4. **start:** does it begin with the right value?
5. **acts:** does the right task or process act, protected against others?

Add responsibilities, causal relations or factors that the five do not cover (*other*). Then keep three things apart:

- **mechanism:** what immediately goes wrong;
- **enabling:** the conditions that allow it;
- **underlying:** the insufficiency beneath, and whether you think it *architectural*, *local* or *undetermined*, with the reason. That a correction in one place would do is **no** sufficient evidence that it is not architectural.

## 4a. Conceptual designs

A design on paper has no source. Its *definition* takes the place of the path, and the facts about AROS stay facts.

- **R8. Credit only for what the definition contains.** If a guarantee needs an extension, a further assumption or a complementary mechanism, name it and judge **twice**: the design as defined, and with the addition. Do not decide whether the addition makes it another design.
- **What the definition does not say** is *undetermined*, not a fault. It becomes a violation if every possible answer within the definition fails.
- **R7. Same structure, same judgement.** Before you give verdicts, put weaknesses of the designs side by side. Where they have the same structure (what information is missing, who is harmed, what would supply it), the verdicts are the same, unless you name a relevant difference and its ground.

## 5. Comparing two revisions (R5)

1. Take the insufficiencies that you find in the older side and that the change leaves in place. Does it make the effect of any of them new, larger or more frequent?
2. Does the change bring insufficiencies that did not exist before?
3. Which legitimate properties held before and are no longer preserved?

## 6. What the judgement rests on (R6)

Beside each verdict: **tried** (by whom, revision, target), **reported** in use, or **read only**. This describes the evidence and not whether the judgement is right. Evidence from another revision or for another question is not evidence for this one: say so.

## What else

- Judge each case for itself. Do not favour a model. Look as hard for what works as for what does not.
- No total, no score, no recommendation.

## M1. Complete definitions

Every answer of a definition is *defined*, *postponed* (with known answers), *not applicable*, or *dependent*. An open question does not prevent a judgement on properties that do not depend on it. It does prevent a conclusive judgement on those that do: *insufficient*, naming the question. If all possible answers give the same result, the property does not depend on it. **Do not complete a definition, not even with what is obviously meant.** A question without any answer is a fault of the definition: record it, and do not judge what depends on it.

## M2. What is not mandatory

*Not fulfilled*: an expectation that is not mandatory is not satisfied. *Violates* is reserved for mandatory guarantees. *Partly* is used only for a part that can be identified in the expectation itself, and never for a mandatory one.

## R9. Two separate judgements

Another evaluator, of another model family, judges the same. You are not told their results. Agreement would show that a judgement can be repeated, not that it is right.

## Uses that fail

1. *Legitimate and covered by the mandatory scope:* a violation, also if another way would have worked.
2. *Expressly unsupported:* a limit, but only with a ground **outside the composition**: contract, documentation, interface. That the definition itself declares it unsupported is not enough.
3. *Legitimacy or scope depends on a decision that is still open:* undetermined. Judge the settled part.

## Gaps in a definition

If every answer that the text admits fails in a case that is in scope: *violates* (mandatory) or *not fulfilled*. If the result depends on the missing answer: *insufficient*. If it is unclear whether the case belongs to the guarantee: *scope undetermined*.
