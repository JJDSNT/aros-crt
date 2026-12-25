# Is the foundation mature enough?

Date: 2026-12-25, at the project owner's request, after the [external survey](external-software-survey.md) and the work on [state and ownership](state-ownership.md). An assessment, with criteria for judging it again. It closes nothing and starts nothing: the [roadmap](roadmap.md) and all suspensions stay as they are.

> **Later the same day:** [what the workarounds say](workaround-patterns.md) was one more round of investigation. It widened condition 2, added a group of modules as owner, and showed that a run must be able to hand state over. Criterion 4 therefore stays unmet. G-compat now has a concrete list of software to try; G-libexit has evidence; G-run gains the case of a program that leaves a driver behind.

## Result

1. **Mature enough to state the problem as a working basis.** Which kinds of state fail, whose they are, and which conditions a solution must meet depends on no open gap in detail. It does depend on three premises, of which only one has been tested from outside. So the statement is usable, not final.
2. **Not mature enough to choose a mechanism.** Four gaps can change that choice.
3. **"Foundation finished" is the wrong question.** Different decisions need different knowledge. We judge readiness **per decision**.
4. Of eight criteria, **three are met, four partly, one not** (section 4).
5. **Most open gaps do not block anything.** Pursuing all of them would delay without changing a conclusion.

## 1. When does a gap block?

A gap blocks a decision only if all three hold:

1. **It matters:** two plausible answers lead to different decisions.
2. **It is dear to be wrong:** the decision is hard to undo, or breaks existing software.
3. **It can be closed** with effort in proportion. If not, it becomes a **stated assumption**, together with what would show it to be false.

Otherwise it refines. A gap can block one decision and only refine another.

## 2. Decisions and what they need

| Decision | Can be sustained now? | Blocked by |
| --- | --- | --- |
| **A. State the problem:** faults, responsibilities, conditions, limits | **yes, as a working basis**, with its premises named | to call it final: criterion 2 |
| **B. Assign owners** to the 15 settled kinds | **yes**, for those that C or POSIX settle | nothing |
| **B2. Assign owners** to the seven open kinds | **no**, each separately | G-env, G-libexit; the others can stay open without harm |
| **C. Say what a run is** and who begins and ends it | **as a definition, yes; as a rule, no** | G-run |
| **D. Choose a mechanism** | **no** | G-run, G-compat, G-feasible, G-arch |
| **E. Say what upstream should guarantee, and to whom** | we can prepare it, not decide it | upstream |
| **F. Treat single defects** that need no contract (a wrong pool, two kinds of `FILE`) | possible in principle, each with its own qualification | per defect; not started |

A and B do not depend on D. The reverse is not true.

## 3. The gaps

### 3.1 Gaps that block a decision

| Gap | Why we need to know | What depends on it | What holds without it | How it could close |
| --- | --- | --- | --- | --- |
| **G-run** Who marks the beginning and end of a run that `RunCommand()` does not bound: moved, hosted, handler, plain worker processes | mechanisms that attach to `RunCommand()` leave these cases to other means | C as a rule; D; the value of restoration, slots per run and run identifier | A, B; every statement about ordinary commands | reading and analysis: decide case by case whether it must be covered |
| **G-compat** Do existing binaries rely on present behaviour, knowingly or not? | a change could break software whose source nobody has | D; question 5 | A, B, C. Sources searched so far show no deliberate reliance | **not completely.** Becomes an assumption: "no reliance known", with trial on real software before adoption |
| **G-feasible** Can functions be separated from state, or state be created on first use, within the binary interface? | without this two families of solutions can be neither chosen nor rejected | the comparison in D | everything else | reading of genmodule and the interface |
| **G-arch** Do the mechanisms hold with several CPUs, on native systems and on m68k? | a mechanism right on one CPU may be wrong elsewhere | D only | the conditions, which do not mention a processor | experiments, **after** a mechanism is a candidate |
| **G-env** May `setenv()` in a program change the Shell? | both answers are in use | owner of the environment; how clean "clean at the end" is | the other 21 kinds | a decision; evidence on both sides is collected |
| **G-libexit** When do a library's exit functions and C++ destructors run? | today never, unless the library acts | B2 for libraries; the C++ guidance | programs | a decision, prepared by reading how other systems do it |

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

These are not gaps in detail. If one fails, much has to be redone.

| Premise | If false | Support | Exposed to refutation? |
| --- | --- | --- | --- |
| **State of a program is private to its run** | conditions 1 to 3 lose their subject | C and POSIX; AROS tree; external sources | **yes**, twice; still open for binaries |
| **Documented promises bind** | condition 3 shrinks to what C and POSIX demand. It does not vanish: clean streams, memory and errno come from there | texts; upstream's own corrections follow them | partly; only upstream can confirm it for AROS's own texts |
| **Sharing, duration and need are separate responsibilities** | the order of work would change, not the faults | a case for each that fails alone | **once, by us**, on cases that we had chosen; the external cases fitted, with one remainder (section 4, criterion 3) |

## 4. Criteria of sufficiency

Meant to be checked by somebody else. **For decision D all must be met, or the exception must be stated and accepted by the owner.** For A and B to be final, criteria 1, 2 and 6 suffice.

| | Criterion | How to check | Now |
| --- | --- | --- | --- |
| **1** | Every known kind of state has a row with owner, source, place, way and end; open ones say what would settle them | the [table](state-ownership.md#1-the-kinds-of-state) against the fields of the three bases and the CRT's own variables | **met** for the CRT libraries; pthread values not included |
| **2** | Every premise of 3.3 was exposed to a search whose counterexample was fixed beforehand | the record of the search | **partly**: one of three |
| **3** | Every known fault and external case falls under a responsibility, or is listed as a remainder | go through the cases | **met**, with one remainder: two forms of `FILE` are a matter of representation, neither of ownership nor of time |
| **4** | The last round of investigation changed no condition and brought no new kind of consumer | compare before and after | **not met**: this round extended two conditions, redefined the run and added at least two kinds of consumer |
| **5** | Every condition has at least one measured violation | results of R0 and R1 | **partly**: 1, 3, 4 and 5 (a flush in a foreign process) measured; 2 only read |
| **6** | Every conclusion names its premises, and says what remains if they fail | 3.3 and the limits of each text | **met** |
| **7** | Every gap is classified by decision, and no blocking gap that reading could close is left | section 3 | **partly**: G-run and G-feasible can still be advanced by reading |
| **8** | Somebody who did not write it has tried to refute it | a recorded review | **partly**: the owner's reviews have changed it several times; no technical reader from outside |

- **To be final, A and B wait only for criterion 2:** the premise about separate responsibilities needs one hostile search. The premise about promises can be stated as an assumption.
- **Criterion 4 has a limit.** New details are always found. It asks only whether *conditions* or *kinds of consumer* change. One quiet round is enough.
- **Criterion 8 does not require upstream.** It must not become a hidden dependence on it.

### When to stop, and when to go back

- **Enough** for a decision: its blocking gaps are closed or turned into accepted assumptions, and its criteria are met. Other gaps may stay open.
- **Go back** if a premise of 3.3 is contradicted, a condition fails in a real case, or a consumer appears that no row covers. That is a reason to reopen, not a failure of the method.
- **Not a reason to continue:** more examples of the same kind, better counts, or the wish for certainty.

## 5. What we still need to understand

In order of value for the next decision. No work is started by this list.

1. **A hostile test of "separate responsibilities"** (criterion 2). Look for a fault that needs two of them at once and cannot be divided. By reading.
2. **G-run**, case by case: which of the unusual runs must a contract cover, and what does it cost to leave one out? By analysis.
3. **G-feasible**: what the binary interface allows. By reading. Needed for a fair comparison, not to prefer these solutions.
4. **G-env and G-libexit**: prepare both sides as decisions for the owner, and later for upstream.

After 1 and 2, if neither changes a condition, decisions A to C would be ready by our own criteria. D would still need G-feasible, the accepted assumption on G-compat, and experiments with a named candidate, which need the owner's authorization.

## 6. Limits of this assessment

- The criteria were written by those whose work they judge, after the work. They may favour what we have.
- "Met" means met by our reading, not checked by others.
- The number of gaps says nothing. One contradicted premise weighs more than all of 3.2.
