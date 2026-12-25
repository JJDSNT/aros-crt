# Architectural compositions, definitions

Date: 2026-12-25. On paper only. **Nothing is judged, ranked or chosen here**, and nothing is implemented. Contract, catalogue and roadmap are unchanged. A composition says *how* guarantees could be provided; the [variants](contract-variants.md) say *what* is guaranteed. Form: the [thirteen questions](responsibility-space.md#1-the-questions), by [M1](judgement-rules.md#m1-and-m2). Source read at upstream `5e0716c030`.

> **Fourth state,** after the owner's decisions on S1 to S10 and a short [second reading](evidence/composition-review/answers-2.md). [Origin of every change](evidence/composition-review/changes.md). **Three points wait for the owner** and are marked **N1** to **N3**; what depends on them is not judged. Earlier: [first](evidence/composition-review/package/COMPOSITIONS.md), [second](evidence/composition-review/second-state.md) state. Accepting a definition is no acceptance of its architecture.

> **Afterwards:** N1 to N3, and two further points, are answered in the [modified compositions](compositions-modified.md). The definitions below are the ones judged in the [first phase](confrontation-results.md) and are kept unchanged.

## Overview

| | Idea | Where the missing knowledge comes from |
| --- | --- | --- |
| **AC1 Record** | the system knows every run; all follows it | whoever starts the program |
| **AC2 Doors** | each opening is a party; to act for another, use its door | the caller, explicitly |
| **AC3 Pairs** | a library's memory is held by run *and* library | starter and module together |
| **AC4 Members** | a run lives in its parts and has two ends | observation of processes and code |
| **AC5 Split** | memory by opener, the shared rest by run | the bases that exist today |
| **AC6 Boundary** | entering a library is marked; the phase decides | generated code and interface description |

Numbers carry no order. The six differ in **where knowledge comes from**, not only in who owns: that question separated the evaluators' descriptions most clearly (I). **AC1, AC4 and AC6 are one family:** results that rest on what they share count once.

## 1. How to read the definitions

**Kinds of state:** **M** memory; **F** streams of both forms (`posixc`, `stdcio`), descriptors, their locks, unwritten output; **S** settings: umask, ids, global locale, signal handlers, random sequence, path mode, position of `strtok()`, buffers for static results; **X** exit functions; **T** errno, a thread's locale, signal mask; **D** current directory and variables.

**Words.** *Account*: memory that ends together. *Table*: descriptors that end together. *Retired*: no longer found by number, base or task; such calls fail with an error. Through a pointer (a block, a `FILE`) nothing is promised after reclaiming. *Reclaimed*: memory given back. *Statement*: something that a module says explicitly. *Event*: the end of the party.

**Four kinds of answer** (M1): what is written plainly is **defined**. **[P]** *postponed*, with the known answers. **[D]** *dependent* on another decision. **[N]** *not applicable*, with the reason. What is not written is a fault of this text; a reader must not complete it.

**A limit that is stated is a legitimate answer.** It is not hidden and not repaired here.

## 2. What is common, and what is not

Nothing in this section is a mechanism that a composition receives. The first state had eight shared answers (W1 to W8); they are dissolved:

| | Property (founded) | Organization of state | Replaceable means | Not founded, or dependent |
| --- | --- | --- | --- | --- |
| **W1** way to memory | release reaches the block's account where blocks pass (QA-027; QA-044 *preserve*) | how many accounts there are | header, list, region, common heap | - |
| **W2** way to files | a program's number means its own file (QA-021, 026, 043) | one table for each party, or shared | table, register, door | a way into other parties' tables: **removed** |
| **W3** thread state | errno for each thread; the outer program's address stays (QA-010, 025, 045) | cell for each run, or one that is saved | slot, record, base | initial signal mask |
| **W4** start content | clean start of a program; inheritance at `exec()` (QA-002, 003, 019, 020) | - | copying, fixed values | a library's start values depend on the variant (CV4) |
| **W5** access | no damage by simultaneous use (QA-079, 081, 082) | what one lock covers | kind of lock | "only what was passed" cannot be checked by anybody |
| **W6** failure | a failed opening leaves nothing (QA-064) | - | order of building and undoing | calls that cannot report an error |
| **W7** end and running calls | nobody else is harmed; the program ends in bounded time (QA-012, 036, 082) | what an end waits for | counting, holding, duty of the closer | **each composition decides** |
| **W8** a library's code | no call into code that is gone (part of QA-057) | whose the function is | list with module, order of unloading | when exit functions of libraries run (AQ-04); destructors at unloading (QA-058, *proposed*) |

### Present behaviour that no composition changes

Read in the source; it is no merit of any composition, and its limits are the same for all:

- **Numbers.** 0 to 2 belong to each table. A fresh number above 2 is reserved in a register for the whole system, so that it is free everywhere. The same number can still stand in two tables: inherited by a child, or named explicitly in `dup2()`; then it has a meaning in each. The register opens no way to a file. Sockets are reached through their own subsystem, which also closes them. A number that is neither in the table searched nor a socket gives `EBADF`.
- **From number to file.** The look-up protects the table only while it reads. *Nothing holds the descriptor between look-up and operation* (`read.c`): a `close()` by another thread in between is not excluded. No composition defines an answer.
- **One open file** has a count of its descriptors and a lock for running operations. Closing the last descriptor waits for an operation that is still running. A `flock()` lock goes when the last descriptor is closed.
- **pthreads** at a normal end: before anything of the composition happens, the program's exit code goes through them one after the other, asks each to cancel, and *waits for it without a limit of time*. The request is a flag and a signal; a thread notices it only at certain points. After `Exit()` nobody asks them. Where a composition says that its end "does not wait", this earlier waiting is not meant.
- **`Exit()`** jumps back to whoever started the program: into `RunCommand()`, or into the first code of the process.
- **`stdin`, `stdout`, `stderr`** are read by code *inside each module* from a field of the module's own base. For a module with one base for all clients this field does not change with the client. A composition that wants the current party there needs a changed function in that module, so the module is linked again. *Until then the limit is the same in every composition that has it.*
- Unloading can happen where task switching is forbidden.

### Common semantics of `vfork()` and `exec()`

Decided for all; how a party is set differs. The child is a **new party from `vfork()` on**, although the parent's task runs its code until `exec()` or `_exit()`.

- **AC1, AC3, AC4:** the task carries the child's record for that time, then the parent's again. **AC5, AC6:** the same with the number in its slots. The C library changes it. Only this task is concerned, not the parent's other threads.
- **AC2: open, N1.** Its party is a door that all threads use, and the task plays no part; how one task alone becomes the child is not defined.
- **A successful `exec()` is an end of the old program** as the composition defines it for `Exit()`: what it ends there, ends here, by the C library and before the new program runs. What the composition keeps for others beyond that end (a pair's memory, remaining members, what was handed on) stays. When control comes back later into the old program's code, its party has ended.
- **The new program** is a program of its own, begun as the composition begins one. The table below goes before the general start content. The C library hands the inherited values to the new party.

| | At `vfork()` | At a successful `exec()` | At `_exit()` of the child |
| --- | --- | --- | --- |
| **inherited** | copies of the descriptors on the same open files; umask, ids, signal mask, path mode | path mode is *not* inherited, but as linked. Descriptors without close-on-exec; umask, ids, signal mask, directory, variables; ignored signals | - |
| **shared for the time** | the parent's memory | - | - |
| **transferred** | - | the child's identity towards its parent (whom it waits for) | status |
| **ends** | - | the old run: its memory (of a child: none, it is the parent's), other descriptors, streams *without* writing out, exit functions *without* calling them, handlers | the child's descriptors |
| **not touched** | parent's S, X, F | processes that the old run started; they are parts that go on | the parent |

A failed `exec()` changes nothing. **[P]** a child's change of umask or variables before `exec()` as seen by the parent (AQ-21, no contract); what a child allocates before `exec()`; the table that a *stream* uses in the child (the parent's; the child's). Calls with numbers use the child's.

### Postponed in every composition

| | Known answers |
| --- | --- |
| **AQ-01, 02** directory and variables: run or DOS process | *defined all the same*, being common to both: whoever gives control back to the lender restores its directory at that moment, also if parts of the run go on; and the variables of a program with `nix=yes` |
| **AQ-04, QA-057** when a library's exit functions run | each composition assumes a policy; **that does not settle the contract** |
| **AQ-09** groups of modules that share state | not offered; or a statement that names group and end |
| **AQ-11** a library that hosts a program | not offered; or a party that the host begins and ends |
| **AQ-17** the two forms of `FILE` passed to each other | not supported; or one form |
| **AQ-19** C functions on a task without run or known library | refuse; or a party without end |
| **AQ-22** `RemTask()` | not covered; or found by the hook for ended tasks |
| initial signal mask of a program | empty; the caller's |
| calls that cannot report a lack of memory | alert; no effect |
| failure in the middle of creating a party, beyond what row 13 says | who undoes what; what others can already see |
| signal handlers whose library is unloaded | not solved; or removed with the module |
| `at_quick_exit()`, keys of threads, waiting children, terminal mode, variables of the link library | as today; no difference known |

### Start content

**A program**, in every composition, as far as its party begins: umask 022, ids of the process, locale "C", path mode as linked, default handlers, random sequence as today, `strtok()` empty, no exit functions, errno 0, a thread's locale the global one, streams 0 to 2 on the current handles of its process. These handles stay the lender's: not closed by the program, and valid only until control goes back to the lender. *Limit:* parts that go on after that have to replace 0 to 2 before. 022 is today's value, a choice.

**A library**, in compositions that know it as a party: umask 022, locale "C", default handlers, no exit functions; **streams 0 to 2 on `NIL:`**, not on any client's handles. Path mode, random sequence and `strtok()` as for a program. **[P]** its ids: those of the system; those of the caller. Its party exists from loading to unloading (AC2, AC5: the door or private base of the library); *single states can end earlier*, by an act of the library. What it alone owns ends at unloading, by whoever unloads; if waiting is forbidden there, the library must have closed its files before.

## 3. The compositions

*Policy at the end* answers what happens to operations that are still running. Each follows from the idea of its composition; where the idea says nothing, it is postponed.

### AC1 Record

*The system keeps a record for each run. Everything that nobody claims belongs to the run on whose task the call is made.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the run whose record the task carries, also for what a library creates silently. During loading and unloading: the library, because the generated start code of a library sets its record |
| **2 Deviation** | a library says "for myself" and "end"; in between everything is its own. It names itself by its base. A block, file or whole account can be handed to a library's record. A program says "I go on in that process"; `detach.c` says it. It takes effect when that process exists |
| **3 Beneficiary** | the run of the task; inside "for myself" the library, which must end this before it calls its client's functions. Streams 0 to 2: by the changed function in the module. errno follows the thread in its run, never "for myself" |
| **4 Way** | M: the header of each block names its account, and the account keeps a list, *because* blocks can be handed over. F: the table of the beneficiary; a stream names its own table |
| **5 Identity** | a record with a number that is never used again; the task carries a pointer to it. New processes and pthreads receive their creator's record at creation |
| **6 Extent** | begins before the first instruction: in `RunCommand()`, or with a process that is created with the mark "new program" (Workbench, handlers). Ends when `RunCommand()` returns in any way, or when the marked process comes back to its first code. After "I go on": when *that* process ends. An unmarked process belongs to its creator |
| **7 Withdrawal** | at the event, after the program's destructors. The starter puts back the outer record. The record stays while a task carries it; calls with an ended record fail |
| **8 Effects outside** | return or `exit()`: written by the program's code; closed at the latest at the event. `Exit()`: the starter writes the run's streams and closes its files |
| **9 Reclamation** | account at the event, see policy |
| **10 Executor** | the program's task; then the starter in the same process, or the process's first code. DOS can be called in both. For a library's record the task that unloads; its files it must close itself before, if unloading happens where waiting is forbidden |
| **11 Content** | section 2 |
| **12 Access** | one lock for each account, table and record. Every task that carries the record may use it |
| **13 Failure** | without a record the program is not started. A record is entered in the list only when complete |
| **T** | in the record, for each thread: a nested program has its own cell, the outer one's stays at its address with its value. Freed at the run's end, or when a task ends (hook of the system) |
| **X** | silent: with the run; if the module is unloaded earlier, then. "For myself": at unloading. After `Exit()`: not called. The module is found by the function's address |
| **Policy at the end** | *the event is the starter's, so the ending task's own calls are known to be over, however it left.* The end does not wait for other tasks. The event closes the run's descriptors; a `flock()` lock goes with the last descriptor of its file, which may be a child's. A file on which another task's operation runs is closed by that task when the operation returns; the starter writes the output of streams that nobody uses. **[P]** a stream in use at that moment: written by the last one leaving; lost. Memory: while another task that carries the record is inside a C function, the account stays, and the last one leaving gives it back |

- **Depends on:** dos.library and process creation knowing a run and calling a cleanup function; that function's code must stay loaded while a record needs it.
- **Presupposes:** that every program is started in one of the two ways; that a library knows when it works for itself.
- **Limits:** a silent cache is lost with its client. Inside "for myself" a client's number is unknown (`EBADF`), and 0 to 2 are the library's. "For myself" is not ended by a `longjmp()` past its end, and does not reach other libraries called inside. A client's function on a library's own worker acts for the wrong party. A plain process of the program that goes on without the statement loses the memory. An entry left by `longjmp()` in *another* task delays reclaiming until that task ends.
- **Costs:** a record for every program, also without C; changes in dos.library in two places; a note at entry and exit of C functions; a list link for each block.
- **Adaptations:** libraries that keep something; drivers that stay; creators of independent processes. Linking again: libraries, for loading and for streams 0 to 2; `detach.c`.

### AC2 Doors

*A party is an opening of the C library. All state lies behind a door, and whoever acts for another uses that one's door.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the door through which the call comes. A plain call of a library goes through its own door, at loading as well |
| **2 Deviation** | naming another door. Generated code gives a library the program's door after opening; a library with a base for each client keeps it there and uses it *only where it names it*. **[P]** the form: functions with a door as argument; a section |
| **3 Beneficiary** | the door. A library speaks as itself unless it names one |
| **4 Way** | the door, for everything: a block, a number, a stream of the client is used through the *client's* door. Releasing or using something through another door is undefined, as today between separate pools. A number unknown to the door: `EBADF` |
| **5 Identity** | the door. The program's first code opens one; all its C libraries and its threads use it. The task plays no part |
| **6 Extent** | from opening to closing. The start code opens before every other library, in the second process if `detach.c` splits, and closes after all destructors. **A door has one keeper**, whose closing ends it; at first whoever opened it. Keeping a program's door beyond its end means naming another keeper before. After `Exit()`: doors opened by a *program* end when the DOS process ends that opened them |
| **7 Withdrawal** | at closing. A call through a closed door is undefined, as through any closed library |
| **8 Effects outside** | at closing: written, closed, unlocked. After `Exit()` only when the process ends |
| **9 Reclamation** | at closing |
| **10 Executor** | the keeper; after `Exit()` the process's first code, which can call DOS |
| **11 Content** | section 2. A door knows by the opening call whether it is a program's or a library's. Old code does not say so; its doors get the program's start content, as today. For `vfork()` and `exec()`: N1 |
| **12 Access** | one lock for each account and table behind a door. Whoever has the door may use it |
| **13 Failure** | the opening fails and leaves nothing |
| **T** | one cell for each *thread*, whatever the door, so that a caller sees errno after a library's call. The start code of a nested program saves the value and puts it back at its normal end; **the address never changes**. After `Exit()` the value is the nested program's last. A thread's cell is freed at its end (hook of the system) |
| **X** | with the door: a program's at closing, a library's at unloading. After `Exit()`: not called |
| **Policy at the end** | *closing is an act of the keeper, as with every library: whoever closes must know that nobody is inside.* The program's start code ends its pthreads before. Nothing is counted and nothing is waited for. Operations of other tasks that still run are undefined |

- **Depends on:** calls to pass and name a door; generated opening code; a notice of the end of a DOS process.
- **Presupposes:** that a library can keep its clients apart; that a program waits for its plain processes.
- **Limits:** a library with *one base for all clients* cannot keep doors and always acts as itself, until it is built otherwise: it cannot use a client's descriptor or release a client's block. After `Exit()` files stay locked, and memory and directory stay, while the Shell lives. Unlike the others, a door for each C library exists in programs that are not linked again.
- **Costs:** full state for each opening, also for the many libraries that need none; every place where a library works on a client's objects must name the door.
- **Adaptations:** programs and most libraries linked again; source changes in libraries that work on objects of their clients. No change for streams 0 to 2 of a library: the field in its own base is the right one here.
- **In tension with the project's direction:** close to a base for each opener, whose *conversion* is not pursued.

### AC3 Pairs

*What a library creates while it works in a run is held by both, and goes when neither is left.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M by a program: its run. **M by a library during a run: the pair of run and library.** F, S: the run. X: a program's the run, a library's the library. During loading and unloading, and on a task whose run has ended: M, F, S, X the library alone |
| **2 Deviation** | a library can give a block to the run alone, or keep a block or file alone. A third module: not offered. A program says "I go on in that process", as in AC1 |
| **3 Beneficiary** | the run of the task; where a library is alone (row 1), the library. Streams 0 to 2: by the changed function in the module |
| **4 Way** | M: the header names the account, *because* what a library returns lies in a pair's account and is freed by the program; the account keeps a list for single blocks. F: the table of the beneficiary; a stream names its own table |
| **5 Identity** | run: a record as in AC1, with its starter, its mark and its creators' rule. Library: **the loaded module**, whatever number of bases it has. It is known by its opening of the C library; for `posixc`, which gives one base to all in a run, each module gets a thin base of its own in front of common state. A program is told by its start call. An opener that is not linked again and has a base for each client is known *by opening* only: a weaker state, see limits |
| **6 Extent** | run: as AC1. Library: from loading to unloading. Pair: until *both* have ended |
| **7 Withdrawal** | run's F, S, X and account at the event. A pair's memory stays valid |
| **8 Effects outside** | as AC1. A file that a library opens silently closes with the client's run |
| **9 Reclamation** | run's account as AC1. Pair: at the later of the two ends |
| **10 Executor** | run: as AC1. Pair: whoever causes the later end; memory only, no DOS needed |
| **11 Content** | section 2 |
| **12 Access** | one lock for each account and table, one for the list of pairs. A pair's memory may be used by every client of the library |
| **13 Failure** | without a record the program is not started. If no pair can be created, the call returns no memory |
| **T** | as AC1 |
| **X** | a program's: with its run, not after `Exit()`. A library's: at unloading |
| **Policy at the end** | run: as AC1, since its extent is AC1's. *Pair: it is held by definition until the library is unloaded, and unloading presupposes that nobody is inside.* So a library's own calls on a pair's memory are not cut off by the client's end |

- **Depends on:** record, starter, mark and statement of AC1 for programs; the thin bases; notice of loading and unloading.
- **Presupposes:** that a library is unloaded some day, or that waste is acceptable; that it is unloaded only when unused.
- **Limits:** results that clients forget add up while the library stays. A silent log file closes with a client. A block passed on to a second library goes when run and first library have ended. With a base for each client and not linked again, a *common cache* goes when the client that filled it has closed and ended. It retains memory; it does not make a wrong pointer, simultaneous use or a lost file right.
- **Costs:** as AC1, and an account for each pair that allocates. Today's pools take 64 KiB at a time, so smaller ones are needed.
- **Adaptations:** none for a library's memory. Source: libraries that keep files; drivers. Linking again: libraries with a base for each client; for streams 0 to 2; `detach.c`.

### AC4 Members

*A run is the set of its living parts. Its effects end with the main code, its memory with the last part.*

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, S, X: the run of which the calling task is a member. A library's own worker, loading and unloading: the library |
| **2 Deviation** | for each object: "this belongs to the library" (M, F). It moves the object, not the beneficiary |
| **3 Beneficiary** | the run; for a library's worker and at loading the library. Streams 0 to 2: by the changed function in the module |
| **4 Way** | M: the header names the account, which keeps a list, *because* single blocks can move to a library. F: the table of the beneficiary; a stream names its own table |
| **5 Identity** | a record with a number that is never used again, and a list of members: the task that runs the main code, while it does; each process or task created by a member whose entry lies in the *program's* code; the program's *kept code*. Entry in a library's code: the library. Entry elsewhere: the creator's run. For processes that the C library creates (`vfork()`, `popen()`), the C library names the party |
| **6 Extent** | begins as in AC1. **First end:** the main code ends, by any way. With `detach.c` the main code is that in the second process; **open, N2:** how the starter learns this. **Second end:** the last member is gone. *Kept code* is code taken from the Shell (`cli_Module` cleared, read by the program's end code; after `Exit()` by the starter). It counts as a member **only if no process of the program owns it**, and then has no end. A nested program can go on only through a process |
| **7 Withdrawal** | first end: F and X. For the remaining members M and S stay; F begins again with an empty table without 0 to 2; X accepts nothing more. Nobody else finds any of it. Second end: everything |
| **8 Effects outside** | at the first end, as in AC1. Files that members open later: at the second end |
| **9 Reclamation** | at the second end, tables and buffers after the last file is closed |
| **10 Executor** | first end: program and starter, as AC1. Second end: the notice of a task's end; DOS cannot be called there, so open files are handed to a process that closes them. **[P]** if this fails: they stay open; a process kept ready beforehand |
| **11 Content** | section 2 |
| **12 Access** | one lock for each account, table and member list. All members may use the run's state |
| **13 Failure** | without a record the program is not started. If a member cannot be entered, process creation fails; for a plain task without DOS it cannot be refused, and the task is no member |
| **T** | in the record for each member, as AC1; freed when the member ends |
| **X** | first end, a library's silent ones too, or earlier at unloading; registered by the library's own worker or at loading: at unloading. After `Exit()`: not called |
| **Policy at the end** | *a task that is inside a call is alive, so it is a member and its memory stays.* Nothing is counted for memory. The first end does not wait: files as in AC1, a running operation finishes and its task closes the file |

- **Depends on:** dos.library, process creation, and a notice of each task's end; the hook for that exists and runs for every task of the system.
- **Presupposes:** that the entry address shows whose worker it is.
- **Limits:** one permanent part keeps *all* memory of its run; kept code without a process keeps it for ever. A driver's streams close at the first end. A library that starts a function of its client gets a member of the client's run, and the reverse. A silent cache is lost with its client's second end. A client's function on a library's worker acts for the library.
- **Costs:** a list entry for each task; a process for late closing; memory of permanent parts; list links for blocks.
- **Adaptations:** source: libraries that keep something; drivers for files. Linking again: libraries for loading and streams 0 to 2. Programs that go on: none for memory.

### AC5 Split

*Memory follows the opener of the C library, the shared rest follows the running program.*

**What exists, and what is a change.** *Exists:* a base of `stdc` for each opener; one base of `posixc` for all in a program; a call that announces the start; private bases. *Change:* memory by opener (today all bases opened on a program's task share one pool); state apart from the base; the number; the slot service; the end by the marked base.

| Question | Answer |
| --- | --- |
| **1 Attribution** | M: a program's account for all of its openings and those of its threads; an account of its own for each opening by a library. Bases that a C library opens for its own work belong to the party of the base that they serve. **Open, N3:** how the opening of a program's *thread* is told from a library's, when a program is linked with a base for each thread. F, S: the running program. X: the opener. *Exception:* memory that `posixc` allocates for its caller (`getline()`, `realpath()`, `getcwd()`) belongs to the running program |
| **2 Deviation** | a library opens a private `posixc` base: then F and S are its own. No statement for single blocks. A program that stays says so once and names a process: M stays until that one ends, or for ever if none is named; F and X end. `detach.c`: **[N]**, it splits before the first opening, so the second process is a program of its own |
| **3 Beneficiary** | the running program; with a private base the library. Streams 0 to 2: a private base has the right field; otherwise by the changed function in the module |
| **4 Way** | M: the header names the account, *because* this composition separates the memory of program and library that share a pool today. F: the running program's table, or the private one; a stream names its own table |
| **5 Identity** | a number that is never used again, given when a C library is opened on a task whose registered slots are empty. Slots hold number and pointer, checked against a list. New processes and pthreads receive their creator's registered slots **when they are created** |
| **6 Extent** | begins with the first opening. `RunCommand()` gives a new program empty registered slots and puts the old ones back; it knows nothing about C. **Ends when the `stdc` base is closed that the start call marked as the program's**, whoever else holds a base. `Exit()`, and programs without a mark: `RunCommand()` hands left-over slots to the cleanup function that was registered with them; in a process of its own its first code does |
| **7 Withdrawal** | at the event the number leaves the list; `posixc` is told by the mark |
| **8 Effects outside** | the same moment, files of `posixc` and `stdcio`; after `Exit()` by the cleanup function: written and closed |
| **9 Reclamation** | program's account: see policy. Library's account: when it closes its opening. The empty base stays as long as somebody points to it |
| **10 Executor** | the program's closing code; the cleanup function in the same process; both can call DOS. For a library whoever unloads |
| **11 Content** | section 2, also for a private base |
| **12 Access** | one lock for each account and table |
| **13 Failure** | without a slot the opening fails; today it silently uses a separate pool |
| **T** | for each thread and number, reached through a slot; put back with the slots. The number is always the running program's, also with a private base. So the outer address and value stay. Freed with the number, or at the task's end |
| **X** | program: at its end, not after `Exit()`. Library: when it closes its opening, before its code goes |
| **Policy at the end** | *an account lasts as long as the openings it was made for.* The program's account ends when the marked base **and** those of its threads are closed; a library's opening does not count. A plain process that only uses the program's base has no opening and is not protected: its running call is undefined. Files are closed at the event; the closing waits for a running operation, as today |

- **Depends on:** a general service for registered slots in `RunCommand()` and process creation.
- **Presupposes:** that a program opens its C libraries before anything else on that task does; that the marked base is closed after the destructors, which is so today. **Needs a change of the program's start code:** that it is also closed after `posixc`; today libraries are closed in the order in which they were opened. Part of N3 for a program with a base for each thread, where the start code closes nothing.
- **Not covered:** a library without running program and without private base **[P]** (refuse; a state for the shared base). Work of a library's constructor that opens C before the program's mark, on empty slots: it begins the program's number.
- **Limits:** a library with a private `posixc` base does not find a client's number in it (`EBADF`), and its 0 to 2 are its own; for the client's it needs the shared base. A library opened by its client for each use loses its memory with that opening. A library's memory from the three functions of `posixc` ends with the client. A process that a library creates during a call carries the client's number. The closing at the end waits as long as a running operation.
- **Costs:** a header with the account for *ordinary* exchange, a need that this composition creates; saving slots at every start; one more step from base to state.
- **Known from our experiments:** restoring slots alone left stale pointers (up to 60 of 60 runs) and lost memory after `Exit()` ([R1](r1-results.md)). Checked number and cleanup are meant to answer this; **untried**.
- **Adaptations:** source: libraries with files or settings of their own; drivers. Linking again: programs, for the order of closing; libraries for streams 0 to 2.

### AC6 Boundary

*Each entry into a library is marked by generated code. The phase of the library decides, and its interface description names the exceptions.*

**Effective party.** At each marked entry: in a function that "keeps", during loading, during unloading: **the library**. Otherwise: **the effective party of the caller is passed on.** Without any mark: the run. The C libraries carry no marks.

| Question | Answer |
| --- | --- |
| **1 Attribution** | M, F, X: the effective party. S: the caller's in "keeps", the library's at loading, unloading and in "speaks". A new task: the party that was effective when it was created. So a library's worker is the library's only if it was started at loading or in a function that "keeps" |
| **2 Deviation** | words in the interface description, for whole functions. *"Keeps"*: M, F, X are the library's. *"Speaks for itself"*: S and streams 0 to 2 are the library's; what is created stays the caller's. Both can be given. A program says "I go on in that process" in its start options, with the effect of AC1/2 |
| **3 Beneficiary** | descriptors and settings of the effective party, with row 1 for S. So in a function that "keeps" a number passed by the client is not found (`EBADF`): such a function does two things at once, see limits. Streams 0 to 2: by the changed function in the module |
| **4 Way** | M: the header names the account, *because* "keeps" and loading create blocks of another party. F: the table of the effective party; a stream names its own table |
| **5 Identity** | a run has a number that is never used again, given by the first code of the program, or at the first marked entry on empty slots. A stack of marks for each task; each notes the stack address, and marks below the current position are dropped at the next entry. A new task receives the effective party of the moment as its lowest mark |
| **6 Extent** | run: from the program's first code, after a split by `detach.c` and before every opening, to its last, after all destructors. `Exit()`, and programs without that code: the slot service of AC5. Library: from loading to unloading |
| **7 Withdrawal** | at the event |
| **8 Effects outside** | at the event; after `Exit()` by the cleanup function: written and closed |
| **9 Reclamation** | at the event, see policy |
| **10 Executor** | the program's last code; the cleanup function; for libraries whoever unloads |
| **11 Content** | section 2 |
| **12 Access** | one lock for each account and table; marks belong to one task |
| **13 Failure** | the first marks of a task lie in its start block. If no more can be added, the library function is not entered and fails like a lack of memory; **[P]** if it cannot report an error |
| **T** | for each thread and *run's* number, as AC5; it does not change with the effective party |
| **X** | the effective party's: with the run, or earlier at unloading; "keeps" and loading: at unloading. After `Exit()`: not called |
| **Policy at the end** | **[P]**, *because marks show who is inside a library, not who is inside the C library.* The ending task itself is outside when the program's last code runs. For other tasks: wait for them; leave the memory; undefined |

- **Depends on:** genmodule for all libraries that use C; the slot service of AC5, also at process creation.
- **Presupposes:** that a *function* keeps or does not; one stack for each task, or that marks are not compared across a change of stack.
- **Limits:** a function that returns a result **and** fills a cache in the same call is not solved: one of the two belongs to the wrong party. The same for a function that works on the client's descriptor **and** keeps something. A cache filled during an unmarked call is lost with the client. A library that is not built again has no marks: all it creates belongs to its caller's party. Hooks and tables of functions are not marked. Calls of client functions from *inside* a function that "keeps" need a generated wrapper that the author must use. After a change of stack a mark can wrongly be taken for left or for valid. A client's function on a library's worker acts for the worker's party.
- **Costs:** a few instructions at every entry of the libraries concerned; one mark for each nesting.
- **Adaptations:** building again without change of source, for the phases and streams 0 to 2; a word in the description; dividing functions that do both.

## 4. Adaptations

The owner's four kinds, each with a test, so that the class does not depend on sympathy:

| Kind | Test |
| --- | --- |
| ***expresses*** a legitimate responsibility | only the author can know it, and it would be needed with a perfect system |
| ***removes*** a workaround | existing code becomes superfluous; nothing new has to be said |
| ***compensates*** a deficiency | would not be needed if the composition gave what the contract demands |
| ***shifts*** responsibility | the system knows it or could know it, and asks nevertheless; or the consumer cannot tell whether it did it right |

**The class depends on the contract variant.** A library that says "this cache is mine" *expresses* something where silent objects end with the client (CV1, CV3). Where they are retained anyway (CV2, CV4) and it must still say so to survive, the same line *compensates*. The marks in section 3 are therefore the author's **provisional** view, for the variant that the composition fits most naturally; they are assigned again for each variant. The next two tables are predictions.

| | Benefit | Price | Workarounds that could go (P) |
| --- | --- | --- | --- |
| AC1 | one rule for everything; private work becomes visible | statements in libraries with caches | runtime process of Inference and OpenAL; handing bases to threads |
| AC2 | dependences visible in the code | the most places to change | own `stderr` in Nouveau; `norootrellibs` as a special case |
| AC3 | silent libraries need nothing for memory | nobody is urged to say what is a result | IntelGMA's bases opened by hand only if it counts as a library |
| AC4 | programs that go on need nothing for memory | waste stays invisible | bases opened by hand to survive |
| AC5 | nearest to what exists | the division is historical and must be known by authors | `norootrellibs` stays as a means |
| AC6 | said once in the description, not at each call | authors must think in whole functions | runtime process, if loading suffices |

**None** removes Mesa's common allocator by itself: memory across modules loaded by different programs stays *postponed* (groups). A header only makes the release reach the right account.

**Binaries not linked again** (recorded, excludes nothing). **P**

| | Without linking again | Linked again | Changed in source |
| --- | --- | --- | --- |
| AC1 | programs: all but the statements; libraries: what they create at loading belongs to the first client | libraries, `detach.c` | who keeps, stays, or starts independent processes |
| AC2 | programs: several doors, constructors outside; no exchange of objects with libraries of their own door | programs, most libraries | who works on objects of clients |
| AC3 | programs, libraries; those with a base for each client count as one library for each | those | who keeps files |
| AC4 | programs; libraries: loading as AC1 | libraries | who keeps something |
| AC5 | programs, libraries, but for the order of closing | programs; libraries for streams 0 to 2 | who needs own files or settings |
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
| **parts that go on** | statement | another keeper | statement | seen | statement | statement |
| **running calls at the end** | end does not wait; memory held by tasks inside | duty of the keeper | as AC1; pair held by the library | being alive holds | openings hold; files wait | postponed |
| **way to a passed object** | run's table; header | the client's door | run's table; header | run's table; header | run's table; header | effective party's table; header |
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

## 6a. Open for the owner

Answers that would *add* something. **Not assumed; what depends on them is not judged.**

| | Missing | Known answers | Holds up |
| --- | --- | --- | --- |
| **N1** AC2 | how one task becomes the `vfork()` child, and how a new program's door gets what it inherits | the C library directs *this task's* calls to the child's door for the time (then the task does play a part); the child must name its door; `exec()` passes values when the new door opens | CS7 for AC2 |
| **N2** AC4 | how the starter learns that a detached program's main code runs in the second process | `detach.c` states it, as in AC1; the starter reads the sign that the code was taken from the Shell | CS8 for AC4 |
| **N3** AC5 | how a thread's opening is told from a library's, and who closes at the end, with a base for each thread | the thread library's hook marks the opening; an opening counts for the module that calls | CS4 for AC5, only with a base for each thread |

## 7. Limits

- **One author.** The division into six and the fit to variants come from the author of the earlier designs. AC3 contains the author's own idea.
- **M1 was used by its author, and not well:** two foreign readers found 95 points in the first state, and 31 in the third.
- **No integral qualification:** groups of modules and the other postponed points stay outside what a confrontation of these definitions can show.
- Costs are predictions without measurement. Nothing was tried on UP, SMP or m68k. The definitions assume no byte order, word size or atomic operation, but no proof of that is given.
- *Not verified:* whether every way of starting a program passes through `RunCommand()` or process creation; whether all generated entries of libraries can carry a mark on m68k. The end of a process can be noticed where DOS can be called after return and `Exit()` (read in `createnewproc.c`), not after `RemTask()`.
