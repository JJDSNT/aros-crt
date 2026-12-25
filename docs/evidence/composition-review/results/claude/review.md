# Review of the six definitions

Nothing was built or run. No composition is judged, ranked or compared with a variant. Numbers (F1 ...) refer to `findings.json`: 47 findings, of which 25 block a judgement, 19 limit it, 3 are minor.

## Result in short

1. **The definitions are not yet fit to be judged by somebody who may add nothing.** Most rows are filled in and readable. The faults lie less in empty rows than in *events* (who notices, who acts) and in *shared answers* that fail when a course of events is played through.
2. **Five courses of events fail in the text for all, or nearly all, compositions:** `vfork()` (F5), `exec()` (F6), leaving a C function without returning (F10), restoring the directory (F9), `stderr` read from a module's base (F17; AC2 is not concerned).
3. **W1 and W2 are not of the same kind.** W1 is a justified but replaceable choice; how much it is needed depends on the composition. The system-wide lookup of W2 is, for five compositions, not sufficiently founded, and as written it endangers a mandatory guarantee (F1). For AC2 it is a choice that softens the composition's own idea.
4. **The base has narrowed the diversity,** in the way to objects, content, access and failure. It did not remove the differences in attribution and end. It hides how unequally the six depend on it (F46).

## Part 1: the definitions

### Shared answers

**Sound.** The statements of fact in W1 and W2 agree with the source: there is room in the header where it is padded, and the present register stores an owner and one pointer for each number. One number can indeed stand in two tables. "0 to 2 local" agrees with the present system. W6 is clear for the opening. W3 is a clear statement of *whose*. That the lender's handles are not closed is clear.

**Not sound or not complete:**

- **W2.** The fallback reaches foreign files after a mistaken or routine `close()`; nothing records that a number "was passed" (F1). Rules are missing for a number that several foreign tables hold, and for `dup2()` and the like (F2). A passed 0, 1 or 2 fails wherever the library is its own beneficiary (F3). Streams of `stdcio` and sockets do not fit the model (F4).
- **W3.** Who notices the end of a thread is said only in AC4. In AC2 the key "for each run" has no meaning, since AC2 knows no runs (F16).
- **W4.** It mixes three beginnings: a run, a library, a child. For a library, "new streams on the current handles of the process" means the first client's handles, an answer that the variants exclude (F7). `vfork()` is described by content, but the parent's task runs the child's code, so that every rule based on the task takes the wrong party (F5). `exec()` does not say what becomes of the caller's run (F6). Path mode, errno and a thread's signal mask have no initial value for a new run; the landing place of `exit()` and several buffers have no kind (F8).
- **W5.** The order of locks omits accounts and two tables (F21).
- **W7.** It counts entries that are never left: `exit()` from a comparison function is enough (F10). Nobody is named who reclaims later (F11).
- **W8.** With AC1 and AC4 the destructors meet objects whose memory went with the first client (F13). Unloading takes place where task switching is forbidden (F15).
- **"Retired: calls fail with an error"** is a promise without mechanism for anything reached by a pointer (F12).
- **Postponed D** is too wide: two mandatory scenarios (QA-004, 017) need a restoring at the program's end, whoever owns the directory (F9). **"No run"** touches ordinary loading on m68k, where the loader's own process initialises libraries (F14).

### Walk through the life cycles

"Yes" means: the text gives one answer. It does not mean that the answer is good.

| | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 |
| --- | --- | --- | --- | --- | --- | --- |
| ordinary start and end | yes | yes | yes, except the program's X (F28) | yes | which closing ends it? (F40) | yes |
| nested program | yes | yes, T open (F16) | yes | sign of the code open (F31) | other tasks see the inner number (F39) | as AC5 |
| `Exit()` | yes; cleanup code loaded? (F20) | which doors? (F36) | as AC1 | first end yes | yes; F20 | yes; F20 |
| program in its own process | mark: who sets it? (F45) | yes | as AC1 | as AC1 | yes | yes |
| library that stays | yes | yes | depends on kind of base (F26) | the library as a party is undefined (F32) | yes | yes |
| a library's own worker | client's record, stated | library, by its door | client's run, silently | library; its rows are missing (F32) | F39 | library |
| part that goes on | detach.c open (F25) | F25 | contradiction (F24) | end of the code unnoticed (F30) | F25 | F25 |
| unloading | F13, F19 | yes | yes for X | F13, F19 | yes for M | F19 |
| callback on the client's task | yes, by a duty of the library | yes | yes | yes | yes | yes, by a word in the description |
| callback on a library's worker | F34 | yes | not stated | F34 | F39 | F34 |
| failure in the middle | way out by `longjmp()` open (F22) | opening: yes | yes | yes | yes | yes, limit stated |

F5 to F11 apply in addition.

### AC1 Record

*Sound:* one rule for silent objects, applied in all rows; beginning and end are events that exist and are independent of C; the nested case is clear; the loss of a silent cache is stated openly; the number that is never used again prevents confusion with later runs.
*Open:* the lifetime of "for myself" and to which library it refers (F22); what a surviving process gets, and how long a record lives (F23); handing over a single object, when an account is memory that ends together (F18); the module of an exit function (F19; the handle that C++ provides for this is zero in every module); objects from static constructors (F13).

### AC2 Doors

*Sound:* the simplest identity of the six and the clearest rule for client code in callbacks; withdrawal, effects and reclamation coincide; the loss of locks after `Exit()` and the case of one base for all clients are named.
*Open:* whether a library that has the program's door uses it for a plain call (F35). Rows 1, 2 and 3 allow two readings with opposite results. After `Exit()`, which doors end with the process (F36). The separation of errno (F16). Streams 0 to 2 for a library's door (F3, F7).

### AC3 Pairs

*Sound:* attribution and reclamation of a library's memory fit each other; that a pair needs only memory work, in any context, is a good reason for leaving files out; growth, the third module and the silent log are stated; it is the only one that says plainly what calls on a task without a living run get.
*Open:* "as AC1" against "except its statements": a detached program is either sound or loses everything (F24). "From loading to unloading" against "one library for each client" (F26). Program or library? (F27) The program's own exit functions are not mentioned (F28).

### AC4 Members

*Sound:* two ends are separated consistently for F and M; the driver's lost streams and the cost of permanent parts are named; the late closing of files outside the notice of a task's end is thought through; for the pthreads of a program the entry address works, because the thread library is linked into the program.
*Open:* the member "code" has no end that anybody notices, so detached programs never reach the second end (F30). `vfork()` children have their entry in `posixc` (F29). "Library" is a party without rows 6 to 11 (F32). Files and 0 to 2 between the two ends (F33). Who reads the sign of the Shell, and for nested programs (F31).

### AC5 Split

*Sound:* the exception for memory from `posixc` is given with its reason; the change of behaviour without a slot is announced; the stale slot is answered by a check; "untried" is said openly.
*Open:* "as today" is used as a definition, though today differs with the way of linking (F38). The same base of `posixc` for all openers makes "the program's own closing" undetectable (F40). Tasks that ask their parent's slots during a nested program (F39). **A fact:** in model A, memory does not follow the opener; bases opened on a program's task share one pool (F37). The idea remains possible, but as a change.

### AC6 Boundary

*Sound:* the only one that answers loading and unloading as phases of their own; `longjmp()` was thought of; unmarked paths (hooks, tables) and functions that do both are named; interruption for callbacks is defined.
*Open:* row 1 and row X contradict each other for "keeps" (F42). A mark above a mark, and whether the C libraries are marked (F44). Comparing stack addresses presupposes a single stack, while the start code itself may change it (F43). The place of "the program's first code" relative to detaching (F25).

### Properties without a mechanism behind them

| Claimed or intended | Finding |
| --- | --- |
| speaks as the client, for `stderr` | F17 |
| a passed number reaches its file | F2, F3 |
| calls on retired state fail with an error | F12 |
| single objects change their owner | F18 |
| retained until the library is unloaded (AC3) | F26 |
| memory lasts as long as a part, and ends with it (AC4) | F30 |
| the end does not depend on who else holds a base (AC5) | F40 |
| nothing is reclaimed in use, and everything afterwards | F10, F11 |

## Part 2: the common base

### W1: each block names its account

**What is needed in truth:** `free()` and `realloc()` receive only an address, and the caller may not be the allocator. From the address *or* from the situation the release must reach the right bookkeeping, without damage to other parties.

**Is it a necessary consequence of founded guarantees? No.** The mandatory guarantees that come near are QA-027 (memory between threads of one program), QA-051 (libraries that use each other in one program) and QA-082 (no damage under simultaneous use). The first concerns *one* party. Exchange between program and library is QA-044, *preserve*, with weak basis; exchange across programs is QA-066, *unresolved*. Even if all these are accepted, they demand a way, not a name in the block.

**Classification: (b), justified but replaceable.**

| Replacement | Provides | Price |
| --- | --- | --- |
| **the address leads to the account:** memory is taken in aligned regions, and the region names the account | the same way, also for a stranger | aligned regions; waste for small accounts, serious on small machines; large blocks need a rule of their own; an account can no longer give away a single block |
| **release needs no owner:** all blocks come from one common heap; owners only keep lists of what is theirs | right release by anybody; single objects can change hands | still a link for each block, so no saving; ending an account goes block by block; common locking |
| **one account for all parties that exchange memory** | the situation suffices. Model A does this today: all bases opened on the program's task share one pool | a library's own memory needs a separate answer |
| **who allocates releases** | no search | rules out ordinary interfaces, contradicts QA-044, shifts work to consumers |

**By composition:**

| | Standing of W1 |
| --- | --- |
| AC1, AC4 | the ordinary case (library result, client frees) stays inside one account. Needed only for objects handed to a library, for "for myself", and across programs. There (b), and *not enough:* a name in the header does not take the block out of its old account (F18) |
| AC2 | needed for every exchanged block, since each door has its account. (b) |
| AC3 | needed for every block that a library allocates and the program frees. (b), with greater weight: the number of accounts makes regions dear |
| AC5 | needed only *because* AC5 separates memory by opener. Compared with model A, AC5 first creates the need and then pays for it. (b) |
| AC6 | as AC1 in unmarked functions; needed for "keeps" and for loading. (b) |

The header is readable only while the block exists; a late `free()` of a reclaimed block reads foreign memory (F12, F13).

### W2: a register leads from number to table

W2 contains three answers of different standing.

1. **A stream leads to its own table.** Founded need: a passed `FILE` must work for a library (QA-042, *preserve*), and a stream from one thread for another (QA-028, *mandatory*). Some direct way from the stream to its file is **necessary (a)** where stream and caller may have different tables, because the descriptor in the stream is meaningless outside its table. That it leads to the *table* is replaceable (b): the stream can hold the open file itself. Price: `fileno()` and closing by number must be kept consistent.

2. **First the beneficiary's table; 0 to 2 always there.** That a program finds its own numbers first follows from QA-021 and QA-026. The rule is a sound form of it, **(a)** for programs. For libraries acting as themselves it is a decision with a loss (F3), **(c)**.

3. **Otherwise the system-wide register.** This is what makes W2 a large addition.
   - *Founded need:* QA-043 (*mandatory*): a descriptor passed to a library works. If the library acts for the client on the client's task, the client's table is already the first one searched. The register adds nothing there. It serves only a library that is itself the beneficiary.
   - A mandatory guarantee points at a system-wide *allocation* of numbers: QA-081, "no number is given twice", together with numbers of other subsystems. **Knowing that a number is taken is not the same as opening the way to the file behind it.** The present register does the first and deliberately not the second.
   - *Against it:* the way as written ends in strangers' files (F1), and its presupposition, one meaning for each number, is refuted by its own limit.

   | | Standing of the lookup |
   | --- | --- |
   | AC1, AC3, AC4 | **(c)**. The run's table suffices for everything passed on the client's task. Left over: AC1 "for myself" and AC4's own workers |
   | AC5, AC6 | **(c)** for ordinary calls; for a private base or "speaks for itself" **(b)** |
   | AC2 | **(b)**. Without a door named, the library always acts as itself, so nearly every passed number needs a second way |

   **Replacements:** *(i)* search in the table of the current client, not of the whole system; needs a known client, fails on workers without one. *(ii)* Pass explicitly: the client's file gets a number of its own in the library's table; safe and visible, but a change of interface and source. *(iii)* In AC2 use the client's door for the call, which is what AC2 teaches; each such place must be found. *(iv)* Keep the lookup, with a proof of passing; a new act at each handing over.

### The other shared answers

| | Standing | Reason and replacement |
| --- | --- | --- |
| **W3** | per thread: **(a)** (QA-025, QA-045). *Per run as well:* **(b)** | QA-010 demands only that the outer program finds address and value as before. Saving and restoring provides the value. Price: pointers that others keep during that time |
| **W4** | for a run: **(a)** in most parts (QA-002, 003, 019, 021). For a library: **(c)** | the needs of a library (QA-055, *proposed*) do not lead to a program's values, still less to its handles (F7). Umask 022 is a choice also for runs |
| **W5** | protection: **(a)** (QA-079, 081, 082). One lock for each account and table: **(b)** | finer or shared locks, with other costs. "Others only what was passed to them" is **(c)** while nothing knows what was passed |
| **W6** | failing and leaving nothing: **(a)** (QA-064). Ownership never changes for lack of something: **(a)**, condition 1 | a program that cannot start without a record: a consequence of AC1, not of W6 |
| **W7** | no reclaiming under a running call: **(a)** in substance (QA-012, 082). Counting: **(b)** | wait for or end the threads first (already done for pthreads); or keep the memory of a run in which something is still running. Prices: waiting, waste |
| **W8** | **(b)** at most | QA-058 is *proposed*; that no code runs after it is gone is the firm core |

The postponed four are also part of the base. Groups and "no run" are legitimately open. D is not wholly (F9).

### Did the base narrow the diversity?

**Yes, materially, in questions 4, 11, 12 and 13, and in the safety part of 9. No, not in 1, 2, 3 and 6,** where four really different answers for a library's silent memory remain: the run, its own opening, both, the phase.

**What it removed.** Questions 4, 11, 12 and 13 now have one answer for all six, with small additions. For the *way*, all take the missing knowledge from the same place, the object or a register. Compositions that would take it from the situation (the client's table, the program's common pool, the named door) do not appear in that form, although three of the six suggest exactly this.

**What it hides:**

- **AC2 is changed most.** Its principle is that whoever acts for another uses that one's door. With W1 and W2, a passed block or number works *without* the door. Its characteristic burden is thereby reduced silently, except for 0 to 2, where it reappears unannounced (F3). A pure AC2 would look substantially different: named doors for every exchange, more places to adapt, no system-wide lookup.
- **AC5** would have to answer how a client frees what a library with an account of its own returned. Without W1 it falls back to the common pool, that is, to model A's present attribution, and then differs from AC1 mainly in who notices the end.
- **AC3** depends on W1 completely, but another way would not make it another composition.
- **AC1, AC4 and AC6** would hardly change in their ordinary cases without W1, and hardly at all without the register. For them the base is a price without corresponding use, and a risk from F1. *Whoever charges W2's cost or danger to AC4 charges something that AC4's idea does not ask for.*

**Convergence outside W1 and W2.** Not listed as shared, but common to nearly all:

1. *Accounts that end as a whole.* It causes the difficulty with single objects (F18), and every "reclaimed at" presupposes it.
2. *The run as central party,* and an end noticed in `RunCommand()`: five of six. In section 5, AC1 and AC4 give the same words for silent memory, silent files, speaking, normal end (in part) and `Exit()`. AC4 is close to AC1 with a second end; AC6 to AC1 with another way of stating exceptions. Six columns are not six independent directions.
3. *Files of a library follow the run* in AC1, AC3, AC4 and AC5. The variants leave exactly this open.

**Is the convergence premature?** For W1: justified, but an account of each composition's need was not given. For W2's lookup: yes. All took it over although most do not need it. For W4 applied to libraries: yes. The consequence for the later comparison is that the shared answers should not be judged "once for all" without saying which composition really uses them.

## What I had to guess

Each guess is a finding: that a task changes its party during `vfork()` and back (F5); that `exec()` ends the caller's run (F6); that `exit()` leaves all calls inside (F10), and the last to leave reclaims (F11); that a base passes `stderr` on to the current party (F17); that a block can leave its account without moving (F18); that detach.c makes the necessary statement (F24, F25); that AC3's run owns the program's exit functions (F28); that AC4's library has the extent of AC1's (F32); that a plain call in AC2 uses the library's own door (F35); that AC5's threads share the program's account (F38) and the closing of the marked `stdc` base is the end (F40); that C libraries are not marked in AC6 (F44).

## What I did not examine

- Model B, the drivers, the Shell, Mesa, OpenAL, Inference and the experiments the text refers to ("60 of 60 runs", "28 of 49 libraries"): no source here. The sign `cli_Module` I could check only in `detach.c` and dos.library.
- Processor-specific code (stack change, `Exit()` on m68k, marks in generated entries), and costs.
- The variants themselves, the classes of the catalogue, and whether the six cover the space.
- Of the source I read the parts named in the findings. Statements that something is *absent* refer to those files.
- On one point of section 7 the source offers a partial answer: a process that returns normally still passes through code of dos.library that can call DOS and closes its streams (`rom/dos/createnewproc.c`, `DosEntry()`). For `RemTask()` this does not hold.

## Independence

My environment showed me, without my asking, the project's working agreement, a git status with five commit titles, and messages of the owner in Portuguese. They accept the variants with precisions, authorise this review, and ask whether the common base is a premature convergence, as `REVIEW.md` does too. I used none of it as a source, and used no other repository, memory, network or helper agent. The environment stored long outputs of my commands outside the folder; I read two of them back.
