# First phase of the confrontation: results

Date: 2026-12-25. Six [compositions](compositions.md), mandatory guarantees only. Documents and source; **nothing was executed, so nothing here is *Red* or *Green***. No architecture is chosen or ranked, and staying in the investigation is no approval. [Protocol](evidence/confrontation-1/protocol.md), [scenarios](evidence/confrontation-1/package/SCENARIOS.md), [Codex](evidence/confrontation-1/results/codex/report.md), [Claude](evidence/confrontation-1/results/claude/report.md). The verdicts are frozen; what is said *about* them here is the author's reading.

> **Afterwards:** the owner kept AC2, decided N1 to N5, and did *not* accept the rule suggested in section 6. The [supplement](confrontation-supplement.md) judges the modified compositions. The text below stays as it was.

## Result

1. **The mandatory guarantees hardly separate the six.** Both evaluators give the same verdict in 126 of 149 cases: 100 *meets*, 26 *violates*. Of the 26, **24 have the same cause in all six** and come from the present system.
2. **Two present weaknesses, whatever composition is chosen:** a program may never end while one of its threads is blocked; a descriptor can be closed between look-up and use, and the operation then reaches another file. Read in the source, **not reproduced**.
3. **One contradiction belongs to a composition, for both evaluators:** in AC2 a library with one base for all clients cannot use its client's descriptor.
4. **The 23 differences** lie mostly in the definitions: they still have gaps in places that nobody had seen.
5. **None of the six drops out** by the criterion fixed beforehand. That says little about their worth: the scenarios of this phase test few of their characteristic prices.

## 1. Verdicts

Codex, then Claude: **m** meets, **V** violates, **i** insufficient. **Bold**: they differ. A dash: not judged (N1, N2). CS4 for AC5 only in the ordinary way of linking (N3).

| | Guarantee | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| CS1a.1 | outer program undisturbed, inner returns | mm | mm | mm | mm | mm | **mi** |
| CS1a.2 | the same after `Exit()` | mm | mm | mm | mm | mm | **mi** |
| CS1b.1 | next program clean, after return | mm | mm | mm | mm | mm | **mi** |
| CS1b.2 | the same after `Exit()` | mm | mm | mm | mm | mm | **mi** |
| CS2.1 | file complete, with waiting threads | VV | VV | VV | VV | VV | VV |
| CS2.2 | lock free, with waiting threads | VV | VV | VV | VV | VV | VV |
| CS2.3 | ends in bounded time | VV | VV | VV | VV | VV | VV |
| CS2.4 | unloading touches nobody's files | **im** | **im** | **im** | **im** | **im** | **im** |
| CS3.1 | own memory comes back | mm | mm | mm | mm | mm | **mi** |
| CS3.2 | also after `exit()` inside `qsort()` | mm | mm | mm | mm | mm | mm |
| CS3.3 | a stateless library prolongs nothing | mm | mm | mm | mm | mm | mm |
| CS4.1 | memory between threads | mm | **mi** | mm | mm | mm | mm |
| CS4.2 | streams between threads | mm | **mi** | mm | mm | mm | mm |
| CS4.3 | simultaneous allocation | mm | mm | mm | mm | mm | mm |
| CS5.1 | library uses the client's descriptor | **Vm** | VV | mm | mm | **Vm** | **Vm** |
| CS5.2 | the same with descriptor 1 | **Vm** | VV | mm | mm | **Vm** | **Vm** |
| CS5.3 | errno reaches the caller | mm | mm | mm | mm | mm | mm |
| CS6.1 | threads and descriptors at once | VV | VV | VV | VV | VV | VV |
| CS6.2 | wrong `close()` harms no other program | mm | mm | mm | mm | mm | mm |
| CS7.1 to .4 | `vfork()`, `exec()` | mm | - | mm | mm | mm | mm |
| CS8.1 | detached program works to its end | **mV** | mm | **mV** | - | mm | mm |
| CS8.2 | others undisturbed | **mV** | mm | **mV** | - | mm | mm |
| CS8.3 | its state ends with it | mm | mm | mm | - | mm | mm |

These are not 149 independent results. AC1, AC4 and AC6 are one family, AC3 shares AC1's run, and equal mechanisms give equal verdicts. The number of different *findings* is about ten.

## 2. Contradictions with mandatory guarantees

### In all six, from the present system

| | Mechanism | Evidence |
| --- | --- | --- |
| **The end waits for a blocked thread** (CS2.1 to .3) | after `main()` the program's exit code asks each pthread to cancel and waits without limit. A thread waiting for a packet of DOS, or for a mutex that nobody releases, never notices | read: `pthread.c`, `__pthread_Exit_Func()`; `waitpkt.c`; `pthread_mutex_lock.c`. Waiting on a *condition* is handled and has an AROS test |
| **A descriptor is not held while in use** (CS6.1) | `dup()` looks a number up and copies the pointer later. If another thread closes and opens in between, the memory may belong to another file | read: `__fdesc.c`, `dup2.c`, `close.c` |

- The two evaluators found the first by different witnesses: Codex a mutex that the main thread holds, Claude a pipe. Both lead to the same loop.
- **They do not depend on whose the state is.** So no answer to the question of ownership repairs them, and they need not wait for one. They are recorded, not opened as new fronts.
- CS2.1 and CS2.2 repeat CS2.3: **a fault of the scenario, mine.** I had put the waiting threads into all four questions. Both evaluators say in their reasons that files and locks would be settled if the threads ended. That is a *conditional* foundation, no verdict.

### In one composition

**AC2 at CS5:** the library has only its own door; the client's number is unknown there, and with number 1 the output is lost without an error. The definition names this as its limit. Two things belong to it:

- *Extension:* a door in the library's interface, or a base for each client. AC2 names the second as an adaptation, so for it this is a **demand on the libraries**, not a missing mechanism. The scenario fixes the kind of library and is loaded against AC2 in this point (Claude).
- *Cost:* about half of the examined modules have one base for all. Changing that is close to the conversion to a base for each opener that the project does not pursue.

AC2's verdict stays *violates*. An AC2 with the extension would have to be confronted as such.

## 3. The 23 differences

| | Cases | Origin | What it shows |
| --- | --- | --- | --- |
| **AC6: marks between programs** (CS1, CS3.1) | 5 | **definition** | nobody says what happens to a task's marks when a program begins or ends, for example after `exit()` out of a client's function. One gap, five cells. Codex did not notice it |
| **AC1, AC3: streams of a detached program** (CS8.1, .2) | 4 | **definition** | the run begins in the Shell's process, and the text gives it "the current handles of its process". Whose, after the split? Codex assumed the second process's, Claude read it literally. `detach.c` does open handles of its own, but the definition does not say that the run takes them |
| **AC2: a base for each thread** (CS4.1, .2) | 2 | **definition** | the text says that threads use the program's door, not how. **I had held the same question open for AC5 (N3) and not for AC2:** unequal treatment, against R7 |
| **Private mode and the client's number** (CS5, AC1, AC5, AC6) | 6 | **rules** | a library *can* use its private mode for a client's descriptor and then fails. Codex: a violation in one admitted configuration is a violation (R2). Claude: the library can avoid it, so it is a limit. R2 and D2 do not say whether a configuration belongs to the scope if a library only gets there by its own choice |
| **Unloading** (CS2.4) | 6 | **definition and contract** | Claude judged a library that is linked again; Codex asks what holds for old `FILE` pointers kept in one that is not. The definition does not say for which case it claims the property |

On the third and fourth line I see a relevant difference between AC2 and the others: a library with one base is in the failing case *without any choice*. But this is my reading, and the rule should be decided and not assumed.

### Agreement that is worth less than it looks

- **CS7, twenty cells *meets*.** They rest on "the C library hands the inherited values to the new party". I wrote that sentence *after* the second reading. How the values pass `RunCommand()` is not said; Claude noted this and accepted the sentence. By R8 these cells are thin.
- **CS6.2:** for files. For a number that is another program's *socket* both leave it open.
- Both are readers of one text by one author. Agreement shows that the judgement can be repeated, not that it is right.

## 4. The compositions

What is founded holds for the definition on paper. *Extension* is what would be added; it brings no merit to the composition as defined.

| | Founded positively | Contradictions of its own | Follows from its mechanism | Undetermined |
| --- | --- | --- | --- | --- |
| **AC1** | separation of nested and successive programs, also after `Exit()`, since the starter always gets control; exchange between threads in both ways of linking; client's objects | none agreed; private mode (Codex), detach (Claude) | needs dos.library; "for myself" cuts off the client's objects | streams after detaching |
| **AC2** | separation without anything outside the C libraries; detach | **CS5.1, .2** | after `Exit()` memory, files and locks stay until the process ends; every library that works for clients must be changed | N1; threads with a base of their own |
| **AC3** | as AC1; a library's memory does not hold the program's own; client's descriptor also for a library that keeps memory | none agreed; detach (Claude) | pairs add up while a library stays (not tested here) | as AC1 |
| **AC4** | as AC1; files and memory have separate ends | none found; **detach not judged** | a permanent part keeps all memory; a process for late files | N2 |
| **AC5** | separation by restored slots; detach, since it begins after the split; a library that stays holds only an empty base | none agreed; private base (Codex) | order of closing in the start code must change; a private base cuts off the client's objects | N3 |
| **AC6** | client's objects in ordinary functions; loading and unloading; detach | none agreed; "keeps" (Codex) | functions that do both must be divided | marks between programs; policy at the end |

**One finding across them:** in AC1, AC2, AC5 and AC6 *acting for oneself* and *using what the client passed* exclude each other, since one switch sets both. AC3 and AC4 do not have this, because they move only the *object* or its memory and leave the caller's table in place. Neither evaluator says it in this form; it follows from their reasons at CS5 (**author's inference**). Whether it matters depends on how often libraries need both at once.

## 5. Who goes on

The criterion was fixed before: in question is only what violates a guarantee under *every* answer that its definition admits, apart from weaknesses that all six share.

- **AC1, AC3, AC4, AC5, AC6:** not in question.
- **AC2: in question** at CS5 as defined. It *can* stay with the extension named above, recorded as violation and cost. **I suggest keeping it:** it is the only one that needs nothing outside the C libraries, and the second phase tests the kind of library it is made for. The decision is the owner's.

No order among them. That five are not in question is no positive result: this phase could hardly have shown otherwise.

## 6. Open for the owner

**Definitions.** Answers that would add something, with the author's suggestion:

| | Missing | Suggestion |
| --- | --- | --- |
| **N1** AC2 | how one task becomes the `vfork()` child | the C library directs the calls of *this task* to the child's door for the time; record that the task then plays a part, against AC2's idea |
| **N1b** all | how inherited values pass the start of the new program | `exec()` leaves them where the new program's C library looks first: with the process |
| **N2** AC4 | how detaching is known | `detach.c` states it, as in AC1; record that this is a statement in a composition meant to observe |
| **N3** AC5, **AC2** | how a thread's opening is told from a library's | the thread library marks it |
| **N4** AC6 | marks between programs | set aside and given back with the slots |
| **N5** AC1, AC3, later AC4 | streams of a detached program | the run takes the second process's handles at the split |

**Rule.** Does a configuration count that a library reaches only by choosing its private mode for a client's object? Suggestion: it is a *limit* if the definition gives the library another way within the same function, and a violation if not. By this AC1 would have a limit, AC6 would not have another way, and AC5 has one through the shared base.

**Scenarios.** CS2 without waiting threads for files and locks; CS2.4 separately for libraries linked again and not.

## 7. What only a running system can answer

Listed, not planned:

1. Does a program end while a thread waits in `read()` on its own pipe, or on a mutex held by the main thread? Decisive for QA-036, independent of any composition.
2. Can the gap between look-up and use be hit, with one CPU and with several?
3. Does every way of starting a program pass `RunCommand()` or process creation? AC1, AC3 and AC4 stand on it.
4. Can a cleanup function always run after `Exit()`, with its code still loaded? AC5 and AC6 stand on it.
5. In which order does a linked program close its C libraries?
6. What do headers, records, marks and pairs cost?

The first two could become tests of the executable suite at once. They ask nothing of the open contract.

## 8. The method

- **Course before verdict worked:** at each difference it can be seen whether it lies in the text or in the rule.
- **M1 did not hold fully.** After two reviews the evaluators found four further gaps (N1b, N4, N5, and N3 for AC2). A definition on paper is probably never complete; the gaps get smaller, not fewer.
- **R7 found my unequal treatment** of AC2 and AC5. **R8** kept seven judgements from being made on assumed answers.
- **One verdict for each cell hides** that the ordinary case is fulfilled when a rare way out is open. Both evaluators ask for a division.
- **My expectations** agreed with Codex in 124 and with Claude in 125 of 149 cells. I had foreseen both weaknesses of the present system, AC2 at CS5 and that little would be separated. I had *not* foreseen the marks, the detached streams, threads in AC2, or that CS2 was badly built. An author who foresees most results has also written the text that leads to them.
- **Independence:** the Claude evaluator was shown project instructions, commit titles and one message of the owner by its environment, without verdicts, and says that it did not use them. The Codex evaluator is the same model as the reviewer. 21 of 21 catalogue entries used are ours.

**No integral qualification.** Not covered: other mandatory entries (among them QA-001, 004, 009, 013, 025, 029 to 031, 064), groups of modules that share state, hosted programs, m68k, and everything postponed.
