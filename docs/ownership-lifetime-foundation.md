# Ownership and lifetime in the current CRT model: architectural foundation

Date: 2026-12-25. Source read at upstream `5e0716c030`, hosted experiments from [R0](r0-results.md) and [R1](r1-results.md). Since that revision upstream changed only posixc's descriptor reservation among the files used here (`6b205e2b6b`).

**What this is.** The project owner's direction, in line with the maintainer's, is to keep the current model and define who owns the library bases and how long they live. This text prepares that definition. It chooses no mechanism, proposes no patch and changes neither the [roadmap](roadmap-2026-12-26.md) nor the plan. Its conclusions stay open to revision. Converting the CRT to per-opener bases is not pursued; the [record of the discussion](community/issue-2100-discussion.md) covers it.

> **Reviewed on 2026-12-25: read together with the [second-order review](foundation-review.md).** The text below is kept as written. Main corrections: only four of C1 to C11 are necessary without further assumptions; C6 is needed to release a shared base, not for every cleanup; restoration separates only state reached through slots, not process state such as the current directory; `norootrellibs`, the way of not holding a base at all, was left out; in P1, "no third choice" is wrong.

**Marks.**

| Mark | Meaning |
| --- | --- |
| **D-exp** | shown by an experiment |
| **D-src** | read directly in the source; the code does this. It does not say how often it matters |
| **I** | our interpretation, or a consequence derived from the source and not run |
| **H** | hypothesis that could be tested |
| **Q** | open question |

**Words.** A *run* is one execution of a program, from its entry to its return or `Exit()`. A *holder* is whoever keeps an object alive. To *find* an object is to obtain its address, which is not the same as holding it.

> **Consolidated on 2026-12-25** in the [architectural basis](architectural-basis.md), which holds where the two differ. This text is kept as written.

> **Later:** V1, V8, V9, C6 and C7 are narrowed by the survey of [uses and guarantees](crt-uses-and-guarantees.md#5-consequences-for-our-foundation).

## Summary

1. The current model uses one counter and one slot for three different things: **finding** an object, **holding** it, and knowing **when that ends**. A slot can only do the first. Most of the faults observed fall between these three (I, from section 2).
2. Putting the slots back around a command restores the rule for *finding*. It cannot restore a rule for *holding*, because there never was one (D-exp for the effect, I for the reason).
3. **Correction of our own work:** we had said that slots tied to a run could also release what a run leaves behind. That is not derivable from the source. An open count does not say *who* holds a base, so the end of a run cannot know what to release. This part depends on telling program and library apart, which we had treated as a separate problem.
4. **Correction:** "no slot names something dead" is too narrow. Copies of slot values also live in fields of the objects themselves, and those have the same fault.
5. **Refinement:** an identifier for each run is not needed for isolation in the cases tested. A resident library that keeps state per program does need to know which program calls it, and what is held may have to be attributed as well.
6. Task and run do not contain one another: a task executes many runs, and a run can have many tasks. A contract that names only one of them is incomplete.

## 1. Inventory of the current model

### 1.1 Who uses the slots

A slot is one machine word per task and number. task.resource stores and returns it and knows nothing about its meaning (D-src).

| # | Consumer | What the slot holds | Purpose | Who frees the object |
| --- | --- | --- | --- | --- |
| 1 | genmodule, per-task base (`posixc`, its variant `posixc_lfa` and 8 other libraries, besides tests) | pointer to a base | find the program's base, or the parent's | `CloseLib`, at open count zero |
| 2 | genmodule, **current base** (`__GM_BaseSlot`, every library with bases of its own per task or opener) | pointer to a base | tell a library function through which base it was called | not its concern |
| 3 | stdc, malloc context | pointer to a context: pool **and the program's global locale** | share one pool among a program's bases | the last stdc base that refers to it |
| 4 | stdc, errno | pointer into a stdc base, or to an `int` of the task | one errno per thread, whatever base is used | the base, or the task's end |
| 5 | stdc and posixc, `uselocale()` | pointer to a locale object | a thread's own locale | posixc's list, by references |
| 6 | posixc, worker's base | a **state marker** (1) while opening, then a pointer | close exactly the base the worker opened | the worker |
| 7 | libpthread, values of tasks it did not create | pointer to a table | `pthread_getspecific()` | the task that ends the program or library, for **its own** table only |
| 8 | libpthread, identifier of such tasks | a number | `pthread_self()` | nothing to free |
| 9 | `relbases.c`, programs linked with the relative libraries | pointer to a table of three bases | reach the program's bases | **nobody**: the file contains no close and no free |

Number 2 was missing from our earlier table of eight. It dates from genmodule's own beginnings with slots and is not a new user.

### 1.2 What each one assumes

| # | "This program" or "this thread" means | Validity is decided by | Assumes about lifetime | Shared with |
| --- | --- | --- | --- | --- |
| 1 | same task and same `pr_ReturnAddr` | reading fields **inside the object being tested** | bases close in reverse order of opening; the saved predecessor still lives | everything opened in the same run, **including resident libraries** |
| 2 | the last library call made in this task | nothing | calls and closes nest strictly; writes without checking the task | the whole task |
| 3 | same task and return address; a context of another task is accepted as the creator's | a list of living contexts | ends with its last user | the program's bases, workers, `vfork()` child, resident libraries |
| 4 | the task; the first base it opened | nothing | the base outlives every use; its close clears the slot | whatever runs in the task while the slot is set |
| 5 | the **address of the program's global locale**, plus task and posixc base | own list when opening; nothing when reading | the closing base puts the previous program's locale back | the thread |
| 6 | the worker | only the worker uses it | the worker's life | nobody |
| 7, 8 | the task, seen from one copy of libpthread | nothing | the task ends before, or with, the program that contains libpthread | the task |
| 9 | the task | nothing | not stated | the program's own code |

All D-src, except the wording of the assumptions, which is ours (I): none of them is written down as a rule.

Five different notions of "this program" are therefore in use at once: task and return address; a living malloc context; the address of a global locale; the first base opened; and, in posixc's startup code, the program's own static variables.

### 1.3 References that are not in a slot

These hold values that were taken from slots or bindings, and outlive the moment they were read (D-src):

| Field | Written by | Later use |
| --- | --- | --- |
| `oldpertaskbase` in a base | `OpenLib` | written back into the slot at close; returned as the parent |
| `oldbase` in a base | `OpenLib` | written back into the current-base slot at close, **in whichever task closes** |
| `previous_stdc`, `previous_stdcio` | posixc's startup code | written back into the base at the program's end |
| saved stdc and stdcio in `__exec.c` | before `RunCommand()` | written back afterwards |
| `parent_posixcbase`, `parent_stdcbase` | `vfork()` | state shared between parent and child |
| descriptors 0 to 2 in posixc's base | `__init_fd()` | the **Shell's** handles, borrowed |

### 1.4 How things begin and end

| | Begins | Ends | Does the system announce the end? |
| --- | --- | --- | --- |
| Library call | entry | return | no |
| Run in the caller's task | `RunCommand()` | return or `Exit()` | no. `RunCommand()` puts back `pr_ReturnAddr` and `pr_Arguments`, not the slots |
| Run in a process of its own | process start | the process ends | as the task's end |
| Task | creation | `RemTask()` | task.resource has a hook; Exec frees the slot array, **not** what it points to |
| Resident library | load | expunge | its own expunge code |
| Slot number | library load, or first use | expunge or exit; for #2 and #9 never | no. Old values stay in every task |

Three facts about these boundaries matter later:

- **A run has several tasks, and a task has several runs.** Workers and a `vfork()` child belong to the run of their creator but have slots of their own. A Shell's task has one run after another, and nested ones (D-src).
- **Who loads a library depends on the target.** On m68k the loader daemon runs the library's initialization. On all other targets the first opener's task does (`INIT_IN_LDDEMON_CONTEXT`, D-src). The CRT bases that a library opens while it initializes therefore belong to the daemon on m68k and to the first program elsewhere (I).
- **A child reads its parent's slots as they are now**, not as they were when it was created (D-src).

### 1.5 Repairs that already exist

The current code restores state after a nested program in several separate places (D-src):

| Place | Restores |
| --- | --- |
| `CloseLib` | the previous per-task base, and the previous current base |
| posixc, closing a base | the previous program's `uselocale()` locale |
| posixc's startup code (#2587) | the stdc and stdcio bindings. Its comment says: "The task base may outlive this program when a library retains it" |
| `__exec.c` | the same two bindings, around `RunCommand()` |
| stdc, opening a base | does not restore, but refuses the caller's malloc context |

The disabled `NewStackSwap()` wrapper would have done it once for all slots. Each author met the same absence and closed it for one kind of state (I).

## 2. Diagnosis

### 2.1 One counter, one slot, three jobs

- **Finding.** The slot says where the base is. Any code in the task finds it, whatever run it belongs to.
- **Holding.** `taskopencount` says how many opens are outstanding. It does not say whose.
- **Ending.** Nothing says when a holder is gone. A program that ends normally closes its base, so in ordinary use the end shows itself as a close. After `Exit()`, or if an open is not closed, the count stands for nobody.

The three agree as long as every program cleans up completely and nobody else holds the base. That is why the model works most of the time, and why it fails without any single wrong line (I).

### 2.2 Inconsistencies, with the evidence

| | Assumption | Contradicted by | Evidence |
| --- | --- | --- | --- |
| **a** | Same task and return address means same program | the next command gets the same stack block | an ended program's base reaches the next one 50 of 50; with slots restored 0 of 99 (D-exp) |
| **b** | An open base has a living owner | `Exit()`, an unclosed library | without any resident library 30 of 30 (D-exp) |
| **c** | A base serves one program | a resident library shares the count of its first client | memory, umask and streams stay until the expunge (D-exp) |
| **d** | Bases close in reverse order | a retained base closes late, or in another task | the running program's binding changes 10 of 10 (D-exp) |
| **e** | The predecessor still lives when it is written back | another task closed it | trap in `__init_fd()`; crash on three targets (D-exp, [ISSUE-0008](../AI_context/issues/ISSUE-0008.md)) |
| **f** | The errno base outlives every use | true today, because closing clears the slot. Untrue for a **copy** of the slots | errno into foreign memory 0 of 56 without restoration, 56 of 56 with it (D-exp) |
| **g** | A new slot number reads zero | old values stay in all tasks | crash in an unrelated library (D-exp, value real, number arranged, [ISSUE-0007](../AI_context/issues/ISSUE-0007.md)) |
| **h** | A handle borrowed from the Shell is valid | the base outlives the program and the handle | another program's file is flushed 5 of 5, in **every** variant tested (D-exp) |
| **i** | A slot's memory is found again by the same task | restoration drops the last reference | 528 bytes per command, 0 with the pthread rework (D-exp) |

### 2.3 Inconsistencies found in the source while writing this

None of these was run. They are recorded as gaps in section 6.

1. **A nested program shares its caller's errno.** stdc sets the errno slot only if it is empty. A program started inside another one finds it set, so both use the same `int` (D-src). It may therefore start with a value other than zero, although C requires zero at program startup (C11 7.5), and change its caller's errno (I). Restoring slots does not alter this: the child still sees the caller's *pointer*. The malloc context and the locale do take precautions against exactly this; errno does not.
2. **The global locale follows the malloc context.** A context is prepared once (`lc_ready`). A later program that inherits a retained context would start with the earlier program's `setlocale()` setting (I), while the source itself quotes the rule that a program starts in "C".
3. **A close in another task writes that task's current-base slot.** The check for the owner's task covers the per-task base only (D-src). Whether a function that is still running then continues with the wrong base was not tested (H). Upstream documents a related case: a worker closed its creator's base because it trusted this slot (comment in `__threadhook.c`, 2026-09-16).
4. **A program linked with the relative libraries appears to leave its base open when it ends normally** (I). We measured that each run uses up one slot number (D-exp), not what happens to the base. If confirmed, contamination needs neither a library nor `Exit()`.
5. **Six places follow the parent base, not one.** Five run when a base is opened: the stdc bindings, the user and group ids, the umask, the locale and the descriptors. The sixth is the start of a program that uses the Unix-style entry code (D-src). We had only named `__init_fd()`, where the traps were seen.

### 2.4 What the experiments separate

Contamination uses an object that is **alive** and belongs to nobody present. A lifetime violation uses one that is **dead**. They need opposite conditions, and neither leads to the other (D-exp). A borrowed handle (h) is a third kind: it involves no slot at all once the base exists.

So "slots have no contract" is true but does not cover everything. The slot is one place where a missing rule about **objects and their holders** becomes visible.

## 3. Invariants

These describe what must be true, not how. The source of each is named so that it can be disputed. The last column says what we know about today's system.

| | Invariant | Source | Today |
| --- | --- | --- | --- |
| **V1** | A run does not receive state from a run that has ended | purpose of the 2012 mechanism ("to clean up after the child command has finished"); C's rules for program startup | violated (D-exp) |
| **V2** | After a nested run its caller finds its own bindings | the bug that motivated the mechanism in 2012; `RunCommand()` returns to a living program | violated (D-exp) |
| **V3** | An operation on one run's object does not change the bindings of another run | follows from V1 and V2 | violated (D-exp) |
| **V4** | Nothing follows a reference, in a slot **or in a field**, to an object that has ended or been replaced | memory safety | violated (D-exp) |
| **V5** | An object lives as long as somebody holds it | meaning of open and close in Exec | holds in our cases; the danger lies in repairs that release too much |
| **V6** | What nobody holds any more is released, or its loss is a stated exception | same; `Exit()`'s documentation is such an exception | violated: a count can stand for nobody (D-exp) |
| **V7** | An object that borrows a resource does not use it after the lender takes it back | ownership of handles in AmigaDOS | violated (D-exp) |
| **V8** | State that must outlive a client does not depend on that client's resources | what "resident" means; [#1699](https://github.com/aros-development-team/AROS/issues/1699) | violated (D-exp) |
| **V9** | What *is* meant to be shared stays shared: a program with its workers, its `vfork()` child, and the libraries it calls | existing behaviour that programs rely on; #1809 | holds in upstream's tests |
| **V10** | Correctness for the next run does not depend on the previous one having cleaned up | `Exit()` is documented and legal | violated (D-exp) |
| **V11** | All of this holds on every target and with several CPUs, and existing binaries keep working | project rule; public ABI | not established |

V6 and V10 are different: V10 protects others, V6 is about cost. A system may satisfy V10 and still lose memory.

V9 limits the rest. A solution that separates everything would satisfy V1 to V4 and break it.

## 4. Our propositions, confronted

Each entry gives the problem, premises, evidence for and against, limits, when it holds, and what is missing. The verdicts are **confirmed**, **refined**, **combined**, **rejected** or **open**.

### P1. Two independent contracts: isolation of runs, and ownership by libraries

- **Problem:** separate what restoration can correct from what it cannot.
- **Premises:** each can be satisfied without the other.
- **For:** isolation fails without any library, 30 of 30; the foreign flush remains when isolation holds, 5 of 5 (D-exp). Neither implies the other.
- **Against:** releasing what a run leaves (V6) needs both. If a program leaves by `Exit()` while a library holds the same base, the count is a sum. Release everything, and the library is left with freed memory (V5). Release nothing, and memory is lost. The source offers no third choice, because the count has no names (I).
- **Limits:** independence was shown for *effects*, not for *cleanup*.
- **Holds when:** the question is what a run can see.
- **Missing:** a case that measures who holds what at `Exit()` (gap G1).
- **Verdict: refined.** Independent for isolation, coupled for release.

### P2. What is missing is an identity for a run

- **Problem:** task and return address are equal for successive commands.
- **Premises:** the fault is a wrong comparison, so a better key corrects it.
- **For:** the comparison does accept a wrong base (D-exp). [#1968](https://github.com/aros-development-team/AROS/issues/1968) asks for program identity for other reasons. Five notions of "program" coexist (1.2). A consumer that is no CRT needs it too: `openal.library` keeps a context per program, has to guess which program a task belongs to, and guesses wrong in known cases ([F3](openal-findings.md#f3-identity-of-a-program), D-src).
- **Against:** isolation was reached with the old key, once ended runs could no longer be found (0 of 99, D-exp). Among runs that are active *at the same time* the return address is unique, since each has its own stack. A key also does nothing for values that are never compared (errno, thread tables), nor says when a run ends.
- **Limits:** the uniqueness argument needs every run to set its own return address. Commands run by the m68k emulation on other CPUs do not pass through `CallEntry()`, and we found no place that sets it for them (D-src; the effect is I).
- **Holds when:** objects of ended runs can still be found, or things held must be attributed to a run.
- **Missing:** the emulated case (G9); whether release needs a name, or only an event.
- **Verdict: refined, and split in three.** For *isolation*: not necessary in the cases tested. For *libraries that keep state per program*: a real need, not met today. For *release*: open. The proposition joined two absences, a name for the run and its end as an event; neither replaces the other.

### P3. Restoring the slots around `RunCommand()` separates runs

- **Problem:** V1 and V2.
- **Premises:** everything a run may not leave behind is reached through slots, and `RunCommand()` bounds every run in a shared task.
- **For:** contamination, lost bindings and memory growth end in every case tested (D-exp). It covers all slot users at once, and restores a purpose stated in 2012.
- **Against:** it restores *values*. Objects can die meanwhile (f), and last references are dropped (i, and about 125 KB per `Exit()` instead of 12.8 KB, D-exp). It copies the caller's pointers into the child, so state reached through them is still shared (2.3, point 1).
- **Limits:** V1 and V2 only. V3 in part, V4 becomes worse for copies, V6 changes from "taken over by the next program" to "lost".
- **Holds when:** every object named by the saved copy outlives the command, or its validity can be checked.
- **Missing:** SMP, other targets, slot numbers that change user during a command (G6).
- **Verdict: confirmed as a means of isolation, rejected as a complete solution.** A possible part of one.

### P4. With restoration we return to a tested state

- **Problem:** estimate the risk of P3.
- **Premises:** the 2012 users of slots are today's.
- **For:** the mechanism ran for eleven years.
- **Against:** only genmodule used slots then. Consumers 3 to 9 were written in 2026, without it (D-src), and one was [designed in the belief that it was active](roadmap-assessment.md#what-we-already-knew-and-did-not-use).
- **Limits, conditions:** true for consumers 1 and 2 only.
- **Missing:** nothing; no system of 2012 to 2023 was run.
- **Verdict: rejected.**

### P5. Slots per run: restore, invalidate copies, clean up at the end

This was our option B, which seemed to cover the most by reading.

- **Problem:** V1, V2, V4 and V6 for all slot users.
- **Premises:** (i) every slot value belongs to a run; (ii) the closer of an object can find every copy of its address; (iii) a slot knows how to release its value.
- **For:** P3's results for the restoring part. The two kinds of side effect have exactly these two causes (I).
- **Against:**
  - (i) The current-base slot belongs to a *call*. Workers belong to a run but have slot arrays of their own, so "the slots of a run" is not one array.
  - (ii) Copies also live in fields (1.3), and in other tasks. A close from another task would have to write into arrays that, by the code's own comment, "only this task replaces" while they grow. That is a race with several CPUs unless the rule changes (D-src for the code, I for the race).
  - (iii) Cleaning up a base at the end of a run meets the count without names (P1).
- **Limits:** its claim to satisfy V6 is withdrawn for bases that a library may also hold. It stays plausible for memory with one owner, such as a pthread table.
- **Holds when:** consumers can state what a value belongs to, and holders are told apart.
- **Missing:** everything beyond restoration is unbuilt.
- **Verdict: open, weaker than we had presented it.** To be read as three separate ideas with separate evidence.

### P6. Validity by a list of living objects

As in #2904, the malloc context and the locale.

- **Problem:** V4.
- **Premises:** an address found in the list is the object that was meant.
- **For:** with #2904, no parent trap in 118 runs, against 6 of 56 without (D-exp); on m68k `unload` ended 4 of 4 instead of 0 of 10. The object is not read before it is known to live.
- **Against:** an address is not an identity. If a base ends and the same task gets a new one at the same address, the old reference finds a living base **of the right task** and is accepted as the parent (I, derived from #2904's check of address and task). The return address then protects reuse, not the choice of a parent.
- **Limits:** each consumer needs its own list. errno has none, and #2904 does not claim to cover it.
- **Holds when:** the address cannot have been used again, or something else tells old from new.
- **Missing:** the case with a reused address (G4).
- **Verdict: confirmed for dead objects, refined for replaced ones.** This does not lessen the value of #2904, which corrects a crash seen on three targets.

### P7. A late close must only undo its own binding

The check on top of #2904: put the predecessor back only if the slot still names the closing base.

- **Problem:** V3.
- **Premises:** a slot that names something else belongs to somebody else.
- **For:** 0 of 10 against 10 of 10, also without restoration (D-exp). It follows directly from V3 and replaces the assumption of reverse order.
- **Against:** if bases close out of order *within* one run, the predecessor that is skipped is recorded only in the base that is freed. Whether a later close still finds the right one was not examined (H). The second write of `CloseLib`, to the current-base slot, has no such check (2.3, point 3).
- **Limits:** the per-task base only.
- **Holds when:** a run has at most one base of a library to undo, as in our cases.
- **Missing:** order within a run; the current-base slot (G5).
- **Verdict: confirmed as a principle, refined in scope.** "A close undoes only what it established" applies to both slots, and to fields.

### P8. Correct ownership by libraries would be enough

- **Problem:** most left-over bases come from resident libraries.
- **Premises:** programs clean up after themselves.
- **For:** it is the only idea that addresses V7 and V8, which stay violated in every variant tested (D-exp).
- **Against:** 30 of 30 without any library (D-exp).
- **Limits:** rejected as *sufficient*; necessary all the same.
- **Holds when:** no program uses `Exit()` or leaves an open behind. Not a condition a system may assume (V10).
- **Missing:** a design. See P9.
- **Verdict: rejected as sufficient, confirmed as necessary for V7 and V8.**

### P9. A resident library gets an owner of its own: explicit context, or a process

- **Problem:** V8, and the names missing in P1.
- **Premises:** the library's state can be told apart from its client's.
- **For:** it would separate the two holders. A process owned by the library works in two ports, Inference and OpenAL: after a loader with umask 123, later programs kept 022 in 3 of 3 runs ([F2](openal-findings.md#f2-the-loaders-umask-and-ownership-by-a-process), D-exp). On m68k the current system already gives library initialization a neutral task, the loader daemon (D-src).
- **Against:** the m68k case also shows that a new owner alone does not suffice. The daemon's bases are closed by other tasks, which leads to the stale parent of ISSUE-0008, seen in the daemon itself (D-exp). Moreover a library sometimes *must* act for its client: a message on the client's `stdout`, a `FILE *` passed in, memory that the client frees (V9). Even one function can need both sides: with a shared base, `getenv()` read the caller's variable but returned storage of the base, and a second caller overwrote it ([F4](openal-findings.md#f4-caller-relative-and-owner-relative-state-in-one-call), D-exp).
- **Limits:** one owner per *library* is too coarse. The choice falls on each kind of state, and for some functions on input and result separately. The process costs a stack per library, and is today a workaround copied into each consumer.
- **Holds when:** the library's interface says which state is whose.
- **Missing:** a table of such state for real libraries; an experiment with streams and descriptors, since only the umask and the sound output were compared; the explicit context without a process, which nobody has built.
- **Verdict: open.** Feasible as a process for two libraries, not shown as a general rule. Refined from "whose base" to "whose state".

### P10. Three lifetimes: task, run, resident library

- **Problem:** find what an object may be tied to.
- **Premises:** every object fits one of the three.
- **For:** it explains why slots, which know only the task, serve the other two badly. jonx described the same three.
- **Against:** the current-base slot lives as long as a **call**. A worker's base lives as long as a **thread** inside a run. A slot number lives as long as a **loaded instance** of a library: after a reload, a new one. The three also do not nest (1.4).
- **Limits:** useful for discussion, incomplete as a specification.
- **Holds when:** the initial thread of a program is the only one involved.
- **Missing:** nothing to test; it is a classification.
- **Verdict: refined.** Call, thread, run, library instance and task; a thread belongs to a run, a run may use several tasks.

### P11. Thread-specific values belong to the task

We used this to argue that slots need different contracts for different users.

- **Problem:** is losing the pthread table at the end of a command a fault of restoration?
- **Premises:** for a resident library, the Shell's task is one thread through all commands.
- **For:** libpthread is written so (D-src), and the table is lost under restoration (D-exp).
- **Against:** that is what the code does, not where the requirement comes from. In POSIX a thread does not outlive its process, and a new program has a new initial thread. If a run corresponds to a process, the next command is *another* thread, and finding the previous command's value is contamination of the same kind as V1 (I). OpenAL, a real resident library, wants its context per *program* and has to build that itself (F3).
- **Limits:** POSIX does not describe several programs in one task. A library may also want a cache per task.
- **Holds when:** the library treats the value as its own cache rather than as the client's state.
- **Missing:** what real resident libraries keep there (G8).
- **Verdict: open, and our earlier use of it is weakened.** The need for *different* contracts is still supported, by the current-base slot and the workers.

### P12. Detach a program's bases from the slots when it ends

- **Problem:** V1, without copying slots.
- **Premises:** the end passes through the CRT's exit code.
- **For:** it separates *finding* from *holding*: the base stays held, but nobody finds it. No copy arises, so no copy can become stale (I).
- **Against:** `Exit()` bypasses the code, and that case is demonstrated. It covers bases only, and the caller's binding (V2) must still be put back.
- **Limits:** programs that use the CRT and end normally.
- **Holds when:** combined with something that acts on every exit.
- **Missing:** not built. Its effect in the normal case follows from the source only.
- **Verdict: open as a mechanism, rejected as sufficient.** The *distinction* it rests on is taken into section 5.

### P13. `RunCommand()` is the boundary of a run

- **Problem:** where to attach the end of a run.
- **Premises:** every run in a shared task passes through it, and `Exit()` returns into it.
- **For:** all callers, `Exit()` and emulated m68k programs pass through it (D-src). P3's results rest on it. `NewStackSwap()` is worse: it is also used in the middle of a program.
- **Against:** programs in a process of their own never pass through it. Their end is the task's end, where the array is freed and objects are not. So a program that leaves by `Exit()` in its own process should lose its base **today** (I). A task that a command started can also outlive the command, and then reads the Shell's slots as its parent's.
- **Limits:** one of two boundaries. Tasks left over by a run cross both.
- **Holds when:** the run shares its caller's task and leaves no task behind.
- **Missing:** the loss in a separate process (G2); a task that outlives its command (G3).
- **Verdict: confirmed for commands, refined as a general definition.** If G2 is confirmed, restoration makes a command behave like a process instead of adding a new kind of loss. That would change how its 125 KB are judged, not their size.

### P14. One missing contract explains the faults

- **Problem:** is there a common root?
- **Premises:** a rule for slot values would have prevented them.
- **For:** a, d, e, f, g and i in 2.2 each break an unwritten rule about a value in a slot.
- **Against:** b, c and h do not. An unclosed base, a shared count and a borrowed handle would be just as wrong if the base were passed as an argument. The late close, stale copies and lost objects can each be changed alone (D-exp).
- **Limits:** a common description is not a common cause.
- **Holds when:** speaking of references only.
- **Missing:** nothing that an experiment would settle.
- **Verdict: refined into two rules**, one for references and one for objects and their holders. Neither replaces the other.

### P15. Slot numbers must read zero when new

- **Problem:** inconsistency g.
- **Premises:** a user takes "not zero" for "mine".
- **For:** the documentation of `GetTaskStorageSlot()`, and three crashes with arranged conditions (D-exp).
- **Against:** a user that validates values does not need it.
- **Limits:** with restoration, saved copies carry old numbers too. A number that changes user *during* a command comes back with the earlier user's value (I).
- **Holds when:** numbers are reused.
- **Missing:** the combination with restoration (G6).
- **Verdict: open; suspended by the owner.** Relevant here only as a condition: a number must not outlive the meaning of its values.

### P16. Smaller propositions

| Proposition | Rests on | Evidence | Limits; what is missing | Verdict |
| --- | --- | --- | --- | --- |
| Compare standard handles as well (PomAROS) | handles differ between programs | they repeat in one Shell; its author calls it partial | reduces V1's violations by chance | **rejected** as a rule |
| Correct genmodule alone | all faults are in bases | errno and tables stay exposed (D-exp) | V3 and V4 for bases | **rejected** as sufficient, **confirmed** as necessary |
| Start each run with empty slots | runs need nothing from the caller | `vfork()`, exec and the start code read the caller's base (D-src) | breaks V9. But 2.3 point 1 shows that *some* slots should start empty | **rejected** for all slots, **open** for each consumer |
| A process for each command | a process isolates | the control never failed (D-exp) | breaks what a command shares with its Shell | **rejected** |
| The pthread rework is independent of R1 | the fault is pthread's own | restoration multiplies the loss; the rework ends it (D-exp) | the rework is not qualified | **rejected**; it is a dependency of P3 |
| Restoration needs #2904 | copies go stale | 6 of 56 against 0 of 118 (D-exp) | bases only | **confirmed** |
| `Exit()` needs no cleanup, by AmigaDOS convention | the documentation says so | it says libraries stay open (D-src) | excuses loss (V6), not harm to others (V10) | **refined** |
| Retention needs its own treatment (jonx) | the first base belongs to the library | right for the first base; growth stops with P3 (D-exp) | | **refined** |

### 4.1 What the confrontation changes

- **Withdrawn:** that slots per run would satisfy the release of what a run leaves (P5), and that thread values are evidence for a task-wide contract (P11).
- **Narrowed:** independence of the two contracts (P1); run identity (P2); the list of living objects (P6); the late-close check (P7).
- **Strengthened:** separating finding from holding (P12, 2.1); the need for library ownership (P8), now also for cleanup and not only for streams.
- **New:** the current-base slot, references in fields, the errno shared with a nested program, the loader's role on m68k.
- **Brought back:** three findings of the OpenAL port (F2 to F4) that the R1 analysis had not used: a working process owner, the need for an identity that libraries can read, and results that belong to another side than the input.

Our working hypothesis since the beginning was "isolation for commands plus some form of library-owned context". It survives, with one change: the second is not only a later addition. It decides whether the first can release anything.

## 5. Foundation of the contract

### 5.1 Necessary conditions

If the current model is kept, these conditions are needed for the invariants to be satisfied together. They are derived (I) from sections 2 to 4 and say nothing about the mechanism. Each one names the counterexample that makes it necessary.

| | Condition | Because otherwise |
| --- | --- | --- |
| **C1** | **Finding is not holding.** A value in a slot gives no claim to the object. Only an open does | the next program adopts what it happens to find (a, b) |
| **C2** | **Every slot user states what its value belongs to:** a call, a thread, a run or a library instance; and what a nested run, a worker and a `vfork()` child see | one rule for all breaks either V1 or V9 (P5, P16) |
| **C3** | **A reference never outlasts the right to use it.** Either it is withdrawn when the object ends, or it can be checked without reading the object. This includes fields and saved copies | e, f |
| **C4** | **A check recognizes the object, not only its address** | a new object at an old address passes (P6) |
| **C5** | **Whoever undoes a binding undoes only its own.** Order is not assumed, nor that the closing task is the opening one | d; 2.3 point 3 |
| **C6** | **Holders can be told apart**, at least the program from a library | no correct release after `Exit()` exists (P1) |
| **C7** | **The end of a run is known to whatever depends on it**, on every way out | V10 for whatever is not merely found; V6 |
| **C8** | **Borrowed is marked as borrowed.** Whoever keeps an object beyond the lender's life gives up what was borrowed | h |
| **C9** | **State is assigned by kind, not by base:** descriptors, streams, memory, errno, locale can have different owners, and so can a function's input and the storage it returns | a library that keeps "its" base keeps its client's streams (c, h); one caller overwrites another's result (F4) |
| **C10** | **A slot number does not outlast the meaning of its values** | g |
| **C11** | **Rules for access from another task are explicit**, for reading and writing | a child reads its parent now; expunge closes from any task |

C1, C3, C4 and C5 concern **references**. C6 to C9 concern **objects and holders**. C2 joins the two. C10 and C11 are conditions on the storage itself.

### 5.2 Do they contradict each other?

- **C1 and V9.** Workers and libraries rely on finding the program's base. That stays possible: they find it and then open it, which makes them holders. Sharing is preserved, provided C6 says whose hold it is.
- **C6 and existing binaries.** Resident libraries already built open the CRT without saying in which role. The difference would have to be recognized from the circumstances, or treated as unknown. **This is the hardest open point** (Q).
- **C7 and V5.** An end that is known must not release what a library holds. This is the same dependence: C7 without C6 is dangerous.
- **C9 and the shared malloc pool.** #1809 lets memory cross between a program's bases. A resident library's memory lies in its first client's pool, and keeps the whole pool alive. That is safe and expensive. Separating it would need a rule for memory that is allocated on one side and freed on the other (Q).

We found no contradiction among the conditions themselves, only an order: **C6 comes before any cleanup in C7.**

### 5.3 What the tested measures satisfy

R = slots restored, L = #2904, C = the late-close check, P = pthread rework.

| | Today | R | R+L+C+P |
| --- | --- | --- | --- |
| C1 | no | in effect: ended runs are not found | same |
| C2 | no | one implicit rule for all | same |
| C3 | partly | worse, copies | bases yes, errno no |
| C4 | no | no | task and address, not a reused address in the same task |
| C5 | no | no | per-task base yes; current base no |
| C6 | no | no | **no** |
| C7 | no | for finding only | same |
| C8, C9 | no | no | **no** |
| C10, C11 | no | no | not tested |

No tested combination touches C6, C8 or C9.

### 5.4 Questions the contract has to answer

For the project owner and later upstream; none is answered here.

1. Is a run something that the system knows and a library can ask for, or something that each library reconstructs?
2. Does a slot user declare what its value belongs to, and to whom?
3. How is a library's hold on a base distinguished from its client's, including for existing binaries?
4. Which kinds of state may a resident library take from its client, and until when?
5. Is loss after `Exit()` accepted, and up to what size?
6. Does a nested program begin with its caller's errno, or with zero of its own?
7. For a resident library, is the next command in a Shell the same thread or another one?

## 6. Gaps in the evidence

Recorded only. **No experiment is planned or started because of this list**, and the current plan is unchanged. The last column says what a result could alter.

| | Not known | Affects |
| --- | --- | --- |
| **G1** | How many opens are the program's, and how many the library's, when a program leaves by `Exit()` | P1, C6 |
| **G2** | Whether `Exit()` in a process of its own loses the base today | P13, how the 125 KB are judged |
| **G3** | What a task that outlives its command finds as its parent's base | P13, C11 |
| **G4** | A stale reference whose address has been reused for a new base in the same task | P6, C4 |
| **G5** | The current-base slot after a late or nested close; order of closing within a run | P7, C5 |
| **G6** | A slot number that changes user during a command, with restoration | P3, P15 |
| **G7** | errno of a nested program at its start, and of its caller afterwards; the global locale after contamination | 2.3 points 1 and 2 |
| **G8** | What real resident libraries keep in thread values, from one command to the next | P11 |
| **G9** | Return address and bases of m68k programs under emulation | P2 |
| **G10** | Whether a program linked with the relative libraries leaves its base open | 2.3 point 4, V10 |
| **G11** | R0 and R1 on m68k, where the loader daemon initializes libraries, and on native systems | V11, P9 |
| **G12** | Any of this with several CPUs | V11, P5 |
| **G13** | How often the conditions arise in ordinary use | priorities, not correctness |

G1 to G10 are cases that the source predicts. A result against the prediction would be more informative than one that confirms it.

## 7. What this rests on

- **Demonstrated:** inconsistencies a to i with the numbers given, on hosted x86_64 with one CPU unless stated otherwise, under conditions provoked on purpose.
- **Read in the source:** sections 1.1 to 1.5, except where marked.
- **Interpretation:** the division into finding, holding and ending; the verdicts; conditions C1 to C11. They would have to change if a consumer is found that they do not describe, or if one of the gaps turns out differently.
- **Not claimed:** that the conditions are sufficient; that one mechanism can satisfy them; that keeping the current model costs less than another; that upstream agrees with any of this.

Related: [who owns what a slot names](slot-ownership.md), [R1 results](r1-results.md), [alternatives](r1-alternatives.md), [contracts by layer](crt-contracts.md), [assessment of the roadmap](roadmap-assessment.md).
