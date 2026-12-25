# Report: AC1′ to AC6′ under CV1 to CV4

All judgements are **read only**: definitions, and source of model A for facts. Nothing was built or run. "Silent" means that L's source is unchanged and L is linked again. No order, total or recommendation is intended.

## 1. The compositions

**AC1′ Record**
- *Without a word:* what a library creates while loading stays; a client's results are released correctly and come back at its end; stderr, umask and a passed descriptor are the client's; exit functions never run after their code is gone.
- *With adaptation:* own table, own file, own voice ("for myself"); a process that goes on.
- *Not at all:* a driver without a process, since the statement names a process; a client's function on a library's worker; a warning that a kept client number is void.
- *Commitments:* a record for every program, dos.library knowing runs, "for myself" around every *use* of a kept number and not only around the opening.

**AC2′ Doors**
- *Without a word:* a library's own memory, file, number and stream stay, and cannot reach another program's file; a client's function on any worker acts for its program.
- *With adaptation:* everything that concerns a client's object: its string, its descriptor, its stderr, its umask. For a library with one base for all, the adaptation includes building it with a base for each client.
- *Not at all:* an object made through an opening that the library itself closes, unless the client's door is named.
- *Commitments:* silent files stay open and locked until unloading; forgotten results add up; calls after the end are undefined, not errors.

**AC3′ Pairs**
- *Without a word:* both the library's table and the client's string survive, also with a base for each client and with an opening for each use.
- *With adaptation:* timely return of a result; own file through a stream; a process that goes on.
- *Not at all:* speaking as itself; own file by *number* (no way is defined); driver without a process; callbacks on workers.
- *Commitments:* memory that grows with each forgetting client until unloading; everything of AC1's record; thin bases.

**AC4′ Members**
- *Without a word:* as AC1 for results and speaking; in addition memory stays for processes and kept code that go on.
- *With adaptation:* own table; own file through a stream.
- *Not at all:* speaking as itself; streams of a driver; own file by number; callbacks on workers.
- *Commitments:* a permanent part keeps the whole memory of its run; a notice for every task; a process for late closing.

**AC5′ Split**
- *Without a word:* a library's memory from `malloc()` stays while its opening does; strings are released correctly; speaking and descriptors follow the client; a client's function on a foreign worker allocates correctly.
- *With adaptation:* own files and settings (private base); memory of a program that stays, with or without a process.
- *Not at all:* a statement for a single block, so forgotten results cannot be made timely; keeping what `getline()`, `realpath()` and `getcwd()` returned; objects of an opening that is closed again.
- *Commitments:* the author must know which function belongs to which half; the end waits for a running file operation.

**AC6′ Boundary**
- *Without a word:* as AC1; loading belongs to the library.
- *With adaptation:* own table and file ("keeps"), own voice ("speaks for itself"); a process that goes on.
- *Not at all:* a driver without a process; callbacks on workers; a function that does both, until it is divided.
- *Commitments:* marks in all libraries that use C; the policy for running calls at the end is still postponed.

AC1′, AC3′, AC4′ and AC6′ share much. Their equal results in CS12.1 to CS12.7, together with AC5′, rest on **one** mechanism: files and settings follow the running party. Under R7 it counts once.

## 2. The variants

**CV1 (timely, as client, by statement).** Obtains: a client's forgotten memory returns in AC1′, AC4′, AC6′ without a word; messages reach the client. Gives up: a library's silent table goes in just these compositions, which CV1 admits. In AC2′, AC3′, AC5′ results stay; AC2′ and AC3′ offer a statement, AC5′ none.

**CV2 (retained).** Obtains: silent tables stay in AC2′ and AC3′, and in AC5′ for `malloc()`; with an opening for each use (CS15.2) only in AC3′. Gives up: timeliness, just there. In AC1′, AC4′, AC6′ the author must state ownership; under this variant that line *compensates*.

**CV3 (seen to go on).** Obtains: only AC4′ provides it silently; it is the composition's own idea. The others need a statement, which AC1′, AC3′ and AC6′ do not have for a driver without a process. Gives up: a bound on memory of permanent parts.

**CV4 (retained, as itself).** Obtains: predictable library files; provided silently by AC2′ only. Gives up: silent work *for* a client no longer follows its umask and stderr; with a start content of `NIL:`, a library's error message reaches nobody. AC1′, AC5′, AC6′ offer a word for speaking as itself; AC3′ and AC4′ offer none.

**Conflicts**
- *Timely* and *retained* for a silent call: CS11 shows both sides in one function. Every silent result here serves one side. This is the logical limit named in VARIANTS, not a finding on a composition.
- *As client* and *as itself*: the same, for speaking.
- *As itself* and passed objects do not conflict in the demand, but they do in AC2′: the one door that speaks for the library is also the one in which the client's descriptor is unknown.
- *Seen to go on* and *timely*: a permanent part suspends timeliness for its whole run (CS14).

CS10.1, 12.3, 12.4, 12.6, 12.7, 13.1, 13.4, 13.5, 15.1, 16 and 17.1 come out the same in every variant. They say something about the compositions as defined, not about a variant.

## 3. CS12

- **Property.** In five compositions a silently opened file is the client's; in AC2′ it is the library's. This alone decides CS12.5.
- **Permission.** No composition lets the system see whether L uses a number for B or for itself. In AC2′ the module says it by the door; elsewhere it follows from the moment.
- **Validity.** In none does the holder of a reference learn that it is void. Accounts and records have numbers that are never used again; descriptors have not.
- **Context of resolution.** A number is resolved by the running party (five) or by the door (AC2′). A stream names its own table, so with an adaptation a stream works where a number does not (AC3′, AC4′).

**Whose weakness?** Three parts:

1. *Descriptor numbers as such:* a small number is reused and carries no trace of its first meaning. That holds in POSIX inside one program too, and the system-wide register does not change it: it prevents double use at one time, not reuse later.
2. *The compositions:* that L's *own* number becomes void without L's act is a consequence of attribution to the client's run. In AC2′ it does not arise. The harm in CS12.3 needs both parts.
3. *Neither:* whether a library may keep a *client's* number (CS12.7) is a missing decision.

CS12.4 is not about numbers. It is an ordinary pointer to reclaimed memory, and the harm needs the place to be given out again.

**My view of the scope.** CS12.3 and CS12.4: settled, since L uses what it opened and never closed, no text outside the compositions makes that illegitimate, and isolation of other programs is owed in every supported context. CS12.6: the use is settled, the keeping is not. CS12.7: undetermined. A reader who ties QA-081 to threads acting at once would write *scope undetermined* for CS12.3 and CS12.4 also.

## 4. CS14

| | Permanent process of A, silent | Worker of L, started in A's call | Grows with |
| --- | --- | --- | --- |
| AC1′ | the ended record; the whole account if the process waits inside a C function | the same, since it carries A's record | programs that leave a part |
| AC2′ | nothing; its calls are undefined | nothing of A | programs with a keeper that never closes, or ended by `Exit()` |
| AC3′ | as AC1′ | as AC1′; pairs besides | the same, and forgotten results of every client |
| AC4′ | all memory and settings of the run, for ever | nothing of A: it is the library's | whole memory of each program with a permanent part |
| AC5′ | the empty base; a *thread* keeps the account | the empty base; L's account | programs that say they stay, or leave a thread |
| AC6′ | postponed: end waits, memory left, or undefined | the same | depends on that answer |

With a statement, AC1′, AC3′ and AC6′ keep the whole run, files and locks included; AC5′ keeps the memory only.

In AC1′ what is kept depends on *where* the process waits at the moment of the end, which its author can hardly control.

## 5. Reasoning, or a running system?

**By reasoning alone:** attribution and end (CS9, 10, 11, 15), whose settings apply (12.1, 12.2), in which table a number is looked up (12.3, 12.6, 12.7), the party of a worker (CS16), the two orders in CS17.1.

**Only a running system:** whether the start code of every library sets its party before the first constructor; whether slots, marks and records survive `Exit()`, `longjmp()` and stack changes; how often a reclaimed place is given to another program's stream; whether unloading can call exit functions where switching is forbidden; the cost of accounts, marks and one more step; whether every program passes through one of the two ways of starting.

**Source outside this folder:** what the socket subsystem does with a socket number used on behalf of another party.

## 6. Faults of definitions, scenarios, variants, rules

**Definitions**
- AC1′, AC3′, AC6′: the adaptations name "drivers that stay", but the statement can name only a process.
- AC3′, AC4′: a file kept by the library is defined as an object; how its *number* is resolved afterwards, and whether it stays reserved, is not.
- AC2′: one door for a library, or one for each of its bases? Section 2 and AC2/6 read differently. Who may be a keeper is not said.
- AC3′: which record a process created during loading carries.
- AC6′: a word in the *start options* names a process that does not exist yet.
- AC4′, AC6′: by what the exit functions of an unloading module are found.
- N3 describes the opening by the thread library's function, not the later one that a program linked with a base for each thread makes on a foreign worker (`relbases.c:69-102`).

**Scenarios**
- CS13.4 asks for "what the composition offers"; where nothing is offered the case is not defined. I recorded the course without an offer.
- CS13.1 asks two questions with different standing in one. The verdicts concern the start state only.
- CS10.1 names `malloc()`; CS9, 11.1 and 15 do not name the allocating function, which matters for AC5′.
- Column *Demanded in*: followed. CS12.5 is demanded by nobody, although QA-054 records a real need. CS13.1's "untouched later" is required in VARIANTS section 3 for every variant, while QA-014 is *unresolved*.

**Loaded scenarios.** L has one base for all clients by default; this is the kind for which AC2′ states its limit. CS11 is built on AC6's stated limit, CS15 on compositions that go by opening, CS9.3 on AC5, CS16 favours attribution by module over attribution by task. No question tests the waiting end of AC5, the lateness of AC2's files, or the permanent memory of AC4; they appear only in CS14 or in a reason.

**Variants.** CV4 does not say whether a message to `NIL:` satisfies it. CV3 depends on what "seen" includes. *Timely* and *retained* are tested by separate questions, so what fails one question of a pair tends to serve the other; the pair should be read together.

**Rules.** The fixed list of verdicts has no "meets for ...": reach and exceptions stand in `reason` and `scope`. "Partly" served for AC5′, where one part of the state is right.

## 7. New findings

**Founded violation**
- AC1′, AC3′, AC4′, AC5′, AC6′: a library that keeps the number of its own silently opened file can write into a later program's file (CS12.3). One mechanism. The same effect through a stream pointer (CS12.4), with the additional condition named above.
- AC2′: a silent library cannot use its caller's descriptor, except a socket (CS12.6, QA-043).

**Insufficient evidence**
- **Sockets, all six:** a number that is not in the searched table is handed to the owner registered for it, with that owner's data and without a check of the caller in `posixc` (`read.c:57-73`, `close.c:54-74`, `__fdesc.c:166-192`). So even AC2′ is not closed against a stale client number that has become a socket. What the subsystem then does is not in the material.
- AC2′ with a base for each client (CS9.3).
- AC2′ on a worker, for programs linked with a base for each thread (CS16).

**Scope undetermined**
- A kept client number after the client's end (CS12.7); no composition offers its holder any sign.
- What a left-behind part does through pointers to its lost memory. This follows from every silent end that reclaims, so only AC4′ avoids it, and there a *number* kept by a driver still resolves in B's table.
- AC5′: closing the last descriptor waits for a running operation, so a part that waits in a read on a file of A holds up A's end without limit. Whether this counts under "ends in bounded time" and QA-036 is not asked by any scenario.
- AC1′, AC4′, AC6′: a silently registered exit function of a library runs at the *first* client's end, while the library may go on serving others. The code is there, so CS17.1 is met; whether this is wanted is AQ-04.

## 8. Not examined, and least trusted

**Not examined:** Mesa, OpenAL, SDL and other consumers named in the catalogue; bsdsocket (not in the folder); the Shell's own code; `vfork()` and `exec()` beyond the text of N1 and N1b; 68k; costs in numbers; libraries that are not linked again; several libraries that call each other. I read only part of the source: descriptors, streams, memory, exit functions, thread hooks, `detach.c`, `relbases.c`, `RunCommand()`, the descriptor register and parts of `genmodule`.

**Least trusted**
- CS12.3 and CS12.4: *violates* rests on my reading of the scope. The mechanism itself I trust.
- CS9.3 for AC2′ and AC5′: *insufficient* against *not fulfilled*. The structure is the same; the difference rests on one sentence of section 2.
- CS13.4 for AC2′: that code without a process can be a keeper is not excluded, but not said either.
- CS9.1, CS9.2, CS11.1 for AC5′: *partly*, because of three functions; a reader who takes "table" as `malloc()` memory only would write *meets*. In CS11.2 and CS15.1 I took the string as `malloc()` memory, by CS10.1.
- CS16 for AC2′ (thread-linked programs) and for AC3′ (record of the worker).

**Checks.** The judgement files hold 150 objects, one for each id and composition. Fields, allowed values, quotes and separators were checked by pattern search, since no JSON parser was available. In `courses.json` the CS14 entries state what grows in the field `present`, where it does not belong; the file was not changed after step 1.
