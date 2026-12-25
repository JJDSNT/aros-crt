# Review of the contract: conditions, and what the open questions share

Date: 2026-12-25, at the project owner's request. By analysis. **Nothing here is adopted:** conditions and principles keep their wording until the owner decides. No mechanism is preferred.

## Result

1. **Condition 3 should stay as it is.** The gap that we had found is real, but lies in condition 1, which does not say what ends a piece of state.
2. **Of 21 open questions, 15 come from five principles.** Three of these are already contained in our six. One is new. One states a question that we cannot answer yet.
3. **Six questions are independent** and need their own answer.
4. **AQ-12 is three questions.** One of them is nearly answered.
5. **AQ-07 and AQ-08 stay open** until the binary interface has been examined.

## 1. Condition 3

| | |
| --- | --- |
| **Now** | What is promised to a run does not depend on others letting go |
| **Proposed earlier today** | What is promised to a run holds from its start to its end; neither others that hold on nor parts of it that end earlier change that |

### 1.1 Is a change needed?

The reason was state that ends too early, with a thread instead of the program. Is this covered already?

| Case | Covered by the present conditions? |
| --- | --- |
| a `FILE` whose memory goes with the thread (QA-028) | yes: condition 4, a reference to something gone |
| the program's `umask()` that a thread does not see (QA-029) | no early end at all, but a split. Condition 1: the responsible is the program, not the thread |
| an exit function that is lost with the thread (QA-030) | **not clearly.** Nobody refers to it, and the responsible is known |

One case in three remains. It is a gap, but not a reason for a new meaning of condition 3.

### 1.2 What would the new wording cause?

| Test | Result |
| --- | --- |
| **Handing on** (drivers) | "to its end" is wrong for state that the run gave away. An exception would be needed |
| **Early release by the program itself** | `free()` ends state before the run ends. Another exception |
| **`Exit()`** | both wordings promise more than AROS does. No difference |
| **Other responsibles** | libraries, groups, open files and threads can lose state too early as well. The wording helps only runs |
| **Overlap** | with condition 4 (references) and principle 3 (what decides the end) |

It repairs a general gap in a special place, and needs two exceptions. **Rejected by us as a proposal.**

### 1.3 Where the gap lies

Condition 1 requires one responsible, known at any time. That the responsible also decides the *end* is only said in principle 3. A possible addition to condition 1, **for the owner's decision**:

> State ends by an act of its responsible or together with it, and in no other way.

| Test | Result |
| --- | --- |
| exit function of a thread (QA-030) | covered: the thread is not the responsible |
| `free()`, handing on | covered: acts of the responsible |
| retained base (QA-001) | covered: a library's holding is not the program's act |
| library, group, open file | covered in the same way |
| end of *findable* before *gone* | no conflict, if "ends" means "no longer findable". This has to be said |
| **`Exit()`** | **conflict:** the responsible is gone and memory remains. It is AROS's documented exception, and has to be named as one |
| **`RemTask()` from outside** | an end by a stranger. Fits only as an exception as well (AQ-22) |

**Is condition 3 then superfluous?** Nearly: "does not depend on others letting go" follows from the addition for state with one responsible. It still says something of its own. It names the *promises to a run*, and can be met by ending *findable* while others keep the memory. We would keep it, as the special case that caused the project. It adds no contradiction.

## 2. What the questions share

### 2.1 Five principles

| | Candidate | Relation to our six | Support outside our own work | Strongest counterexample |
| --- | --- | --- | --- | --- |
| **A** | **What a program starts belongs to it, unless it starts another program or hands it on** | contained in 2 (creation) | upstream: threads and `vfork()` children "belong to the program of their creator" (`malloc.c`) | FileX goes on in silence. A task started inside a *library* may belong to the library: then B decides |
| **B** | **Whoever uses a thing of the client acts for the client.** For everything else the rule is missing | marks the limit of 2 | interfaces that pass `FILE *` or descriptors | `malloc()`, `stderr`, `getenv()`: nothing is passed. **B gives no answer here** |
| **C** | **Nobody ends or changes what is not his responsibility.** What is lent may be used as the lending implies | contained in 1 and 6 | AROS's texts on whose locks and descriptors a close affects | libpng's standard error handler *wants* `exit()` to end the program |
| **D** | **C functions change the program's view, DOS functions change the process** | **new** | autodoc of `chdir()`: undone at the exit; who wants the change to last uses `CurrentDir()`. POSIX on `system()`. Comment in `__posixc_nixmain()` | today `setenv()` without `nix=yes` changes the Shell, and software may rely on it |
| **E** | **Responsibility passes on only by an act that shows it** | contained in 2 (act) | clearing `cli_Module`; replying to a message | IntelGMA only leaves its bases open. AROS ships it |

### 2.2 Which question belongs where

| | Questions | What the principle settles | What stays open |
| --- | --- | --- | --- |
| **A** | AQ-10, AQ-12 | membership of a program's own tasks | the silent end of the first process; the rest of AQ-12, see 2.3 |
| **B** | AQ-04, 07, 08, 18 | state that is passed | everything not passed. **Waits for the binary interface** |
| **C** | AQ-03, 05, 21 | nobody writes another's buffer unasked; a library cannot end *other* clients | what the *calling* client may expect from `exit()` in a library |
| **D** | AQ-01, 02 | AQ-01 would be answered: `setenv()` ends with the program | AQ-02: whether the program's view is common to its *processes*. D says nothing about that |
| **E** | AQ-06, 09, 15, 22 | AQ-06 would be answered: open without closing is no hand-over | the drivers that do it today; a group's end; `Exit()` and `RemTask()`, where nobody can act any more |
| **none** | AQ-11, 13, 14, 17, 19, 20 | - | an offer (11), cost (13), scope of old programs (14), representation (17), extent of the guarantee without a program (19), one variable for each what (20) |

**We do not adopt D or E as answers.** Each would settle a question that has a real loser: programs that prepare the Shell with `setenv()`, and drivers that AROS ships. Before a decision one has to know who they are.

**Did we force the grouping?** AQ-15 and AQ-22 are the weakest members of E: they share the absence of an act, not its form. AQ-04 belongs to B only for its context; its time is a matter of principle 3. AQ-18 could disappear if the path mode is regarded as passed with the path.

### 2.3 AQ-12, divided

*Is a process or task that pthread did not create a thread of the program?*

| Part | State |
| --- | --- |
| **Membership:** does it belong to the program? | A says yes if the program started it. Upstream says so for its own threads, and documents errno and descriptors for the others. **Close to an answer** |
| **Its own state:** errno, keys, their release | errno is settled (QA-025, QA-034). Keys: open for destructors (QA-039) |
| **Its rights:** may `exit()` in it end the program? What may it do after the program's end? | open. Membership does not answer it: a thread and a plain process can both belong to a program and still have different rights |

The word "thread" hid that these can have different answers.

### 2.4 Why AQ-07 and AQ-08 cannot be answered now

Both ask whether a call can *show* for whom it is made. That depends on what a call carries within the present interface: a base, a task, an address, a slot. We know these for single cases, not as a whole. Three outcomes are possible: it can be shown for every call; only for some; or not at all, and then a rule has to say what holds by default. The reading of the binary interface should be judged by whether it distinguishes these three.

New since the review of the expectations: **the text on `malloc()` already contains a default, the application.** Three known needs contradict it. A solution that keeps the text and one that changes it are both possible.

## 3. Trace

| From | To |
| --- | --- |
| evidence and texts | [review of the expectations](evidence/expectation-review/README.md), [trace.tsv](qualification/trace.tsv) |
| principles, conditions, candidates A to E | scenarios: `trace.tsv` (sources *principles*, *conditions*, *candidate principles*) |
| questions | principle: 2.2, and the [list](qualification/questions.md). Scenarios: [catalogue](qualification/catalogue.md), field "Open" |
| scenarios | conditions, questions, foundation: catalogue. Sources: `trace.tsv` |

`render.py` refuses a scenario without a source, a source without scenario or reason, an open scenario without a question, a question without a scenario, and a mandatory scenario without a foundation. The assignment of questions to principles is kept by hand.

## 4. Limits

- The five principles were found by looking at the questions. Explaining them is what they were made for. They have predicted nothing.
- The counterexamples are those that we know. For D and E, programs without source would matter most.
- The analysis is ours alone. An independent reader is missing here too.
