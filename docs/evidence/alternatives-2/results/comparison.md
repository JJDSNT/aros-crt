# Part B compared

2026-12-25. Sixteen judgements by each of two evaluators on four designs on paper. **They rank nothing.** Names: P is like OPENER, R like RUN, S like DECLARED, each as defined in [PART-B](../package/PART-B.md) without additions; Q is the *joint* form. The evaluators were not told.

| Codex / Claude | T1 nested program | T2 later client | T3 library's own data | T4 library's own file |
| --- | --- | --- | --- | --- |
| **P** | violates / meets | **partly** | meets / partly | insufficient / meets |
| **Q** | insufficient / meets | **meets** | **meets** | partly / violates |
| **R** | insufficient / meets | **partly** | insufficient / violates | partly / violates |
| **S** | **violates** | **partly** | insufficient / partly | partly / violates |

**6 of 16 agree** (bold). Origins of the ten differences, assigned by the author and not final:

| Origin | Cases | What happened |
| --- | --- | --- |
| **the definition is silent** | P:T4, Q:T1, R:T1, R:T3, S:T3 | "Fresh" does not say with which umask; "running" does not say how errno and inherited streams begin; "end" does not say whether state is unfindable or gone. Codex stops at the silence, Claude reads what is meant |
| **the rules have no word** | Q:T4, R:T4, S:T4 | a *not mandatory* expectation that fails. *Violates* is defined for mandatory ones. **Both evaluators reported this gap.** Claude says *violates*; Codex says *partly*, since some access modes are not affected by the umask |
| **scope of the scenario** | P:T1, P:T3 | is a setting kept by a *library* "A's umask"? Are libraries that open the C library once for each client included? Each evaluator states the reading chosen |

No difference is about a fact of AROS.

## What the first trial says about the rules

| | Observed |
| --- | --- |
| **D1** | scope, coverage and reach are given separately in all 32 judgements. For the first time both say *meets* in the same cases (Q:T2, Q:T3), with limits. **New question:** how much must a definition say before *meets* can rest on it? |
| **D2** | nobody excluded a configuration for lack of examples, or included one without saying so. It makes different readings visible; it does not remove them |
| **R7** | **each evaluator is consistent:** cases that one of them calls equal get equal verdicts, or a reason. Shared by both: P:T2 and S:T2; Q:T4 and R:T4; R:T3 and unnamed S:T3; Q:T1 and R:T1. The unequal marking of the first confrontation did not recur: R's silent library is marked no more mildly than S's. They do not always agree on *what* is equal (P:T1 and S:T1: only Codex) |
| **R8** | works in this trial. Additions are judged apart, and both list credits that they wanted to give and withheld |

R7 and R8 are **tried once, not qualified.**

## Expected and found

- As expected: T3 and T4 for R; T4 for Q; T2 for P; the divided S:T3; `Exit()` for S.
- **Not expected:** that S:T1 fails already without `Exit()`: a library with one base, opened by the outer program, still acts for it while the inner one runs.
- **Not expected, against Q:** (1) in `posixc` of model A program and library have the *same* base, so the library's creation is not recognized as such, and Q:T3 does not hold there; (2) numbers 0 to 2 exist in every program, so a register for the whole system cannot tell them apart. The source of A agrees: it registers only numbers above 2.
- **Suspected bias confirmed:** Q meets three of four *here*. The scenarios do not contain its cost, results of clients that stay until unloading. Both the expectation and Claude's report say so. **Nothing about Q's merit follows.**

## Deficiency that matters for a confrontation

Five of ten differences come from definitions that do not answer some of the [questions of the space](../../../responsibility-space.md#1-the-questions): content at the start, and the different meanings of an end. With such definitions, judges compare what they supply themselves. **No further judgements were made.** Laid before the project owner in [the questions](../../../confrontation-questions.md#6-what-a-confrontation-needs-besides).

## Limits

Small numbers; the author wrote definitions, scenarios and this assignment. Codex ran part B as a new session with its part A in the folder; Claude continued its own. Claude's environment showed it a message of the project owner on this subject. Checked by script: no work outside the folders except two helper scripts of Claude's in the directory above, removed by itself; no network.
