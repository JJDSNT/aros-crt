# Rights, and how each of them ends

2026-12-28. Asked by the owner: *let the nature of the rights and their life cycles lead, without fixing how many phases, parties or structures there will be;* examine the case of a library that closes its C library and opens it again; go on refuting our hypotheses. H1 to H9 and all implementations are untouched. Marks: **shown** in AROS or in a model; **read**; **H** hypothesis; *open*.

## In short

1. **The difference our model had found is not the one that exists.** The model gave the present form a rule that it does not have.
2. **Looking for it brought two real faults of ours, F98 and F99,** both shown in AROS on x86_64, AArch64 and m68k, one CPU, in emulation or hosted.
3. **Against the approved contracts, one set of holders for each *loading* stands.** One set for each *memory* fails H2 by the letter; the present form fails H3 and H4.
4. **Both faults have one root:** *what* somebody has a right to, and *in whose name*, is taken from a place and a moment, not from who acts.
5. **S1 to S4 were attacked: S1, S2 and S3 had to be narrowed again, S4 stands but is not enough.** S5 and S6 are new, with their own counterexamples.

## 1. Closing and opening again

**The mistake first.** `ends.c`, variant 5, lets only those hold a memory who open the library *while that memory is open*. `lddemon` does otherwise (**read**): at the end of the setup it looks **once** for the memory of the library, notes all later openers for *that* one, and holds it until unloading.

**In AROS,** [`again`](../tests/part-2/again.c) with [`givethree.library`](../tests/part-2/givethree.c), [output](evidence/part-2/step-5-again.txt):

| | Unchanged | Part 2 | Contract |
| --- | --- | --- | --- |
| control: two blocks, one opening of `stdc`; ten loadings | 0 each | 0 each | |
| **the setup closes `stdc` and opens it again between the blocks** | 0 each | **78 480 bytes, each loading** (m68k 20 440) | **H3, H4 violated: F98** |
| - A frees the *first* block | 0 | 0 | |
| - A frees the *second* block | 0 | 78 480 | *so it is the first memory that stays* |
| control: A's own block, A closed `stdc` and ended | lost | lost | *the program does see a lost block* |
| control: a block given to A and B, A ends, unloaded, B lives | **lost** | whole | H2 |
| **the same, but the library had closed and opened `stdc` in a call by A** | lost | **lost** | **H2 violated: F99** |

*Unchanged AROS was run on x86_64 only.*

**F98, cause.** The first memory is closed before `lddemon` looks. It finds the second. Nobody is noted for the first, so our code rightly does not dare to free it, *ever*. A regression against unchanged AROS.

**F99, cause.** A library's code runs in the task of whoever calls it. So the C library that it opens *in a call* is opened in the name of **A**, and the memory is taken for a program's: it goes when the opening is closed, without asking who else has something. That unchanged AROS loses it too does not make it right.

**Who does this today?** In the parts of AROS's tree that we searched (`workbench`, `rom`, `compiler`, `arch`, `tools`) we found no library that closes and opens again. The AHI drivers and `ahi.device`, which open `stdc` by hand, do it in their setup and close it at their end (**read**). Mesa's own function opens it in the task of each caller and never closes (**read**): *the premise of F99, though not its loss, which needs an unloading.* Libraries outside the tree: *not known.*

### The rules against the contracts

[`reopen`](../tests/part-2/model/reopen.c) plays every history of up to 10 events, 439 745 states:

| Rule | Lost for one who has it | Lost by the letter of H1 | There for good |
| --- | --- | --- | --- |
| **S** openers while that memory is open | **35 274** | 81 356 | 0 |
| **P** present form: one memory noted, others not | 0 | 0 | **4964** |
| **L** the library, those who have it open when the memory is made, and later ones | 0 | **1680** | 0 |
| **M** one set for the loading | **0** | **0** | **0** |

- **The tempting repair of F98 is a trap:** note the new memory for those who open *from now on*. Who has the library open *already* is forgotten. A first version of rule L did just that, and lost blocks.
- **L against M:** they differ for one who had closed the library before the memory was made. He can hardly have a block of it, but H1 says that closing does not end it. **M follows the contract as approved.** L would need a narrower H1. *We do not ask for that.*
- **M, too, has a price, which has to be named:** on unchanged AROS, closing the C library gives all its memory back. A library that uses this to *start afresh*, again and again while loaded, gets it back at once there; under M, what it had not freed stays until unloading. That is so in the present form already. H4 speaks of loadings and openings of the library, not of this. *Open, for the owner, before a design.*
- **M keeps memory without a right** while the library is loaded and nobody of H1 lives. *Corrected on the same day: [rule N](closing-the-crt.md).*
- **M does not mend F99.** Its set is right; the memory is not *the library's*.

## 2. The rights, by their nature

Not by who has them or where they are kept. **For each, four questions decide its life:** can it be ended without its holder? Can the system see it? Does somebody wait for its end? What if it never ends?

| | What it is | End without the holder? | Seen by the system? | Who waits | If it never ends |
| --- | --- | --- | --- | --- | --- |
| **work** | a task runs my code, or acts in my name | **no**, short of stopping the task | yes: contexts. *Not* a task that only passes through in a call | my code | code stays |
| **possession** | he has the address of what I gave | **no** | **no.** Only that he *could* have it | my memory | memory stays |
| **debt** | what was opened must be closed | yes, by another in his place, *if nobody still works with it* | only if noted | the count of the opened thing | the thing stays |
| **exclusion** | a lock, a semaphore, an exclusive file | files and locks: yes. A semaphore: what it protects may be half done | partly | **others, now** | they wait for ever |
| **being called** | my interrupt, hook, patch, exit function | yes, *but a call may be under way* | partly | my code | a jump to where nothing is |
| **loan** | a message, a request under way | **no.** `AbortIO()` still needs `WaitIO()` | by the borrower | the lender | the lender can not go |

**And one that is no right over a thing: the name.** Whoever acts, acts *in somebody's name*, and that decides who gets the rights and debts above. F99 is a wrong name, not a wrong right.

**What follows without fixing a number of phases:**

- *A phase is not a property of a party.* It is the moment when the last claim **of one nature** ends. A party has as many as there are natures of claims on it that can end apart: our library three, a run without a library's role fewer.
- *Work and possession can not be ended from outside, only awaited.* The others can. **That, and not the kind of party, divides what an end can do at once from what it has to wait for.**
- *Exclusion pulls the other way:* it should end first. So "all at the end" can not be right for everything.

### The parties, by the claims on them

| | Work | Possession | What ends it, who learns of it |
| --- | --- | --- | --- |
| **run** | its task, its threads | *what it gave to a library that keeps it:* lost at its end, [*m0*](memory-handed-over.md). No interface that asks for it was found; *open* | dos; the last thread |
| **module** | setup, end functions, its threads. **Not seen:** a client's task in a call; only the count of openings protects that | its openers, H1 | `lddemon`; the last thread; the last opener |
| **task** without a run | itself | as a run | exec, also on removal by another |
| **thread** | itself | none of its own: what it takes is its run's or module's | its own end; the last one brings the second end of its party |

*Open here:* the row **being called**. An interrupt server or a patch of a module that ends is nobody's record. AROS leaves it to the module, as AmigaOS does. We have not looked at it.

## 3. S1 to S4, attacked

| | Counterexample | Now |
| --- | --- | --- |
| **S1** withdrawal can not fail, completion can | a block whose address is out *can not be withdrawn at all*. A task that runs my code neither | **narrowed:** *giving no more* can not fail. Taking back is possible only where each use passes a check |
| **S2** whole, or an answer that it is gone; "therefore memory is the hard case" | the reason is wrong. **Nearly all handles of AmigaOS are plain addresses:** `struct Window *`, a file handle, a port. After `CloseWindow()` nobody answers "gone" | **narrowed:** the hard case is every *address*. `dnssd` is easier not for being a service, but because it checks a number |
| **S3** who acts on an end has to know whose, and learn of it | `lib_OpenCnt`: the last one to close brings the end, and nobody knows who the others were | **narrowed:** needed if the end comes *without* the party's help. F98 adds: he has to learn of new **things**, too, not once only |
| **S4** claims of different nature are counted apart | one count for two is *safe*, and only late: `lib_OpenCnt` keeps code and base. Without `TOK_HELD`, one count kept code at 25 % of the steps, and rings for good | **stands, for a reason now:** apart where one may end long before the other, or where rings can form. **Not enough:** in F99 each count was right, and the name was wrong |

**New, and to be attacked next:**

- **S5** *What is done for a party belongs to it, whoever's task does it.* For: F99; Mesa, which had to write its own function; the child of `vfork()`, which works with its parent's memory. **Against, already:** a signal bit, a semaphore, the current directory belong to the *task* whatever library asks for them, and must. *And exec can not see for whom a call is made.* So S5 can hold for what a library keeps, at most, *and how anybody would know is open.*
- **S6** *A claim is against the giver, not against the container he took it from.* For: F98; rule M. **Against, already:** a library with a base for each opener gives for *one* of them, and one set for the loading lets all others hold it too: exact by H1, later than needed.

## 4. What this changes

| Before | Now |
| --- | --- |
| one record with two counts does without `TOK_HELD` "except when a library reopens the C library" | *There it is even the only one of four rules that meets H2, H3 and [H4 (c)](h4-corrected.md#5-earlier-results-that-rested-on-h4-judged-again); in a library that reopens its C library again and again it fails H9.* Still a model, without threads and without missing memory |
| F91, F93, F95 to F97 before any integration | **F98 and F99 with them** |

**Next:** (1) **the name,** S5: who acts for whom, in calls, callbacks, threads made in a call, `vfork()`; on paper and with tests on unchanged AROS and ours. *It comes before the relation, for a right noted under a wrong name is exactly wrong.* (2) The second model of the two counts, with threads, missing memory, removal by others, *and with F98 and F99 as cases.* (3) Do classic libraries refuse to open without memory? (4) The form of the relation, last.
