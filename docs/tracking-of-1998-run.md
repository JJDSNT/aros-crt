# The initiative of 1996 to 1998: which limits are its own, and which did we bring?

2026-12-28, asked by the owner: *perhaps we ascribed to it limits that come from demands we introduced ourselves.* **Partly so.** No contract and no implementation was changed. Marks: **run**, the old code itself, on the build machine; *model*; **read**; **H** hypothesis.

## In short

1. **We had never run it.** Now its code of 1998 was taken from AROS's history and compiled *without changing a line* ([`rt1998.sh`](../tests/part-2/model/rt1998.sh), [output](evidence/part-2/step-5-1998.txt)). It does what its manual says.
2. **We had overlooked what matters most to us: it notes the opening of a library** (`RTT_LIBRARY`), and closes it at the end if the program forgot. *That note is the user's right to the library*, and with it to what the library lent. We had described the design as one for blocks.
3. **Of its limits as we listed them, three were ours,** by H1. One was a **fault in the code** (`RT_Init()` a second time). Two are rules of its **design**: *one current account for each task, without an outer one*, and *noted for the task that runs*.
4. **Both fall by the same small step, outside the tracking:** whoever starts a run, and a library that works for itself, puts another account into the field for that time and puts the old one back. **Run:** then nested programs and F99 come out right, with the tracking itself untouched.
5. **That is what our part 1 does, in the same field.** So part 1 is nearer to it than we said. *Part 2's relation of holders has no counterpart there, and needs none unless H1 stays.*

## 1. Run

| | Case | 1998 as it was |
| --- | --- | --- |
| 1 | a program forgets memory and a library | **all back,** the library can be unloaded |
| 2 | two programs have something of one library, the first forgets to close it and ends | **the second's block is whole,** later all is back. *Without a record of who borrowed* |
| 3 | the account of a dead task is given back **by another task** | **works.** `RT_FreeResource()` takes the account as an argument; only the loop over it was missing |
| 4 | a Shell and its program, one task, both take part | the second `RT_Init()` empties the Shell's lists. *Its things are not freed but forgotten.* [Fault or design?](#1a-the-second-rt_init-fault-or-design) |
| 5 | the same, and whoever runs the program sets the field aside | **right** |
| 6 | a library opens its C library in a call | **block lost** for others: F99, thirty years earlier |
| 7 | the same, the library puts its own account into the field meanwhile | **right,** also if that account ends in another task |
| 8 | no memory for the note | the library **is not opened** |

*A prediction of ours was wrong:* in 4 we expected the Shell's library to be closed under it.

**Limits.** One thread. What stands for exec is a toy: memory that is counted, libraries with a count, unloaded at once when nobody has them open. Memory and libraries only; windows, files and ports were not run.

## 1a. The second `RT_Init()`: fault or design?

**The fault (read, run).** `RT_Init()` has two halves. The first sees that an account is there, says *"RT_Init() called twice"* and does nothing. **The second does not know of that and empties the lists.** So the author had thought of the case and meant to refuse it. *What we saw in case 4 is an error of programming, and says nothing about the design.*

**What is left when it is repaired?** Three small repairs, each on a copy ([`rt1998-nested.sh`](../tests/part-2/model/rt1998-nested.sh), [output](evidence/part-2/step-5-1998.txt)):

| | Lines | Shell keeps its library | the program's things back at *its* end | all back after the Shell | Shell safe if the program's account finds no memory |
| --- | --- | --- | --- | --- | --- |
| **0** as it was | 0 | yes, but forgotten | yes | **no** | no |
| **1** the refusal is heeded: what the author *meant* | 5 | **no: closed under it** | yes | yes | no |
| **2** the calls are counted | 9 | yes | **no,** only with the Shell | yes | yes |
| **3** `RT_Init()` puts the outer account aside, `RT_Exit()` brings it back | 15 | **yes** | **yes** | **yes** | **no** |

- **1 shows the limit of the design:** *there is no word for "a run within a run".* With the fault repaired the result is worse than with it.
- **3 shows that the limit is no intrinsic one:** lists, notes and functions stay, one field is added.
- **The last column stays open in 3:** the program that got no account ends the Shell's at its `RT_Exit()`. *So the account must be there before the program begins,* which only the one who starts it can see to. That is dos, and it is what part 1 does.

| | | |
| --- | --- | --- |
| **fault of the code** | lists emptied by a refused call; `RT_Init()` without memory uses NULL (**read**) | repair, no redesign |
| **step left out**, foreseen in their text | nobody goes through the account of a dead task | case 3: the function was ready |
| **limit of the design, not intrinsic** | no run within a run; noted for who runs; no lock, no count of threads; the freeing code lives in the program | can be added; *the first two were tried here, the others not* |
| **intrinsic** | a note needs room; who is *meant* can not be seen from the running task | stays, in every design |

*A condition of ours was wrong:* for forms 0 and 1 the test first said "not back", as it asked for equality, and more had gone back than should. Corrected after the first run; for form 0 our prediction had been wrong as well.

## 2. Whose limits?

| We had written | Whose it is |
| --- | --- |
| the lender does not wait for borrowers | **ours.** Who has the library open keeps the lender. Only H1 asks for more |
| what is borrowed needs a note, with room for it | **ours**, the same |
| the hard part, holders after the end, does not occur in their texts | **ours.** It is not a gap of theirs, it is a demand of H1 |
| only programs compiled for it took part | a choice, for file and line; corrected before |
| nothing is freed after a crash | **a step not done.** The data were reachable, and case 3 shows that the function was ready |
| refused, if there is no memory for the note | **its own rule,** and against H5. *H5 is a demand of compatibility, so not arbitrary.* For openings a place would have to be there before |
| one account for each task | **its design's,** and too little: form 1 above. *Case 4 as we first told it was the fault, not this* |
| noted for who runs | **its design's,** and wrong for libraries: case 6 |
| several threads with one account, other CPUs | not thought of; it has neither lock nor count of who works. **Still open work, whatever the contract** |

## 3. An older relative: ARP

`arp.library` (header in AROS since 1998, **read**) kept lists of tracked resources: memory, locks, files, windows, **opened libraries, segments of programs**, *and lists inside of lists* (`TRAK_RESLIST`, "nested"). A list could be taken out of the task for a while (`ARL_link`, "for temp removal"). And its rule: *what stands in this list must not depend on the task still existing*, so that another program can go through the lists and free what is left.

**H** *So accounts within one task, and setting one aside, were thought of on the Amiga before AROS.* What its functions did exactly is not known to us; no documentation was found.

## 4. A form that we had not considered: the design of 1998, completed

| Part | From |
| --- | --- |
| an account hangs on the task; a note for each thing, with a function that gives it back | 1996 to 1998 |
| **an opening is a note like any other.** *It is the claim on what the library lends* | 1997 |
| whoever starts a run, sets up a module, or works for a library **changes the account in the field** and puts the old one back | ours (part 1); ARP perhaps |
| the end of a run gives back what is left; if the task dies, somebody else does | planned in 1997; part 1 |
| threads: a count of who still works for the account | ours (part 1) |
| the note for an opening must not be a new reason to fail | open; H5 |

**It meets the contract "who has it open holds it" in the cases that were run, not H1.** What it would do without: holders, loans, the artificial owner, room for pairs, rules for a closed C library.

**What may refute it:**

- a program that gives an open library to another task, and ends. Its note closes the library under the other. *Our F72 leaves openings of the program's own calls alone for this reason; the design of 1997 closed them, for programs that had asked for it.* **So noting can be for all, and giving back what the program itself opened only for those who agree.**
- old binaries: nobody changes the field when their library works for itself (F99);
- several CPUs, and an end that comes while others use the account.

*Not proposed for AROS. It is an alternative on equal terms.*

## 5. The same code as a client

**Run:** `rt.c` and `rt_exec.c` of 1998, *not one character changed,* on top of the [lower part](identity-and-ends.md) that knows only runs, participations and ends ([`rt1998-life.sh`](../tests/part-2/model/rt1998-life.sh), [output](evidence/part-2/step-5-1998.txt)). Whoever begins a run switches the account in the field; at the end the lower part tells it. All as predicted, but for one crash that we had only read before:

| | alone | as a client |
| --- | --- | --- |
| a program in a Shell | the Shell's account is lost | **right** |
| a task removed in the middle of a program | nobody looks after it | **both accounts back,** by another task |
| a thread opens something for the program and ends | a thread had no way to belong | **the program has it** |
| a library in set-up and call | lost for the next user (F99) | **right,** *if the library names itself* |
| no memory for the program's account | **crash:** writes to address 8 | the Shell is safe; *the program can open no library* |
| no memory for a note | refused | **refused still** |

| What we called its limits | Where it belongs, now that it was run |
| --- | --- |
| lists emptied, crash without memory | **faults of the code** |
| no run within a run, none after a removal, no thread | **a missing part beside it,** not a limit of the account. *It was thought of as whole by itself* |
| written for one CPU, one program for each task, a debugging aid that a program asked for | **its time and purpose** |
| the lender does not wait for borrowers; room for them | **ours,** by H1 |
| a note needs room; nobody sees who is meant | **intrinsic** |
| no lock; the freeing code lies in the program | *open:* can be added, was not tried |

**So its potential is larger as a ledger than as a system:** list, note, function that gives back, openings among them. That is form A of the [comparison](identity-and-ends.md#2-the-account-on-top-in-two-forms), thirty years earlier. *What it lacked is just what the lower part has.* **H**, one thread, a toy for exec; *no reason to take over its code.*
