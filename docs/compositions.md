# Architectural compositions, definitions

Date: 2026-12-25. On paper only. **Nothing is judged, ranked or chosen here**, and nothing is implemented. Contract, catalogue and roadmap are unchanged. A composition says *how* guarantees could be provided; the [variants](contract-variants.md) say *what* is guaranteed. Form: the [thirteen questions](responsibility-space.md#1-the-questions), by [M1](judgement-rules.md#m1-and-m2). Source read at upstream `5e0716c030`.

> **Second state, after the [review](composition-review.md) by two readers.** Corrections of wording and presuppositions made explicit are worked in ([record](evidence/composition-review/answers.md); [first state](evidence/composition-review/package/COMPOSITIONS.md)). Ten substantive changes wait for the owner. Where an answer depends on one, it says **open: S1** to **S10**. **Until they are decided the definitions are not ready to be judged.**

## Overview

| | Idea | Where the missing knowledge comes from |
| --- | --- | --- |
| **AC1 Record** | the system knows every run; all follows it | whoever starts the program |
| **AC2 Doors** | each opening is a party; to act for another, use its door | the caller, explicitly |
| **AC3 Pairs** | a library's memory is held by run *and* library | starter and module together |
| **AC4 Members** | a run lives in its parts and has two ends | observation of processes and code |
| **AC5 Split** | memory by opener, the shared rest by run | the bases that exist today |
| **AC6 Boundary** | entering a library is marked; the phase decides | generated code and interface description |

Numbers carry no order. The six differ in **where knowledge comes from**, not only in who owns: that question separated the evaluators' descriptions most clearly (I). They are not six independent directions: AC4 and AC6 share most answers with AC1.

## 1. How to read the definitions

**Kinds of state:** **M** memory; **F** streams, descriptors, their locks, unwritten output; **S** settings: umask, ids, global locale, signal handlers, random sequence, path mode; **X** exit functions; **T** errno, a thread's locale, signal mask; **D** current directory and variables.

Belong to F: streams of both forms (`posixc`, `stdcio`). Belong to S: the position of `strtok()`, conversion states and buffers for static results. Sockets: owned by another subsystem, ended through its hooks together with the table. *Postponed*, with no known difference between the six: keys of threads, waiting children, terminal mode, functions of `at_quick_exit()`, variables of the link library (AQ-20: for each module or each program). *Dependent* on X: the place where `exit()` lands; for a program its start code, for a library AQ-05.

**Words.** *Account*: the memory that ends together. *Table*: the descriptors that end together. *Retired*: no longer found by number, base or task; such calls fail with an error. **Through a pointer** (a block, a `FILE`) nothing is promised after reclaiming. *Reclaimed*: memory given back. *Statement*: something that a module says explicitly.

**Answers:** what is written is **defined**. *Postponed*, *not applicable* and *dependent* are marked. What is not written is a fault of this text and must not be completed by the reader.

## 2. Shared answers

They belong to every composition unless its table says otherwise. They are additions to the present system too, and count as such (rule R8). **Being shared does not make them necessary:** how far each is founded and needed is in the [review](composition-review.md#1-the-common-base).

| | Question | Definition |
| --- | --- | --- |
| **W1** | Way, M | *Property:* `free()` and `realloc()` reach the account of the block, whoever calls. *Justified, replaceable means:* the header of each block names it. The present header has room for a pointer; aligned blocks have a second form. Where single blocks change hands, an account must be able to give one up: today's pools cannot. Ordinary case in AC2, AC3, AC5; exceptions in AC1, AC4, AC6 |
| **W2** | Way, F | a stream always uses its own table, whoever calls. A number is looked up in the table of the *beneficiary*; 0 to 2 always there. What happens with a number that is *not* there is **open: S1**. The first state led it to other parties' files, which contradicts the isolation that every variant demands |
| **W3** | T: whose, way, end | the thread's, for each run that it is in: a nested program has an errno of its own, and the outer one's stays at its address. At the start errno is 0 and the locale the global one; the signal mask is *postponed* (empty, or the caller's). Ends with the thread or that run. Notice of a thread's end: for pthreads the thread library, for other tasks the system's hook. If there is no room for T: *postponed* (one shared errno, or refusing the task). For AC2, which knows no runs, **open: S10** |
| **W4** | Content at the start | **of a run:** umask 022 (as today, a choice), ids of the process, locale "C", path mode as linked, default signal handlers, random sequence as today, no exit functions, new streams for 0 to 2 on the current handles of the process. **The handles stay the lender's** and are not closed; they are valid until the program's end. A pthread inherits the signal mask, has its own T, and shares M, F, S, X. **Of a library: open: S2.** **`vfork()` and `exec()`: open: S3** |
| **W5** | Access | one lock for each account and each table, one for S and X of a party, one for lists of parties. Order: list, table, settings, account. Two of the same kind are never held together. No lock is held while a client's function runs or while waiting for DOS; a file in use is protected by a count of its own, as today. Every thread of the party may use its state; others only what was passed to them |
| **W6** | Failure | a party can be found only when it is complete; what was begun is undone by the one who began. If account or table cannot be created, the opening fails and leaves nothing. Later failures are errors of the call. For calls that cannot report one: *postponed* (alert, or no effect). Ownership never changes because something is lacking |
| **W7** | Retiring and use | *Property:* nothing is reclaimed while a C function works on it. This does not protect a program's own access through a pointer. Means, calls that never return, and who reclaims later: **open: S4** |
| **W8** | A library's code | C++ destructors run at unloading, before the code goes (QA-058). *Presupposed:* a library is unloaded only when none of its tasks lives and nobody is inside; today this is the library's own duty. *Presupposed:* for an exit function or signal handler the module is known, since C++'s handle is 0 in every library. *Not solved by any composition:* a signal handler whose library is unloaded. Unloading can happen where task switching is forbidden, so what needs DOS must be done before or by another process. The code of a cleanup function must stay loaded while anybody can call it |

**Postponed in every composition:**

| | Question | Known answers |
| --- | --- | --- |
| **D** | AQ-01, 02: directory and variables | run, or DOS process. *Not* postponed, since both answers have it in common: at the end of the run, whoever ends it restores the lender's directory, and the variables of a program built with `nix=yes` (QA-004, 017) |
| **RemTask** | AQ-22: a task removed while it holds a lock or is counted as inside | not covered; or found by the hook for ended tasks |
| **no run** | AQ-19: C functions on a task that belongs to no run and no known library. The process that loads libraries on m68k is no such case: see S2 | refuse; or a party without end |
| **groups** | AQ-09: modules that share state across programs | not offered; or by a statement that names group and end |
| **hosted** | AQ-11: a library that runs a program's main code | not offered; or a party that the host begins and ends |

pthreads that are still running at the end of the main code are ended as today, before anything is reclaimed; no composition changes this. They are never "parts that go on".

**Streams 0 to 2 in the present modules** are read from a field of the module's own base. Until **S9** is decided, no composition reaches them for a library with one base for all clients.

## 3. The compositions

"Expresses", "removes", "compensates", "shifts" are the kinds of adaptation of [section 4](#4-adaptations).

### AC1 Record

*The system keeps a record for each run. Everything that nobody claims belongs to the run on whose task the call is made.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the run whose record the task carries. This includes what a library creates without a statement. At loading and unloading: **open: S2** |
| **2 Deviation** | a library says "from here on for myself" and "end": in between, everything belongs to the library's own record. One object or a whole account can be handed to a library's record. A program can say "I go on in that process"; `detach.c` says it, linked again. It takes effect when that process exists; if it cannot be created, nothing changes |
| **3 Beneficiary** | the run of the task; inside "for myself", the library. The library must end this before it calls its client's functions |
| **4 Way** | W1, W2 |
| **5 Identity** | a record with a number that is never used again; the task carries a pointer to it. A nested run has a new record that knows the outer one. New processes and pthreads receive their creator's |
| **6 Extent** | begins before the first instruction of the program: in `RunCommand()`, or when a process is created with the mark "new program" (Workbench, handlers). Ends when `RunCommand()` returns, by any way, or when the marked process ends: its first code in dos.library gets control back after return and `Exit()`, and can still call DOS. The starter puts back the outer record. Whoever starts something independent must set the mark; without it the process belongs to its creator. After "I go on in that process": when that one ends. A library's record: from loading to unloading |
| **7 Withdrawal** | at the end, after the program's destructors. A task that still carries the record finds it ended: calls fail. The record itself stays while a task carries it |
| **8 Effects outside** | `exit()` or return: streams written by the program's own code, files closed at the latest at the end. `Exit()`: unwritten output of the run's streams is written and files are closed by the starter |
| **9 Reclamation** | at the end, when no call is inside any more. Processes of the program that go on lose the memory |
| **10 Executor** | the program's own task; what it did not do, the starter in the same process. For a library's record the task that unloads |
| **11 Content** | W4; a library's record starts with the same fixed values |
| **12 Access** | W5 |
| **13 Failure** | W6; without a record the program does not start |
| **X** | silent: with the run, or earlier if their module is unloaded. "For myself": at unloading. After `Exit()`: dropped |

- **Depends on:** dos.library and process creation knowing a *run*. It need not know C, only call registered cleanup.
- **Presupposes:** that programs are started by these two ways; that a library knows when it works for itself.
- **Limits:** "for myself" is not ended by a `longjmp()` past its end, and does not extend to other libraries that are called inside. A client's function on a library's own worker acts for the wrong party. A silent cache is lost with its client. A process that a library starts during a call carries the *client's* record until the library states otherwise.
- **Costs:** a record for each run, also of programs without C; two changes in dos.library; two calls around private work.
- **Adaptations:** libraries that keep something (*expresses*); drivers that stay (*expresses*); creators of independent processes: the mark (*expresses*).

### AC2 Doors

*A party is an opening of the C library. All state lies behind a door, and whoever acts for another uses that one's door.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the door through which the call comes. A library's own opening is its own door |
| **2 Deviation** | using another door. After opening a library, a program's generated code gives it the program's door; a library with a base for each client keeps it there, **and uses it only where it names it**: a plain call goes through its own door. How a call names a door: *postponed* (functions with a door as argument, or a section). A door can be kept open on purpose and passed on |
| **3 Beneficiary** | the door. Without a statement a library speaks as itself |
| **4 Way** | W1, W2, with the door as beneficiary |
| **5 Identity** | the door. The program's first code opens one, and all C libraries of the program and its threads use it. The task plays no part, except for T |
| **6 Extent** | from opening to closing. The start code opens before every other library and closes after all destructors. It opens after a split by `detach.c`, in the second process. After `Exit()` nobody closes: doors that a *program* opened end with the DOS process that opened them, a library's do not. Several holders of a door: **open: S10** |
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
- **Limits:** a library with *one base for all clients* cannot receive doors and always speaks as itself, until it is built otherwise. After `Exit()` files stay locked, and memory stays, while the Shell lives. A passed 0 to 2 means the library's own stream unless the client's door is named. Old programs have doors that do not know of each other.
- **Costs:** a full state for each opening, also for the 28 of 49 examined libraries that need none. Existing programs that start without the new code have a door for each of their C libraries.
- **Adaptations:** programs and libraries linked again; libraries that speak or create for clients must name the door at each such place (*expresses*; for calls that the system could attribute, disputed: *shifts*).
- **In tension with the project's direction:** close to a base for each opener, whose *conversion* is not pursued. It is here because the space contains it.

### AC3 Pairs

*What a library creates while it works in a run is held by both, and goes when neither is left.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M by a program: its run. **M by a library: the pair of run and library.** F, S: the run. X by a library: the library |
| **2 Deviation** | a library can give a block to the run alone (a result) or keep it alone (a table); the same for a file. Handing to a third module: not offered. A program can say "I go on in that process", as in AC1 |
| **3 Beneficiary** | the run of the task |
| **4 Way** | W1, W2 |
| **5 Identity** | run: a record as in AC1. Library: from loading to unloading. The module is known by its own opening of the C library. For `posixc`, which gives one base to all openers in a run, each module gets a thin base of its own in front of common state. What counts as *the library* if it has several bases: **open: S8**. Program or library is told by the program's start call; an opener without it counts as a library |
| **6 Extent** | run: as AC1. Pair: until *both* have ended |
| **7 Withdrawal** | F, S at the end of the run. The pair's memory stays valid |
| **8 Effects outside** | as AC1. A file that a library opens silently closes with the client's run |
| **9 Reclamation** | run's account: at its end. Pair: at the later of the two ends |
| **10 Executor** | run: as AC1. Pair: whoever causes the later end; memory only, so the context does not matter |
| **11 Content** | W4 |
| **12 Access** | W5; a pair's memory may be used by every client of the library |
| **13 Failure** | W6. If no pair can be created, the call returns no memory |
| **X** | a program's: its run. A library's: at unloading, before its code goes |

On a task whose run has ended, a library's calls belong to the library alone, a program's calls fail.

- **Depends on:** record, starter and mark of AC1, its statement for programs that go on, *not* its "for myself"; and the thin bases.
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
| **5 Identity** | a list of members with a number for the run. Members: the first task; each task created by a member whose entry lies in the *program's* code; and the program's code itself, if it was taken away from the Shell. A task that runs several programs is a member while the program's main code runs on it. Entry in a *library's* code: member of the library, whose extent and content are **open: S2**. Kept code, and processes that the C library creates: **open: S5** |
| **6 Extent** | begins in `RunCommand()` or with a marked process, as AC1. **First end:** the main code returns or leaves by `exit()` or `Exit()`. **Second end:** the last member is gone. The sign of the Shell is read by the program's end code, which knows whether it was started by that Shell or nested; a nested program can go on only through a process |
| **7 Withdrawal** | first end: F and X. For the remaining members M and S stay usable, and nobody else finds them; F begins again with an empty table, without 0 to 2; X accepts nothing more. Second end: everything |
| **8 Effects outside** | at the first end, as AC1. Afterwards a member can open new files; they close at the second end |
| **9 Reclamation** | at the second end; tables and buffers only after the last file is closed |
| **10 Executor** | first end: program and starter, as AC1. Second end: the notice of the task's end. DOS cannot be called there, so files that are still open go to a process that closes them |
| **11 Content** | W4 |
| **12 Access** | W5 |
| **13 Failure** | W6. If a member cannot be entered, the process is not created |
| **X** | first end; a library's silent ones too, or earlier at unloading |

With `detach.c` the main code runs in the second process: the first end is *its* end.

- **Depends on:** dos.library, process creation, and notice of each task's end. The hook for that exists and runs for every task of the system.
- **Presupposes:** that the entry address shows whose worker it is. A library that starts a function of its client, or the reverse, breaks this. For a plain task without DOS the entry must be read when it is created; the hook reports it but cannot refuse it.
- **Limits:** one permanent part keeps *all* memory of its run. A driver's streams close at the first end.
- **Costs:** a list entry for each task; a process for late closing; memory of permanent parts.
- **Adaptations:** libraries that keep something (*expresses*); drivers: only for files that they opened before the first end (*expresses*).

### AC5 Split

*Memory follows the opener of the C library, the shared rest follows the running program.*

The first state called this today's division. That is **wrong for the present upstream system**, where all bases opened on a program's task share one pool (`malloc.c`). For memory it is a change.

| Question | Answer |
| --- | --- |
| **1 Attribution** | M: the opener, through its own base. Each opening has an account; those that the start call marks as the program's own end together. F, S: the running program. X: the opener. *Exception:* memory that `posixc` allocates for its caller (`getline()`, `realpath()`, `getcwd()`) belongs to the running program, since there the opener is not visible |
| **2 Deviation** | a library opens a private `posixc` base: then F and S are its own. No statement for single blocks. A program that stays keeps its bases open on purpose and says so once: then M stays until the process ends that it names, or for ever if it names none; F and X end |
| **3 Beneficiary** | the running program; with a private base, the library |
| **4 Way** | W1, W2 |
| **5 Identity** | a number, never used again, given when a C library is opened on a task whose slots are empty. The slots hold number and pointer, and both are checked against a list, so a stale slot finds nothing. New threads and processes: **open: S6** |
| **6 Extent** | begins with the first opening. `RunCommand()` gives a new program empty slots and puts the old ones back, without knowing about C; this concerns only slots that were registered for it. Ends when the *program's own* bases are closed, whoever else holds one. The call that announces the start marks which these are; how a closing of the shared `posixc` base is recognized is **open: S6**. `Exit()`: at its return `RunCommand()` hands left-over slots to a cleanup function of their owner. In a process of its own: at the process's end. A program that does not use C itself marks nothing; what libraries put into its slots ends by the same cleanup |
| **7 Withdrawal** | with the last own base of the program |
| **8 Effects outside** | the same moment; after `Exit()` by the cleanup function: files closed and written |
| **9 Reclamation** | program's account: the same moment. Library's account: when it closes its opening. The empty base stays as long as a library points to it |
| **10 Executor** | the program's own closing code; the cleanup function in the same process; for a library whoever unloads |
| **11 Content** | W4, also for a private base |
| **12 Access** | W5 |
| **13 Failure** | W6. *Changed against today:* without a slot the opening fails, instead of using a separate pool |
| **X** | program: as today. Library: when it closes its opening, before its code goes |

If a library calls through a shared `posixc` base on a task without a running program, it should get a state of its own that ends at unloading; by what it is recognized there is **open: S6**.

- **Depends on:** a general service for slots in `RunCommand()`; state separated from the base.
- **Presupposes:** that a program opens its C libraries before anything else on that task does.
- **Limits:** a library opened by its client for each use loses its memory with that opening. What a client keeps from a library ends when the library closes. A library's memory from the three `posixc` functions ends with the client.
- **Costs:** a library's memory leaves the program's account, so W1 becomes necessary for ordinary exchange; saving slots at every start; one more step from base to state.
- **Known from our experiments:** restoring slots alone left stale pointers (up to 60 of 60 runs) and lost memory after `Exit()` ([R1](r1-results.md)). The checked number and the cleanup function are meant to answer this; **untried**.
- **Adaptations:** libraries with their own files or settings: private base (*expresses*). Drivers: one statement (*expresses*).

### AC6 Boundary

*Each entry into a library is marked by generated code. The phase of the library decides, and its interface description names the exceptions.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: during loading, unloading and on its own tasks: **the library.** During a client's call: **the run**. During a function that the description marks "keeps": M, F and X the library |
| **2 Deviation** | a word in the interface description, for whole functions: "keeps", "speaks for itself". Nothing in the code. For a program that stays: a statement in its start options, with the effect of "I go on" in AC1 |
| **3 Beneficiary** | the run; during loading, on own tasks and in functions that "speak for themselves": the library |
| **4 Way** | W1, W2 |
| **5 Identity** | a stack of marks for each task: run, or library with run. Each mark notes its stack address, so that a `longjmp()` out of a library removes the marks above it. How a mark above a mark decides, and which libraries carry none: **open: S7**. A run has a number that is never used again, given by the first code of the program; if that code does not do it (old programs, programs without C), at the first entry into a marked library on empty slots |
| **6 Extent** | run: from the program's first code after a split by `detach.c`, before every opening, to its last, after all destructors. After `Exit()`, and for programs without that code: `RunCommand()` hands over what is left, as in AC5; in a process of its own its end does. Library: from loading to unloading |
| **7 Withdrawal** | at the end |
| **8 Effects outside** | at the end; after `Exit()` by the cleanup function: closed and written |
| **9 Reclamation** | at the end, with W7 |
| **10 Executor** | the program's last code; the cleanup function; for libraries whoever unloads |
| **11 Content** | W4, also for libraries. A process created while a mark "library" is on top belongs to the library, otherwise to the run |
| **12 Access** | W5; the marks belong to one task only |
| **13 Failure** | W6. The first marks of a task lie in its start block; if no more can be added, the library function is not entered and the call fails like a lack of memory. *Limit:* functions that cannot report an error |
| **X** | loading: at unloading. During a call: with the run, or earlier at unloading; in a function that "keeps": at unloading |

If a function marked "keeps" calls its client's function, the description must say so, and the mark is suspended for that call by the generated code.

- **Depends on:** genmodule for all libraries that use C; the slot service of AC5.
- **Presupposes:** that a *function* keeps or does not. One that returns a string and fills a cache in the same call does both.
- **Limits:** a cache filled during an unmarked call is lost with the client. Libraries that are not built again have no marks: all they create belongs to the run. Functions that do not pass through generated code (hooks, function tables given to clients) are not marked. Calls to a client's function from *inside* a library are covered only where the author uses a generated wrapper. Stack addresses compare only within one stack; after a change of stack a mark can be taken for left or for valid wrongly. A client's function on a library's worker acts for the library.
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

**The class depends on the contract variant.** A library that says "this cache is mine" *expresses* something where silent objects end with the client (CV1, CV3). Where they are retained anyway (CV2, CV4) and it must still say so to survive, the same line *compensates*. The marks in section 3 are therefore the author's **provisional** view, for the variant that the composition fits most naturally; they are assigned again for each variant. All statements in the next two tables **depend on the open points** and are renewed after their decision.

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
| a server that holds all state | the ordinary call becomes a message. *Not examined further.* The first state said that W1 and W2 contain its useful part; that was unfounded |
| nothing automatic, only statements | contradicts mandatory guarantees for a program's own memory and files (QA-006, 007) |
| search for reachable memory | C hides pointers; the result would be a guess |
| today's system with single corrections | is the point of comparison, not a composition; AC5 is its consequent form |
| **mixtures**, such as AC5 with the record of AC1 | possible and perhaps better than any pure form. First the pure ones, so that an effect can be attributed. Section 5 shows where they can be exchanged: noticing the end is nearly independent of attribution |

## 7. Limits

- **One author.** The division into six, the shared answers and the fit to variants come from the author of the earlier designs. AC3 contains the author's own idea.
- **The shared answers do not serve everybody equally.** The first state said so, wrongly: W1 is the ordinary case in three compositions and an exception in three.
- **M1 was used by its author, and not well:** two foreign readers found 95 points. A second reading has not taken place.
- Costs are predictions without measurement. Nothing was tried on UP, SMP or m68k. The definitions assume no byte order, word size or atomic operation, but no proof of that is given.
- *Not verified:* whether every way of starting a program passes through `RunCommand()` or process creation; whether all generated entries of libraries can carry a mark on m68k; whether the end of a process can be noticed in a context that may call DOS.

## 8. Before the judgements

1. The [ten substantive changes](composition-review.md#2-substantive-changes-for-deliberation) are decided and worked in.
2. The [proposal for the confrontation](confrontation-proposal.md) is decided. It replaces the first state's suggestion to judge way, content, access and T *once for all*: they depend on beneficiary, party and end, and so on the composition.
