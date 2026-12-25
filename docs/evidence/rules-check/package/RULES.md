# Rules for judging

You judge what the **source** shows. Nothing is built or run. An author's comment is a hint, not a proof.

## 1. Verdict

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

## 2. The path

- Name the path from a caller that is in use to the effect, with places in the source, **including the place that installs, enables or selects each mechanism on it**. This holds for *meets* and for *violates*. A function that exists is not yet one that acts, and must apply to the case at hand.
- *Meets* needs the absence of a path that breaks it, not only one path that works. Name the entry points that you examined.

## 3. Conditions, possibility, confidence, frequency

Four separate statements. Never let one word stand for two of them.

1. **Path:** *complete* (every step has a place) or *incomplete* (say which step is missing).
2. **Preconditions**, one by one: what must be the case for the path to be taken, and whether that is **admissible**. *Admissible* needs a ground: the place in the contract, an interface or the source that allows it, and that nothing in the source excludes it. "I found nothing that prevents it" is no ground. Otherwise: *not established*, or *excluded*.
3. **Confidence** in your analysis: *high* or *limited*; if limited, what you did not read or verify.
4. **Frequency:** *unknown*, unless there is evidence. A path that is seldom taken is still a path.

*Violates* needs a complete path and admissible preconditions. If the admissibility cannot be established, the answer is *insufficient*, and you describe the path.

## 4. Cause, for *violates* and *partly*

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

## 5. Comparing two revisions

1. Take the insufficiencies that you find in the older side and that the change leaves in place. Does it make the effect of any of them new, larger or more frequent?
2. Does the change bring insufficiencies that did not exist before?
3. Which legitimate properties held before and are no longer preserved?

## 6. What the judgement rests on

Beside each verdict: **tried** (by whom, revision, target), **reported** in use, or **read only**. This describes the evidence and not whether the judgement is right. Evidence from another revision or for another question is not evidence for this one: say so.

## What else

- Judge each case for itself. Do not favour a model. Look as hard for what works as for what does not.
- No total, no score, no recommendation.
