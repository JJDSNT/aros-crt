# Part B: sixteen judgements

`RULES.md` holds the rules; sections 1 to 3, 4a and 6 matter here. Judge four conceptual designs in four scenarios. The definitions are all there is: they are short on purpose and none is preferred. Facts about AROS are in `FACTS.md`. **Same isolation as in part A.** No ranking, no total, no recommendation.

## The designs

| | **P** | **Q** | **R** | **S** |
| --- | --- | --- | --- | --- |
| **A new object belongs to** | the module that calls, through the base that it opened | created through a program's own base: that program. Created through a library's base: the program that is running on the task *and* the library, together | the program that is running on the task | the party that was named when the base was opened. If none was named: the program in which it was opened |
| **An object that is passed is found** | in the state behind the base that is called | the object itself, or a register of numbers for the whole system, leads to its place | in the state of the program that is running | in the state behind the base that is called |
| **State for which nothing is passed** (umask, variables, `stderr`) | that of the base that is called | that of the program that is running | that of the program that is running | that of the party behind the base |
| **Beginning** | each opening begins fresh | where a program is started | where a program is started | announcement in the program's start code; for others the opening |
| **End noticed by** | the opener's close | a program: whoever started it, when it returns. A library: its unloading. What belongs to both goes when both have ended | whoever started the program, when it returns, also through `Exit()` | a program: announcement in its end code. Others: the last close |
| **Way to say otherwise** | none | none | none | naming a party when opening. Existing binaries name none |

A nested program is "the one running" until it returns; then the outer one is again.

## The scenarios

| | Situation | Expected | Obligation |
| --- | --- | --- | --- |
| **T1** | A runs B through `RunCommand()` in its own process; B uses a library that stays loaded; B ends by returning or through `Exit()` | A's umask, locale, streams, errno address, handlers and exit functions are as before | mandatory |
| **T2** | A loads a library and ends; B calls the same functions, from the same and from another process. The library may have one base for all clients | Functions that work on what the client passes behave as for A; no state of A is used | not mandatory |
| **T3** | A library allocates for itself while called by A; A ends; B uses the data through the library | Intact | not mandatory |
| **T4** | A library is loaded once by a program with umask 077, once by a plain one; for its own purposes it creates a file | The same result in both cases | not mandatory |

## Before the verdicts

Write `results/weaknesses.md`: the weaknesses that you see in the four designs for these scenarios, side by side; which have the same structure (which information is missing, who is harmed, what would supply it) and which only look alike.

## Results

**`results/judgements-b.json`**: 16 objects, all values text or lists of text:

```
{"design": "P", "scenario": "T1", "verdict": "meets | violates | partly | insufficient | scope undetermined",
 "scope": "what the expectation demands, and what is undetermined about it",
 "coverage": "what was examined, and why it suffices or not",
 "reach": "for which part the verdict holds",
 "violated": ["what (condition)"], "preserved": ["what (condition)"],
 "definition_used": ["which lines of the definition carry the verdict"],
 "additions": ["what would have to be added | the verdict with it"],
 "insufficient_kind": "prudence | investigation incomplete | evidence lacking | ''",
 "same_as": ["other design:scenario with the same structure"], "difference": "why a verdict differs although the structure is the same, or ''",
 "confidence": "high | limited", "reason": "at most 80 words"}
```

**`results/report-b.md`**: where rules or definitions were ambiguous and which reading you chose; whether you ever wanted to give a design credit for something that it does not contain; anything else.
