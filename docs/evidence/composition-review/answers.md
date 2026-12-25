# Answers to the findings

By the author, after the reports were frozen. **W** wording, **P** presupposition or limit made explicit, both applied in [compositions.md](../../compositions.md); **S1 to S10** substantive, *not* applied, in [section 2](../../composition-review.md#2-substantive-changes-for-deliberation). With "P S6", a part is applied and the rest waits. In doubt, S. The reviewers' own class for the change is in the reports and sometimes differs. Findings are shortened; the full text is in the reports.

## Codex

[findings.json](results/codex/findings.json). 5 W, 17 P, 26 S.

| | Place | Finding | Answer | Class | Where, or why only partly |
| --- | --- | --- | --- | --- | --- |
| F1 | Shared state inventory; W1-W8 | The inventory does not allocate several kinds of state present in the catalogue, nor mark them postponed or outside scope: static-result buffers ... | partly | P | Kinds: remaining state listed and postponed. Partly: link-library variables lie in each module, not in a party (AQ-20) |
| F2 | W3; all AC/5,6,11,13 | W3 specifies thread-and-run attribution and errno address stability, but not how that identity is selected and retained, its initial contents, ... | accepted | P | W3: initial values; failure and signal mask postponed; AC2 in S10 |
| F3 | W4; AC2/11; AC3-AC6/11 | W4 gives defaults for a new run, while several compositions apply it to doors, private bases and libraries. The process supplying ids and handles ... | accepted | S2 |  |
| F4 | W4/W8; AC2, AC3, AC5, AC6 library streams | Not closing borrowed standard handles defines ownership but not the validity interval of the borrow or its withdrawal when the lender ends. | accepted | S2 |  |
| F5 | W4; all AC/6-11 | exec and vfork have inheritance lists but no composition-specific transition from old to new identity and lifetime. Descriptor copies do not ... | accepted | S3 |  |
| F6 | W5; all AC/12 | Locks are defined for accounts and descriptor tables, but mutable S, X and party registries have no stated synchronization or lock ordering. ... | accepted | P | W5 |
| F7 | W2/W5 | The table-then-register order does not describe a cross-table operation after registry lookup. Locks must also be released for DOS without ... | accepted | S1 P | cross-table case falls with S1; file in use during DOS: W5 |
| F8 | W6; all AC/13 | Opening fails and leaves nothing is a useful outcome, but no readiness or rollback boundary connects it to published slots, records, doors, marks, ... | accepted | P | W6: nothing visible before complete |
| F9 | W6; W3; AC6/13 | ENOMEM is not a complete failure convention for operations without an error result, address-returning errno access, or cleanup itself. AC6 ... | partly | P | W6: calls without error result postponed. Partly: the general convention of C covers most calls |
| F10 | W1/W2/W7 | Counting calls inside an account does not define the atomic boundary between finding a live object, admitting a call and retiring that account. ... | accepted | S4 P | W7 |
| F11 | W7; all AC/7-10 | W7 postpones reclamation only; it does not order withdrawal and settling external effects against an in-flight operation. Nor does it say which ... | accepted | S4 |  |
| F12 | W7; AC1/6; AC5/6; AC6/5 | Nonlocal exits and thread termination can abandon counted C calls; no release rule is supplied. The postponed RemTask case does not cover ordinary ... | accepted | S4 |  |
| F13 | W7/W8; all AC/9-10 | Account call counts do not retain a module whose instructions, callback or worker may still execute. No general rule joins code unloading with ... | accepted | P | W8: presupposition on code |
| F14 | W8; all AC/X | Library C++ destructors at unloading can conflict with X attributed to runs or doors. There is no rule identifying, separating and dispatching ... | accepted | S2 S10 |  |
| F15 | Shared postponed answers; section 1 | The four postponed rows do not exhaust open topics in the supplied catalogue. Groups names a condition for availability rather than known ... | accepted | P | postponed table |
| F16 | W1; common base | Cross-module release motivates provenance independent of the current caller, but does not require an account pointer in every block header. No ... | accepted | P | W1 reworded as a property |
| F17 | W2; common base; section 6 | A system-wide number-to-table registry is not entailed by correct use of passed descriptors. The beneficiary may already select the correct table; ... | accepted | S1 P | W2; reason for leaving out a server withdrawn |
| F18 | W2 | Not there does not distinguish an absent descriptor, a deliberately closed local descriptor and an unavailable or retired table. Registry ... | accepted | S1 |  |
| F19 | W2; AC2/4; AC5/4 | The stated collision limit covers beneficiary-local ambiguity, but does not define which table the registry returns when several non-beneficiary ... | accepted | S1 |  |
| F20 | W2 streams; all AC/4 | A stream points to its table, but the definition does not state that subsequent numeric operations retain that table rather than performing the ... | accepted | W | W2: a stream always uses its own table |
| F21 | AC1/2,3,5; AC3 inheritance | A nested record knows its parent, but task binding restoration and the dynamic lifetime of for myself sections on abnormal exits are unspecified. | accepted | P | AC1/6; way out of a section by longjmp() is a limit |
| F22 | AC1/2,6-10 | Object/account handover and I go on in that process name deviations without defining their effective lifetime boundary, authorization, failure, or ... | accepted | P | AC1/2 |
| F23 | AC1/6,10; AC3/6; AC4/6 | The same-process starter covers RunCommand, but the own-process path lacks an identified cleanup stage and usable executor before DOS resources ... | accepted | P | AC1/6, 10: end of a process |
| F24 | AC2/2,3; adaptations | Generated opening code automatically gives the program door to a library with a client base, yet silent library calls are said to speak as itself ... | accepted | W | AC2/2 |
| F25 | AC2/2,6-10 | Closing a door is not distinguished from releasing one of several retained references. What counts as keeping a door open, and whether it ... | accepted | S10 |  |
| F26 | AC2/5,6; existing binaries | For programs without new startup, a door per C library opening is named, but no mechanism links those doors into one program end or distinguishes ... | accepted | P | AC2, limits |
| F27 | AC2/X; AC4/X; AC5/X; AC6/X | Only AC1 explicitly says Exit drops X. Other compositions neither adopt that answer expressly nor define whether their delayed cleanup executes or ... | accepted | S10 |  |
| F28 | AC3/5; existing binaries | Library identity is loading-to-unloading, but module detection is an opening of the C library, and the binary table treats some client bases as ... | accepted | S8 |  |
| F29 | AC3/2,3,6-13; after-run paragraph | Library-only state is reachable by handover and after a run ends, but AC3 defines F/S beneficiary only as the run and does not give complete ... | accepted | S8 S2 |  |
| F30 | AC3/1,6,9,10,X | The pair end is explicit, but the responsible group decision rule and reclamation of emptied or reassigned pair records are not. X by a program is ... | accepted | W S8 | AC3/X |
| F31 | AC4/5,6 | Membership uses task lifetimes although the first task may be a Shell that runs many nested or sequential programs. Removal from a run on command ... | accepted | P | AC4/5: a task is a member while the program's main code runs on it |
| F32 | AC4/5,13; dependency on task hook | The existing task hook does not by itself expose the classified program entry or a veto for member allocation failure. The wrapper passes tags but ... | partly | S5 | Partly: the hook cannot refuse, but process creation can; plain tasks are now a limit |
| F33 | AC4/7-10; W7 | At the second end everything is withdrawn and memory reclaimed all at once, while pending files are sent to another process. The queued work needs ... | accepted | P | AC4/9 |
| F34 | AC4/1-3,6-13; W4/W8 | Classifying an own worker as the library does not define that library party lifecycle and its F/S/X rules. Per-object deviation also lacks the ... | accepted | S2 S5 |  |
| F35 | AC4/6,9; shared pthread shutdown | AC4 retains memory for living parts, but the shared statement ends running pthreads as today. The text does not say whether the surviving members ... | accepted | W | AC4/5 |
| F36 | AC5/1,5,6; startup | Program-own bases are marked at the start announcement, but opening precedes that announcement and can occur recursively through constructors. The ... | accepted | S6 |  |
| F37 | AC5/5; AC6/5 | A number-and-pointer check rejects stale bindings only if a new incarnation cannot reuse the same checked pair. AC5 does not give the number a ... | accepted | W | AC5/5, AC6/5: number never used again |
| F38 | AC5/3,5; after-run paragraph | A shared posixc base on a task with no running program cannot identify which library is calling from the mechanisms AC5 names. Checking a run ... | accepted | S6 |  |
| F39 | AC5/2,6-10 | Keeping bases open and saying so once does not define the survivor identity, monitored end or which F/S/X move with it. The distinction from an ... | accepted | P S6 | AC5/2 |
| F40 | AC5/6-10,X; existing binaries | The cleanup path is explicit for Exit and programs without C, but withdrawal for runs with no own marks is not reconciled with Q7 last own base. ... | accepted | S6 |  |
| F41 | AC6/1,3,5,11 | Mark precedence across nested libraries and the distinction between a library-identifying mark and a library-beneficiary mark are unstated. The ... | accepted | S7 |  |
| F42 | AC6/5; W7 | Recording a stack address does not itself detect a longjmp or specify when stale marks are removed. Exception unwinding and alternate/swapped ... | accepted | S7 |  |
| F43 | AC6/2,3; callback paragraph | A callback declaration says generated code suspends keeps at that callback, but the specified generator handles library entries, not arbitrary ... | accepted | P S7 | AC6, limits |
| F44 | AC6/1,3,6,X; W8 | Unloading is attributed to the library in Q1, omitted from the library-beneficiary cases of Q3, and X during a call is scheduled with the run ... | accepted | S7 |  |
| F45 | AC6/2,6; AC1/2; AC5/2 | AC6 refers to a program-survival option but does not define which successor process or code-only party owns the run, its end or cleanup; unlike ... | accepted | P | AC6/2 |
| F46 | All AC/X and S; unloading | The text protects some exit function code by ending X early at module unload, but does not define the fate of signal handlers and other ... | accepted | P | W8 |
| F47 | Section 4 adaptation classes and binaries | Several adaptation predictions rely on mechanisms not yet complete: no memory adaptations for AC3 depends on module identity; only files for AC4 ... | accepted | P | section 4 |
| F48 | Section 8/2; common answers | The proposal to judge way, content, access and T once for all is stronger than their shared wording supports: beneficiary changes numeric routing; ... | accepted | W | section 8 |

## Claude

[findings.json](results/claude/findings.json). 5 W, 18 P, 24 S.

| | Place | Finding | Answer | Class | Where, or why only partly |
| --- | --- | --- | --- | --- | --- |
| F1 | W2 | The fallback to the system-wide register makes every number above 2 that the beneficiary does not hold reach whatever program holds it. W5 says ... | accepted | S1 |  |
| F2 | W2 | W2 defines only the lookup of a number. It does not say which table wins if neither candidate is the beneficiary's, how a stale register entry is ... | accepted | S1 |  |
| F3 | W2 / AC2/3, AC2/4 | '0 to 2 are always the beneficiary's' defeats passing 0, 1 or 2 to a library that is its own beneficiary. The text names the limit of duplicate ... | accepted | S1 |  |
| F4 | W2 | Two kinds of object do not fit 'a stream points to its table' and 'the register leads to the table': streams of stdcio, which are a separate form ... | accepted | S10 P | sockets: kinds |
| F5 | W4, all rows 1 and 3 | The vfork() child is defined only by its content ('copies of the descriptors'), not by who it is. In the present system the parent's own task runs ... | accepted | S3 |  |
| F6 | W4, rows 6 of all | exec() is defined by what the new program receives. Not said: whether the caller's run ends, when, and what happens to its memory, unwritten ... | accepted | S3 |  |
| F7 | W4, rows 11 of AC1, AC2, AC5, AC6 | A library's own state starts with 'W4' or 'the same fixed values'. W4 for F means new streams 0 to 2 on the current handles of the process. For a ... | accepted | S2 |  |
| F8 | W4, W3, section 1 | The list of kinds is not closed, and some listed kinds have no starting value. Without initial value: errno, a thread's locale and the signal mask ... | accepted | P | kinds; W3 |
| F9 | Postponed D | Directory and variables are postponed as 'run, or DOS process. Until then as today'. 'As today' ties the restoring of the directory to the closing ... | accepted | P | postponed D: restoring is not open |
| F10 | W7 | The count of calls inside presupposes that every call that enters also leaves. Several ordinary ways leave a C function without returning: exit() ... | accepted | S4 |  |
| F11 | W7, rows 9 and 10 | If the count is not zero at the end, reclaiming is delayed, but nobody is named who does it later, nor whether the starter waits. Also only ... | accepted | S4 |  |
| F12 | 'Retired' (section 1), W1, W2 | 'Retired: calls fail with an error' has no mechanism for objects that are reached by a pointer. After reclaiming, the block, the FILE and the ... | accepted | P | words: "retired" |
| F13 | W8 with AC1/1, AC4/1 | Objects that a library's static constructors create at loading belong, silently, to the run on whose task the library is loaded (AC1, AC4: ... | accepted | S2 |  |
| F14 | 'no run' postponed; AC1/1, AC4/1, AC5/5 | Loading a library does not always happen on the client's task. On m68k the initialisation runs in the process of the library loader, which belongs ... | accepted | P | postponed "no run" |
| F15 | W5, W8, rows 10 | 'Whoever unloads' works in a context where task switching is forbidden. Closing files, running destructors and waiting for a lock there breaks ... | accepted | P | W8 |
| F16 | W3 | 'Ends with the thread or that run' names no event and no executor for a thread's state, and 'for each run that it is in' presupposes that runs are ... | accepted | P S10 | W3 |
| F17 | Rows 3 of AC1, AC3, AC4, AC5, AC6 | The beneficiary is taken from task or phase at each call, but stdin, stdout and stderr are read by code inside the calling module from a field of ... | accepted | S9 |  |
| F18 | AC1/2, AC3/2, AC4/2 with W1 | Single objects can be handed to another account, but an account is 'the memory that ends together'. No mechanism says how one block leaves its ... | accepted | P | W1: ability to give up a single block |
| F19 | Rows X of AC1, AC4, AC6 | 'With the run, or earlier if their module is unloaded' presupposes that the module of an exit function is known. In these three compositions the ... | accepted | P | W8 |
| F20 | Rows 6, 8, 10 of AC1, AC3, AC4, AC5, AC6 | The starter or slot service calls a cleanup function that belongs to the C library, after the program has closed that library. Nothing says what ... | accepted | P | W8 |
| F21 | W5 | The order 'table, then register' leaves out accounts and two objects of the same kind. | accepted | P | W5 |
| F22 | AC1/2, AC1/3 | 'For myself' and 'end' are a state of the task, but only its use before callbacks is defined. Not defined: leaving by longjmp(), exit() or error; ... | accepted | P | AC1/2, limits |
| F23 | AC1/7 and 12 | What the calls of a process that outlives its run return is not said. AC3 has a sentence for it, AC1 only 'lose the memory'. A task carries a ... | accepted | P | AC1/7 |
| F24 | AC3/2, AC3/6, 'Depends on' | AC3 takes the extent of a run 'as AC1', which includes the end after the statement 'I go on in that process'. But AC3 'depends on everything of ... | accepted | W | AC3/2 |
| F25 | AC1, AC2, AC5, AC6 / 6 | Only AC4 says what happens with detach.c, though the scenario is mandatory. For the others it is not said whether the start file makes the ... | accepted | P | AC1, AC2, AC5, AC6 row 6 |
| F26 | AC3/5, AC3/6, section 4 | The extent of a library is 'from loading to unloading', but the module is 'known by its own opening of the C library', and section 4 lets a ... | accepted | S8 |  |
| F27 | AC3/1, AC3/5, AC5/1, AC5/6 | Both need to know whether an opener is a program or a library. FACTS says that opening does not show it. AC5 relies on a call that marks the ... | accepted | P S8 | AC3/5 |
| F28 | AC3/1 and row X | The exit functions of the *program* are not answered: row 1 says 'X by a library: the library', row X speaks of a library only. Not said either: a ... | accepted | W | AC3/X |
| F29 | AC4/5 | Membership follows the entry address, with two classes: the program's code, a library's code. Not covered: entry in code that belongs to neither ... | accepted | S5 |  |
| F30 | AC4/5, AC4/6 | The program's code counts as a member 'if it was taken away from the Shell', but no event ends this membership. The only announced notice is that ... | accepted | S5 |  |
| F31 | AC4/6 | Who recognises that the code was taken away, and when? The sign is a field of the command line structure that is set and used by the Shell. ... | accepted | P | AC4/6 |
| F32 | AC4, rows 6 to 11 | 'A library's own worker: the library', 'this belongs to the library': but the library as a party has no extent, content, withdrawal, effects ... | accepted | S2 |  |
| F33 | AC4/7, 8 | After the first end the table is withdrawn, yet members 'can open new files; they close at the second end'. Not said whether this is a new table, ... | accepted | P | AC4/7 |
| F34 | AC1/3, AC4/3, AC6/1, 3 | A function of the client that a library calls on its *own* worker acts for the library by these rules. Callbacks are treated only on the client's ... | accepted | P | limits of AC1, AC4, AC6 |
| F35 | AC2/1, 2, 3 | It is open whether a library that *has* the program's door uses it by itself. Row 1: its own opening is its own door; row 2: generated code gives ... | accepted | W | AC2/2 |
| F36 | AC2/6, 8, 10 | After Exit() 'the rest ends with the DOS process', but a door is no part of a task ('the task plays no part'). Nothing relates a door to a ... | accepted | P | AC2/6 |
| F37 | AC5, idea and row 1 | 'Today's division: memory follows the opener' does not describe the supplied model A. There all bases opened on a program's task share one pool, ... | accepted | W | AC5, idea and costs |
| F38 | AC5/1, 5 with 'as today' | 'New threads and processes: as today, through the program's base' is not an answer: today differs with the way of linking. Programs with a base ... | accepted | S6 |  |
| F39 | AC5/5, 6; AC6/5, 6 | Identity lies in slots of the task, and RunCommand() exchanges them. Whoever looks at the slots of the parent task during a nested program finds ... | accepted | S6 |  |
| F40 | AC5/6 | The end is 'when the program's own bases are closed, whoever else holds one'. For posixc of model A all openers on the task receive the *same* ... | accepted | S6 |  |
| F41 | AC5/6, AC6/6 'slot service' | 'RunCommand() gives a new program empty slots' concerns every user of slots, not only the C libraries. The effect on others, and on the slot ... | partly | P | AC5/6: registered slots only. Partly: other users see the restoring as they would today |
| F42 | AC6/1, 2 and row X | Row 1 gives X in a 'keeps' function to the library; row X says 'during a call: with the run'. For 'keeps', S is left out; for 'speaks for itself' ... | accepted | S7 |  |
| F43 | AC6/5 | Marks are removed by comparing stack addresses. That presupposes one stack for each task, growing in one direction. In this system a task may ... | accepted | P S7 | AC6, limits |
| F44 | AC6/1, 5 | For a chain of libraries it is not said whose client counts: 'run, or library with run'. Nor whether the C libraries, which are themselves ... | accepted | S7 |  |
| F45 | AC1/6, AC4/6, section 7 | 'When a process is created with the mark new program' has no list of who sets it, and the default of an unmarked process is the creator's run. The ... | accepted | P | AC1/6 |
| F46 | Sections 5 and 7 (common base) | 'The shared answers favour everybody equally' is not so. Where library and program share an account and a table, the running party already finds ... | accepted | S1 P | section 7 |
| F47 | W1 | The statement on size is right but can be sharper: in model A there is room for a pointer on every pointer width that the code foresees. Not ... | accepted | W | W1 |
