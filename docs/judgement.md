# The organization as a whole: basis for the judgement (A4)

2026-12-29, prepared for the owner. **It contains no decision and no recommendation to accept or reject.** Nothing was run for it; it uses what is on record. Line M stays the recorded direction until the owner decides.

**How to read it.** *Shown* means: in a run on the slices, hosted x86_64, one CPU, mostly one run and our own test libraries. *Rule only* means: the organization has a place for it, but no run on the slices shows it. A result of another line is not counted for the slices. Judged by programs linked again; [binary compatibility comes last](contract-decisions.md#2026-12-29-binary-compatibility-with-compiled-programs-comes-last).

> **Decided since, 2026-12-29:** the owner [takes the organization as the direction](contract-decisions.md#2026-12-29-a4-the-new-organization-is-the-direction), without approving the implementation. The text below is the basis as it was laid before the owner, with one correction, marked. What follows: [closing the evolution](closing-the-evolution.md).

## 1. In short

1. **The purpose is met in its core, not at its edges.** Access, identity, state and life are told apart, and the inherited defects around *who runs, and when does it end* go away together.
2. **Of eleven guarantees of M, four are shown on the slices, two in part, one only with another setting, one is missing, and three were never run there** ([4](#4-does-it-bring-back-what-m-had-shown)). None of the four needed M's way of finding the module.
3. **`experiment-1` does not meet H1 as it is in force.** Its default keeps a block for who asked, not for everybody who opened. The other setting exists and has run.
4. **The clearest fault against our own principles is T07:** a fact that we had, and dropped.
5. **What is intrinsic is mostly one thing:** the system does not see what nobody says. This holds for all three lines. The organization makes it visible; it does not remove it.
6. **The largest unknowns are not in the design as written, but in what was never tried on it:** threads of a library after its client, work for many clients, several CPUs beyond a first look, real libraries with state of their own.

## 2. Against the purpose

*To turn the fragmented evolution of the CRT into a coherent one* ([purpose](purpose.md)).

| Asked for | For | Against |
| --- | --- | --- |
| **access, identity, state, life apart** | one organization carried [four slices](three-slices.md); none had to undo the one before | new files and blocks still take their owner from the name of the opening ([T07](form-is-not-ownership.md)) |
| **obstacles of circumstance overcome** | gone: `fd_pretend`, the thread hook of `posixc`, one decision for a whole opening | `EXEC_PARENT` and `PRETEND_CHILD` are still there, their duty not examined; `stdcio.library` was not reached |
| **duties where they belong** | `dos` says a program ends, `lddemon` that a module goes, `stdc` and `posixc` draw the consequence. No account of the CRT in `dos` or exec | *fact without reaction:* `dos` sees an old program leave, and nobody closes for it |
| **AROS's own direction** | continues 2013 (a library's own base) and draws its missing half, a library's own end | the names are kept in `task.resource` by new functions, *not proposed to anybody yet* |
| **simplicity as a consequence** | one question answered in one place | the experiment adds more code than it removes. *It is a test build; this neither proves nor refutes simplicity* |

**A pattern that weighs against us:** eight times we took [a fact that mostly coincides for the one that is meant](three-slices.md#4-the-same-mistake-seven-times), T07 being the last. That is the very fault of the old CRT. *It was found each time, but mostly by a question or a program from outside our tests.*

## 3. Against the contracts

| | On the slices | |
| --- | --- | --- |
| **G1** a library that is open keeps what it gave | shown | |
| **G2** who had loaded it | shown | follows from *asked for* |
| **G3** who was given a block | **in part** | kept for who asked; lost for who got it from somebody else, or from a stock |
| **H1** everybody who opened | **not met by the default** | *met but for a client without a C library, and a block that another library keeps, with the setting "asked or opened"* |
| **H2** a rightful block stays whole | **as far as H1** | a library that keeps a block it got in a client's call loses it (F99), *in all lines* |
| **H3, H4, H9** all comes back; bounded growth | shown | 0 kept for nobody; about 1.5 KB for each forgotten loading, *without end in a server that never ends* |
| **H5** no new refusal | not compared on the slices | 16 allocations failed in turn, no block wrong; whether *more* openings are refused than on unchanged AROS was compared for earlier builds only |
| **H6** nothing asked for at an opening | default: **rule only**. With "opened": **not met** | that setting has to note each opener, and the room for it is not built |
| **H7** an end comes once, on any CPU | one CPU: shown. Several: **first look only** | 400 rounds in emulation without a wrong block; in one run 1.2 MB were missing, cause unknown (F116) |
| **H8** possession exact, whatever the memory | safety: held in what was run | *by its words* not met: a block can stay for somebody who asked through another library and never opened this one |
| **Life of tasks** E1 to E4, N1 to N5 | shown for programs and their threads | a plain process: [6](#6-what-kind-of-limit-each-is) |
| **T1** a program ends in bounded time | **not met** for threads that compute or are blocked in a read | the same on every line (QA-107) |
| **W2, W2a** working for a client, job by job | **rule only** | |
| **U1, U3** no unloading while in use, nobody waits | **not met:** closing still waits under `Forbid()` (F56) | |
| **QA-105** a library's own file | one base: shown. A base for each client: **violated** | T07 |
| **Principle 12** no legitimate behaviour lost | **violated in two known cases** | F125, F128, both plain processes. *Also `dup2()` onto a library's number, now refused* |

## 4. Does it bring back what M had shown?

M's guarantees are those that its [evaluation](evaluation-4b.md#list-1-guarantees-shown) and its last experiments list. *The suites had different versions, so numbers of verdicts are not compared.*

| Guarantee | M: by what | The organization: by what | State on the slices |
| --- | --- | --- | --- |
| **1** a library's memory stays after the client | a pool of the module | the block says which module it is of | **shown** |
| **2** a library's own files stay, clients do not reach them | bases of its own, *in both forms of library* | the name of the opening | **in part:** one base shown; a base for each client **lost** (T07) |
| **3** library and client never share a number | range of its own, later `fd.library` | `fd.library`, from the top of the 64 | **in part:** shown but for T07. `select()` on a library's file: *rule only* |
| **4** a client's file reached through a library | table of the running program | the client of the moment | **shown,** both forms |
| **5** a block for one client reaches a later one, library unloaded (*h2*) | notes who opened | default notes who asked | **only with the other setting** |
| **6** `Exit()` leaves next to nothing | bases closed afterwards by the hooks | the startup code says how to close, `dos` when | **shown:** 48 to 60 bytes, M 51 to 54 |
| **7** `exit()`, `abort()`, a break leave nothing behind | end of the run | the same fact, said by `dos` | **shown for `exit()`, `Exit()`, `abort()`;** the break was not looked at separately |
| **8** a library's thread goes on after its client, with the library's memory and files | thread known by who started it | `libpthread` says it works for the library | **not run** (T31) |
| **9** a client's memory comes back while such a thread lives; the thread can work for several clients | the same; the library copies the descriptor | the same rule; the word for a job exists | **not run** (T31) |
| **10** no state of an unloaded library in its successor; libraries that use each other; constructors | module bases | the module's own end | **not run** in M's form (S4, T32, T33). *C++ in a library: shown, and M did not have it* |
| **11** a library's files are closed without waiting under `Forbid()` | the unloading done by a process that may wait ([run](unloading-without-waiting.md)) | nothing yet | **missing.** *The way does not depend on M's idea of ownership; not tried here.* (Corrected 2026-12-30: it changed `posixc` and `stdc` beside `lddemon`) |
| *no guarantee of M:* a client's plain block that a library keeps after the client's end | not kept | not kept | the same (F85), accepted by the owner |

**What this says to the question,** whether guarantees can be had without the mechanisms:

- **Yes, where it was shown** (1, 4, 6, 7). M's own bases for each module, its range of numbers and its exchange of bases around a run are not needed for these.
- **For 2 and 3 there is a reason to expect it, and no run.** M succeeded because the opening knew that *a library* made it. That is a fact, and can be kept without M's bases. [Prediction and what would refute it](form-is-not-ownership.md#6-if-it-is-tried).
- **For 5 a fact is needed that our default does not use:** *who opened*. ~~The mechanism does matter~~ *(corrected after the owner's word: the fact can not be saved, but M's way of noting it is only one of several).* `lddemon` says it already. What it costs to keep it without asking for memory at the opening is open. *A receiver who says it, by a copy or by keeping the library open, needs neither.*
- **For 8 to 10 nothing can be said.** The rule is there; that a rule is there was also true of T07.

**What the slices have and M had not:** the output of a library reaches the client of the moment, where M gave it closed streams; two losses of M against unchanged AROS (a library that opens its C library again) were not in the line that the slices build on, *not run again on the slices*; `atexit()`, destructors and exceptions in a library; `abort()` ends one program and not the system; threads share the program's state in both ways of linking.

## 5. The other two lines

| | Taken into the organization | Shown there, and not here |
| --- | --- | --- |
| **M** | memory block by block, each knowing its place; "in whose name it was asked for"; a library is nobody's program | section 4, rows 2, 5, 8 to 11 |
| **O**, ownership layer | rules of life in one small core, checked outside AROS: 13 of 13 faults found. *Since then the slices added cases to `stdc` around it; those are not in the check* | everybody who opened keeps (G3 whole); one place that knows all a program holds; more runs with several CPUs |
| **P**, third line | each fact said by who knows it; one word instead of a relation | what the startup code had opened comes back after `RemTask()`: test programs only, *not looked at on the slices* |

**The price of the present division:** nobody has the whole account. After a crash or a removal only what somebody had put on record can come back, and that all parties keep their small rule can not be checked in one place. O could do both, and paid by putting the policy of each service into a common account. *This is a choice between two goods and not a fault of either.*

## 6. What kind of limit each is

*The class is our judgement. "Intrinsic" means: we know of no way within this organization, not that none can exist.*

### A. Intrinsic

| | Limit | Of the organization, or of AROS? |
| --- | --- | --- |
| **A1** | **a giving is not seen.** Every sign for it errs to one side: too short or too long | AROS: one memory for all, and C has no word for it. *All lines* |
| **A2** | **who says nothing is not known.** Whether a plain process was made for a program or for a library, whether a block was given or forgotten | AROS and old interfaces. *But the organization rests on statements, so it feels it more* |
| **A3** | **a task has one name at a time.** A server's own task that works for many clients has to say for whom, job by job | the organization. A word for it exists |
| **A4** | **a bare number does not say whose it is.** It needs one authority for all | C. *Only the authority is a matter of design* |
| **A5** | **no common account** | the organization, by choice (section 5) |
| **A6** | a thread that computes can not be ended safely | AROS (QA-107) |

### B. Gaps in applying our own principles

| | Principle | What we do |
| --- | --- | --- |
| **B1** | no fact stands in for another | **T07:** that a library made the opening is dropped. *New blocks follow the same rule and were not examined for it* |
| **B2** | nothing fails in silence | without `fd.library`, `posixc` goes on with a count of its own (F115). A plain process is given a name of its own, and nobody is told that it loses blocks and files (F125, F128) |
| **B3** | whoever has the fact, somebody reacts | the old startup code: the end is known, and nothing closes. *Its effect on old programs comes last; the missing rule for a silent party does not* |
| **B4** | contracts in force stay until changed | the default of `experiment-1` departs from H1 |
| **B5** | one way for all state | `stdcio.library`; a library's copy of `getenv()` (F21); children of `vfork()` made by a thread (F107, F112) |

### C. Circumstances of the implementation

| | |
| --- | --- |
| **C1** | who is a holder is read from a named semaphore: a switch for tests |
| **C2** | unloading waits under `Forbid()` (F56); a way was shown on M |
| **C3** | the end of a loan depends on what a file system grants (F114): the line arrives, or `EBADF` is given |
| **C4** | 10 to 20 ns for each question by name; 348 bytes of stack for each loading on m68k. *Time on m68k not measured* |
| **C5** | records on the stack of a task, right only if a removed task has stopped (F95, F105) |
| **C6** | a process that outlives its program calls through a base that is gone (F08, F52). *The crash is of this class; for whom it works is D2* |

*Found and repaired in the experiment, so no longer counted:* `atexit()` missing from the build, Mesa's crash by exception tables, `realloc()` that changed the owner.

### D. Open questions of contract

| | Question | What hangs on it |
| --- | --- | --- |
| **D1** | **On which side to err** when a right is not seen (G3, H1, H8)? | row 5; growth in a server; room at each opening |
| **D2** | **For whom does a plain process work,** when nobody says it? | F08, F52, F125, F128 |
| **D3** | How long does a file live that a library made while working for a client? | the second half of T07. *Isolation is owed whatever the answer* |
| **D4** | Is `fd.library` required, from the first number above 2? | B2, `dup2()` |
| **D5** | May a library end its client by `abort()`, by `exit()`? What if its own thread aborts? | [direction only](ending-a-program.md) |

**None of D is decided by the organization,** and by what is on record none of the answers would refute it. *They differ in what they cost it:* D1 most, for one answer brings a relation back that it was glad to be without.

## 7. What bears on the decision

**Speaks for it**
- One cause explains what it resolves, and the same separation answered programs, threads, children, loans and ends.
- 132 of 148 named verdicts pass, 100 on unchanged AROS; nothing that passed there fails.
- No intrinsic obstacle was found on m68k, AArch64 or the native PC, in short runs.

**Speaks against it, or for caution**
- What it resolves was what the slices were built to look at. *The suite did not notice G3, T16 or the fault in `realloc()`.*
- It repeated the old mistake several times under our own eyes. Whether that is over can not be shown.
- Two legitimate cases are worse than on unchanged AROS (F125, F128).
- Three guarantees that M had shown have not been run on it, and just those concern libraries with a life of their own.
- It rests on everybody saying what they know, and the rule for silence is not written.

**What would refute it,** and has not happened: a fact that has to be guessed where somebody could not say it; B1 not to be closed without M's bases; an answer to D2 that needs a rule for single cases.

**What would only change it:** the answers to D1 and D3; the cost of names on m68k.

## 8. The three ways, as the [roadmap](roadmap.md) names them

*Equally open. For each, what would have to be accepted with it.*

| | It would mean | To be accepted knowingly |
| --- | --- | --- |
| **Take the organization as the direction** | it replaces M in the record; contract and design (B1) begin | rows 8 to 10 not shown; F125 and F128 as debts; D1 to D3 to be answered first. *It approves neither the code nor `experiment-1`'s defaults* |
| **Take it with changes** | the same, with conditions named by the owner before it replaces M. *B1 to B4 and rows 2, 5 and 8 to 11 are the candidates* | more time before a contract; the list has to be closed, or the stage has no end |
| **Go back to M** | M stays; what was found here goes into it | M's own open points: a plain process taken for a thread, losses at a second opening, a library's output nowhere; and that in it *who acts is still found through a base*, as we see it |

**What this page can not show:** a fair comparison by equal runs. M was judged by its suite and tests, the slices by theirs, and the slices came last and with all knowledge of the others. *That is no merit of theirs.*
