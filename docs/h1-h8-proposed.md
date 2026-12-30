# Three clarifications, H1 and H8 as proposed, and predictions

2026-12-30, [asked by the owner](contract-decisions.md#2026-12-30-three-clarifications-before-h1-and-h8-are-touched). **Reading and reasoning. Nothing was built or run. No contract is changed: section 4 is a proposal and H1 to H9 stay in force as they are.** Marks: **run** (earlier), **read** in the code of the joined build, **derived**, *open*. X and Y are libraries; A, B, D are clients.

It corrects [the study of the same day](what-a-resource-is-for.md) in three places.

> **Continued and corrected on the same day:** [one allocation, M once more, access apart from context](who-asked-and-m.md). *C5* is an old idea of M's, and a note in each block does the same without a new failure. *E1* is withdrawn. **The wordings of section 4 are hypotheses for experiments, not approved** (owner).

## In short

1. **A holder of the whole memory is not needed for K6.** It came from *our* choice in step 4 that a library has one memory which goes as a whole. **More exact: one memory for each pair of maker and asker.** Whoever had blocks made holds *these* and no others (section 1).
2. **The act does not respect the separation.** It says for whom X works, and purpose, access and custody were read out of that. *It is right for a number handed on, and wrong as a word for purpose* (section 2).
3. **The name for a period is not needed.** It would have made `lddemon` keep a fact about blocks. With memories by asker the C library knows that already. What is missing is smaller: *the number of openers, which `lddemon` has and does not tell* (section 3).

## 1. K6: why the whole memory, and what is more exact

**Why it was proposed.** H1 speaks of the library: who opened it may have *any* of its blocks. Step 4 builds just that: one memory, one set of holders. I put the asker into that set, and so he got everything. **That was a consequence of the form, not of the need.** The setting before step 4 kept for him his own blocks only.

**Facts that are there:**

| Fact | Known by | When |
| --- | --- | --- |
| which module makes the block | the C library | at the making |
| in whose name it works | `CurrentTaskRun()` | at the making. *Not noted since step 4* |
| to which memory a block belongs | the block itself (**read**) | always |
| the asker has ended | `TNA_LASTUSE`, step 1 (**read**) | once |
| who opened the module lives | `lddemon`, step 2 | asked, and told once |

**So the blocks can be grouped by asker, without a note on each:** the block names its memory, and the memory names maker *and* asker.

> **C5.** Y's memory for A stays while Y is loaded, while somebody lives who opened Y, **or while A lives.** Y's own memory is the pair (Y, Y), a program's is (A, A).

| | [C3](what-a-resource-is-for.md#ways), whole memory | **C5, by pairs** | Setting before step 4 |
| --- | --- | --- | --- |
| A keeps the blocks he had made | yes | **yes** | yes, a C program only |
| what others forgot in Y stays because of A | **yes** | **no** | no |
| goes into `lddemon`'s relation | yes: *opened* and *served* mixed | **no, it stays "who opened"** | no |
| for each block | nothing | **nothing** | 16 bytes and a walk through all blocks |
| for each client who had something made | an entry | **a small memory record** | nothing |

**It also divides the duties better:** `lddemon` answers for openings, the C library for what it made and for whom it was working.

**What stays inexact or lost, plainly:**

- **That A asked does not say that he got it.** A silent library's cache, filled in A's call, stays for A too after the unloading. *No fact can tell the two apart.*
- **A block made in B's call and handed to A,** who did not open Y, is not protected. The setting before did not do it either. This is [*c2*](contract-decisions.md#2026-12-28-c2-and-f85-are-accepted-differences), an accepted difference. *C3 would have covered it, at the price of keeping everything.*
- **Memory for the record can be missing** at the first block for a client. To refuse the block then is a new refusal, against H5; to put it into Y's own memory loses K6 in that case; to keep it for good is against H8. *Whether record and block can come from one allocation was not examined.*
- **A look-up for each allocation in a library,** under a lock. Not measured. None for a program.
- **More records.** H4 (b) and H9 allow 5 KB for each unloaded library, however many blocks. A record for each client *who forgot something* is outside that bound if they are many. Records without a block have to go at the client's end.

## 2. Does the act respect the separation?

**No.** `BeginTaskRun(own)` changes one number, the name in which a task works, and these follow at once (**read**):

| Dimension | What the act does to it | Wanted, when X only says "this block is mine"? |
| --- | --- | --- |
| **identity of the execution** | the task keeps its place in A's ring, so A's end is not told early. *But `CurrentTaskRun()` answers "X" to everybody.* One number serves for identity and context: [known since F130](declarations-on-paper.md#1-five-things-and-what-says-them) | no |
| **context of work** | becomes X | no |
| **right of access** | A's numbers can not be reached: the finder stops at X's own table | **no, and it does harm** |
| **ownership** | the maker stays X, as before | - |
| **custody** | the asker is X; a library opened now is X's opening | no |
| **purpose** | *read out of the above* | **yes, only this** |

**A case that shows the harm:** X reads A's file and fills a cache of its own with it. Under X's name `read()` on A's number is refused. Without it, `malloc()` for the cache is A's asking. *The library would have to change its name back and forth within one loop.*

**My praise "one act answers for every kind of resource" named the fault as a virtue.** It is what we want to leave: one thing said, five read out of it.

### What follows: three statements, each for its own question

| Statement | Question | Where it is right |
| --- | --- | --- |
| **"X is asking now"** | context | X calls Y as Y's client, and hands on its own number (F135). *Here X really is the client. That Y finds X's table, and works for X, is meant* |
| **"this one is mine"** | purpose | said of **the thing**, and it changes nothing about who runs or what can be reached |
| **"what I make in a call and do not claim is not mine"** | purpose, once for the library | the promise, as before |

- For a block, "mine" can mean that it goes into the pair (X, X) and not (X, A). **Owner and maker do not change.** *How it is said, at the making or afterwards, is open. No interface is proposed.*
- A switch "from now on for me", kept beside the name, would be shorter to use. But it would have to count for X only and not for Y, which X calls meanwhile. *Of the thing is cleaner.*
- **Neither K6 nor F135 needs the purpose.** Only the return while a library stays loaded does.

**A price of the first statement that I had not seen:** if X asks Y in its own name, Y's block belongs to the pair (Y, X). If X hands it to A, and X and Y are unloaded, A loses it: he neither opened Y nor asked. *For the number that is right, for the block it brings K6 back by another door.* X has to answer for what it hands on. **Not solved.**

## 3. The name of a period

**What it would represent, exactly:** *which blocks were made before the moment at which nobody was left who may have one.*

| Part of it | Whose fact |
| --- | --- |
| "nobody is left who opened it" | `lddemon`: it alone hears openings and keeps openers |
| "this block was made before that" | **the C library:** it alone makes blocks |

**So a number given by `lddemon` for the use of blocks puts a duty of the C library there.** `lddemon` would have to count time for somebody else, and the C library would have to ask at each making. *This is the mixing that the owner asks about, and it speaks against my proposal.*

**With memories by asker it is not needed (derived):**

1. A memory (Y, D) can go while Y is loaded only when **D has ended**. That is final: a name never comes back.
2. *After that* it is asked: *does anybody live who opened Y?* If not, then at that moment nobody has a block of it, by the proposed H1, and Y has promised that it keeps none.
3. If B opens Y a moment later, his blocks go into (Y, B). **They can not be among those given back.** He can not have been given one of D's either: nobody had it.

*So the answer need not be final.* If it is out of date it errs to the safe side: something stays until the next time.

**What is missing, then:**

| | New? |
| --- | --- |
| **a question:** does an opener live, whether it is loaded or not? | the fact is there, `lm_Openers` (**read**). Today's question mixes it with "loaded" |
| **a message** when the last one goes while it is loaded | yes, from the same place that tells `TNA_UNHELD`. *It says "ask again", not "for ever"* |

No new state, no second keeper. *Withdrawn: "a period with a name". It repaired a difficulty that came from putting everybody's blocks into one memory.*

**Only the promise makes this reachable.** Without it Y itself is a holder while loaded, and neither question nor message is used.

## 4. The proposals

### H1

**In force:**

> **Who may hold.** Every owner in whose name the library was opened, from that opening until nobody works in that name any more. Closing the library does not end it. Who never opened it does not count.

**Proposed:**

> **Who may hold.**
> (a) *Any block of the library:* every owner in whose name it was opened, from that opening until nobody works in that name any more. Closing the library does not end it.
> (b) *A block that the library made while it worked in somebody's name:* he too, from the making until nobody works in that name any more, whether or not he opened the library.
> (c) Nobody else. To whom a block was only handed on, without his having opened the library or had the block made, does not count.

### H8

**In force:**

> **Possession does not depend on memory.** The set of H1 is exact at all times. Missing memory may change the mechanism, never who holds or for how long. No block stays because of an owner who did not open that library, not even for a time.

**Proposed:**

> **Possession does not depend on memory.** For each block the set of H1 is exact at all times. Missing memory may change the mechanism, never who holds or for how long. No block stays because of somebody who is not in H1 *for that block*, not even for a time.
> *Reading:* that somebody had a block made says that he may have it, not that he was given it. What stays for this reason is no breach.

**Words that follow:** in H2, H3 and H4 (c), (d) "one of H1", "the last of H1", "an opening" and "last holder" would be read *for the block in question*. Their texts need no other change. H5, H6, H7 and H9 stay.

### What differs

| | In force | Proposed |
| --- | --- | --- |
| who opened | holds any block | **the same** |
| who had a block made and did not open (K6) | loses it when the library is unloaded and no opener is left | **keeps it until he ends** |
| the same, a process without a C library (near F125) | loses it | keeps it (*derived; F125 itself not checked against it*) |
| to whom a block was only handed on (*c2*) | does not count | **the same,** now said |
| a forgotten block after the unloading | goes with the last opener | **may stay longer: until the asker has ended too** |
| a cache of a silent library, filled in a stranger's call | the same | the same, *though he never had it* |
| exactness | one set for a library | one set for each block. *More to keep, and more that can be wrong* |
| for each client who had something made | nothing | a record; a look-up at each allocation in a library |
| missing memory | at the opening (H6, H8 short today) | **also at the first block for a client: a new place where H5 or H8 can be broken** |
| a task that never ends and asks | keeps nothing | keeps *its* forgotten blocks, once more with each loading of the library |

**No guarantee of the present text is taken from anybody who has it.** What gets weaker is the *return:* some blocks go later than today. By H4 (b) that is allowed growth, and it is named here.

### If it is not adopted

K6 has to be accepted as a loss by name, or remain a regression at the end of A5. A third way, that only *said* blocks are protected, leaves out every library of today.

## 5. Predictions, for trials that are not authorized

**Written before any code. Nothing here has been run.** Hosted x86_64, one CPU, our own test libraries; several CPUs and m68k open.

### E1. "X is asking now," for numbers

| | Case | Prediction |
| --- | --- | --- |
| **N1** | X hands its number to Y, says it is asking | written into X's file |
| **N2** | the same, not said | `EBADF`, as today |
| **N3** | X has closed the number, A has put a file of his on it; Y uses it | said: `EBADF`. **Not said: into A's file,** as today |
| **N4** | Y needs a number of A's in the same call | **refused.** *A limit: one call, one asker* |
| **N5** | Y writes to 1 meanwhile | not to A's output |
| **N6** | Y calls a function of A's, that uses A's number and `malloc()` | A's file, A's memory |
| **N7** | the last other thread of A ends meanwhile | A's end is not told until this task has left too |
| **N8** | Y makes a block meanwhile, X hands it to A, X and Y are unloaded | **lost for A:** the price of section 2 |
| **N9** | nothing is said anywhere | every result as in step 4 |

*Refuted if* anything of A's or of a third library is reached under X's name, if N7 fails, or if the finder of numbers has to be changed. **N4 or N8 worse than here would speak against the statement itself.**

### E2. Memory by maker and asker, for K6

| | Case | Prediction |
| --- | --- | --- |
| **M1** | `openers asker`, a C program and a process | both keep the block, and it goes at their end |
| **M2** | B forgets a block, B and all openers have ended, Y is unloaded, A lives and has one of his own | **B's goes, A's stays.** *C3 fails here* |
| **M3** | a block made for B, handed to A who opened nothing | gone (*c2*), as before |
| **M4** | Y keeps a cache, filled in A's call; Y loaded, A ended | the cache stays |
| **M5** | a thousand clients that give everything back | nothing grows |
| **M6** | a thousand clients that forget one block each | the block, and one record for each. *Over the bound of H9 at some number; to be measured* |
| **M7** | no memory for the record | *no prediction: the behaviour has to be chosen first* |
| **M8** | `malloc()` and `free()` for a program | the same time |
| **M9** | the same in a library | slower. *By how much is not known* |
| **M10** | the host test with a referee and planted faults | no difference; every fault found |
| **M11** | the suite, and steps 1 to 3 | no verdict worse; `lddemon` untouched |

*Refuted if* a note on each block is needed, if `lddemon` has to know askers, if a silent library loses something that it has today, or if a program pays.

### E3. Return while the library is loaded

Only after a decision on the promise. *The point to be tried first:* D has ended, the last opener goes, B opens at that very moment and is given a block. **B's block stays, D's goes, in every order of the two messages.** One failure refutes section 3, and the period would have to be looked at again.

## 6. For the owner

1. **H1 and H8** as proposed: adopted, changed or refused?
2. **Missing memory for the record:** which of the three evils of section 1, if one allocation should not be possible?
3. **"X is asking now"** is a statement about context and has the price N8. Is it worth a trial for F135 on these terms?
4. **The word for purpose** may wait. K6 and F135 do not need it.

*My recommendation:* the wording as a basis for E2, E1 on test libraries only, and E3 together with the promise later.
