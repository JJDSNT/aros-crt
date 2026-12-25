# Principles for unusual runs and contexts

Date: 2026-12-25, at the project owner's request. By reading and analysis. It looks for general properties *before* deciding which cases a contract has to cover, and proposes no mechanism. Marks as in the [basis](architectural-basis.md).

## Result

1. **Five things that we had treated as one can all differ:** who created a piece of state, who is responsible for ending it, for whom it is, in whose context code runs, and what ends it.
2. **Six principles** explain the ordinary and the unusual contexts together. Four are already practice in Exec and AmigaDOS for other resources.
3. **"Which runs must a contract cover?" becomes a smaller question.** Only state whose responsible is a *run* needs its boundaries. The unusual cases mostly concern state that has another responsible, or that was handed on.
4. **One asymmetry limits everything:** ending too early destroys, ending too late wastes, *except* where the state acts outside: locks, current directory, output.

> **Later the same day:** the [review of the expectations](evidence/expectation-review/README.md) limits two statements. For *temporary settings* in principle 5 no text was found; in POSIX changed terminal settings stay. And principle 3 does not settle the exit functions of a library: the text on `atexit()` names the end of the process. C++ destructors are a separate case. The [review of the contract](contract-review.md) relates the open questions to these principles.

## 1. Five attributes

| Context | Created by | Responsible | For whom | Runs in | Ends |
| --- | --- | --- | --- | --- | --- |
| Memory of an ordinary program | program | program | program | its process | with the run |
| Memory allocated by a worker | worker | program | program | worker | with the run, **not with the worker** |
| Library's own state | first client's task | library | all clients | any client | when unused and asked to go |
| A client's `FILE` given to bz2 | client | client | client | library's code | with the client |
| Output of the Shell used by a command | Shell | Shell | both | command | with the Shell, **not with its user** |
| IntelGMA and similar drivers | a program | the driver that stays | the system | any task | never, or at reset |
| Program that detaches | first process | the program | the program | a second process | with the second process |
| Memory of the Mesa modules | any of them, in any client | the group | all clients | any client | with the last module |
| Program hosted in a library | host | host | hosted program | host's client | when its main code returns |
| Expunge | – | library | – | **whoever lacks memory** | – |

No column can be derived from another. Each pair differs in at least one row. In most ordinary programs all five coincide, which is why the difference goes unnoticed.

## 2. Principles

| | Principle | Already practised where | Test: what it explains |
| --- | --- | --- | --- |
| **1** | **One responsible at any time.** Possibly a group, but never nobody and never two | messages: the receiver has them until the reply; `CreateNewProc()` asks for each handle and for the code who frees it | freed twice; closed by nobody |
| **2** | **The responsible follows from the nature of the state. Where that does not settle it, from its creation. It changes only by an act of the present one** | as above. Clearing `cli_Module` takes the code away from the Shell | detaching and resident drivers become ordinary. *Survival alone is not a hand-over:* a base that somebody forgot belongs to nobody |
| **3** | **The kind of responsible decides the end.** What runs ends by an event. What is used ends by disuse | `lib_OpenCnt` and delayed expunge; `tc_MemEntry` freed with its task | why "exit functions at the program's end" is wrong for a library |
| **4** | **Two ends: no longer findable, and gone.** The first is due at the event. The second may come later, but never earlier than the last use | libraries; deleted but open files on Unix | contamination without memory loss, and the reverse |
| **5** | **What acts outside ends at the event itself.** Locks, current directory, unwritten output, temporary settings | the texts of `flock()` and `chdir()` | why "later is harmless" fails for these |
| **6** | **Running somewhere says nothing about owning**, except for state that is defined by the thread or process | `Input()` and `CurrentDir()` belong to the process | expunge in a foreign process; tasks that a library creates |

**Attempts to break them:**

| Against | Result |
| --- | --- |
| Two libraries that hold each other (posixc and usergroup) are never unused | **limits 3.** Disuse can only be counted if holding has no cycles |
| A group has no visible members and no common count | **limits 1 and 3.** For Mesa nobody can tell today when the group ends |
| `Exit()` skips every act of the program | principle 4 still applies, if ending *findable* does not depend on the program's cooperation. Principle 5 does **not** hold for it: locks remain |
| A program that continues without telling anybody (FileX) | its *C state* is not harmed, as it links the functions statically. With a shared CRT, principle 2 would treat it as ended. **It breaks** |
| `malloc()` in a library, for itself or for its client | **limits 2**: neither the state's nature nor its creation tells which. Found by [designing tests](qualification-suite.md#41-contradictions-and-gaps) |
| Environment changes meant for the Shell | principle 1 does not settle it: program and process both have a claim |

The last three rows are the real limits: a hand-over that nobody can see, a creation that does not say for whom, and state with two legitimate claims.

## 3. Four kinds of behaviour

| | Test |
| --- | --- |
| **Legitimate** | a text grants it, and it works independently of circumstances |
| **Tolerated** | no text grants it, but it is common and rests on a stable property |
| **Undefined** | no text, or texts in conflict; the result depends on circumstances |
| **Defect** | contradicts a text, or one of the conditions |

"Common" does not make a behaviour legitimate, and "undocumented" does not make it a defect.

| Behaviour | Kind | Reason |
| --- | --- | --- |
| Detaching through `detach.c` | legitimate | documented interface |
| Two programs that share a handle's output | legitimate | the handle is lent by the Shell |
| Clearing `cli_Module` oneself (three display drivers, GfxControl, FileX) | tolerated | no text found, stable for decades |
| Opening a CRT library and never closing it, so that a driver can go on | tolerated | whoever opens decides when to close. **But:** by the source, a later command of the same Shell can then join that memory pool (I, not run). The need is legitimate; today's result is not |
| Plain processes that use the program's base | tolerated | very common; clib2 documents it with its limits |
| `exit()` from such a process | undefined until 2026, then handled by the CRT | – |
| `setenv()` that changes the Shell | undefined | POSIX and the use of Amiga scripts disagree |
| Exit functions of a library | undefined | no text on libraries |
| `abort()` in a library | excluded by its text | the need remains, without an answer |
| `__posixc_nixmain()` inside a library call | excluded by its text | as above |
| `Exit()` leaves memory behind | **announced**, so no defect | "libraries will not be closed" |
| The next program finds what `Exit()` left | **defect** | contradicts what C promises a starting program |
| A program that receives another's base; a library whose streams belong to its first client | **defect** | the same |
| Closing that changes a foreign process | **defect** | condition 5 |

## 4. From principles to coverage

Instead of a list of cases, four questions for any behaviour:

1. **Whose is the state by its nature?** If a thread or process: the context answers, and the case is not unusual.
2. **If it is a run's: did the run pass it on by an act?** If yes, a new responsible, and the run's end does not concern it.
3. **What ends the responsible?** Event or disuse. If neither can be observed, the case needs a decision.
4. **Does the state act outside?** If yes, its end cannot wait.

Applied:

| Context | Outcome |
| --- | --- |
| Ordinary command, `System()`, handler, worker processes | settled by 1 and 3 |
| Detached program | settled: one run, longer than the command |
| Resident driver | settled in principle: handed on. **Open:** whether opening without closing counts as the act |
| Library for itself | settled, except the exit functions, whose *time* follows from principle 3 (disuse), not their *presence* |
| Hosted program | settled in principle: the host begins and ends it. **Open:** whether the CRT offers that |
| Group of modules | **not settled**: question 3 has no answer |
| Continuing in silence | **not settled**: nothing can be observed |
| Environment | **not settled**: question 1 has two answers |

**What must be covered** (I): cases that these questions settle, since leaving one out would need an exception. **What needs a decision:** the three that they do not settle. This is a result about the *contract's content*. How it is met stays open.

## 5. Limits

- The principles were formed with these contexts in view. New contexts should be used to test them.
- "Practised in Exec and AmigaDOS" shows that they fit the system, not that anybody intended them for the CRT.
- Whether the display drivers for SDL and Cocoa use the CRT after they stay resident was not examined; only IntelGMA opens its libraries by hand for this purpose.
