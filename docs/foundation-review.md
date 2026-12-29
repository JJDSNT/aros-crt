# Second-order review of the ownership and lifetime foundation

> **Consolidated on 2026-12-25** in the [architectural basis](architectural-basis.md), which holds where the two differ. This text is kept as written.

> **Later:** the two surveys proposed at the end were made on 2026-12-25: [needs of resident libraries and guarantees to programs](crt-uses-and-guarantees.md). They reword question 3 and add two. The text below is unchanged.

Date: 2026-12-25. Subject: the [architectural foundation](ownership-lifetime-foundation.md), its conditions C1 to C11, propositions P1 to P16 and gaps G1 to G13. Source read at upstream `5e0716c030`. **By reading and reasoning only:** nothing was run, no mechanism is chosen, and the [roadmap](roadmap-2026-12-26.md) is unchanged.

Marks as there: **D-exp** shown by experiment, **D-src** read in the source, **I** interpretation or derived and not run, **Q** open.

## Result

1. **The invariants hold up better than the conditions.** Of the 11 conditions, five are necessary only under assumptions that we had not stated, chiefly that bases stay shared as they are. One was wrong as worded and one is a special case of another. Four hold without such assumptions.
2. **The central claim of the foundation was overstated.** "Telling holders apart comes before any cleanup" is true for releasing a *shared base*. It is not true for cleaning up *what is inside it*.
3. **A whole dimension was missing: where a cleanup runs.** Closing a base changes the *process that executes the close*, not only memory. Restoring slots cannot help there.
4. **An existing answer was missing:** a library that does not hold a CRT base needs no rule for holding it. Upstream does this already for four libraries.
5. The 13 gaps are mostly **not** what decides the contract. Several could be answered by reading; most of the others would confirm an exposure without changing a condition.
6. **Five questions are determining** (section 6). The hardest is whether a library and its client may share one base object at all, because the ways of telling them apart lead towards separate bases.

## 1. The conditions, tested one by one

Test: can we describe a system that satisfies the invariants and **not** the condition? If so, the condition is not necessary as written.

| | Counterexample or objection | Result |
| --- | --- | --- |
| **C1** finding is not holding | Our own inventory contradicts it. The `int` that stdc allocates for a task's errno, the pthread table and the table of `relbases.c` are reachable **only** through their slot. There the slot *is* the ownership, and that is coherent if somebody releases it at the end | **reformulated:** each slot either owns or refers, and says which. An owning slot needs an end |
| **C2** each user states what its value belongs to | None found. But "states" can mean a rule in a document or a declaration that the system can read. Only the first is necessary | **kept**, weaker |
| **C3** a reference is withdrawn or checked | Incomplete. Two more ways: the reference **counts as a hold** (a child could hold its parent's base), or the memory is **never reused** while the library is loaded. stdc's named locales do the latter, "so a locale_t or a stream that refers to one can never dangle" (D-src) | **kept as a property**, the list of ways was too short |
| **C4** a check recognizes the object, not the address | Needed only where C3 is met by checking | **conditional** |
| **C5** undo only one's own binding | Needed only while bindings are undone by whoever closes. Moreover, **restoration around a command breaks it by design**: it undoes everything, whoever wrote it. That is right for values of a run, and wrong for a value that belongs to the task | **conditional**; it conflicts with P3 unless C2 is settled |
| **C6** holders can be told apart | Needed to release a base that program and library share. Not needed if they do not share one, if loss is accepted (V6 allows it), or for what is inside the base | **conditional**, and too narrow: see below |
| **C7** the end of a run is known on every way out | Isolation can do without. With an identifier that is never repeated, the next run simply does not match. The end could also be noticed later, when the next run begins | **conditional:** needed for timely release and for borrowed handles |
| **C8** borrowed is marked | Needed only if the borrower may outlive the lender. A handle can be checked against the process when it is used; `__close_stdio()` does so since 2026 (D-src) | **conditional** |
| **C9** state is assigned by kind | None found for V8 and V9 together. A library that prints for its client and caches for itself needs both sides at once | **kept**; it is stronger than we had presented it |
| **C10** a slot number does not outlast its values' meaning | A special case of C3: a number is a reference too | **merged into C3** |
| **C11** rules for access from other tasks | None, as long as other tasks may close. It covers memory access only, and misses what the close does to the task that runs it | **kept, extended** (section 3) |

**C6 looked at the wrong level.** Holders form chains: a program holds `bz2.library`'s base, which holds stdc's. The libraries that open their own CRT bases per run hold them on the *run's* behalf. What matters is therefore not "program or library" but **where a chain begins**: at a run, at a loaded library, or at a task. Each beginning needs a known end (I).

**What remains without an assumption:** each piece of state belongs to something that has an end (C2, C9), no reference is followed beyond that (C3, with C10), and changes made from outside follow a rule (C11). The others follow *if* bases remain shared, *if* closers undo bindings, *if* release has to be prompt.

## 2. Are they consistent?

Three tensions were not visible in the foundation, which reported "no contradiction".

**T1. Telling holders apart and sharing one base.** `CloseLibrary()` receives a base and nothing else (Exec's interface). If two holders have the same pointer, a close cannot say whose it is. So C6 has two forms: give each holder a base of its own, or infer the holder from the circumstances. The first is a step towards separate bases, in a direction that we decided not to pursue *for the CRT as a whole*. The second is a guess, like the return address. This does not reopen the decision. It shows that "keep the current model" does not yet say **how much** sharing is part of it. The current model is already mixed: stdc and stdcio give every opener a base of its own and share the pool through a separate context; only posixc shares the base itself (D-src).

**T2. Restoration and values that belong to the task.** See C5. Both can be right only if slot users are of different kinds, so C2 must come first.

**T3. V9 and V8 meet inside single functions.** `getenv()` through a shared base reads the caller's variable and stores the result for everybody ([F4](openal-findings.md#f4-caller-relative-and-owner-relative-state-in-one-call), D-exp). No choice of owner for the *base* resolves that.

**The corrected order.** We had "C6 before any cleanup in C7". More precisely:

| To be done at the end of a run | Needs to know the holders? |
| --- | --- |
| drop borrowed handles 0 to 2 | no: they are borrowed from the run, whoever holds the base |
| restore the current directory, forget umask and ids | no |
| release memory only the run used | only if a library's memory lies in the same pool |
| release the base itself | yes |

So much of what does harm to others could be described without solving the hardest point (I). Whether a library relies on that state after its client has ended is not known.

## 3. What the foundation did not see

### 3.1 A cleanup acts on the process that runs it

`CloseLib` runs its hooks in whatever task closes last, and an expunge can run in any task that allocates memory. The system's `CloseLibrary()` holds `Forbid()` meanwhile (D-src).

- **Current directory.** `chdir()` keeps the process's original directory in the base. Closing the base puts it back with `CurrentDir()` and unlocks what was current, **in the process that closes** (`__exit_chdir()`, D-src).
  - If a retained base closes in another process, that process should get a foreign directory, and its own lock should be freed (I).
  - If the base is retained, it does not close when the program ends, so the Shell should stay in the program's directory (I). We found no place in the Shell that puts it back after a command.
- **Streams.** Upstream met this already. `__close_stdio()` now checks that a handle belongs to the closing process, because a write from a late close had been "seen as a DosList node's dol_Next gaining FHF_NOBUF" (comment in the source).
- **Descriptors.** `__exit_fd()` closes files in the closing task. That is file I/O during an expunge, and a wait in it ends the protection of `Forbid()` (I).

**Consequence.** V1 and V2 spoke of slots and bases. What leaks here is **process state**, and restoring slots does not touch it (I). None of our experiments looked at the current directory. This is the most important omission, since it limits the claim "restoration separates runs" to state that is reached through slots.

### 3.2 Not holding at all

The root base of a resident library opens its CRT libraries when it is loaded, in the loading program's task. Upstream's own commit for `norootrellibs` (`ab51eebe38`, 2026-09-19) describes this defect exactly as we did, base, slot and return address included, and removes the *hold*: the root opens nothing. It is used by bz2, lzma, z1 and usergroup.

It was in our [audit](upstream-audit.md) and our first [architecture](architecture.md), and is absent from the foundation. That is another case of rule 9 in [AGENTS.md](../AGENTS.md) not being followed.

- **For:** no new rule is needed for such a library. In effect it moves the beginning of the chain from the library to the run.
- **Limits:** only for libraries with bases of their own per opener or task, and only if no root code uses the CRT. Our audit counted at least 19 libraries that cannot use it. It does not help after `Exit()`.
- **What it changes:** the question "who owns the library's CRT state" arises only for libraries that *need* the CRT outside a client's call. How many of those there are, and what for, is not known. If few, the general contract may be smaller than we assume.

### 3.3 One object with many lifetimes

A posixc base holds descriptors, umask, user ids, the current directory and the path to errno and streams. One count decides for all of them. errno, a thread's state, lies inside a stdc base, an object of another duration.

**Rival explanation, to be taken seriously:** the root is not the slot, nor the count, but that state of different duration is **bundled into one object**. Tested against the inconsistencies of the foundation (2.2):

| Explained by bundling | Not explained |
| --- | --- |
| c (umask, memory, streams), f (errno), h (borrowed handles), and the current directory | a (next program finds the base), b (nobody left to close), d (late close), e (dead predecessor), g (slot numbers), i (lost tables) |

So it explains the *damage* well, and the *access* not at all. It is a partial cause that we had not named, not a replacement (I).

### 3.4 Program state and process state

AmigaDOS commands share their Shell's process on purpose. `CD` must change it. A C program's `chdir()` should not, by the CRT's own code. V1 does not draw this line, so as written it is **too broad**: it would forbid what `CD` does. The invariant needs the words "state that the CRT promises to keep to the program". Nobody has listed that state (Q).

The Shell already knows the end of a command for one kind of process state: after `RunCommand()` it compares the allocated signal bits with those before and puts them back, with a message (`Shell.c`, D-src). So a run as an event is not foreign to the system. But it is done by one caller, for one resource, and it would also free a signal that a library had legitimately allocated and kept in that task (I).

### 3.5 Other dimensions

| Dimension | Why it matters | State |
| --- | --- | --- |
| **Code and stack addresses** in bases (exit functions, `exit_jmpbuf`, the pointer to the program's result) | after `Exit()` they name unloaded code and a dead stack | D-src that they are stored; no path that uses them was found. The case of a library's C++ destructors is ISSUE-0005 |
| **Use of one base by several tasks at once** | lifetime can be right and the result still wrong (F4) | outside the foundation |
| **User identity** | a retained base also hands over the user ids that posixc reports. The operating system's own identity is a separate matter | D-src for the fields, I for the effect |
| **Lack of memory** | `__GM_SetPerTaskBase()` ignores a failure; expunges happen exactly then | D-src; no condition covers it |
| **Detecting a violation** | a contract nobody can check is broken unnoticed, as in 2023 | no condition covers it |
| **Mixed versions** | task.resource and dos.library are in the kernel, the CRT on disk, startup code inside each program. posixc already tests stdc's revision before a private call | V11 mentions it, no condition does |

## 4. The refined propositions

| | Does the refinement hold? |
| --- | --- |
| **P1** isolation independent, release coupled | **Corrected.** Only the release of a shared base is coupled. We wrote that the source offers "no third choice". It does: the program's startup data records which libraries it opened (`_set_open_libraries_list()`), and stays in memory until the Shell unloads the program. After `Exit()` nobody reads it. The information exists and is lost, which is different from not existing |
| **P2** identity split in three | **Holds.** The need by libraries rests on one consumer, OpenAL |
| **P3** restoration confirmed for isolation | **Narrowed** to state reached through slots (3.1, 3.4) |
| **P5** slots per run cannot release what a run leaves | **Holds, for a weaker reason:** as designed it has no access to that information, not that none exists |
| **P6** list of living objects | **Holds.** The reused address is derived, not seen |
| **P7** undo only one's own | **Holds.** Order within a run is less of a concern than we wrote: `OpenLib` reuses the run's base, so a run normally has only one per library (D-src) |
| **P8, P9** library ownership | **Supported by less than it seems:** the working examples are our own two ports and were compared by umask and sound output |
| **P10** lifetimes | **Holds**; "on whose behalf" (3.2) is not a lifetime and is missing |
| **P11** thread values | **Holds as open** |
| **P13** `RunCommand()` as the boundary | **Holds for commands**; it does not bound process state |
| **P14** two rules instead of one | **Incomplete:** cleanup in a foreign process follows from neither |

## 5. The gaps

### 5.1 What kind they are

| Kind | Gaps | Comment |
| --- | --- | --- |
| **Answered by reading, to a useful degree** | **G2, G3, G9, G10** | see below; what remains is size or confirmation |
| **Would confirm an exposure** | **G1, G4, G5, G6, G7** | the source predicts the result. If confirmed, no condition changes. If refuted, one may fall |
| **Survey, not experiment** | **G8** | the only one about what consumers *need* |
| **Validity of everything else** | **G11, G12** | can refute a mechanism; do not define the contract |
| **Priority** | **G13** | does not bear on correctness |

- **G2.** A process that ends frees its slot array and closes no libraries on the path we read. A base left by `Exit()` is therefore lost there **today** (D-src). Its size was not measured. Restoration then makes a command equal to a process in this respect.
- **G3.** A child reads its parent's slots at the moment of reading. When the parent task ends, Exec gives the child to the grandparent. So the parent can change its meaning during a child's life (D-src).
- **G9.** The m68k emulation sets no `pr_ReturnAddr` in our reading (D-src). Its commands share the key of their caller. Whether they open a CRT base natively is not known.
- **G10.** Nothing in `relbases.c` closes the base (D-src). Whether something else does was not found.

### 5.2 Independent or related?

Removing one problem in thought and asking whether the others remain gives four that **do not reduce to one another**:

| Problem | Remains if the others are solved? | Conditions | Gaps |
| --- | --- | --- | --- |
| **A. Belonging:** what each state and each hold belongs to | yes: with perfect references a program can still use another's state | C1, C2, C6, C8, C9 | G1, G7, G8, G10 |
| **B. End:** when that is over, and who learns of it | yes: a known owner whose end is unnoticed | C7 | G2, G3, G9 |
| **C. References:** no use after the end | yes: another task may close at any time | C3, C4, C10 | G4, G6 |
| **D. Execution:** who may change what, and where cleanup runs | yes: a late close harms the process it runs in even if everything else is known | C5, C11, **3.1** | G5, G12 |

They are **separate problems that depend on each other in one direction**. B has no meaning without A, and C needs B to know what "after" means. D is independent of the order and limits the solutions of all. This is a classification (I), and replaces both "one missing contract" and our "two rules". It may again prove too coarse.

## 6. What decides the contract

### 6.1 Constraints that any contract meets

Listed without preference.

| Constraint | Consequence |
| --- | --- |
| Exec's open and close carry no holder | T1 |
| Any task may trigger an expunge, at any allocation | cleanup must be harmless in a foreign process, be left to the right one, or be forbidden there. Each has a cost: the right process may be gone |
| Startup code, `relbases.c` and libpthread are linked **into** programs and libraries | a duty placed there reaches only what is linked again. For the rest a safe default is needed |
| Commands share a process by design | the line between program and process must be drawn, not assumed |
| Sharing inside a program is relied upon | full separation is excluded (V9) |
| Kernel and disk parts can be of different age | a contract across both must survive a mixed system |
| Several CPUs | today's slot array may be written only by its own task |

### 6.2 Determining questions

These change the *form* of the contract. Their order follows from section 5.2.

1. **What is a program's state, and what is the process's?** Without this line, V1 cannot be tested. (A)
2. **Is a run something that the system knows?** Or does each library work it out? (B)
3. **May a resident library and its client share one base object, or only what is inside?** This decides whether C6 is needed at all, and how much of the current model is kept (T1). (A)
4. **Where may cleanup run, and what may it touch?** (D)
5. **What holds for binaries that declare nothing?** A contract that only new code follows needs a rule for the rest. (A, B)

Questions 3 and 5 depend on each other: the more is shared, the more an undeclared holder matters.

### 6.3 What can wait

These need an answer, but the contract keeps its form whichever is chosen:

- the way references are kept valid: withdraw, check, hold, or do not reuse;
- the size of an accepted loss after `Exit()`;
- reused slot numbers; the reused address; the nested errno, once question 1 is answered;
- emulated programs and programs linked with the relative libraries;
- frequency, and the qualification on several CPUs and other targets. These can wait for the *definition*, not for any *implementation*.

### 6.4 What we cannot yet formulate well

- **"On whose behalf"** a library acts: during a client's call, in a worker started by one client that serves all, in a callback, in a cache filled by the first client. A list of lifetimes does not capture it.
- **What a resident library needs from the CRT** when no client is calling. We have argued about it from examples. Without a survey we do not know whether the question concerns many libraries or few, nor which kinds of state.
- **What currently works *because* of the present behaviour.** All our cases were built to fail. Nobody has looked for programs or libraries that rely on finding a left-over base or on a shared directory. V9 rests on two upstream tests. This is a bias of the whole investigation.
- **How a contract is kept,** once written. The 2012 rule was lost because nothing guarded it.

## 7. How solid is the foundation?

| Part | Judgement |
| --- | --- |
| Inventory | solid for slots; incomplete for process state |
| Diagnosis | solid where it cites experiments. "One counter, one slot, three jobs" stands, joined by bundling (3.3) |
| Invariants | usable. V1 too broad (3.4). V3 follows from V1 and V2, and V10 is V1 with emphasis: fewer independent ones than the list suggests. **Missing:** a cleanup does not change the state of a process that is not its own |
| Propositions | the verdicts stand, five with corrections (section 4) |
| Conditions | properties to look for, not a list of necessary conditions. Four hold without further assumptions (C2, C3, C9, C11) |
| Gaps | well described, wrongly weighted |

**Limits of this review.** The same people wrote the foundation and this text, with the same source and the same experiments. It found four of its corrections by reading more code, which suggests that more reading may find more. Statements marked I in section 3 are predictions, above all those about the current directory.

**What it does not say.** It does not favour separate bases, restoration, or an identifier, and does not ask for new experiments. Two activities would inform the determining questions **without experiments**: a survey of what resident libraries use the CRT for, and a list of the state that the CRT promises to a program. Neither has been started; both are the project owner's decision.
