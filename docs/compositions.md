# Architectural compositions, complete definitions

Date: 2026-12-25. On paper only. **Nothing is judged, ranked or chosen here**, and nothing is implemented. Contract, catalogue and roadmap are unchanged. A composition says *how* guarantees could be provided; the [variants](contract-variants.md) say *what* is guaranteed. Form: the [thirteen questions](responsibility-space.md#1-the-questions), by [M1](judgement-rules.md#m1-and-m2). Source read at upstream `5e0716c030`.

## Overview

| | Idea | Where the missing knowledge comes from |
| --- | --- | --- |
| **AC1 Record** | the system knows every run; all follows it | whoever starts the program |
| **AC2 Doors** | each opening is a party; to act for another, use its door | the caller, explicitly |
| **AC3 Pairs** | a library's memory is held by run *and* library | starter and module together |
| **AC4 Members** | a run lives in its parts and has two ends | observation of processes and code |
| **AC5 Split** | today's division, carried through: memory by opener, the rest by run | the bases that exist today |
| **AC6 Boundary** | entering a library is marked; the phase decides | generated code and interface description |

Numbers carry no order. The six differ in **where knowledge comes from**, not only in who owns: that question separated the evaluators' descriptions most clearly (I).

## 1. How to read the definitions

**Kinds of state:** **M** memory; **F** streams, descriptors, their locks, unwritten output; **S** settings: umask, ids, global locale, signal handlers, random sequence, path mode; **X** exit functions; **T** errno, a thread's locale, signal mask; **D** current directory and variables.

**Words.** *Account*: the memory that ends together. *Table*: the descriptors that end together. *Retired*: no longer found; calls fail with an error. *Reclaimed*: memory given back. *Statement*: something that a module says explicitly.

**Answers:** what is written is **defined**. *Postponed*, *not applicable* and *dependent* are marked. What is not written is a fault of this text and must not be completed by the reader.

## 2. Shared answers

They belong to every composition unless its table says otherwise. They are additions to the present system too, and count as such (rule R8).

| | Question | Definition |
| --- | --- | --- |
| **W1** | Way, M | the header of each block names its account. `free()` and `realloc()` use that account, whoever calls. Size: where the header is padded there is room, otherwise one pointer for each block |
| **W2** | Way, F | a stream points to its table. A number is looked up first in the table of the *beneficiary*. If it is not there and greater than 2, a register for the whole system leads to the table that holds it. **0 to 2 are always the beneficiary's.** Model A has such a register, but it stores only that a number belongs to `posixc`, and the descriptor. *Limit:* after `vfork()` or `dup2()` two tables can hold the same number; then the beneficiary's wins, and a number that was meant for the other table reaches the wrong file |
| **W3** | T: whose, way, end | the thread's, for each run that it is in: a nested program has an errno of its own, and the outer one's stays at its address. Ends with the thread or that run |
| **W4** | Content at the start | a new run: umask 022, ids of the process, locale "C", default signal handlers, random sequence as today, no exit functions, new streams for 0 to 2 on the current handles of the process. **The handles stay the lender's** and are not closed. A pthread inherits the signal mask and shares everything else. `exec()`: descriptors, umask, ids and signal mask from the caller. `vfork()` child: copies of the descriptors; memory shared until `exec()` |
| **W5** | Access | one lock for each account and each table. Order: table, then register. No lock is held while a client's function runs or while waiting for DOS. Every thread of the party may use its state; others only what was passed to them |
| **W6** | Failure | if account or table cannot be created, the opening fails and leaves nothing. Later failures are errors of the call (`ENOMEM`). Ownership never changes because something is lacking |
| **W7** | Retiring and use | nothing is reclaimed while a C function works on it: each account counts the calls inside. This does not protect a program's own access through a pointer. *Limit:* a call that waits for ever delays reclaiming for ever |
| **W8** | C++ destructors of a library | run at unloading, before its code goes (QA-058) |

**Postponed in every composition:**

| | Question | Known answers |
| --- | --- | --- |
| **D** | AQ-01, 02: directory and variables | run, or DOS process. Until then as today |
| **RemTask** | AQ-22: a task removed while it holds a lock or is counted as inside | not covered; or found by the hook for ended tasks |
| **no run** | AQ-19: C functions on a task that belongs to no run and no known library | refuse; or a party without end |
| **groups** | AQ-09: modules that share state across programs | only where a statement offers it |

pthreads that are still running at the end of the main code are ended as today; no composition changes this.

## 3. The compositions

"Expresses", "removes", "compensates", "shifts" are the kinds of adaptation of [section 4](#4-adaptations).

### AC1 Record

*The system keeps a record for each run. Everything that nobody claims belongs to the run on whose task the call is made.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the run whose record the task carries. This includes what a library creates without a statement |
| **2 Deviation** | a library says "from here on for myself" and "end": in between, everything belongs to the library's own record. One object or a whole account can be handed to a library's record. A program can say "I go on in that process" |
| **3 Beneficiary** | the run of the task; inside "for myself", the library. The library must end this before it calls its client's functions |
| **4 Way** | W1, W2 |
| **5 Identity** | a record with a number that is never used again; the task carries a pointer to it. A nested run has a new record that knows the outer one. New processes and pthreads receive their creator's |
| **6 Extent** | begins before the first instruction of the program: in `RunCommand()`, or when a process is created with the mark "new program" (Workbench, handlers). Ends when `RunCommand()` returns, by any way, or when the marked process ends. After "I go on in that process": when that one ends. A library's record: from loading to unloading |
| **7 Withdrawal** | at the end, after the program's destructors |
| **8 Effects outside** | `exit()` or return: streams written by the program's own code, files closed at the latest at the end. `Exit()`: unwritten output of the run's streams is written and files are closed by the starter |
| **9 Reclamation** | at the end, when no call is inside any more. Processes of the program that go on lose the memory |
| **10 Executor** | the program's own task; what it did not do, the starter in the same process. For a library's record the task that unloads |
| **11 Content** | W4; a library's record starts with the same fixed values |
| **12 Access** | W5 |
| **13 Failure** | W6; without a record the program does not start |
| **X** | silent: with the run, or earlier if their module is unloaded. "For myself": at unloading. After `Exit()`: dropped |

- **Depends on:** dos.library and process creation knowing a *run*. It need not know C, only call registered cleanup.
- **Presupposes:** that programs are started by these two ways; that a library knows when it works for itself.
- **Limits:** a silent cache is lost with its client. A process that a library starts during a call carries the *client's* record until the library states otherwise.
- **Costs:** a record for each run, also of programs without C; two changes in dos.library; two calls around private work.
- **Adaptations:** libraries that keep something (*expresses*); drivers that stay (*expresses*); creators of independent processes: the mark (*expresses*).

### AC2 Doors

*A party is an opening of the C library. All state lies behind a door, and whoever acts for another uses that one's door.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the door through which the call comes. A library's own opening is its own door |
| **2 Deviation** | using another door. After opening a library, a program's generated code gives it the program's door; a library with a base for each client keeps it there. A door can be kept open on purpose and passed on |
| **3 Beneficiary** | the door. Without a statement a library speaks as itself |
| **4 Way** | W1, W2, with the door as beneficiary |
| **5 Identity** | the door. The program's first code opens one, and all C libraries of the program and its threads use it. The task plays no part, except for T |
| **6 Extent** | from opening to closing. The start code opens before every other library and closes after all destructors. After `Exit()` nobody closes: the rest ends with the DOS process |
| **7 Withdrawal** | at closing. A call through a closed door is as undefined as a call through any closed library |
| **8 Effects outside** | at closing; after `Exit()` only when the process ends |
| **9 Reclamation** | at closing, with W7. What a library allocated through its own door stays until it closes that door |
| **10 Executor** | whoever closes; after `Exit()` the ending process |
| **11 Content** | W4 for *every* door, also a library's |
| **12 Access** | W5 |
| **13 Failure** | W6: the opening fails |
| **X** | with the door through which they were registered; for a library with one door at unloading |

- **Depends on:** a call to pass a door, generated opening code, and somebody who notices the end of a DOS process.
- **Presupposes:** that a library can keep its clients apart.
- **Limits:** a library with *one base for all clients* cannot receive doors and always speaks as itself, until it is built otherwise. After `Exit()` files stay locked while the Shell lives.
- **Costs:** a full state for each opening, also for the 28 of 49 examined libraries that need none. Existing programs that start without the new code have a door for each of their C libraries.
- **Adaptations:** programs and libraries linked again; libraries that speak or create for clients must name the door at each such place (*expresses*; for calls that the system could attribute, disputed: *shifts*).
- **In tension with the project's direction:** close to a base for each opener, whose *conversion* is not pursued. It is here because the space contains it.

### AC3 Pairs

*What a library creates while it works in a run is held by both, and goes when neither is left.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M by a program: its run. **M by a library: the pair of run and library.** F, S: the run. X by a library: the library |
| **2 Deviation** | a library can give a block to the run alone (a result) or keep it alone (a table); the same for a file. Handing to a third module: not offered |
| **3 Beneficiary** | the run of the task |
| **4 Way** | W1, W2 |
| **5 Identity** | run: a record as in AC1. Library: from loading to unloading. The module is known by its own opening of the C library. For `posixc`, which gives one base to all openers in a run, each module gets a thin base of its own in front of common state |
| **6 Extent** | run: as AC1. Pair: until *both* have ended |
| **7 Withdrawal** | F, S at the end of the run. The pair's memory stays valid |
| **8 Effects outside** | as AC1. A file that a library opens silently closes with the client's run |
| **9 Reclamation** | run's account: at its end. Pair: at the later of the two ends |
| **10 Executor** | run: as AC1. Pair: whoever causes the later end; memory only, so the context does not matter |
| **11 Content** | W4 |
| **12 Access** | W5; a pair's memory may be used by every client of the library |
| **13 Failure** | W6. If no pair can be created, the call returns no memory |
| **X** | a library's at unloading, before its code goes |

On a task whose run has ended, a library's calls belong to the library alone, a program's calls fail.

- **Depends on:** everything of AC1 except its statements, and the thin bases.
- **Presupposes:** that a library is unloaded some day, or that waste is acceptable.
- **Limits:** results that clients forget add up while the library stays. A silent log file closes with a client. A block that a library passes on to a second library goes when run and first library have ended, even if the second still uses it.
- **Costs:** an account for each pair that allocates. Pools are taken in pieces of 64 KiB today, so pairs would need smaller ones.
- **Adaptations:** none for a library's memory; a library that keeps files (*expresses*); drivers' files (*expresses*). A driver's memory is held only where the driver counts as a library.

### AC4 Members

*A run is the set of its living parts. Its effects end with the main code, its memory with the last part.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the run of which the calling task is a member. A library's own worker: the library |
| **2 Deviation** | *for each object*: "this belongs to the library". No section, no hand-over of accounts |
| **3 Beneficiary** | the run; on a library's worker the library |
| **4 Way** | W1, W2 |
| **5 Identity** | a list of members with a number for the run. Members: the first task; each task created by a member whose entry lies in the *program's* code; and the program's code itself, if it was taken away from the Shell. Entry in a *library's* code: member of the library |
| **6 Extent** | begins in `RunCommand()` or with a marked process, as AC1. **First end:** the main code returns or leaves by `exit()` or `Exit()`. **Second end:** the last member is gone. Code that stays for ever means that there is no second end |
| **7 Withdrawal** | first end: F and X. For the remaining members M and S stay usable, and nobody else finds them. Second end: everything |
| **8 Effects outside** | at the first end, as AC1. Afterwards a member can open new files; they close at the second end |
| **9 Reclamation** | at the second end, all at once |
| **10 Executor** | first end: program and starter, as AC1. Second end: the notice of the task's end. DOS cannot be called there, so files that are still open go to a process that closes them |
| **11 Content** | W4 |
| **12 Access** | W5 |
| **13 Failure** | W6. If a member cannot be entered, the process is not created |
| **X** | first end; a library's silent ones too, or earlier at unloading |

With `detach.c` the main code runs in the second process: the first end is *its* end.

- **Depends on:** dos.library, process creation, and notice of each task's end. The hook for that exists and runs for every task of the system.
- **Presupposes:** that the entry address shows whose worker it is. A library that starts a function of its client, or the reverse, breaks this.
- **Limits:** one permanent part keeps *all* memory of its run. A driver's streams close at the first end.
- **Costs:** a list entry for each task; a process for late closing; memory of permanent parts.
- **Adaptations:** libraries that keep something (*expresses*); drivers: only for files that they opened before the first end (*expresses*).

### AC5 Split

*Today's division, carried through: memory follows the opener of the C library, the shared rest follows the running program.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M: the opener, through its own base. Each opening has an account; those that the start call marks as the program's own end together. F, S: the running program. X: the opener. *Exception:* memory that `posixc` allocates for its caller (`getline()`, `realpath()`, `getcwd()`) belongs to the running program, since there the opener is not visible |
| **2 Deviation** | a library opens a private `posixc` base: then F and S are its own. No statement for single blocks. A program that stays keeps its bases open on purpose and says so once |
| **3 Beneficiary** | the running program; with a private base, the library |
| **4 Way** | W1, W2 |
| **5 Identity** | a number, given when a C library is opened on a task whose slots are empty. The slots hold number and pointer, and both are checked against a list, so a stale slot finds nothing. New threads and processes: as today, through the program's base |
| **6 Extent** | begins with the first opening. `RunCommand()` gives a new program empty slots and puts the old ones back, without knowing about C. Ends when the *program's own* bases are closed, whoever else holds one. The call that announces the start marks which these are. `Exit()`: at its return `RunCommand()` hands left-over slots to a cleanup function of their owner. In a process of its own: at the process's end. A program that does not use C itself marks nothing; what libraries put into its slots ends by the same cleanup |
| **7 Withdrawal** | with the last own base of the program |
| **8 Effects outside** | the same moment; after `Exit()` by the cleanup function: files closed and written |
| **9 Reclamation** | program's account: the same moment. Library's account: when it closes its opening. The empty base stays as long as a library points to it |
| **10 Executor** | the program's own closing code; the cleanup function in the same process; for a library whoever unloads |
| **11 Content** | W4, also for a private base |
| **12 Access** | W5 |
| **13 Failure** | W6. *Changed against today:* without a slot the opening fails, instead of using a separate pool |
| **X** | program: as today. Library: when it closes its opening, before its code goes |

If a library calls through a shared `posixc` base on a task without a running program, it gets a state of its own that ends at unloading.

- **Depends on:** a general service for slots in `RunCommand()`; state separated from the base.
- **Presupposes:** that a program opens its C libraries before anything else on that task does.
- **Limits:** a library opened by its client for each use loses its memory with that opening. What a client keeps from a library ends when the library closes. A library's memory from the three `posixc` functions ends with the client.
- **Costs:** saving slots at every start; one more step from base to state.
- **Known from our experiments:** restoring slots alone left stale pointers (up to 60 of 60 runs) and lost memory after `Exit()` ([R1](r1-results.md)). The checked number and the cleanup function are meant to answer this; **untried**.
- **Adaptations:** libraries with their own files or settings: private base (*expresses*). Drivers: one statement (*expresses*).

### AC6 Boundary

*Each entry into a library is marked by generated code. The phase of the library decides, and its interface description names the exceptions.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: during loading, unloading and on its own tasks: **the library.** During a client's call: **the run**. During a function that the description marks "keeps": M, F and X the library |
| **2 Deviation** | a word in the interface description, for whole functions: "keeps", "speaks for itself". Nothing in the code. For a program that stays: a statement in its start options |
| **3 Beneficiary** | the run; during loading, on own tasks and in functions that "speak for themselves": the library |
| **4 Way** | W1, W2 |
| **5 Identity** | a stack of marks for each task: run, or library with run. Each mark notes its stack address, so that a `longjmp()` out of a library removes the marks above it. A run has a number, given by the first code of the program; if that code does not do it (old programs, programs without C), at the first entry into a marked library on empty slots |
| **6 Extent** | run: from the program's first code, before every opening, to its last, after all destructors. After `Exit()`, and for programs without that code: `RunCommand()` hands over what is left, as in AC5; in a process of its own its end does. Library: from loading to unloading |
| **7 Withdrawal** | at the end |
| **8 Effects outside** | at the end; after `Exit()` by the cleanup function: closed and written |
| **9 Reclamation** | at the end, with W7 |
| **10 Executor** | the program's last code; the cleanup function; for libraries whoever unloads |
| **11 Content** | W4, also for libraries. A process created while a mark "library" is on top belongs to the library, otherwise to the run |
| **12 Access** | W5; the marks belong to one task only |
| **13 Failure** | W6. The first marks of a task lie in its start block; if no more can be added, the library function is not entered and the call fails like a lack of memory. *Limit:* functions that cannot report an error |
| **X** | loading: at unloading. During a call: with the run, or earlier at unloading |

If a function marked "keeps" calls its client's function, the description must say so, and the mark is suspended for that call by the generated code.

- **Depends on:** genmodule for all libraries that use C; the slot service of AC5.
- **Presupposes:** that a *function* keeps or does not. One that returns a string and fills a cache in the same call does both.
- **Limits:** a cache filled during an unmarked call is lost with the client. Libraries that are not built again have no marks: all they create belongs to the run. Functions that do not pass through generated code (hooks, function tables given to clients) are not marked.
- **Costs:** a few instructions at every entry of the libraries concerned; one mark for each nesting.
- **Adaptations:** building again, without change of source, for the phases; a word in the description (*expresses*); functions that do both must be divided (*shifts*, disputed).

## 4. Adaptations

The owner's four kinds, each with a test, so that the class does not depend on sympathy:

| Kind | Test |
| --- | --- |
| ***expresses*** a legitimate responsibility | only the author can know it, and it would be needed with a perfect system |
| ***removes*** a workaround | existing code becomes superfluous; nothing new has to be said |
| ***compensates*** a deficiency | would not be needed if the composition gave what the contract demands |
| ***shifts*** responsibility | the system knows it or could know it, and asks nevertheless; or the consumer cannot tell whether it did it right |

**The class depends on the contract variant.** A library that says "this cache is mine" *expresses* something where silent objects end with the client (CV1, CV3). Where they are retained anyway (CV2, CV4) and it must still say so to survive, the same line *compensates*. The marks in section 3 are therefore the author's **provisional** view, for the variant that the composition fits most naturally; they are assigned again for each variant.

| | Benefit | Price | Workarounds that could go (P) |
| --- | --- | --- | --- |
| AC1 | one rule for everything; private work becomes visible | statements in libraries with caches | runtime process of Inference and OpenAL; handing bases to threads |
| AC2 | dependences visible in the code | the most places to change | own `stderr` in Nouveau; `norootrellibs` as a special case |
| AC3 | silent libraries need nothing for memory | nobody is urged to say what is a result | IntelGMA's bases opened by hand only if it counts as a library |
| AC4 | programs that go on need nothing for memory | waste stays invisible | bases opened by hand to survive |
| AC5 | nearest to what exists | the division is historical and must be known by authors | `norootrellibs` stays as a means |
| AC6 | said once in the description, not at each call | authors must think in whole functions | runtime process, if loading suffices |

**None** removes Mesa's common allocator by itself: memory across modules loaded by different programs stays *postponed* (groups). W1 only makes the release reach the right account.

**Binaries not linked again** (recorded, excludes nothing). **P**

| | Without linking again | Linked again | Changed in source |
| --- | --- | --- | --- |
| AC1 | programs: all but the statements | - | who keeps, stays, or starts independent processes |
| AC2 | programs: several doors, constructors outside | programs, most libraries | who acts for clients |
| AC3 | programs, libraries; those with a base for each client count as one library for each | those | who keeps files |
| AC4 | programs, libraries | - | who keeps something |
| AC5 | programs, libraries | - | who needs own files or settings |
| AC6 | programs: constructors not covered; libraries as silent | programs, all libraries that use C | functions that do both |

## 5. Side by side

| | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 |
| --- | --- | --- | --- | --- | --- | --- |
| **silent memory of a library** | run | library's door | both | run | library's opening | by phase |
| **silent file of a library** | run | library's door | run | run | run | by phase |
| **speaks silently as** | run | itself | run | run | run | by phase |
| **run known outside the C libraries** | yes | no | yes | yes, and its tasks | no, only slots | no, only slots |
| **who notices the normal end** | starter | start code | starter | starter, last task | start code | start code |
| **who notices `Exit()`** | starter | end of the process | starter | starter | slot service | slot service |
| **parts that go on** | statement | open door | statement for files | seen | open bases, statement | statement |
| **what is new and largest** | record in DOS | passing doors | pairs, thin bases | membership | state apart from base | generated marks |

**Where a composition was aimed** (intention, no result): AC1 and AC6 at CV1; AC3 and AC5 at CV2; AC4 at CV3; AC2 at CV4. Each is to be confronted with **all four**. Nothing was added to make a composition fit a second variant.

## 6. Left out, with reasons

| | Why |
| --- | --- |
| a process for each program | breaks commands that change their Shell and the text of `RunCommand()` ([confrontation](alternatives-confrontation.md#16-process)). Stays a means for a library |
| a server that holds all state | the ordinary call becomes a message; W1 and W2 already contain its useful part, state that is reached from everywhere |
| nothing automatic, only statements | contradicts mandatory guarantees for a program's own memory and files (QA-006, 007) |
| search for reachable memory | C hides pointers; the result would be a guess |
| today's system with single corrections | is the point of comparison, not a composition; AC5 is its consequent form |
| **mixtures**, such as AC5 with the record of AC1 | possible and perhaps better than any pure form. First the pure ones, so that an effect can be attributed. Section 5 shows where they can be exchanged: noticing the end is nearly independent of attribution |

## 7. Limits

- **One author.** The division into six, the shared answers and the fit to variants come from the author of the earlier designs. AC3 contains the author's own idea.
- **The shared answers favour everybody equally, but hide a price:** W1 and W2 are large additions. If one of them fails, all six change.
- **M1 was used by its author.** Whether the definitions are really complete, only a foreign reader can show.
- Costs are predictions without measurement. Nothing was tried on UP, SMP or m68k. The definitions assume no byte order, word size or atomic operation, but no proof of that is given.
- *Not verified:* whether every way of starting a program passes through `RunCommand()` or process creation; whether all generated entries of libraries can carry a mark on m68k; whether the end of a process can be noticed in a context that may call DOS.

## 8. Before the judgements

1. **A check of completeness by a foreign reader**, without verdicts: is any of the 78 answers missing, ambiguous or contradictory? M1 forbids evaluators to complete a definition, so gaps should be found before.
2. **What to judge first.** Six compositions and four variants make 24 pairs. By the [earlier analysis](contract-variants.md#6-which-differences-can-change-what-is-viable) way, content, access and T can be judged once for all; attribution, beneficiary, extent, reclamation and executor for each variant.
3. **The scenarios must contain the characteristic cost of each composition**, not only its strength: a lost cache (AC1), a client's message at the wrong place (AC2), growth by forgotten results (AC3), a permanent part (AC4), a library opened for each use (AC5), a function that does both (AC6).
