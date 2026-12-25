# Part A: the space of possible solutions

No order expresses preference. **[A]**, **[B]**: exists in that model (read in source). Nothing was built or run.

## 1. Responsibilities

| | Question | Without an answer |
| --- | --- | --- |
| **Q1 Responsible** | What sort of party owns each kind of state? | A thread's end closes the program's descriptors. |
| **Q2 Attribution** | At creation, *which* instance is it? | A library's cache dies with its first client. |
| **Q3 Reach** | How does a later call find the state? | A worker calls through a NULL base. |
| **Q4 Identity** | What distinguishes two parties, also nested or reused ones? | A nested program shares its caller's pool. |
| **Q5 Beginning** | From when does the party exist and is its state ready? | A constructor allocates before the run is announced. |
| **Q6 End** | What ends the party, and who notices? | After `Exit()` nobody ends anything. |
| **Q7 Withdrawal** | When does state stop being findable? | A slot names a freed base. |
| **Q8 Reclamation** | When may storage and code go? | A thread writes into a deleted pool. |
| **Q9 Outward effects** | When are locks, directory, unwritten output settled? | A file stays locked until an unrelated library closes. |
| **Q10 Executor** | On which task, as which party, does cleanup run? | Expunge runs an exit function in a stranger's process. |
| **Q11 Access** | Who else may use state, how synchronised? | Two threads grow one descriptor table. |
| **Q12 Initial content** | Fresh, copied or shared, from whom? | A command changes its caller's umask. |
| **Q13 Transfer** | By which act does the responsible change? | A driver's memory dies with its installer. |
| **Q14 Foreign release** | What if state is released through another path than created it? | `free()` uses the wrong pool. |
| **Q15 Old binaries** | What do unrelinked modules get? | The rule silently holds only for new programs. |
| **Q16 Failure** | What if Q2, Q3 or Q5 cannot be answered at run time? | Without a slot, ownership silently changes. |

## 2. Positions

Each answer is followed by its characteristic failure.

**Q1**
- run: needs Q4–Q6, which no single present event supplies
- opener/base [A `stdc`, B]: program and library become two owners
- task [A: errno]: splits a program; outlives a command
- DOS process [directory, variables]: nested programs merge
- module: client data lives until unload
- declared group/arena: silent code declares nothing
- the object, by references [A: `flock`]: one forgotten reference
- system: no natural end
- tree of parties: a parent's end kills a legitimate survivor

Different kinds may have different owners; that is itself a position.

**Q2**
- base of the call [A, B]: one base for all clients says nothing
- task's current party [B: program context; A: pool chosen at open]: wrong for a library's own state and service tasks
- return address: shows who calls, not for whom
- argument, new call or scoped "I act for X": old binaries; missed restore
- mark on the module: modules that do both
- the container touched: nothing for first allocations
- decided later, e.g. at release: temporarily nobody

**Q3**
- base register [A, B]: may be the wrong base
- task slot [A, B]: shared by nested runs
- program global [A]: one value for all threads
- chain through another base [A]: chains diverge
- origin stored in the object: stale handles
- system table [A: `fd`; B: allow-list by task]: lock cost, stale keys
- parent task's slot [A]: parent dead or unrelated

**Q4**
- task: reused, or runs several programs
- task plus return address [A]: equal addresses from one call site
- base address [A, B]: several per run
- save/restore around `RunCommand()` [B]: the array is copied, not cleared, so the nested program starts with its caller's values
- unique run number or counted record: old code does not carry it
- segment list: one resident segment run twice

**Q5**
- first open [A, B]: a library may open first
- start code [A: exit data; B: program context]: constructors ran earlier
- `RunCommand()`/process creation: knows nothing about C
- lazily, at first call [A: relative bases]: the wrong party touches first
- prepared by the parent: parent may end meanwhile
- provisional, confirmed later: merging

**Q6**
- last close [A, B]: `Exit()`, outsiders
- announcement after `main()` [A, B: exit functions]: `Exit()`, later destructors
- return of `RunCommand()`: survivors
- process/task end: shells run many programs
- last process of the run: permanent threads
- last user: breaks condition 3
- explicit "I stay": silent old programs
- observer of live tasks: delay
- never, or unload: growth
- composites: complexity, e.g. "command returned *and* no process remains"

**Q7**
- clear the slot [A]: other tasks keep theirs
- restore earlier slots [B]: likewise
- check against live contexts [A]: reused addresses pass
- generations: old code ignores them
- one revocable indirection: cached pointers
- poisoned vectors: crash instead of error

**Q8**
- at once: late use
- count [A]: one leaker holds everything
- wait for users: deadlock
- grace period: guessed length
- kill users: they hold others' locks
- deliberate leak: growth
- memory freed, code pinned: two mechanisms to align

**Q9**
- run's end: hurts a sharing survivor
- last object reference: delay
- base close [A]: missed by `Exit()`
- dos.library: does not know C buffers
- never: loss

**Q10**
- ending task [A, B]: its bases may be gone
- program's first task, others are parked [A]: it may be blocked
- `RunCommand()`'s caller: runs foreign code
- reaper: wrong errno, directory, thread
- last closer/expunger: arbitrary context

**Q11**
- thread-private [A: errno]: cannot share
- one lock per container [A, B]: callbacks can deadlock
- messages to an owning task: owner may die
- documented prohibition: unverifiable

**Q12**
- fresh: lost redirection
- copy: stale snapshot
- share: changes leak back
- copy on change: ambiguous moment
- set by the starter: silent starters

The source may be the calling run, parent task, process or system; the parent task need not be the logical parent.

**Q13**
- forbidden: no drivers
- per object: nested objects missed
- arena: mixed contents
- whole party stays: keeps too much
- implicit survival: unknown until too late

`vfork()`/`exec()` is a pretended transfer [A, B].

**Q14**
- undefined [A, B across pools]: corruption
- origin in the block: old headers
- address map: lookup cost
- common allocator, separate ownership lists: races at the end
- one pool per run [A: attempted]: fails across runs
- reject: breaks legitimate exchange

**Q15**
- same promise by inference: wrong guesses
- declared weaker promise: two classes
- old library kept alongside: objects cross between them
- loader patch/wrapper: fragile
- refusal: lost software

**Q16**
- refuse to open: clients unprepared
- silent fallback [A: one pool per base]: ownership depends on resources
- alert: system stops
- reserve in advance: still finite

**Outside the present shape:** one process per program behind `RunCommand()` (breaks commands meant to change their caller's process); descriptors, locks and output in dos.library or a server, leaving C memory and callbacks; ownership tracked in exec's allocator; reachability collection (hidden references); a static C library per module (state no longer shared).

## 3. Independence

| Pair | Result |
| --- | --- |
| Q1–Q3 | Independent: A's worker has its own base but uses its creator's descriptors. |
| Q2–Q3 | Independent: a stream made for X, passed to Y, still names its table. One only when the base serves as both. |
| Q1–Q6 | Owner limits the kind of end (principle 3), not the detector: start code or dos.library may notice the same end. |
| Q3–Q4 | Independent: a run number can travel by slot, argument or registry. |
| Q2–Q5 | Dependent: attribution needs an existing party. |
| Q6–Q7–Q8 | Separate: run ended, slot cleared, pool waiting for a thread. But Q7 must not follow Q8. |
| Q8–Q9 | Independent: memory held, file unlocked. |
| Q6–Q10 | Independent, except that after `RemTask()` the ended task cannot clean up. |
| Q1–Q11, Q1–Q12 | Independent: a program's table under a lock; a umask owned here, copied from there. |
| Q2–Q14 | Independent if objects record origin; otherwise dependent. |
| Q2/Q6–Q13 | Dependent in need: transfer repairs attribution, and allows survival after the end. |

**Seem one, are several.** "Which base?" bundles owner, attribution, reach and lifetime. "Program end" bundles return of `main()`, command return, last process and last close. "Inherit" bundles value and ownership. "Current party" may differ by kind within one call: errno the thread's, descriptor the client's, table the library's.

**Seem several, are one.** Stale slots, nested `RunCommand()` and reused return addresses are all Q4 with Q7. Silent allocation, library exit functions and library-opened files are one attribution question. Drivers, detached programs and handlers without command are parties whose life is not a command's.

## 4. Impossible or incoherent combinations

1. **Unchanged binaries + always correct attribution + mixed libraries, without outside information:** identical calls need different answers.
2. **Run as owner + last close as end:** an outsider delays it; `Exit()` prevents it.
3. **Start code as only detector + `Exit()`/`RemTask()` covered:** the signal never comes.
4. **`RunCommand()` return as unconditional end + silent survivors supported.**
5. **Task alone as identity + several programs per task.**
6. **Immediate reclamation + unknown surviving users + memory safety:** needs waiting, isolation or killing.
7. **Creator's end frees + exchange between programs, without group or transfer.**
8. **Module as owner + state only in per-opener bases:** it ends with a client.
9. **Reaper as executor + callbacks expecting their thread's state,** unless it can assume that context.
10. **Exit functions at run end + their module unloadable earlier,** unless pinned or removed at unload.
11. **Refusing unknown attribution + full compatibility with silent libraries.**

Possible, despite appearances: different owners behind one base; one base for all clients with separate state per client.

## 5. The hard case: the silent library

| Rule | Wrong for | Who pays |
| --- | --- | --- |
| Client (current run) | private tables, caches | *Other clients*: dangling pointers, late and far from the cause |
| Library | results for clients | *System*: growth until unload |
| Opener/base | one-base modules; results kept after closing | as "library"; or the *client*, whose result vanishes |
| Task | workers, service tasks | *Clients*, or a leak |
| Module type (one base → library, otherwise client) | mixed modules | whichever side is misrepresented; predictable |
| Time (during initialisation → library, later → client) | lazily made caches | *Later clients* |
| List of known modules/call sites | unknown, updated modules | *Maintainers*, then users |
| Hold until client and library have both ended | timely end | *System*, by delay; the end depends on others |
| Never automatic | all who relied on cleanup | *System*, permanently |
| Refuse/diagnose | every silent module | *User*, at once and visibly |

Errors are asymmetric: too short a life corrupts someone uninvolved; too long leaks. For locks and unwritten output, too long blocks or loses data. So a rule per *kind* is possible, for example memory long, outward effects short; its error is a library's own log closed at a client's end.

Silent *speaking* (whose errno, locale, directory) has no lifetime, so its errors are momentary. Library exit functions combine both: early, they break the library for others; late, their code or client is absent. A scoped "for myself" must be suspended during callbacks into the client.

## 6. Decisions

**Before comparing**, since otherwise one architecture both passes and fails:

| Decision | What follows |
| --- | --- |
| **G1** When does a run end if parts survive? | *Command return:* survivors need an explicit act; old drivers break. *Last process:* processes must be attributed to runs. *Per kind:* two ends to specify. |
| **G2** Does `Exit()` promise what `exit()` does? | *Yes:* dos.library or a counterpart must take part. *Partly:* list the kinds. *No:* condition 3 needs an exception. |
| **G3** What do old binaries get? | *All:* limited by impossibility 1. *Safety, not timely cleanup:* holding rules pass. *Only relinked modules:* declarations become admissible. |
| **G4** Whose is a silent library's state, or is nothing promised? | Without an answer, attribution cannot be scored. |
| **G5** Directory/environment: run or process? | *Run:* restore afterwards. *Process:* changes persist. |
| **G6** Is release across runs promised? | *Yes:* group, origin or transfer. *No:* existing exchange groups need another path. |
| **G7** Are `RemTask()` and crashes in scope? | *Yes:* outside detector and executor. *No:* record the exclusion. |
| **G8** When do library exit functions run? | Client end, close or unload fixes owner, executor and code lifetime. |

**A comparison can clarify:** how much attribution can be inferred; whether one run record serves all kinds; costs of lookup, locking and delay; how much must change outside C; whether separating nested `RunCommand()` suffices. It can also price G3, G4 and G6 if results are given *per variant*. G1, G3 and G4 interact: "last process", "everything for old binaries" and "client pays" together leave few candidates. Eliminating candidates must not decide them silently.

## 7. Presuppositions

- **"Run… in whatever processes it uses"** favours the run as owner and includes survivors, yet speaks of an end of main code: G1 is hidden there.
- **Table: "program"** is silently equated with run; C and POSIX do not consider several programs per process.
- **"Never two"** disfavours sharing; "may be a group" readmits it without saying when a group ends. **"Never nobody"** excludes deferred attribution.
- **"Changes only by an act of the present one"** excludes adoption after a silent end, although FACTS describes silent survivors.
- **Condition 3** disfavours counting and holding; principle 4 allows them for storage. Is delayed memory a breach?
- **"What runs… what is used"** presupposes two classes; a hosting library is both.
- **"Never before the last use"** presupposes that last use is knowable.
- **Principle 6** disfavours task attribution, one of the few signals unmarked calls give.
- **Condition 2** presupposes that "acts for a client" is known at the call; FACTS denies it.
- **"Nothing shows for whom"** holds for present calls, not for new calls, marks or build data. "Until they are linked again" makes relinking the natural border, ignoring wrappers and loaders.
- **The events table** suggests choosing an existing signal; new or combined ones are possible.
- **`flock()`** is settled by an implementation's own documentation.

## 8. Uncertainties and outside information

- Frequency of mixed libraries and exchange groups is unknown; "about half" concerns bases, not behaviour.
- The equal-return-address case is constructed, not observed.
- B replaces its program slot at C start; I did not establish which other inherited slots do harm.
- B's allow-list functions exist; I found no module using them in this folder.
- The decomposition is not proved minimal: Q5 and Q6 could be one "extent", Q16 a part of every question.
- Source was read selectively; file systems and crash handling were not examined.

**From outside:** general knowledge of C, POSIX, AmigaOS and allocators. My environment showed me, unasked, project instructions, recent commit titles and an owner's message on this subject. It names compositions ("RUN, DECLARED, OPENER, PROCESS"), says to favour none, and gives rules about scope and coverage. I opened none of the related files and did not use this; an influence on vocabulary cannot be excluded.
