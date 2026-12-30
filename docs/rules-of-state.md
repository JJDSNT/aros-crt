# Rules of state: whose, found how, until when

> **Accepted by the owner on 2026-12-29 as the basis of an experimental slice,** with two reservations, now in the text: that each kind of state asks for *one* fact is a **hypothesis**; and S5 must not decide H1 ([decision](contract-decisions.md#2026-12-29-the-rules-of-state-and-the-slice)).

2026-12-29. Follows from the [three attempts to refute](coherent-crt.md#12-the-three-together-and-what-we-knew-before). Nothing is built and no contract is changed. Marks: *in force* (decided before, with the place), **proposed**, *open*. H1 to H9, G2 and G3 are not touched.

## In short

1. **`errno` generalizes, but not as "everything by the name".** That was too wide. There are three facts, and a call may ask for one *or several* of them: *for whom* the task works, *which module* calls, and *what the object itself says*.
2. **None of them is guessed from the pointer that happens to be in use.** This is the principle that `errno` showed.
3. Three proposals: files after `Exit()` live until the program's last thread; the child of `vfork()` gets the heap that its text promises; `free()` works for whoever the interface lets free, *without prolonging any life*.

## 1. Three facts, three ways

| Fact | Said by | State found by it |
| --- | --- | --- |
| **for whom does this task work now?** (name) | `dos` for a program, `libpthread` for its threads, a library for a job, `vfork()` for the child | `errno` (with the task), numbers of files that a client gives, `umask()`, path mode, signals, streams 0 to 2 |
| **which module calls?** (its opening of the C library) | genmodule and startup code: the base of the call | new blocks and streams, `atexit()`, locale, `strtok()`, random sequence |
| **what does the object say?** | the object, since it was made | `free()`, `realloc()`, `fclose()`, everything with a `FILE *`; the number of a library's own file |

**Hypothesis, not a rule:** that each kind of state needs one fact only. `vfork()` and `umask()` speak against it: opening a file asks *for whom* (whose table of numbers), and perhaps also *which module* (whose `umask()`, if a library opens it for itself). The table names the fact that leads, no more. *The slice notes for each operation which facts it really needed.*

*Why not one way:* in one call of a library `errno` is the thread's, the number the client's, the table the library's. [Known since the review of responsibilities](responsibility-space.md#3-what-is-independent-of-what): attribution and beneficiary are independent. **So yesterday's sentence, "the base says which C library, the name says whose state", is corrected here:** the base says *who calls*, and that is a fact of its own.

*Why it was one fault:* today all three are answered by one pointer. For a program without threads and children the three answers agree, so nobody sees it.

## 2. Each kind of state

"Program" includes its threads. "Library" is one that acts for itself.

| State | Belongs to | Child of `vfork()` begins with | Closed at the logical end | Status |
| --- | --- | --- | --- | --- |
| `errno` | the task in each run | the parent's value | - | *in force* (N1 to N5); [run](design-part-1.md#step-5-results) on x86_64, m68k, AArch64 |
| new blocks | the module that calls | **an empty heap of its own** | release only, section 4 | library: *in force* (direction M); child: **proposed** |
| `FILE` | the module that opened it | streams 0 to 2 on its own numbers; *others open* | written, closed | **proposed**; QA-028 |
| numbers of files | program; library's own: the library | copies | closed | program, child: *in force* (QA-021, 026). Library's own and client's side by side: QA-043 *in force*, way shown on the prototype ([S3](s3-numbers.md)) |
| `umask()`, path mode, signals | program; library: its own (W5) | copies | gone | program: *in force* (QA-029, 031); child: **proposed** (AQ-21) |
| `atexit()` | the module that calls | empty | run, once, for `return` and `exit()` | program: *in force* (QA-030); library: *open* (AQ-04) |
| locale, `strtok()`, random sequence | program; each separate opening its own, *as today* | *open* | gone | threads: *in force* (QA-031) |
| variables, current directory | the process, kept by `dos` | directory: as today. Variables: *open* | not ours | *open* (AQ-01, 02), **not touched** |

**A separate opening** by a call of one's own keeps a state of its own, as today (principle 12).

## 3. Common rules

| | Rule | Status |
| --- | --- | --- |
| **S1** | The three facts are kept apart. No state is found by a fact that does not concern it | accepted as basis |
| **S2** | The name is *said*, by who knows it, for a time, and put back. Nothing said: a program's thread works for the program, a library's for the library | *in force* (W1 to W4) |
| **S3** | A task without a name (a plain task with a borrowed base) works in the state of the opening through which it calls. *That is no guess:* it is the second fact, the only one there is | **proposed**; close to today |
| **S4** | An end has three steps: logical end, withdrawal, release | *in force* (E1) |
| **S5** | Who works in a name holds its state. **A pointer alone proves no right; neither does it prove that there is none:** a legitimate handing on can give a right that the system can not observe | first half *in force* (T3). *The first version said "who only has a pointer does not"; that would have decided H1 in passing. What follows from a right that nobody can see stays with H1, G2, G3* |
| **S6** | Who changes the name decides what the new one begins with: table above, nowhere else | **proposed** |
| **S7** | No component asks another for a guess, and no kind of state has its own way to find out who is working | **proposed**; the measure for the compensations |

## 4. The three questions

### 4.1 Files after `Exit()`

**What is written.** AROS: `Exit()` "bypasses normal termination"; libraries "will not be closed, destructors will not be called". The [classic autodoc](https://amigadev.grimore.org/Includes_and_Autodocs_2._guide/node059a.html) is for programs in BCPL and sends C programs to `exit()`. Neither says that something shall *stay*.

| What can be seen today | Legitimate or accident |
| --- | --- |
| exit functions do not run | **legitimate:** written |
| a thread of the program goes on and uses the program's files | **legitimate.** The files were never handed to it; *it shared them from the beginning* (QA-026) |
| files, locks and bases stay open after the last thread, for good | **accident.** It follows from nobody being told. "A's own losses are allowed" (QA-008) lets them be lost; it does not ask for it |
| the next program finds them | **fault** (QA-008) |

**So our own T3 was written too wide.** "Files that were not handed to it are closed" is right where closing is *asked for*: C says that `return` and `exit()` close all streams. For `Exit()` nobody asks. E2 already protects what is shared "as long as the responsibility for it lasts".

**Proposed precision of T3:** after `return` or `exit()` as now. After `Exit()` the files stay usable for the program's threads, and are closed when the last has ended; without threads, at once. That also answers AQ-15 for files and locks of the C library. *Handles from `Open()` of `dos` are not ours and are not touched.*

*What can be seen to differ:* a file that a program without threads left open by `Exit()` is closed. No program was found that wants it left; that is no proof. *Not covered:* a plain process that goes on after `Exit()`, unseen by the C library (L2). Where the program has detached itself in the documented way, its end has moved (E4).

### 4.2 The heap of the `vfork()` child

| | |
| --- | --- |
| **2011** | the [heap is exchanged](https://github.com/aros-development-team/AROS/commit/da1c1087f1) for the time of the child, on purpose |
| **August 2013** | the promise is [written down](https://github.com/aros-development-team/AROS/commit/62ab2d58ce) with its reason: programs made for `fork()` "need more than just the bare POSIX requirements". Heap of its own, removed at `_exit()`, or used by the program that `exec()` starts |
| **September 2013** | the C library is [split](https://github.com/aros-development-team/AROS/commit/30252ad78a). The exchange now concerns a public field that neither the program's `malloc()` nor that of `posixc` uses |
| **today** | the text stands. The child uses the parent's heap; [run](evidence/part-2/vfork-heap.txt), all lines alike. *We had predicted a crash for mixed calls: wrong, all is consistently the parent's* |

**The intention was lost by the split, not taken back:** no word about it was found. The form of 2011 had a gap of its own, by reading: `free()` in the child of a block of the parent went to the wrong heap. *That is question 4.3.*

**Proposed: the documented promise.** Not because it is written, but because the reason holds: a child that ends without giving back leaves its blocks in the parent, once for each `vfork()`. And it needs nothing special: the child is an identity, so it has a heap. With 4.3 it may also free the parent's blocks, *which are then gone for the parent too, as the text says of all memory.*

**What speaks against it:** since 2013 a block made by the child can be used by the parent after `_exit()`. POSIX leaves this undefined and our text excludes it, *but it has worked for thirteen years.* So before the slice is judged: a search in the ported programs for blocks of the child that the parent uses. *If one is found, it comes back here.*

> **Found by reading, the same day: a few places, all rare. It comes back to the owner.** The children of the ports in the contrib tree that use `vfork()`; the original sources were read, not only our patches. *Nothing of this was run.*
>
> | Port | What its child leaves in the parent |
> | --- | --- |
> | **findutils** (`find -exec`, `xargs`) | If `exec()` fails, the child quotes the name of the program in its message. gnulib keeps the buffer for that in a [static table](https://github.com/coreutils/gnulib/blob/master/lib/quotearg.c): 256 bytes are there from the start, **a longer name gets a block, and the parent uses that block for its next message** |
> | **tar** | With `--backup` and a compressor the child [makes the copy](https://cgit.git.savannah.gnu.org/cgit/tar.git/tree/src/system.c) and keeps two names in static variables. *Whether the parent of the same run ever uses them: not found, not excluded* |
> | **Python 2.5.2**, an experimental port of 2008 | `os.fork()` is `vfork()`, and the child goes on in the interpreter. An arena that it asks for would stay in the tables of the parent. *Derived, not shown* |
> | **git, gawk, flex** | nothing found: files, signals, `exec()`. git's patch says why it leaves out three calls: they "would stay replaced in the parent" |
> | bison, m4, coreutils, Perl, regina, llvm | not read to the end. *In the port of Perl, `fork()` refuses, so it says nothing about AROS* |
>
> **What it says:** the variables of the program stay common to both, whatever we do with the heap. A block of the child that such a variable points to is then *gone*, where today it is whole. That is a difference in a case that worked (principle 12), in a rare error path.
>
> **What it does not say** (pointed out by the owner the same day): *that sharing is right.* These programs were written for `fork()`, where the child has a **copy** of the memory. The ports put `vfork()` in its place, because AROS has no `fork()`. So the block that stays in the parent is not something the program counts on, but a side effect of that way around, and git's three left out calls are another trace of it. By [principle 10](workaround-patterns.md) this is evidence of a need that AROS does not meet, a child with a state of its own, and *no* ground for form B. *That the porters saw it as a stopgap is likely, and said only in git's patch and in flex's, which was rebuilt for it.* What stays is the duty of principle 12: say what would differ.
>
> **What the slice does:** both forms, **A** (its own heap) and **B** (the program's), by a switch. [Neither is chosen](slice.md#4-the-heap-of-the-vfork-child-two-forms-not-decided).

### 4.3 Who may free a block

**2001:** each block notes [the pool it came from](https://github.com/aros-development-team/AROS/commit/fdb65cc756), so another process can free it, "with the limitation that the other process must be still alive". **2002:** [taken back](https://github.com/aros-development-team/AROS/commit/50c2934aeb), for want of a need "at the moment", and because the way "wasn't the correct one anyway". *What was wrong with it is not said.*

| | |
| --- | --- |
| **The intention** | right, and the same as ours: the object says where it belongs |
| **Its limit** | way and life were tied: the note pointed to a pool that could be gone |
| **The need** | absent in 2002, there today: clients in another process crash (F20, [T13](qualification-5.md)); QA-044 |

**Proposed, in two halves that stay apart:**

- **Who may:** the interface of the library says so, not the C library (*in force*, QA-044, D4). The C library can not see a right change hands and does not pretend to check it.
- **What the C library owes:** a valid block goes back to where it came from, *whoever calls*: another module, thread, program, or child. The same for `realloc()`; the grown block stays where the old one belonged.
- **What does not follow:** the right to free prolongs nothing. How long a block lives without its owner is H1, G2 and G3, *and stays open.* The limit of 2001 is therefore not lifted here, only named.

*Not covered:* blocks of `AllocVec()`, and of the static C library, which was not looked at.

## 5. Compensating mechanisms

By the owner's [criterion](contract-decisions.md#2026-12-29-refute-first-then-build-once-what-a-compensation-that-stays-has-to-show). They go in the same step; each that stays has to show a duty of its own, or counts against the proposal.

| Mechanism | Exists because | By which rule it loses its reason |
| --- | --- | --- |
| hook of `posixc` for threads; base for each task in `relbases.o` | a thread has no base | access is the module's, S2 |
| `fd_owner` | a thread's base is not its program's | numbers by the name |
| `fd_pretend_owner`, `fd_pretend_task` | one base, two identities | the same; *the duty behind it stays and serves all state* |
| mark `PRETEND_CHILD` in the base, exchange of `StdCBase` | the same; causes [F107](../AI_context/findings.md) | the same. *How `_exit()` returns to the parent is a duty of its own* |
| `memctx`, `__posixc_inherit_mempool()` | the pool is found by the task | module that calls, and object |
| return address as a sign of a program, in genmodule | nobody says who runs | `dos` says it. *Only for the C library's own bases; other libraries with a base for each task: not shown* |

## 6. What may still refute this

1. **Price of the name on each call.** For `errno` it got cheaper, also on m68k (28 to 19 µs). *Files and `umask()` ask in addition for the caller's table: not measured.*
2. **A state that needs two of the facts in one call.** Candidate: a library that opens a file *for itself* during a client's call, with whose `umask()`? *By S2 the client's, unless it says otherwise; W5 speaks for the library's.* **The weakest point of the table.**
3. **Many threads on one state** at the same time, and several CPUs: locks that each base has for itself today.
4. **No memory** for a child's or program's state: the start may not fail for a new reason (H5).

## 7. Decided, and what is open

By the owner on 2026-12-29 ([decision](contract-decisions.md#2026-12-29-the-rules-of-state-and-the-slice)):

| | | |
| --- | --- | --- |
| **1** | the three facts and S1 to S7 are the basis of the slice | accepted; *one fact for each state stays a hypothesis* |
| **2** | files after `Exit()` | accepted, T1 and the rights of legitimate users kept |
| **3** | heap of its own for the `vfork()` child | **open again** after the search in the ports (4.2): need, adaptation and transfer are to be told apart, both forms tried ([decision](contract-decisions.md#2026-12-29-the-heap-of-the-vfork-child-is-open-again-until-the-evidence-is-together), [slice](slice.md)) |
| **4** | `free()` from any caller goes back to the origin | accepted; H1 is not decided by it |
| **5** | a library's own file in a client's call | open. The slice has no library in it |

**The slice:** a program with threads and `vfork()`: heap, streams, numbers, `umask()`, from unchanged AROS, with the first five rows of section 5 taken out in the same step.

## Access, ownership, lifetime

Added 2026-12-29, by the [owner's word](contract-decisions.md#2026-12-29-access-ownership-and-lifetime-are-three-questions-step-3-on-paper). For each resource three things are asked apart:

1. **Who may use it?**
2. **Whose is it,** that is, who has to give it back?
3. **When does it end?**

One answer must not stand in for another. A place in a table answers all three at once today, for files; that is where [T07](a5-first-steps.md#7-do-the-three-exceptions-come-from-one-misplacement) came from. *That memory and files are asked the same questions does not mean that they need the same mechanism:* the use of a number can be checked, the use of a pointer can not ([H1 on paper](h1-on-paper.md#1-three-questions-for-memory-and-for-files)).

**Principle:** an invalid resource never leads silently to another one.
