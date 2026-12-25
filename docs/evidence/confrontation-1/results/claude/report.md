# Report on the first phase, one evaluator

149 verdicts, read only; nothing was built or run. The courses were finished before the first verdict and not changed afterwards.

## 1. The compositions, one by one

In every composition, for reasons that lie before or beneath it: CS2.1 to CS2.3 (the program's exit code waits without limit for a thread in `read()`) and CS6.1 (nothing holds a descriptor between look-up and operation). They say nothing about the composition and are not repeated below.

**AC1 Record**
- *Contradiction:* a detached program's run begins in the Shell's process, so its streams 0 to 2 are on the Shell's handles and nobody named replaces them (CS8.1, CS8.2).
- *Founded:* the starter gets control after return and `Exit()`, so end and putting back do not depend on the program (CS1a, CS1b, CS3). The party is found through the task, not the base, so the way of linking plays no part (CS4); a client's number and errno are reached (CS5).
- *Limits:* a client's number is not found inside "for myself".
- *Undetermined:* how the C library reaches the record that `RunCommand()` creates, to hand over what `exec()` inherits.

**AC2 Doors**
- *Contradiction:* a library with one base for all clients cannot use its client's descriptor; with number 1 the output is lost without an error (CS5.1, CS5.2).
- *Founded:* separation of outer and inner program, of successive programs, and of the library from both, without anything outside the C library (CS1, CS2.4, CS3, CS8). One errno cell for each thread (CS5.3).
- *Limits:* after `Exit()` memory, files and locks stay until the process ends. The value of errno after a nested `Exit()` is the inner program's.
- *Undetermined:* whether a thread that opens the C library itself gets the program's door (CS4.1, CS4.2). CS7 not judged (N1).

**AC3 Pairs**
- *Contradiction:* as AC1 for the detached program (CS8.1, CS8.2), because the run is AC1's.
- *Founded:* as AC1 for run, files and errno. Memory of the program's own code is never a pair's, so a silent library prolongs nothing (CS3.3).
- *Limits:* pair memory outlives the program (CS8.3); no text settles whether that is "its state".
- *Undetermined:* how the base of a program's thread is told from a module's. The results in CS4 are the same either way.

**AC4 Members**
- *Contradictions:* none beyond the common ones in what was judged.
- *Founded:* two ends keep files and memory apart (CS2.4, CS3); threads are members by their entry address (CS4).
- *Limits:* code taken from the Shell without a process keeps memory for ever; a library's own worker does not find a client's number.
- *Undetermined:* which run is meant while a task is a member of two (nested program). I took it from "while it does". CS8 not judged (N2).

**AC5 Split**
- *Contradictions:* none beyond the common ones in what was judged.
- *Founded:* saved and emptied slots separate nested and successive programs (CS1); state apart from the base lets a library hold an empty base without holding the client's state (CS2.4, CS3.3); the detached program begins after the split (CS8).
- *Limits:* depends on a changed closing order. A library with a private base does not find a client's number there. C calls in a library's exit code act for the program that happens to unload it.
- *Undetermined:* N3; a library on a task without a running program.

**AC6 Boundary**
- *Contradictions:* none beyond the common ones in what was judged.
- *Founded:* loading and unloading are the library's phases (CS2.4); passing the caller's party on reaches descriptor and errno (CS5); the C libraries carry no marks, so `exit()` out of `qsort()` leaves none (CS3.2).
- *Limits:* a function that keeps something and also works on the client's number has to be divided.
- *Undetermined:* what happens to marks that are on a task when a program begins, ends, or becomes a `vfork()` child. CS1a.1, CS1a.2, CS1b.1, CS1b.2 and CS3.1 are *insufficient* for this one reason; they are one finding, not five.

## 2. Costs and adaptations that the scenarios brought out

- Bounded end (CS2.3), for all: blocking reads and mutex waits that can be ended, or code that stays loaded while a thread is blocked. This is work in the thread library and DOS, in none of the definitions.
- Holding a descriptor during an operation (CS6.1), for all: one count for each operation, and every caller of the look-up.
- AC1, AC3: a rule for streams 0 to 2 of a program that goes on, in `detach.c` or in the statement.
- AC2: a library that works on descriptors needs a base for each client, or a door in its interface, plus naming it at each place.
- AC4: memory of a run waits for its last part; a process for closing late files.
- AC5: the program's closing order; a private and a shared base side by side in libraries that do both.
- AC6: a rule for marks at the borders of programs; divided functions.
- AC1, AC3 to AC6: libraries linked again for `stdin`, `stdout`, `stderr` by name. The scenarios never test this, as CS5.2 speaks of descriptor 1.

## 3. Faults of the definitions, the scenarios and the rules

**Definitions**
1. *Streams 0 to 2 of a detached program* (AC1, AC3; probably AC4 once N2 is answered). The common start content says "current handles of its process" at the beginning; for AC1 that process is the Shell's. The limit passes the duty to the "parts that go on", but `detach.c` is only said to make the statement. If the author meant the second process's handles, the text has to say so, and the verdicts on CS8.1 and CS8.2 change.
2. *Marks* (AC6). Whether they belong to the slot service is not said. Row 5 also gives a new task its creator's party as lowest mark, and row 6 a run from the program's first code; which wins is open. Read literally, a Shell that a C program started would carry that program's party into everything it runs. I took row 6 as deciding and did not count this against AC6 outside CS1 and CS3.1.
3. *AC2 and a base for each thread.* Row 5 says the threads use the program's door, the idea says every opening is a party. This is the question held open for AC5 as N3; only AC5 was exempted.
4. *Inheritance at `exec()`.* The text says that the C library hands the values over, not how they pass `RunCommand()`, which gives a new record or empty slots. The second half of N1 is the same question; it was held open for AC2 only. I accepted the common sentence as an answer for the other five.
5. "Return ... closed at the latest at the event" presupposes that the event comes. No definition says what holds if the exit code never gives control back.
6. Descriptors above 2 that are another program's sockets: the common text says that the socket subsystem closes them, but not whether for anybody.

**Scenarios**
1. *CS2 is loaded, evenly against all.* It puts a thread in `read()` on an empty pipe into the situation of all four expectations, while QA-005, 006 and 012 have no threads. So 2.1 and 2.2 repeat 2.3 and hide what the compositions do with files and locks. I judged as written and noted in each reason that both would be fulfilled if the threads could be ended. Another evaluator can rightly separate them; the difference is one of scope, not of analysis.
2. *CS5 is loaded against AC2:* "one base for all clients" is the one kind of library that AC2 names as its limit. The kind exists and is in use, so the verdict stands, but libraries with a base for each client were not tested, where the other five have their own limits.
3. *CS8 touches the question of when a run begins* and so falls only on compositions whose run begins outside the C code.
4. *CS1a and CS3 favour what the starter notices;* limits of AC1, AC3 and AC4 (caches lost with a client, memory that adds up in pairs, permanent parts) have no scenario here. CS3 says "memory that its own code allocated", which leaves out the main limit of AC3.
5. CS1a.1 names the *address* of errno, not its value. That matters for AC2 after `Exit()`.
6. CS6.2 says "file"; sockets stay open.
7. The two forms of detaching differ (`Detach()` called by the program, or automatically). "At once" fits the automatic one. With the other, `detach.c` closes handles that the C library has already taken; present behaviour, outside the scenario as I read it.

**Rules**
- One field for the verdict, but rule 2a wants a verdict for each part. *Insufficient* because of a rare way out hides that the ordinary case is fulfilled (AC6 in CS1, AC2 in CS4). The reasons say so.
- "Judge the settled part, list the other" and "if one part cannot be judged, *insufficient*" pull apart. I used the first where the *scope* was open (sockets) and the second where the *definition* was silent on a case in scope.

## 4. What only a running system could show

- Whether a handler of the pipe reacts to a break signal in some configuration, and how long an end really takes.
- How often the gap in CS6.1 is hit, on one processor and on several.
- Whether every start passes `RunCommand()` or process creation.
- Whether the cleanup function of AC5 and AC6 can always run after `Exit()`, with the C libraries still loaded.
- What use of the Shell's handle after its end does: nothing visible, lost output, or damage.
- Order of closing in linked programs; cost of marks, records and headers; growth "after a warm-up".
- What the socket subsystem does with a number of another program (its source is not in the material).

## 5. What was not examined, and what I trust least

*Not examined:* m68k start code and assembler; `stdcio` in detail; `popen()` and `system()`; the sources of `usergroup` and `z` beyond a look; the Shell's own code, which is not in the folder. That a Shell closes its output handle at its end is therefore an assumption in the witness of CS8.1; the use from two tasks in CS8.2 does not need it.

*Trusted least:*
1. CS8.1 and CS8.2 for AC1 and AC3. They rest on a literal reading of the start content. *Insufficient* would be defensible.
2. CS3.1 for AC6. *Insufficient* only for the sake of equal treatment with CS1; the ordinary case is fulfilled.
3. CS4.1 and CS4.2 for AC2. Row 5 can be read as an answer.
4. CS2.1 and CS2.2, because of the scope described above.
5. CS7.3 for AC6. If `vfork()` is called in a pthread, the same silence about marks applies as in CS1. I left it out because the scenario names a process and not, as CS5 does, a pthread; who includes it arrives at *insufficient*.
6. CS1a for AC4, because membership of two runs is only implied.

**What I saw besides the folder.** My environment showed me, without my asking: the project's working agreement and global user instructions; the branch state with five commit titles about the review of these compositions ("95 findings", "31 findings answered", "three points left to the owner"); and a message of the owner that approves this phase and mentions the split of CS1 in two, the policies at the end, R8, and equal treatment of limits around stderr. No verdict on any composition was among them. I did not use them and opened no file outside the folder. I belong to the same family of models as other participants may; agreement between us is weak evidence. The scripts that wrote the JSON files are in `helpers/`.
