# Report

74 judgements: 61 *meets*, 13 *violates*. Several verdicts share one cause. Courses were finished first and not changed afterwards.

## 1. The modified compositions

**AC1′.** *Founded:* files and locks at the end; unloading of a library linked again; passing of descriptors; `vfork()`/`exec()`; detaching. The starter sees both ends and both records, so inheritance and closing happen before the first instruction of a new program, with or without C.
*Violation:* CS2U.N. An old library never becomes a party of its own. A descriptor that it opened while being loaded ends with the first client, its number is given out again, and the library's own cleanup, run on another program's task, closes that program's file.
*Undetermined:* which record the child's own process carries.

**AC2′.** *Founded:* files at the end; threads with a base of their own (N3); the `vfork()` child (N1), except as below.
*Violations:* CS5.1 and CS5.2: a library with one base for all clients cannot use a client's descriptor. For descriptor 1 this is silent; the data goes to `NIL:`. CS2U.N: the door of an old library gets the loading program's output handle and is written out when the library is unloaded, after the Shell closed the handle. CS7.3: see AC5′.
*Undetermined:* what a door closed by the C library means for the old start code, which closes it again.

**AC3′.** *Founded:* as AC1′. Numbers are safe with old libraries too, because loading and unloading are known by notice.
*Violation, low confidence:* CS2U.N, only for an old library that keeps a `FILE` opened during a client's call.
*Undetermined:* as AC1′; whether a pair's memory is part of the state of a detached program.

**AC4′.** *Founded:* as AC1′, and here the text names the party of the child's process. N2 gives detaching a founded course.
*Violation:* CS2U.N, as AC1′.

**AC5′.** *Founded:* files at the end, also where the start code closes nothing; threads with a base of their own; descriptors through the shared base, also from a pthread.
*Violations:* CS2U.N as AC1′. CS7.3: if the new program opens no C library, the old party lasts until that program has ended, and with it the close-on-exec descriptors. A pipe whose write end is among them does not end; parent and child can wait for each other.

**AC6′.** *Founded:* nested and successive programs, also after `Exit()`; memory over many programs. N4 closes the way by which a mark could outlive a run.
*Violations:* CS2U.N as AC1′. CS7.3 as AC5′. CS5.1 and CS5.2: a function that works on the client's descriptor *and* keeps something in the library does not find the descriptor, or, for number 1, writes to `NIL:`.
*Undetermined:* programs without the changed first code and without a marked entry have no number; a pthread that calls `vfork()`.

**What counts once.** CS2U.N of AC1′, AC4′, AC5′ and AC6′ is one weakness: the library is not recognised as a party, and numbers are given out again. CS7.3 of AC2′, AC5′ and AC6′ is one limit of N1b. CS5.1 and CS5.2 are one weakness in each composition. AC1′, AC3′ and AC4′ share the record, so their equal results are not independent.

## 2. Character, and disturbance elsewhere

| | |
| --- | --- |
| **N1 in AC2′** | Changes the character for a time, as the modification says: the door in the call no longer tells alone who is meant. Code that keeps the program's door and is called by the child on this task reaches the child's door, and the same code on another task the program's |
| **N1b in AC1′, AC3′, AC4′** | Fits: the starter already sees both records. dos.library gets one more dependence on the C library, at a moment when the new program has not begun |
| **N1b in AC2′** | The process becomes a carrier of knowledge, which the original excluded. The C library closes the program's door, though its keeper is the start code (AC2/6) |
| **N1b in AC5′, AC6′** | "The old party ends when the new program has begun" replaces the original "before the new program runs". For programs without C this is the violation in CS7.3. A regression against the present `vfork()` path, where `__exec_do_pretend_child()` closes close-on-exec descriptors before the hand-over. Also: a program without C that starts another by `RunCommand()` leaves the further slot to that one, which then takes over what was meant for its caller |
| **N2 in AC4′** | Changes the character for detached programs: AC4 is told here, not observing. The rest of the observation is untouched |
| **N3 in AC2′** | Weakens the central sentence "a party is an opening": the thread's opening is none. In line with AC2/5 |
| **N3 in AC5′** | Fits "memory by opener" only with the addition that the *module* that made the thread decides |
| **N4 in AC6′** | Keeps the character. "The run goes before the lowest mark that a new task receives" is clear for a program started in a process, not for a pthread that becomes a `vfork()` child |
| **N5** | Moves part of the start content from the starter to the first opening of a C library, for every run. |

## 3. New findings

*Founded violation*

1. AC2′, AC5′, AC6′: close-on-exec descriptors survive `exec()` of a program without C (CS7.3). Origin: modification N1b.
2. AC1′, AC4′, AC5′, AC6′: the cleanup of an old library closes another program's file by a number given out again (CS2U.N). AC5′ has the same course for a library linked again that has files but no private base; whether that library counts as "linked again as asked" is undetermined.
3. AC2′: the door of an old library writes through a handle that the Shell has closed (CS2U.N).
4. AC3′, low confidence: an old library's kept `FILE` pointer after its client's end (CS2U.N). The four in finding 2 have it as well.

*Insufficient evidence*

5. AC1′, AC3′, AC5′, AC6′: which party the child's own process carries. If it received the creator's before the change to the child, `exec()` there would mark the parent's. The common table settles the wanted result, not the way.
6. AC1′, AC3′, AC4′: descriptors duplicated from 0 to 2 before `Detach()`. If N5 replaces the table entries, the duplicate leads to a handle that `detach.c` then closes; if it changes the open file, it does not.
7. AC2′, AC5′: with a base for each thread, `relbases.c` makes a second opening on the thread at its first C call. N3 speaks only of the thread library's opening.
8. AC6′: whether the lowest mark of a pthread leads to the child's number while it is a `vfork()` child. If not, the child's `close()` acts on the parent's table.
9. AC6′: the number of a program without the changed first code that never makes a marked entry.
10. AC2′: calls through, and second closing of, the program's door after `exec()` without `vfork()`.
11. All but AC2′: what the fields for `stdin`, `stdout`, `stderr` in an old library's base hold after the client's end.

*Scope undetermined*

12. `exec()` of a program that detaches. AC2′: the second process has no note and takes nothing over. AC5′, AC6′: a copy of the slot, while the first process may already have ended the old number. AC1′, AC3′, AC4′: precedence of N1b and N5 for 0 to 2.
13. Destructors (`DTORS`, `FINI_ARRAY`) of the old program run after `_Exit()` when `exec()` comes back. The same in all six; the way is present behaviour. Are they "exit functions"?
14. AC2′: after `Exit()`, the program's door is closed at the end of the process and written through handles that may be closed by then. QA-012 speaks of unloading only.
15. A relinked library that silently keeps a stream opened in a client's call (all but AC2′).

## 4. Faults of the texts

- **Contradiction:** the original says that what ends at `exec()` ends "before the new program runs"; N1b says only after it has begun, for programs without C only after they have ended. The modification goes first, but does not say that it withdraws this sentence.
- **N1b, AC5′ and AC6′:** nothing is said about clearing the further slot when `RunCommand()` returns -1.
- **N5** is written under a title about detached programs, its first sentence speaks of every record.
- **N3** leaves out `relbases.c`'s own opening, though the scenario is about programs linked with it.
- **AC1/5:** "New processes receive their creator's record" has no exception for `vfork()`; AC4/5 has one.
- **CS2U:** "linked again *as the definition asks*" does not say whether source adaptations are included. I took them as included for R and excluded for N. This favours R.
- **CS5** does not say whether the function that uses the descriptor may also keep something. AC6′ depends on it.
- **CS7** mentions neither close-on-exec nor programs without C, on which CS7.3 turns.
- **Loaded scenarios:** CS5 fixes "one base for all clients", which decides AC2′ beforehand. CS2U.N rewards a composition that states less support, since only stated support can violate. CS2F and CS4T leave out what is hard for the policies at the end.
- **Rules:** "expressly unsupported" needs a ground outside the composition, but legitimate use of a composition's own statements ("for myself", private base, "keeps") can only be read from the composition. I used the contract's condition 2: code inside such a statement does not act for the client. For AC6′ this does not help, since the whole function is covered.

## 5. Not examined, and least trusted

Nothing was built or run. Not examined: SMP, m68k, sockets as descriptors, lack of memory, wide-character streams, costs, and whether programs in use combine close-on-exec with programs without C.

Read in the source: `vfork()`, `exec()`, descriptors, `RunCommand()`, `Exit()`, process creation, `detach.c`, `relbases.c`, the thread hook, `malloc()`, closing of `stdcio`.

Least trusted: CS2U.N of AC3′ (needs reuse of memory); CS5.1 and CS5.2 of AC6′ (rest on counting a function that does both as in scope); CS7.1 and CS7.3 of AC1′ and AC3′ (finding 5); CS4T of AC2′ (finding 7); CS8.1 (finding 6).

**Seen outside the folder.** My environment showed me, unasked: project instructions of the repository; its last commit titles (one says that mandatory guarantees separate the six compositions little, and mentions two weaknesses of the present system); and two messages of the owner about this supplement. These say that another way inside the same function does not turn a violation into a limitation, that CS2 is corrected, that some CS7 verdicts were thought weakly founded, and that new findings are to be classed. I took no verdict from them, but I had read them before judging, so I am not a blind evaluator. The first of these rules is also in `INSTRUCTIONS.md`, from where I applied it.
