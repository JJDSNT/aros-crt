# Architectural basis, consolidated

Date: 2026-12-25. Written at the project owner's request after the [survey of uses and guarantees](crt-uses-and-guarantees.md). It examines three distinctions that the survey brought out, confronts them with everything we had proposed, and restates conditions, questions and gaps.

**Read this first.** The [foundation](ownership-lifetime-foundation.md), its [review](foundation-review.md) and the survey remain as they were written, with their details and evidence. Where they differ from this text, this text holds.

> **Later the same day:** three texts refine this one and hold where they differ. [External software](external-software-survey.md): no reliance on left-over state found in 37 chosen repositories; a run can span processes, be hosted by a library or leave its command. [State and ownership](state-ownership.md): question 2 worked out for 22 kinds; section 5 there lists what changes here. [Maturity](foundation-maturity.md): which gaps block which decision. A fourth, [what the workarounds say](workaround-patterns.md), proposes a common cause for four families of workaround: the owner of state is inferred from circumstances and cannot be stated.
>
> **Most recent, and valid where they differ:** the [adversarial review](adversarial-review.md) rewords that cause and three conditions, adds a sixth (initial contents), takes *need* out of the list of responsibilities, and separates *findable* from *existing*. The [principles](ownership-principles.md) treat runs and unusual contexts. Section 4.2 below shows the older wording.

**By analysis only.** Source at upstream `5e0716c030`; upstream's later commits up to 2026-12-25 change nothing used here. No experiment was run, no solution is preferred, the [roadmap](roadmap-2026-12-26.md) is unchanged.

Marks: **D-exp** shown by an earlier experiment, **D-src** read in the source or a symbol table, **I** interpretation, **Q** open.

Names used below:

| Short name | Distinction |
| --- | --- |
| **Need** | depending on a *function* of the CRT, or on *state* that it keeps |
| **Sharing** | sharing *contents*, or sharing the *object* that holds them |
| **Duration** | the life of a *run* of a program, or the life of the *object* |

## Result

1. **All three distinctions are valid, and none is a simple pair.** Each has cases between or outside its two sides (section 1).
2. **They are three separate responsibilities that meet in one act.** Opening a CRT library gives access to functions, attaches the caller to state, and extends the life of that state. The caller cannot ask for one without the others. Each distinction can fail while the other two hold (section 2).
3. **Separating them does not finish the work.** Two problems lie outside all three: references that outlast their object, and the process in which a cleanup runs.
4. **Separating contents from the object does not by itself solve their duration.** It creates more owners, and each of them needs an end. Upstream's shared memory pool shows it: it has an owner of its own, and recognizes a run by the same unreliable key as the base did.
5. **Need gives no condition for correctness.** It decides *how many* modules a contract concerns, and what loss is acceptable. We had been inclined to give it more weight.
6. Five conditions remain that we could not do without, two of them new (section 4). The seven questions become five, in an order (section 5). One gap can overturn the central statement of the survey: use outside the AROS tree (section 6).

## 1. The three distinctions examined

### 1.1 Need: functions or state

**Valid?** Yes. AROS already lives with both sides:

- 127 modules of the reference image define C functions such as `strlen` or `snprintf` themselves and open no CRT. 50 link the CRT libraries, one of them a test (D-src, by symbol name, [data](evidence/crt-use-survey/README.md)).
- `stdc.static` exists for this: "kickstart modules cannot auto-open stdc.library" (D-src).

**Not a pair, but a scale:**

| A function ... | Example | Depends on |
| --- | --- | --- |
| computes only | `strlen`, `sin` | nothing |
| reads a setting | `snprintf` reads the locale | whose setting? |
| reports beside its result | `strtol` sets errno | where will the caller look? |
| keeps something | `rand`, `strtok`, `malloc` | an owner |
| acts on something of another | `fwrite`, `chdir` | the right party, now |
| presumes a program | `exit`, `atexit` | a run |

- **Correction to the survey.** Of its 28 modules "without state", 21 touch none, and 7 touch state in the second or third way, or on failure (`assert`). `setjmp`, which it listed as used, is in 21 of the 28 startup code that modules ignore (D-src).
- **Even the first row needs a living object.** A call to a dynamic CRT library jumps through the base's table. If the base is freed, `strlen()` fails too. Mesa's source describes such crashes. Moreover each call into a library with bases of its own records that base as the task's current one, whatever the function does (D-src).

So a base is also a **door**. "No state" does not mean "no dependence on lifetime".

**Consequence.** Code without a need for state can still hold a base, and with it a program's heap (D-src, not measured for these modules). Static linking avoids this at a price: copies of the code, and different behaviour. In `stdc.static` the errno report of `strtol()` is compiled out (D-src), so the function is the same only in name.

### 1.2 Sharing: contents or object

**Valid as a requirement, not yet as a fact.** The survey said that no case needs the same base object. That is true of what the *interfaces* demand. Today's *code* differs by kind of state (D-src):

| Found through | Kinds of state |
| --- | --- |
| the thread's own slot | errno, the thread's locale |
| an owner of its own | memory pool with the global locale; descriptors (a pointer to the owning base) |
| **the base object only** | list and memory of streams, umask, current directory, path mode, user ids, storage of `getenv()` results, exit functions, exit point, random sequence, `strtok()` |

- **Counterexample to our own statement:** `fclose()` returns the stream's memory to the pool of the base through which it is *called*. A stream opened through one base and closed through another goes to the wrong pool (D-src; #1809 says so and leaves it open). deadwood2 names the same example as the cost of a base per opener.
- **The object is visible.** Its public fields hold the standard streams and the character tables. Part of its identity is therefore binary interface (D-src).

**"Shared" has several meanings,** and they can be granted separately: to read, to change, to free, to keep beyond the call. A library that writes to a client's stream needs the first two. bz2 closing a stream that it opened needs none of the client's.

**Contents can also be shared wrongly.** `getenv()` through a common base gave one process the result of another (D-exp, [F4](openal-findings.md#f4-caller-relative-and-owner-relative-state-in-one-call)). So the question has two directions: what must be common, and what must not.

**Limit.** Some contents *are* addresses inside an object: a `FILE *`, the result of `localeconv()` or `getpwnam()`. For these, separating contents from object only means that another object must live long enough.

### 1.3 Duration: run or object

**Valid.** The CRT's documentation promises things at the **program's exit**; several are carried out when the **object** is closed for the last time (survey, 2.1, D-src). Experiments show the difference: without any resident library, an ended program's base reached the next one in 30 of 30 runs (D-exp).

**The difference goes both ways.**

- *Object longer than the run:* a library retains it, or nobody closes it. This is what we measured.
- *Object shorter than the run:* a worker's base closes while the program goes on. Memory from it must survive, which is why #1809 moved the pool out. This is legitimate and common.

**Two durations are too few.** Also in play: one call, a thread, a loaded library, a task, and a handle lent by the Shell. And "run" does not cover everything:

| Case | Why "run" does not fit |
| --- | --- |
| A library's initialization and expunge | happens inside some program's run, on nobody's behalf |
| A driver called from any task | there may be no run |
| A program that detaches | the Shell's call returns while the program continues in a new process (`detach.c`, D-src) |
| A task that outlives its command | belongs to a run that has ended |

The third row corrects us: we had confirmed `RunCommand()` as *the* boundary of a command. It bounds the use of the **Shell's task**. For a detached program the run goes on.

## 2. One problem or three?

### 2.1 The test

If they were one problem, no case would fail in one distinction alone.

| Fails in | Case | The other two |
| --- | --- | --- |
| **Need** only | a module that needs `strlen()` holds a program's heap until expunge | nothing is shared by intention; every rule on open and close is respected (D-src, I) |
| **Sharing** only, too little | before #1809, `getline()` allocated from one pool and the program freed into another | one run, everything alive (D-src) |
| **Sharing** only, too much | `getenv()` result overwritten by another process | everything alive, state truly needed (D-exp) |
| **Duration** only | `Exit()` without any library; the next program takes over | one holder, state needed, nobody to share with (D-exp) |

And if one were solved completely:

| Solved | What remains |
| --- | --- |
| Need | bz2, Mesa and every program still have state: Sharing and Duration unchanged |
| Sharing | each kind of content has an owner, but its end is still open; modules still open more than they need |
| Duration | the harm done by unnecessary holding becomes a cost only; `getline()` and `getenv()` still fail |

**They are independent as responsibilities** (I). They are not independent in effect: solving Duration removes most of the damage that Need causes.

### 2.2 What they have in common

They share a **place**, not a cause. One act, `OpenLibrary()` on a CRT library, and one object, the base, serve as:

1. the **door** to functions,
2. the **container** of state,
3. the **unit** that is held and released.

Need separates 1 from 2. Sharing separates 2 from the object's identity. Duration separates 2 from 3.

This extends what the foundation called "one counter, one slot, three jobs" (finding, holding, ending). That described how a base is *found and released*. It did not ask why it was opened, nor what is in it.

**Rival explanations,** tested against the same four cases:

| Explanation | Explains | Does not explain |
| --- | --- | --- |
| "AROS has no notion of a run" | Duration | `getline()`, within one run; drivers without a run |
| "State of different duration is bundled in one object" (review) | Need, much of Sharing | `Exit()` with a single holder |
| "Slots have no contract" | how a wrong object is found | everything that would also go wrong if the base were passed by hand |
| **"One act carries three meanings"** | why the three appear together, and why correcting one uncovers another | stale references, cleanup in a foreign process |

The last one covers most, and it is still a description. It predicts something that can be checked: a change that addresses one meaning only should move the difficulty to another. This has happened: a base per opener solved finding and lost the shared `FILE *` (its author's account); restoration solved finding and lost the last reference (D-exp); the shared pool solved crossing memory and now lets a library hold a program's heap (D-src). It would be weakened by a correction in one dimension that leaves no such effect.

The two answers given on [#2100](community/issue-2100-discussion.md) fit in: deadwood2 describes an object that outlives its use, Kalamatee the sharing that is lost if it is taken away. Each describes one dimension (I).

### 2.3 What lies outside all three

- **References.** Even if every state has the right owner and end, an address may be kept in a slot, a field or a copy (D-exp: errno into foreign memory 56 of 56 with restored slots).
- **Execution.** Closing acts on the process that closes: it can change that process's current directory or files (D-src; the effect was not run). Several tasks may use one base at once.

Together with the review's four problems, the picture is:

| Responsibility | Question | Review's name |
| --- | --- | --- |
| **Need** | is there anything to own? | new; precedes A |
| **Sharing** | whose is it, and who reaches it? | A, belonging |
| **Duration** | until when? | B, end |
| **References** | who still points to it afterwards? | C |
| **Execution** | who may act on it, from where? | D |

The first three have an order: Need decides whether Sharing arises; Sharing must be settled before "until when" has a subject. The fourth depends on the third. The fifth constrains all.

## 3. Earlier propositions

| Proposition | Status | Reason |
| --- | --- | --- |
| **P1** isolation and ownership are two contracts | **reformulate** | the two lines run within Sharing and Duration. Contents and object are the better division |
| **P2** a run needs an identity | **reformulate** | needed for its beginning and end, and by libraries with state per program. No help for code without a run |
| **P3** restoring slots separates runs | **holds, narrow** | acts on how objects are *found*. It touches none of the three, which explains its side effects |
| **P4** restoring returns to a tested state | **rejected**, unchanged | |
| **P5** slots per run can release what is left | **withdrawn for bases**, open for memory with one owner | the count has no names |
| **P6** list of living objects | **holds** | concerns References only |
| **P7** a close undoes only its own | **holds as a principle** | extends to what a close does to the process |
| **P8** correct ownership by libraries suffices | **rejected as sufficient**, unchanged | |
| **P9** a library gets an owner of its own | **reformulate** | right for state it keeps for itself; wrong for a client's `FILE *`; meaningless for the 21 modules without state |
| **P10** three lifetimes | **reformulate** | incomplete (1.3) |
| **P11** thread values belong to the task | **open** | is the next command in a Shell the same thread? |
| **P12** detach bases at the program's end | **open** | one of several places for the end |
| **P13** `RunCommand()` is the boundary | **reformulate** | bounds the use of the caller's task, not every run |
| **P14** one missing contract | **rejected again**, for better reasons | 2.1; common place, separate responsibilities |
| **P15** new slot numbers read zero | **holds**, part of References | suspended |
| `norootrellibs` | **holds, narrow** | right for libraries that act only for the caller. Single-base libraries cannot use it, and a hold can pass through another library |
| Survey: "contents suffice, never the object" | **corrected** | true of interfaces, not of today's code (1.2) |
| Survey: legitimate sharing stays within one run | **holds for the AROS tree** | the most exposed statement we have (section 6) |

### 3.1 Possibilities that emerge

Described, not ranked. Each distinction admits several positions, and earlier alternatives turn out to be combinations of them.

| | Positions seen |
| --- | --- |
| **Need** | everything through one base (today) · functions linked into the module (exists) · a base whose state is created on first use · separate access for functions without state |
| **Sharing** | the same object (posixc today) · contents with an owner of their own (errno, pool, descriptors today) · contents looked up through the caller at each call · passed on explicitly |
| **Duration** | at the last close (today) · in the program's end code (today for some) · at the boundary where a run is started · noticed by the next run |

What the table shows:

- **The present system already uses at least two positions in every row.** The choice is not between keeping the model and replacing it, but which rule decides where each kind of state stands.
- **Rows can be answered separately, but not every combination is coherent.** Contents with their own owner and an end "at the last close" repeat today's problem on a smaller scale. Work in the end code does not serve a run that leaves by `Exit()`. Contents looked up through the caller serve nobody when there is no caller.
- **State created on first use** and **separate access for functions** had not appeared in our work. Whether they are feasible within the binary interface was not examined (Q).
- **Different kinds of state may have different answers.** We found no reason why one rule should serve all.

## 4. Conditions

Test as in the review: can a system satisfy the invariants without it?

### 4.1 Invariants, reworded

| | Now |
| --- | --- |
| **V1** | A run starts and ends clean of the state that the CRT promises to a program (list in the survey, first version). The process's own state is excluded |
| **V2, V4, V5, V7** | unchanged |
| **V6** | what nobody holds is released, or its loss is a stated exception. `Exit()` is one |
| **V8** | State that a library keeps *for itself* does not depend on a client. At least 9 of 49 modules have one base for all clients together with files, streams or environment |
| **V9** | Contents meant to be common are common **within a run**: program, workers, `vfork()` child, and libraries acting for it |
| **V11** | unchanged, not established |
| **V12, new** | A cleanup does not change the state of a process that is not its own |

V3 and V10 follow from V1, V2 and V12.

### 4.2 Conditions we could not do without

| | Condition | From | Example without it |
| --- | --- | --- | --- |
| **1** | **Every kind of state has an owner, and the owner has an end.** This includes storage that a function returns | C2, C9 | `getenv()`; umask of an ended program |
| **2** | **Code acting for a client reaches that client's contents, at the time of the call** | V9, **new as a condition** | bz2 given a `FILE *` |
| **3** | **What is promised to a run does not depend on whether others have let go** | **new** | directory, memory and file locks after a program whose base is retained |
| **4** | **No reference is followed beyond its object**: slots, fields, copies, slot numbers, pointers to owners | C3, C10 | errno; stale parent |
| **5** | **What another task or process may do to state, and where cleanup runs, follows a rule** | C11, V12 | expunge in a foreign process |

- 2 and 3 are not independent discoveries: they turn V9 and V1 into demands on a design. What is new is that they are needed whatever is shared.
- Condition 3 is the consequence of Duration, 1 and 2 of Sharing. **Need yields none:** a system with correct ends can afford modules that hold too much. It then wastes memory but breaks nothing. The exception is a decision about scope: *if* code without a run is to use the CRT, some functions must work without one.
- **We do not claim that the five suffice.** Known not to be covered: lack of memory while state is created; simultaneous use of one state by several tasks; the two meanings of `FILE *` (posixc and stdcio).

### 4.3 Conditions that depend on a choice

| Earlier | Needed only if |
| --- | --- |
| **C1** a slot owns or refers, and says which | state is found through slots |
| **C4** a check recognizes the object, not its address | references are kept valid by checking |
| **C5** undo only one's own binding | closers undo bindings |
| **C6** tell holders apart | client and library hold the same object **and** it must be released on time |
| **C7** a run's end is known on every way out | cleanup must happen promptly. Otherwise a clean *beginning* of the next run is enough |
| **C8** borrowed is marked | a borrower may outlive the lender |

C6 was once "the hardest open point". It remains hard, but only on one path.

## 5. Determining questions

The review had five, the survey added two. Merged where they ask the same, and ordered:

| | Question | Replaces | Who can answer |
| --- | --- | --- | --- |
| **1** | **For whom is the CRT?** Which parts may a resident module use, and is code without a client served at all? | 6, 7 | **revised:** who uses it and what each needs can be answered from evidence ([answer so far](state-ownership.md#4-for-whom-is-the-crt)). Only what AROS *promises* is upstream's to say. The texts of 2000 and 2013 and the practice disagree |
| **2** | **For each kind of state: whose is it, and how is it reached?** By the caller, by an owner of its own, or by the object | 1, 3 | largely from C, POSIX and AROS's own texts; umask and `setenv()` without Unix-style startup are open |
| **3** | **What begins and ends a run, and who says so?** Including detached programs, tasks that remain, and code with no run | 2 | a decision, limited by AmigaDOS |
| **4** | **Where may cleanup act, and on what?** Including a library's `atexit` and C++ destructors | 4 | a decision, limited by Exec |
| **5** | **What holds for binaries that say nothing?** | 5 | a decision; its weight depends on software that we have not seen |

- 1 limits the others: it says for whom the answers must hold. 2 comes before 3 for each kind of state, since not every kind needs a run.
- **One premise runs through all:** that the promises in AROS's documentation are binding. Condition 3 rests on it. The documentation is old in places, and one text is demonstrably outdated (`umask()` "not used in any function", while `open()` uses it). For the C and POSIX rules the premise is firm; for the rest upstream would have to confirm it (Q).

## 6. Gaps and limits of the evidence

### 6.1 What the evidence cannot say

| Limit | Consequence |
| --- | --- |
| **Linked is not used.** Symbol tables show what a module contains. `setjmp` in 21 modules is code that never runs | counts are **upper bounds** of use among the functions scanned. They do not show reads of a base's fields |
| **Used is not harmful.** A held base may never meet the conditions that we provoked | no statement on frequency |
| **One image,** hosted x86_64, 324 module files. Missing: kernel modules, lavapipe, llvmpipe, Vulkan, amdgpu | the group "no client" is **under-represented**: it consists largely of drivers absent here. "28 of 49" is not a proportion for AROS |
| **Modules are counted, not weighted.** FreeType and muimaster are everyday, others rare | a count is not importance |
| **Only the AROS tree.** No third-party library, no m68k binary | "nothing relies on a left-over base" is absence of evidence |
| **Experiments** used our own probes, on hosted x86_64 with one CPU unless stated | effects are real, their occurrence in ordinary use unknown |

### 6.2 The gaps again

No experiment is planned or started because of this list.

| What an answer could do | Gaps |
| --- | --- |
| **Overturn a central statement** | **External software** that relies on state across runs, or on sharing that we did not see (new). It would break "within one run", and with it V1 and V9. Reading or asking may answer part of it. **Partly answered:** [survey](external-software-survey.md); open for binaries |
| **Change whom the contract concerns** | which linked functions are reached, and for whom (new); what libraries keep in thread values (G8); modules outside this image (new) |
| **Refute a mechanism, not a condition** | several CPUs (G12); m68k and native systems (G11); reused address (G4); slot number changing user (G6); current-base slot (G5) |
| **Confirm what the source predicts** | who holds what after `Exit()` (G1); errno of a nested program (G7); directory and lock after a retained base (survey); a stream closed through another base (new); what modules without state really retain (new) |
| **Answered by reading, except for size** | G2, G3, G9, G10 |
| **Priority only** | frequency (G13) |

- **G7** gained weight: that a program starts with errno zero is a rule of C, so it falls under condition 3 and no longer under "consumer's choice".
- **G1** lost weight: it matters only where C6 does.
- Most of our gaps would confirm. The review noted this bias; the new ones about external and effective use are the first that could prove us wrong at the centre.

## 7. How far this carries

- **Firm:** the measured faults; the texts and code quoted; that each distinction can fail alone, for three of the four cases in 2.1. The first case (Need) is read, not measured.
- **Interpretation:** that one act carries three meanings; the order of the five responsibilities; the wording of the conditions. They were formed after the cases, on the same cases, by the people who had collected them.
- **Would change it:** a legitimate use across runs; a fault that belongs to none of the five responsibilities; a system that meets the invariants without one of the five conditions.
- **Not said:** which position is right in any row of 3.1; that the present model should be changed; that upstream shares this view.
