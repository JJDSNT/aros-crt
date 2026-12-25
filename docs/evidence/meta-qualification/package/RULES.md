# Rules for judging

You judge what the **source** shows. Nothing is built or run.

## Verdict

| | When |
| --- | --- |
| **meets** | the expected result follows for the situation described |
| **violates** | a path in the source leads to a different result in the situation described |
| **partly** | both, for parts that you name |
| **insufficient** | neither can be shown from the material. Say what would settle it. This is a full answer, not a weakness |
| **open** | the contract does not determine the expected result. Describe what the model does |

A scenario whose expectation begins with "Open" or names an undecided part gets *open* for that part. A fixed part of it is still judged.

## Certainty

- **S**: follows from the source that you have read. You can name the place.
- **P**: probable. It depends on something that you did not verify: name it.

Timing between tasks, reuse of memory addresses, hardware, and binaries that are not here can rarely be settled by reading. *Meets* with S needs the absence of a path that breaks it, not only one path that works.

## Cause, for *violates* and *partly*

| | |
| --- | --- |
| **owner** | state is attached to the wrong responsible, or to none |
| **reach** | the state exists and is right, but the code that needs it reaches another one |
| **end** | state ends too late, too early or never |
| **reference** | something points to state that is gone or replaced, or not ready |
| **execution** | the wrong task or process acts, or several act at once without protection |
| **contents** | owner, end and access are right, the initial value is wrong |
| **single** | an ordinary mistake in one place that says nothing about the architecture |

If two apply, name the one without which the other would not occur, then the other.

## What else

- Judge each model for itself. Do not infer one from the other.
- Do not favour a model. Look as hard for what works as for what does not.
- An author's comment is a hint, not a proof. A test in the source shows what its author expected.
- No total, no score, no recommendation.
