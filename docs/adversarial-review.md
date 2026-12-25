# Adversarial review: common cause and separate responsibilities

Date: 2026-12-25, at the project owner's request. By reading; nothing was run. Marks **D-exp**, **D-src**, **I**, **Q** as in the [basis](architectural-basis.md). Hypotheses, samples and predictions were [published before the cases were read](evidence/adversarial-review/protocol.md); the [classified cases](evidence/adversarial-review/cases.tsv) are there too.

## Result

1. **The common cause does not hold as we had worded it.** Taking the owner from the context is not the fault. For state of a thread or a process it is the right method, and several corrections consist in doing exactly that.
2. **What holds is narrower:** the CRT has no rule, for each kind of state, from *what* its owner follows. In its place stands whichever base the code reaches.
3. **It is one cause among several.** Of 41 cases new to us, 9 had a wrong or missing owner. 10 had the right owner and a wrong end, 8 were about simultaneous or foreign action.
4. **Certainty about the owner does not require a declaration.** None of the 9 corrections added one. The need for certainty is architectural; a way to declare is one possible means.
5. **Our set of responsibilities was incomplete.** Missing were the *beginning* of state and its *initial contents*. And **need** is not a property of state at all.
6. **A distinction returns that we had given up:** state can stop being *findable* and stop *existing* at different times. It explains more than any other what we measured in R1.

## 1. The common cause under test

### 1.1 Predictions and outcome

Sample: 292 commits of 2026 and 19 issues of upstream, chosen by rule. 69 cases concern state, 41 of them new to us.

| Class | New | All |
| --- | --- | --- |
| **O** wrong or missing owner | 9 | 17 |
| **E** end missing, early, late or out of order | 10 | 15 |
| **R** reference to something gone | 1 | 7 |
| **X** simultaneous use, or the wrong one acts | 8 | 13 |
| **V** wrong value, also at the start | 6 | 6 |
| no class of the protocol | 5 | 7 |
| several, not divisible | 2 | 4 |

| Prediction | Outcome |
| --- | --- |
| **P1** wrong owner is frequent | **yes, but not dominant.** Among cases that we knew, its share is higher (8 of 28 against 9 of 41): our earlier view was tilted towards it |
| **P2** corrections supply the owner from outside the guess | **refuted as worded.** 5 take the calling thread or task, or the program's base. 2 record the owner at creation. In one the object itself is the owner, in one the creator supplies the state |
| **P3** end, reference and execution also fail with a clear owner | **yes.** A task's own slot storage was not freed at its end; two tasks of one program got one descriptor |
| **P4** few cases are indivisible | **yes**, 2 of 41. The protocol asked for one class, which favours this result |
| **P5** every case fits | **refuted.** 5 of 41 concern use *before* the state was ready |
| **P6** clib2 lacks the faults of the shared base and has others | **partly**, see 1.3 |

**A limit that matters:** the new cases of class O come mostly from tasks and threads. None is about a library caught by its first client, or about memory shared by several modules. For those two families the evidence is still the one from which the hypothesis was formed.

### 1.2 From what can the owner be known?

| | Kinds and cases | Is context enough? |
| --- | --- | --- |
| **By the nature of the state** | errno: the thread. Current directory: the DOS process. File lock: the open file | yes, if the *right* context is asked. The fault was to ask the base |
| **At creation, by whoever creates it** | which base a thread opened; from which pool a block came; whether a library opens for itself or for a caller | yes, if it is **recorded**. genmodule knows when it opens for the root base; this knowledge was not used before `norootrellibs` |
| **By the argument** | `fclose(f)`, `free(p)` | the object names its owner, if it can be asked |
| **Only by the consumer** | a program that leaves a driver behind; modules that share memory; a session inside a program; a program hosted in a library | no. Nothing in the context tells it |

**Only the fourth row needs something from outside.** Even there, a declaration is not the only way: such state can be kept outside the CRT, as is done today, or be nobody's by rule. Whether the CRT should serve these cases is not decided here.

### 1.3 Another runtime as a control: clib2

clib2 is linked into each program and each library. Its state therefore belongs to a module image, without a shared base.

| Observation (D-src) | Meaning |
| --- | --- |
| in 1175 entries of its change log we found no fault of a library caught by its first client, or of memory crossing between a program's runtimes | that family depends on the shared base, as we thought |
| errno, `exit()` and signals are open problems for further processes of a program; the text forbids `exit()` there | the question of the owner **returns without any shared base** |
| standard streams go to the handles of "the process performing these operations" | taking the context on purpose, as a documented rule |
| faults of the end: a locale closed twice, clean-up that did not run, destructors started again by `exit()` | class E exists where the owner is beyond doubt |
| a library calls `__lib_init()` and `__lib_exit()` itself | a runtime whose library has its own beginning and end |
| variables set with `setenv()` are removed at the end | for one other runtime, the environment change ends with the program |

A search by keywords in the change log, not a review of the code.

### 1.4 Causes, consequences, independent problems

| | |
| --- | --- |
| **Causes that we cannot reduce further** | no rule for the owner of each kind · an end that is tied to closing instead of to the owner's end · no order between ready, findable and gone · no rule for who may act |
| **Consequence of several together** | the central fault of R0. A library holds its client's base (*owner*), so it does not end (*end*), and the next program finds it (*findable*). Removing any one of the three ends the contamination, and leaves the other two |
| **Consequences** | workarounds, growth per command, loss of diagnostics |
| **Independent** | two forms of `FILE`; wrong values; missing functions such as `kill()` |

The middle row agrees with the experiments: restoration removes only *findable*. Contamination ended (0 of 99) and the loss of memory stayed (D-exp).

## 2. The distinctions under test

### 2.1 What each one is

| Distinction | Result |
| --- | --- |
| **Need** | **not of the same kind.** It is a relation between a consumer and the CRT, not a property of state. It decides *whether* the other questions arise for a consumer. Kept, but outside the list |
| **Sharing** | **holds, renamed belonging**: whose, and for whom. The two can differ: a lock belongs to the open file and serves a program |
| **Duration** | **divided.** It has a beginning and two ends (2.2) |
| **References** | **tied to duration**, not free of it. A reference fails when *findable* lasts longer than *existing* |
| **Execution** | **holds**: 13 cases, most with owner and end in order |
| **Initial contents** | **new**: fresh or inherited, and from whom. User ids and closed descriptors lost at `exec()`; a task that inherited from a processor instead of its parent |

### 2.2 The order of a life

> being prepared → ready → **findable** → no longer findable → **gone**

- **Findable must lie within ready.** Violated at the beginning: a lock used before it was initialized, a record visible before it was cleared, errno set before the base was published. Violated at the end: slots, handles and exit points that outlived their object.
- So the seven cases without a class and the seven of class R are **the same rule, broken at opposite ends**. We had looked only at the end.
- **The two ends are separate.** Exec does the same with a library: it can be taken from the list while still loaded.
- The documentation of `Exit()` states that libraries are not closed. What then remains in memory is announced. That the *next program finds it* is not.

### 2.3 Against consumers, owners and workarounds

| Test | Result |
| --- | --- |
| Workarounds, five families | tasks: belonging. First client: belonging, end and findable. Memory across modules: belonging, with a **group** as owner. End of a library: end. New program per session: belonging. **All fit, none needs a further dimension** |
| Owners: thread, program, library, process, group, open file, system | the open file is new here. Owners are of different kinds: some are *things that run*, others *things that are used*. **Only the first kind has an event as its end** |
| Two forms of `FILE` | still outside. Representation is a matter of the interface |
| One act carries three meanings | **stands as a description** of opening. No longer the best explanation: classes E and X occur without any opening |

## 3. What this does to earlier statements

| Statement | Now |
| --- | --- |
| Owner "is inferred and cannot be stated" ([workarounds](workaround-patterns.md#31-the-proposal)) | **reformulated**: no rule says from what the owner follows. "Cannot be stated" is withdrawn as a cause |
| Four families have one deficiency | **weakened**: they share *a* deficiency. The first-client family needs three |
| Need, sharing, duration as three responsibilities | **reformulated** as in 2.1 |
| P1 isolation and ownership are two contracts | **partly restored.** We had replaced it. As *findable* and *existing* it is right, and carries the results of R1 |
| P3 restoration separates runs | **holds**, and now has a place: it ends *findable* only |
| P6 list of living objects | **holds**, wider: "living" must mean ready, not only allocated |
| P7 a close undoes only its own | **holds**, supported by a new case (`d6d8a2d823`) |
| P12 detach at the program's end | **open**, better described: it would end *findable* at the right moment |
| P14 one missing contract | **stays rejected** |
| `openzfs.library` as a legitimate run inside a run | **corrected.** The need is real, but the documentation says that `__posixc_nixmain()` "must not be nested" |
| Results of R0 and R1, 15 settled kinds, evidence of the surveys | **unchanged** |

### Conditions

| | Condition | Change |
| --- | --- | --- |
| **1** | Every kind of state has **one responsible at any time**, and it is known from what this follows | *was:* an owner with an end. The responsible can change; the rule for finding it is now part of the condition |
| **2** | Code acting for a client reaches that client's contents at the call | unchanged |
| **3** | What is promised to a run does not depend on others letting go | unchanged. Can be met by ending *findable*, even if existence lasts longer |
| **4** | **State is findable only while it is ready** | *was:* no reference beyond its object. Now also at the beginning |
| **5** | What others may do, and where cleanup runs, follows a rule | unchanged |
| **6** | **For each kind it is fixed whether it starts fresh or inherited, and from whom** | **new.** Without it `exec()`, workers and new processes cannot be right. It was hidden in V1 |

None was contradicted. We still do not claim that they suffice.

> **Later the same day:** the [design of the qualification suite](qualification-suite.md#4-what-the-design-showed-about-the-foundation) shows that condition 3 speaks only of an end that comes too late. A wording that also excludes one that comes too early was proposed there. The [review of the contract](contract-review.md#1-condition-3) advises against it and proposes an addition to condition 1. Nothing is adopted.

## 4. Limits

- **One reader** formed the hypotheses, wrote the protocol and assigned the classes, from the authors' descriptions. A protocol fixed beforehand limits the choice of cases, not the judgement.
- Corrected faults are not all faults. Those that nobody noticed or could correct are missing, and these may well be the ones about owners.
- 2026 only, and a few authors wrote many of the corrections.
- Section 2.2 was formed on these cases. It explains them; it has not predicted anything yet.
