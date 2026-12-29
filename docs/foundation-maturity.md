# Is the foundation mature enough?

> **Continued on 2026-12-25 in [Can we begin to formulate alternatives?](readiness.md)** after reading the [binary interface](binary-interface.md). G-feasible is closed as a question of principle: no family is excluded. Formulating and confronting on paper is possible; choosing (decision D) is still not.

Date: 2026-12-25, at the project owner's request. **Second version**, the same day, after the [adversarial review](adversarial-review.md) and the [principles for unusual contexts](ownership-principles.md). The first version is in the history (`8298dd6`). It closes nothing and starts nothing: the [roadmap](roadmap-2026-12-26.md) and all suspensions stay as they are.

## Result

1. **The problem can be stated, and owners assigned to the 15 settled kinds.** These statements have now met cases that were not chosen by us, and stood with corrections.
2. **What a run is can be proposed as a rule**, for the owner's decision. It no longer waits for further investigation.
3. **A mechanism still cannot be chosen.** Three gaps block it.
4. **The first set of criteria was flawed**, and is replaced (section 4). It counted quiet rounds and fulfilled items, neither of which measures understanding.
5. **What remains uncertain has changed in nature.** No open question threatens the statement of the problem in what we know. Those that remain are decisions, or concern particular mechanisms. The exception is software without source, which we cannot examine.

## 1. When does a gap block?

A gap blocks a decision only if all three hold:

1. **It matters:** two plausible answers lead to different decisions.
2. **It is dear to be wrong:** the decision is hard to undo, or breaks existing software.
3. **It can be closed** with effort in proportion. If not, it becomes a **stated assumption**, together with what would show it to be false.

Otherwise it refines. A gap can block one decision and only refine another.

## 2. Decisions and what they need

| Decision | Now | Before | Still missing |
| --- | --- | --- | --- |
| **A. State the problem:** causes, conditions, limits | **can be sustained** | working basis | nothing that blocks. Premise: documented promises bind |
| **B. Assign owners** to the 15 settled kinds | **can be sustained** | yes | nothing |
| **B2. Assign owners** to the seven open kinds | **each separately.** For a library's exit functions the *time* now follows (disuse) | no | environment: a decision between two claims |
| **C. Say what a run is,** who begins and ends it | **can be proposed** as a rule, by the [four questions](ownership-principles.md#4-from-principles-to-coverage) | definition only | the owner's decision; three contexts it does not settle |
| **D. Choose a mechanism** | **no** | no | G-feasible, G-compat, G-arch |
| **E. Say what upstream should guarantee** | can be prepared | the same | upstream |
| **F. Treat single defects** that need no contract | possible in principle | the same | each its own qualification; not started |

> **After the [design of the qualification suite](qualification-suite.md):** A stands; an addition to condition 1 is [proposed](contract-review.md#13-where-the-gap-lies), condition 3 stays. B stands for state that a *program* creates; what a library allocates, writes or reads is open (AQ-07, AQ-08). For D, a catalogue of requirements now exists, 53 of its expectations are grounded, 21 are assumptions, 25 open ([review](evidence/expectation-review/README.md)). It adds cost as a missing criterion.

"Can be sustained" means: with evidence, named premises, and known ways in which it could be wrong. It does not mean final.

## 3. The gaps

### 3.1 Gaps that block a decision

| Gap | Why we need to know | What depends on it | What holds without it | How it could close |
| --- | --- | --- | --- | --- |
| **G-run** (reduced) Three contexts that the principles do not settle: a group of modules, a program that continues in silence, and whether opening without closing counts as handing on | a mechanism has to do *something* in these cases | details of C; a requirement on D | A, B, and C for all other contexts | decisions; no further reading is needed to take them |
| **G-compat** Do existing binaries rely on present behaviour, knowingly or not? | a change could break software whose source nobody has | D; question 5 | A, B, C. Sources searched so far show no deliberate reliance | **not completely.** Becomes an assumption: "no reliance known", with trial on real software before adoption |
| **G-feasible** Can functions be separated from state, or state be created on first use, within the binary interface? | without this two families of solutions can be neither chosen nor rejected | the comparison in D | everything else | reading of genmodule and the interface |
| **G-arch** Do the mechanisms hold with several CPUs, on native systems and on m68k? | a mechanism right on one CPU may be wrong elsewhere | D only | the conditions, which do not mention a processor | experiments, **after** a mechanism is a candidate |
| **G-env** May `setenv()` in a program change the Shell? | both answers are in use | owner of the environment; how clean "clean at the end" is | the other 21 kinds | a decision; evidence on both sides is collected |
| **G-libexit** When do a library's exit functions and C++ destructors run? | today never, unless the library acts. The [principles](ownership-principles.md#2-principles) suggest disuse as the time | B2 for libraries; the C++ guidance | programs | a decision, prepared by reading how other systems do it |

### 3.2 Gaps that refine

| Gap | Would add | Why it does not block |
| --- | --- | --- |
| Directory and file lock after a retained base (predicted) | two more examples of condition 3 | umask, streams and memory already show it by experiment. **Needed before anybody claims these two effects** |
| Stream closed through another base (predicted) | size of the damage | the fault is plain in the source. The same reservation |
| Who holds what after `Exit()` (G1) | exact holders | matters only if release must be prompt, a choice of D |
| errno of a nested program (G7), reused address (G4), slot number with a new user (G6), current-base slot (G5) | cases for a test plan | they test a mechanism that is not chosen |
| What libraries keep in thread values (G8); is the next command in a Shell the same thread (P11)? | owner of thread values | the table of state does not include them. It would block a decision about pthread values |
| Other gaps of the foundation: `Exit()` in a separate process (G2), tasks that outlive a command (G3), emulation (G9), relative libraries (G10), native systems and m68k (G11), several CPUs (G12) | details of single mechanisms | G2, G3, G9 and G10 were largely answered by reading; G11 and G12 are part of G-arch |
| Which linked functions are really reached | better numbers | conclusions rest on single proven cases, not on counts |
| More modules and other images | better proportions | as above; a new *kind* of consumer would matter, a larger count would not |
| Frequency in daily use (G13) | priority | says how urgent, not what is right |
| Other open kinds (output, path mode, link library variables, directory between workers) | completeness | no fault depends on them so far |

### 3.3 Premises that could bring the foundation down

| Premise | If false | Exposed to refutation? | Result |
| --- | --- | --- | --- |
| **State of a program is private to its run** | conditions 1 to 3 lose their subject | three times | **stands, corrected**: unless the run hands it on |
| **Documented promises bind** | condition 3 shrinks to what C and POSIX demand; it does not vanish | no; only upstream can confirm it for AROS's own texts | an **assumption**, named as such |
| **The responsibilities are separate** | the order of work would change, not the faults | once on cases chosen by rule | **stands, corrected**: need is taken out, beginning and initial contents are added |

## 4. Criteria of sufficiency, revised

### 4.1 What was wrong with the first set

| Flaw | Consequence |
| --- | --- |
| **"The last round changed no condition"** | a quiet round may only mean weak questions. The first external survey was quiet about beginnings because nobody asked. And a round that refines counts against us, though it shows that the search works |
| **Fulfilled items were counted** (three met, four partly) | eight unequal things added up. One contradicted premise outweighs seven fulfilled items |
| **"Every fault falls under a responsibility"** | can always be met by adding a responsibility |
| **Nothing asked for predictions** | explaining known cases is cheap |
| **The authors judged themselves** | noted then, not remedied |

### 4.2 Three kinds of finding

| Level | A finding that | What follows | Examples |
| --- | --- | --- | --- |
| **1** | **contradicts a premise** | stop; decisions built on it are reopened | none so far among the premises of 3.3. Of our earlier hypotheses, "one missing contract" and "a run is what `RunCommand()` executes" fell this way |
| **2** | **changes the wording of a condition or a principle** | check which decisions used the old wording | hand-over by a run; beginning of state; initial contents; the common cause reworded |
| **3** | **adds a case, number or detail** | record it | more libraries of the same kind; the open file as owner |

What counts is the level and **whether a decision would have been different**. For decisions A and B no finding of the last three rounds would have reversed what they say; some would have made them incomplete. For D, two would have mattered: a rule "everything ends with the run" would have broken IntelGMA, and a list of living objects without the beginning would have missed seven cases. **That is a reason to have waited with D, and no reason to wait with A.**

### 4.3 The criteria

| | Question | Test | Now |
| --- | --- | --- | --- |
| **Explanatory power** | Does it explain cases that it was not made from, without new parts? | cases chosen by rule, with predictions fixed beforehand; count what fits, what needs a new part, what stays outside | **good for faults, with a new part.** 34 of 41 new cases fitted, 5 showed the missing beginning, 2 were indivisible. The new part has not been tested in its turn |
| **Consistency** | Can all conditions hold together, and with the system's rules? | look for a case in which meeting one breaks another | **one conflict found and resolved** (3 against handing on). One open: ending at the event and `Exit()`, which skips every act |
| **Resistance** | What did we try in order to refute it, and what fell? | the record; a search counts only if it could have failed | **real**: two of six predictions refuted, one partly; a cause reworded; a condition added. The conditions themselves were not contradicted |
| **Nature of the uncertainty** | Could what is still open change the *statement*, or only decisions and mechanisms? | for each gap: name the answer that would change the statement | **mostly decisions and mechanisms.** The exception is unknown binaries |
| **Independence** | Has somebody judged it who did not write it? | a recorded review | **weak**: the owner's reviews changed it repeatedly; no other technical reader. The cases are published so that this is possible |

**No sum is formed.** For a decision, ask whether a weakness touches *that* decision. For A and B, none does decisively. For D, the first, third and fifth do.

### 4.4 Going on, stopping, going back

- **Enough for a decision:** no open question whose plausible answers would lead to a different decision; premises named; at least one serious attempt at refutation.
- **Going back:** a finding of level 1, or one of level 2 that touches a decision already taken.
- **Neither a quiet round nor a fruitful one says anything by itself.** Ask what was tried and what level the findings had.

## 5. What we still need to understand

No work is started by this list.

| | Blocks | By |
| --- | --- | --- |
| **G-feasible:** what the binary interface allows: functions apart from state, state on first use, a separate end of *findable* | D | reading |
| **The three unsettled contexts and the environment** | details of C, requirements for D | decisions of the owner, later upstream |
| **G-compat:** present software | D | an assumption, then trial with real software; the [workarounds](workaround-patterns.md#5-our-foundation-in-this-light) give the first list |
| **G-arch:** several CPUs, native systems, m68k | D | experiments with a named candidate, which need the owner's authorization |
| Test of the order *ready, findable, gone* on cases from another year | nothing; strengthens A | reading |
| A reader from outside | nothing formally; the weakest point of all | the owner's choice |

## 6. Limits of this assessment

- The criteria were written by those whose work they judge, after the work. They may favour what we have.
- "Met" means met by our reading, not checked by others.
- The number of gaps says nothing. One contradicted premise weighs more than all of 3.2.
- The revised criteria come from the same hand as the first. Their use here is their first use.
