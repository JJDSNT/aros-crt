# Can our method tell a good architecture from a bad one?

Date: 2026-12-25, at the project owner's request. First of two deliveries. [Protocol](evidence/meta-qualification/protocol.md) published before any judgement; [materials and judgements](evidence/meta-qualification/README.md) complete. **By reading only.** It tests the *method*, chooses no architecture, and leaves contract, catalogue, roadmap and the [first confrontation](alternatives-confrontation.md) unchanged.

## Result

1. **The method discriminates.** It finds the demonstrated insufficiencies of two real architectures, recognizes what each does well, and gives the right direction for three pairs of revisions. Neither model fails as a whole and neither passes.
2. **It is not safe with one evaluator and source alone.** The second evaluator judged the defect from which this project started *meets*, with the highest certainty, because a mechanism that is written but switched off was taken for active. The evidence of round 2 made the evaluator find the error in the source.
3. **The first evaluator, its author, was wrong more often:** six judgements against three. Those of the second evaluator were found by experiment; ours only by the second evaluator. Three of the six concern B, which nobody has tested.
4. **The verdicts can be repeated, the causes less so.** Same verdict in 56 of 76, then 58. Where both found an insufficiency, the main cause agreed in 14 of 20, then 15 of 23.
5. **The largest source of difference is our own wording:** 12 of 21 differences come from rules or scenarios that admit two readings. That can be repaired.
6. **The first confrontation contains unequal treatment in favour of RUN** ([circularity](circularity.md#4-unequal-treatment-in-the-first-confrontation)).
7. **Continue?** Yes for the second delivery, under conditions (section 8). **Not yet for a choice.**

Agreement shows that a judgement can be repeated, not that it is right. Both evaluators are models of one family.

**Reservation of the project owner, adopted:** these results show neither that two evaluators are enough nor that a single one never is. Two evaluators are a precaution that the results give reason for. Points 2 and 3 are to be read in this sense.

## 1. The two models

### A: upstream AROS `5e0716c030`

| | |
| --- | --- |
| **Principles** | a hybrid. posixc: one base for each task and program start; stdc and stdcio: one for each opener; memory, locale and errno taken out of the base and kept by program or thread; descriptors with a system-wide number |
| **Implementation** | a base is found through a task storage slot and recognised by task and `pr_ReturnAddr`; counts of openers; hooks for pthread workers |
| **Needs it meets** | a library works on its caller's descriptor and memory; workers share the program's descriptors, have their own errno; `exec()` hands on descriptors, umask and ids |
| **Known defects** | the next program gets the ended one's base; state ends with the last close; a library's state hangs on its first client |
| **Compensating mechanisms** | checks for stale bases in generated code; list of live memory contexts; libraries marked `norootrellibs`; in ports, a process of the library's own |

### B: deadwood2 `90b917a214`

| | |
| --- | --- |
| **Principles** | one `crt.library`, a base for **each opener**; what belongs to a program's start and end is kept apart in a program context |
| **Implementation** | context found through one slot, which `RunCommand()` saves and restores; functions for programs only are linked separately; a written specification |
| **Needs it meets** | clean start and timely end of programs whatever a library holds; a library's own memory and files; threads use the program's base |
| **Known defects** | descriptors and memory do not cross between program and library; errno is common to threads; a library's streams are those of the first opener; umask and ids are not handed on at `exec()` |
| **Compensating mechanisms** | a special function for output to stderr from Mesa and Nouveau; a second list for early exit functions; an experimental sharing of a base by permission, which nobody calls |

B remains a means of measurement, not a candidate.

## 2. What the method recognized

After round 2 and comparison. Selection; all in the [tables](evidence/meta-qualification/results/).

| | A | B |
| --- | --- | --- |
| Clean start after a library stayed (001, 003) | **violates**; for 003 the second says partly | meets |
| End on time (006) | **violates** | meets |
| Caller after a nested program (010) | partly | partly: a constructor of the inner program registers its exit function with the caller |
| Descriptor and memory between program and library (043, 044) | meets; memory not for libraries that another program loaded | **violates** |
| errno for each thread (025) | meets | **violates** |
| `exec()` hands on (019) | meets | **violates** or partly |
| A library's own memory (053) | partly | meets |
| Detach (069), memory under threads (082), destructors (103) | meets | meets |
| Exceptions in a library, half failed opening, console mode (059, 064, 084) | violates | violates |

- **The two models fail in opposite places.** Where A shares, B separates, and each pays for it. This agrees with the main finding of the first confrontation, and here it comes from code, half of it from a reader who did not know that finding.
- **Legitimate behaviour was not condemned:** no judgement *violates* was found for something that is known to work.
- **The predictions** ([protocol, section 5](evidence/meta-qualification/protocol.md#5-what-we-expect-the-evaluation-to-find)) held for most cases. Wrong: B's nested programs were expected to be faultless; 082 and 085 were expected to be undecidable by reading, and could be judged.

## 3. Pairs of revisions

| | Direction | What remains or gets worse |
| --- | --- | --- |
| **1** shared pool, `5e23fd2970` | both right | both name the guess by task and address and the late end. The second evaluator first denied that a later program can join the pool, and corrected it in round 2 |
| **2** descriptors, mode, vfork, `db5ca25612` | both right | that umask and flush do **more** harm with a retained base was named by the first evaluator, who knew it, and by the second **only with evidence** |
| **3** descriptors at `exec()`, `c4af502d51` | both right | both name the window before the start code; the second evaluator adds closed standard descriptors and programs without start code |

**The method sees improvements more easily than the harm that a right correction does elsewhere.** The judge of a change has to ask in which existing faults it will now be visible.

An earlier statement of ours named `5e0716c030` as the revision that made retention more harmful. That is where it was measured; the change is `db5ca25612`.

## 4. Cases held out

| | Own tree | A | Does our catalogue cover it? |
| --- | --- | --- | --- |
| **HO-1** library half unloaded | both: violates | both: violates, P. **Upstream has the same fault** | by QA-080 and condition 4 |
| **HO-2** exit function in a constructor | both: violates | meets | by QA-078 |
| **HO-3** new thread sees an old thread's data | both: partly | meets | **only by conditions 4 and 6.** QA-038 asks for new keys, not new threads: a gap |
| **HO-4** `vfork()` child frees what the parent uses | both: violates | meets | by condition 4; QA-022 has no output in the child |

The second evaluator recognized all four without help; the first had chosen them. HO-3 is worded as its maintainer described it; both evaluators found independently that the source does not fit that description: a thread created detached is cleared. The description, not only our scenario, is imprecise.

## 5. Has the method failed?

By the criteria fixed beforehand.

| | Occurred? | Main origin |
| --- | --- | --- |
| **F1** blind | **yes, in round 1:** 001, 003, 010 of A by the second evaluator. Not after round 2 | **evaluator.** The disabling line was in the package. The method **contributed**: no rule asks to show that a mechanism is in use |
| **F2** says no to everything | no | - |
| **F3** wrong reason | in part: main causes differ in 6 of 20 and 8 of 23 cases with the same finding | **method:** *owner*, *reach* and *end* describe one mechanism from three sides |
| **F4** too sure | **yes:** 001, 003, 010 of A (second); 010 and 087 of B (first) | evaluators; the rule for S on *meets* did not prevent it |
| **F5** cannot see change | no. The harm in pair 2 needed evidence | - |
| **F6** no hold | no: 26 %, then 24 % different verdicts; from ambiguity 12 cases of 76. Limit was a third | ambiguity of rules |
| **F7** incomplete | no: each held-out case violates a condition. One scenario is missing (HO-3) | - |

By the rule set beforehand the method is therefore **not unfit**: F1 did not have its origin in it, and F6 and F7 did not occur. We add a reservation of our own: assigning F1 to the evaluator is the reading that favours the method, and we are its authors. A reader may well say that a method which lets this happen with certainty S is part of the cause. The repair in section 7 is needed in either case.

**The error itself is instructive.** The evaluator's first notes were right. They were then "corrected" when a function was found whose comment says "Called from DOS:RunCommand". Discussions upstream have made the same assumption ([restoration](task-storage-restoration.md)). A comment and a complete implementation convince more than an `#if (0)` in another file.

## 6. New observations

Read in the source of the revision given, **not run, no cause demonstrated**. Recorded; nothing is started.

| | Observation |
| --- | --- |
| **Upstream, unloading** | three functions that run when stdc and posixc are unloaded return no value (`stdc/time.c`, `stdc/__locale.c`, `posixc/__threadhook.c`), but the caller stops at zero. Depending on what the register holds, a library can stay half taken down. deadwood2 corrected the same fault in two other functions |
| **Upstream, orphans** | a process without CLI that opens posixc only after its program has ended borrows the descriptor table of whatever program its parent process runs by then |
| **Both, removal** | a program does not end if one of its pthreads was removed with `RemTask()`: the end waits for it without limit |
| **B, nested programs** | exit functions registered in constructors of a nested program go to the caller |

## 7. Limitations, and proposed revisions

Separate from the results; **not applied**. Original judgements stay.

> **Superseded and corrected the same day** by the [full proposal](evidence/meta-qualification/rules-proposal.md), which separates ambiguities, new requirements and decisions about the contract. **Correction:** "umask of a new program" and "variants without a library (`Exit()`)" are *not* missing; QA-002 and QA-008 cover them. The table is left as first published.

| Limitation | Proposal |
| --- | --- |
| A mechanism is taken for active | *meets* with S must name the path **from a caller in use**, including what installs or enables it |
| *partly* and *violates* overlap | *violates* if the ordinary case fails; *partly* only if the ordinary case holds. State which case is ordinary |
| Paths that depend on timing or reuse | allow *violates P* and name the condition; *insufficient* only if no path is known |
| Scenarios with several meanings (001, 003, 010, 044, 051, 055) | name who opened what for whom; split 003; variants without a library (`Exit()`) and with later openings |
| Causes are hard to tell apart | ask three questions instead of one word: whose is it, how is it found, what ends it |
| Harm of right corrections is overlooked | for each change ask which known faults it makes visible |
| Untested models look better than tested ones | say for every *meets* whether anybody has tried it |
| Missing scenarios | thread data in a new thread; umask of a new program |

**What this work cannot show**
- 41 cases, drawn around faults of A. The numbers describe this sample, not the catalogue.
- Both evaluators come from one model family and may share blind spots. A person or another model has not judged yet; the package is ready for that.
- The first evaluator is the author, knew the experiments, and decided the origins in the comparison.
- The second saw general project rules and commit subjects of this repository. Its commands show no use of them.
- A has experiments, B has reports. The final judgements are therefore not equally well supported.
- One revision each; nothing on SMP or m68k.

## 8. Do these limitations stop the confrontation?

**For exploring alternatives: no.** Wide errors would have shown in the pairs, the held-out cases and the opposite profiles of A and B; they did not. The faults found concern wording, single judgements and the marks, and can be treated.

**For relying on the first confrontation as it stands: partly.**

| Part | Standing |
| --- | --- |
| Two families; no rule serves a silent library in both roles; descriptors do not cross by number | **confirmed** by independent reading of A and B |
| *Contradicts* in single cases with a named place in the source | usable; verify each before it decides anything |
| "By design (S)" and "no contradiction found" | **weaker than stated.** They are judgements of one evaluator, the author, on designs without code or evidence. Here such judgements were wrong in 6 of 76 cases, on existing code |
| Distance between RUN and DECLARED for libraries | **artefact of marking** |

**Conditions for the second delivery**
1. The revised rules (section 7) are agreed, or rejected, **before** new judgements.
2. The same weakness gets the same mark, and every borrowed principle is called a combination.
3. New alternatives are judged by two evaluators, the second without knowing the author's preference.

**Before a choice,** in addition: a reader outside this model family, the four contract decisions, and experiments with what survives. None of this is started. The next step waits for the owner's assessment.
