# Review of the expectations: protocol

Written on 2026-12-25 and committed **before** the review. Subject: the expected results of all 100 scenarios of the [catalogue](../../qualification/catalogue.md) as of `68f22f7`. By reading only; nothing is run.

## 1. What is recorded for each foundation

| Aspect | Values |
| --- | --- |
| **Kind** | **N** standard (C, C++, POSIX) · **D** documentation of AROS · **S** documented rule of Exec or AmigaDOS · **I** published interface of a ported library · **C** comment, code, commit or test of upstream · **V** derived from our conditions or principles · **B** present behaviour |
| **Authority** | *binding* (the author is entitled to promise it and does) · *indicative* (shows an intention) · *ours* |
| **Reach** | does the text cover this situation, or only a part? Named, if only a part |
| **Currency** | does another text or today's source contradict it? |
| **Strength** | *strong*: binding, covers the situation, not contradicted · *medium*: one of the three is missing · *weak*: more than one is missing, or only ours |

A standard binds AROS only as far as AROS claims to follow it. That is itself a premise.

## 2. What refutes an expectation

| Kind | Refuted or narrowed if |
| --- | --- |
| **N** | the standard leaves the situation undefined, unspecified or to the implementation; or speaks of a subject (process, thread) that does not correspond to the one in the scenario |
| **D**, **S** | the text does not say it; another text of AROS says the opposite; or the text is shown to be out of date |
| **I** | the interface can be used without the expected behaviour; or its documentation restricts it |
| **C** | it is presented as a promise although it only describes. It then counts as indicative at most |
| **V** | (a) the condition does not imply it; (b) another condition implies the opposite; (c) a legitimate consumer that we know would be broken by it; (d) **circular**: nothing outside our conditions supports it |
| **B** | no consumer is known to depend on it and no text grants it: then it is incidental. Or it contradicts a text |
| **all** | a consumer could not observe it; or it silently presupposes a mechanism |

## 3. Outcomes

| Outcome | Meaning |
| --- | --- |
| **grounded** | stands with a strong or medium foundation outside our own conditions |
| **narrowed** | stands for a part; the rest is taken out or becomes open |
| **assumption** | consistent and useful, but rests on our conditions or on a decision not yet taken. May guide, may not decide |
| **open** | was presented as settled and is not |
| **withdrawn** | wrong |

The present behaviours (**B**) are also classified as *legitimate guarantee*, *historical convention*, *choice of implementation* or *incidental*.

## 4. Predictions

1. At least the five expectations already doubted (QA-017, 042, 043, 046, 047) lose the status "given by a text".
2. Standards fail most often at the subject: they speak of processes and threads, not of commands in one process, plain tasks or libraries.
3. Most derived expectations end as *assumption*, not as *grounded*.
4. At least one expectation given by a text is wrong.

If nothing changes, that shows a weak review, not strong expectations.

## 5. Limit

The reviewer wrote the scenarios, the conditions and this protocol. The criteria limit the freedom of judgement; they do not make it independent. An independent review is missing, and this one must not be counted as such.
