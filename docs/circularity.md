# Does our contract presuppose its own answer?

Date: 2026-12-25. Part of the [meta-qualification](meta-qualification.md). On paper only. It changes **nothing** in the contract, the catalogue or the [first confrontation](alternatives-confrontation.md). Material: [catalogue](qualification/catalogue.md), [rewordings](evidence/meta-qualification/package/rewordings.md) and what two evaluators [said about them](evidence/meta-qualification/results/round-1/).

## Result

1. **The execution of a program is founded independently of us.** C defines program startup and termination, POSIX the process and its end, the autodocs of AROS what `Exit()` and `RunCommand()` do.
2. **It does not follow that AROS must represent it.** Existing systems meet guarantees about executions without any object that stands for one. Whether there should be one is a design choice, and the contract must not decide it by its wording.
3. **Our conditions 3 and 5 and several expectations say "run". That word is not the problem; "whose" is.** No attempt to remove the notion kept the full meaning. What was lost each time is *to whom something belongs*, not a mechanism.
4. **The first confrontation treated the same weakness unequally,** in favour of RUN. Its judgements stay as they are; the finding belongs beside them (section 4).
5. **RUN's advantage over *both* others rests mostly on weakly founded scenarios** about libraries, and there are founded scenarios in which OPENER does better (section 5).

## 1. Two questions that must be kept apart

| | Question | Answer |
| --- | --- | --- |
| **a** | Is there such a thing as one execution of a program, with a beginning and an end, that things belong to? | **Yes,** by texts that are not ours: C (startup, `exit()`, storage at termination), POSIX (`_exit()`, `exec`, threads of a process), autodocs of `malloc()`, `flock()`, `chdir()`, `Exit()` |
| **b** | Does the system have to know it: a record, an identifier, an announcement? | **Not settled by any text.** It is one way to meet (a) |

**Evidence that (b) does not follow from (a),** from models that exist or were tried:

| Guarantee about an execution | Met without a record of it by |
| --- | --- |
| a clean start after another program | B: a new base at each opening. Restored slots (R1) |
| the caller finds its state again | B: slots restored, base untouched by the inner program (for all kinds but one, see [results](meta-qualification.md)) |
| what is unfreed comes back at the end | B: the pool goes with the program's own base |
| threads share the program's state | B: they use the program's base. A: by links from creator to thread |

**What these ways do not give** is as important: B pays with everything that a program and a library share by number or by pool (QA-043, 044); restored slots do not end anything (QA-006). That such a cost exists does not prove that a record is necessary; it shows where it would have to earn its place.

## 2. Can the guarantees be said without the notion?

Ten were reworded in terms of events, tasks and calls. The author judged with knowledge of the purpose, the second evaluator without.

| | Author | Second evaluator | What the new wording loses or needs unnamed |
| --- | --- | --- | --- |
| **W1** clean start | weaker | different | closed list; forbids a constructor's exit function, which is right |
| **W2** end does not wait | same | weaker | other ends (`_exit()`, `Exit()`, `abort()`), other holders than libraries |
| **W3** own state after a nested program | slightly stronger | different | *own state* as against the world outside; otherwise it cannot be met |
| **W4** memory comes back | weaker | different | *whose* block |
| **W5** stream not the thread's | same | weaker | what follows from belonging: `fflush(NULL)` and the end include it |
| **W6** task that outlives | different | different | *state of a program* as against everything it observes; the author's "did not start it" lets the run in by the back door |
| **W7** library serves a later program | different | different | output, errno, return values |
| **W8** detached program | weaker | weaker | the time after `main()`; whose state |
| **W9** a library's own memory | same | stronger | *own* memory as against memory allocated for a client |
| **W10** fresh or inherited | same | different | *from whom*; sharing is not copying |

- **The second evaluator is stricter in seven of ten and gives the better reasons.** We accept their objections to W2, W3, W5, W9 and W10. "Same" by the author was too generous: he knew what was meant and read it in.
- **None of the ten is a full replacement.** By our own rule that is a finding, not an obstacle.
- **What cannot be removed is belonging.** W4, W5, W8 and W9 lose *whose it is*; W3 and W6 lose *own* state; W10 loses *from whom*. The notion "one execution of a program" is one answer to "whose". In W7 and W9 the party is a **library**, for which we have no equally clear word.
- **The rewordings showed gaps in the originals too:** which ends are covered (`abort()`, `_exit()`), whether sharing counts as inheritance (a file position after `exec()`), what a library may rightly remember. These are proposals for later wording, not changes.

## 3. Where the wording does lean

- **"Run" is defined, "a library's own work" is not.** Our words are *run*, *responsible*, *findable*. A library appears as something that acts for a client or holds on too long. For programs we have a noun; for libraries a paraphrase.
- **Condition 3 is stated for runs only.** The matching sentence for libraries, "what a library keeps does not depend on whether its clients have ended", is only a scenario (QA-053) of weak standing.
- **A library-centred catalogue** would begin with loading, first use, unloading and clients that come and go. From it the natural design is a state for each library, and it is the *program* that would have to say when it acts for itself. That is OPENER's or DECLARED's world. The founding texts do not decide between the two views, because C and POSIX do not know AROS's shared libraries. **Here lies the real circularity:** not in the word "run", but in asking the questions from the program's side.

| Scenarios (103 in force) | founded in a text | assumed | open |
| --- | --- | --- | --- |
| 33 tagged as concerning libraries or their clients | 10 | 14 | 9 |
| 70 others | 44 | 9 | 17 |

By tags; a rough division.

## 4. Unequal treatment in the first confrontation

For a library that says nothing, each family serves one of two roles (section 2 of the confrontation). The marks did not reflect that:

| | Weakness | Mark given | Completion |
| --- | --- | --- | --- |
| **RUN** | library's own memory ends with the client (QA-053, 054) | *on condition* | "the library declares its own execution". That is DECLARED's act; **accepted** |
| **DECLARED** | silent library with one base serves the wrong client (QA-046, 047) | *contradicts* | "ask who is running". That is RUN's question; **refused** as leaving the principle |
| **OPENER** | the same (QA-046, 047) | *contradicts* | an interface that carries more; counted as leaving the principle |

- Both pairs of scenarios have the same standing: assumed or open, weak. The certainty is the same (S).
- Two consistent treatments were possible: *on condition* for all, or *contradicts* for all.
- **Consequence:** result 7 of the confrontation, "for RUN we found no contradiction with a grounded guarantee", stays literally true, since QA-053 is not grounded. But neither are QA-046 and 047, and there the word *contradicts* was used. The apparent distance between RUN and DECLARED in this group is **an artefact of marking**. Two contradictions noted for the others remain, and are founded: DECLARED in nested programs (QA-010), OPENER with descriptors (QA-043).
- Results 1 and 2 of the confrontation (two families; no rule serves both roles) do not depend on the marks and stand.

## 5. What RUN's position rests on

From the table of the confrontation, all scenarios in which the three marks differ:

| | Scenarios | Standing |
| --- | --- | --- |
| RUN better than DECLARED, equal to OPENER | 001 to 006, 008 to 011, 014, 076, 078, 103 | founded, except 014 and 103. **They speak against announcing, not for RUN** |
| RUN better than OPENER, equal to DECLARED | 026 to 031, 041 to 044, 051, 081, 089 | mostly founded. **They speak for sharing within a program, not for RUN** |
| RUN better than **both** | 012; 034, 046, 047, 050, 055 | **one founded, five assumed and weak** |
| OPENER better than RUN | 007, 061; 053, 054, 056, 058, 068, 101; 079, 084, 087 | 007, 061, 079 and 087 founded, the others assumed or open |

RUN stands out because it is second to neither in two groups, each of which is founded. That is a real argument for it, but an argument from the *combination* of groups. No founded group shows that a run must be represented. OPENER's lead in 007 and 061 rests on a founded text (`malloc()`), and was mentioned in the confrontation only as a condition.

## 6. What this means for our work

- The conditions remain usable. Read "run" as question (a). Whoever judges a design must not require (b).
- To be proposed separately, not done here: a word for a library's own work, equal in rank to *run*; condition 3 for both parties; the ends that are covered.
- In the next confrontation: the same mark for the same weakness, whoever has it; a completion that borrows another design's principle is named as a **combination** for every design, RUN included.
- Scenarios from the library's side should be looked for by somebody who does not start from programs.

## Limits

The wording test covers ten sentences. Both evaluators are models of one family. The author of the contract wrote the rewordings and may have written them badly; a failed rewording shows that *this* one fails. The tags in section 3 were not made for this division.
