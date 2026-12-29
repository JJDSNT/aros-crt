# Which duty belongs to whom? The whole architecture, seen after the experiments

2026-12-28, asked for by the owner. **The aim is not a smaller implementation, nor the repair of single faults of the CRT, but to understand whether duties and borders in AROS stand where they should,** and where our own solutions make up for gaps of other levels. So this page is ordered by duty, not by implementation: *it should stay true whichever one is chosen.*

Nothing here is an oracle: not AROS as it is, not our parts 1 and 2, not 1997, not other systems. **A proposal for deliberation; no decision.** Revises [who is responsible](who-is-responsible.md). Marks: **run** (hosted x86_64, *one CPU*, unless said otherwise); *model*; **read**; **H** hypothesis.

## In short

1. **What we found most often is one pattern: a component guesses a fact that another one knows.** It explains R, M, E and the threads. *It does not explain H1, F99, nor what follows from memory that is missing.*
2. **"Shared" was one word for four things:** identity, news of an end, the time of use, and the policy for a resource. The first two need a common place. The third has a different owner for each kind of use. The fourth is each service's own.
3. **The common part that these experiments show to be needed is small, and none of it is an account of ownership:** a word that names for whom a task works; news of an end; *"nobody is in this code any more", said from outside;* and, by reading, exec's "it has stopped on every CPU".
4. **To have the information in a common place is not to use it.** Part 2's owner knows that a thread lives. `dos` closes the libraries all the same, and the thread crashes (**run**).
5. **What could still ask for a common account is H1**, and it is undecided whether H1 is a need or a premise of ours.

## 1. The duties

| Guarantee | Who knows the fact | Who makes up for it today | Evidence | What would refute this |
| --- | --- | --- | --- | --- |
| **one program is told from the next** (R) | `dos` | genmodule and `stdc`, by return addresses | **run** | a run that `dos` does not start |
| **a library works for itself in its set-up** (M) | `lddemon` | libraries with ways out of their own | **run** | - |
| **in a later call** (C, F99) | *only the library's code* | nobody can | **run:** naming cures it | a rule that is right for silent source |
| **what the startup code had opened** (E) | the startup code | *our part 2*, by return addresses again (F84) | **run**, [exit by statement](exit-by-statement.md) | a start that fails half-way and leaves something else than an ordinary end |
| **the program's libraries are in use by a thread** | `libpthread` | nobody | **run**, [who leaves last](who-leaves-last.md) | threads made by `CreateNewProc()`: *seen by neither architecture* |
| **the program's code is in use** | `dos`, which loaded it and has a record of it, *if told* | nobody | **run:** [every use of `RunCommand()`](who-leaves-last.md#the-code-without-the-shells-conventions) | code that `dos` did not load |
| **nobody runs in this code any more** | only who called it | `libpthread` says "finished" while still inside | *model*; **run** | a way to say it from inside |
| **a task has stopped on every CPU** | `exec` | `task.resource`, in front of `RemTask()` | **run on several CPUs,** [narrower than we thought](what-only-exec-knows.md) | - |
| **a base can be found by who opened it** | genmodule's code, in a word of the task | nobody: the failure to write that word is ignored | **run**, F104 | - |
| **what a heap, a stream, `errno` is, and how it goes** | CRT | - | - | - |
| **a block outlives its library for who opened that library** (H1) | the opening: `lddemon`. *The need: nobody has said so* | part 2, holders | **run**; ground undecided | classic and present contracts; F85, c2 |

**Where we made up for gaps of other levels ourselves:** return addresses in step 3; `TOK_HELD` and the notes in `lddemon`, for a core that knew one kind of holding; `RemTask()` replaced from outside. *And one thing the small build does as well:* it keeps records on the stacks of tasks and takes them away in `task.resource`'s `RemTask()`, which is right only if the task has stopped.

## 2. Confronted with what we had learnt

| | Says | Does the new form meet it? |
| --- | --- | --- |
| **F95:** records on a stack, in a list of all | they have to go before the stack goes | on one CPU yes: `RemTask()` takes them out. **On several CPUs open:** it is the same moment that only exec knows. *So F95 was no slip of part 1 but a border: whoever puts records on stacks depends on exec* |
| **1996-97** | the right question, *for whom?*, and the place for the answer, a word in the task. The freeing was code of the program, which may be gone by then | the statement of the startup code **has the same weakness**, and needs that `dos` calls it while the code is still there. After `RemTask()` or a crash nothing is given back, *as in 1997* |
| **RTEMS** | taking the records away is a step of thread termination in the kernel; dependents hear first | supports exec's duty. *Its code never goes, so it says nothing about unloading* |
| **Plan 9** | each kind of resource counts its own users | that is the count in `libpthread`. **Against it:** there the kernel counts, and a process can not vanish without being counted down. Ours can (`RemTask()`): then all stays |
| **RISC OS** | the module says who it is, at each entry | C is a duty of the library, or of generated code |
| **Windows** | run-down protection: "may still be used, no new users". At the end of a process, do not free what stopped threads had in hand | the first is our count. The second is why the libraries must not be closed at `Exit()` |
| **MorphOS, FreeBSD** | years of faults in order at an end, and in hooks that take themselves out | a warning: our order rests on the list of libraries and has been run on one CPU |

*All other systems by reading, some of them only their documentation.*

## 3. Would it still be AROS?

*The owner, the same day:* before, we looked for an architecture that satisfies our invariants for the CRT. Now we also ask **how these guarantees can come from AROS's own architecture as it evolves.** No general resource management is to be put upon it, and its character is to be kept.

### Exec and dos: a stricter question

They carry the interfaces and contracts of classic AmigaOS. That does not make their present code unchangeable, but a change of duty there needs more: the [four questions](who-is-responsible.md#4-the-criterion-for-changes-to-exec-corrected) (can the lack be told without the CRT; would it be one with another alternative; can only this component guarantee it; is there one sentence that it would then keep) **and a fifth: what could a classic program see?**

| Change | Four questions | What a classic program could see | |
| --- | --- | --- | --- |
| **exec** tells "it has stopped on every CPU" | yes, all | nothing: a moment inside `RemTask()`. *What is told must not wait or allocate* | **grounded;** by reading only |
| **dos** marks beginning and end of a run | yes, all. *`secSetUIDBegin()` and `secSetUIDEnd()` show that dos does tell already* | nothing | **grounded;** run |
| **dos** lowers a count when it is out of the code | yes: *"nobody is in this code any more"* can be told without the CRT | nothing, unless the code asks for it | **grounded in its need; the form is open.** One word in a private record |
| **dos** closes a program's libraries by itself (step 3 of part 2) | **no:** it needs return addresses, and the startup code knows better | what `Exit()` leaves is documented; it chose cautiously | **not dos's duty** |
| **exec** keeps an account of memory or openings for each task | **no**, not the third | *much:* on classic systems memory and openings of a task stay when it ends, and may have been given to others on purpose | **against the character of the system** |

**What existed already:** `dos` keeps a record of every seglist that it loaded, and looks it up when it unloads. *The surviving thread needed one more note in it, no new interface. That is a hint of evolution and not of a foreign body.* Our first form used `cli_Module` and `pr_SegList`; it served the Shell and processes only, and wrote into data of others.

### The initiative of 1996 to 1998: three questions

*From [its history](what-iet-rt-was.md), [the comparison](convergence-1997.md) and [its code, run](tracking-of-1998-run.md). It has a weight that other systems have not: it was born in the building of AROS. It is no oracle for that.*

**Was its intention coherent with the system?** *In its form, yes; in its full aim, only in part.*

- It was **voluntary**: only a program compiled for it took part. So no classic program saw anything, and the rule "what you open, you close" stood. That is the character of the Amiga.
- It put the *place* in exec's private record, and the *knowledge* (file, line, how to free) in the code that has it. The same division as in our table.
- The paper of 1997 goes further: stop a process *at any time* and free what it had. **For every program that would be against the classic contract. For what a program itself has put on record it is not.**

**Were its limits intrinsic?**

| Limit | |
| --- | --- |
| nothing freed after a crash; the second `RT_Init()` | **circumstance:** a step not taken, and a mistake |
| no run within a run; noted for who runs | **of the design, not intrinsic:** 15 lines more, and the outer account is kept |
| the freeing code goes with the program | **of the design.** Mended if a component that stays does the freeing, or `dos` calls the code while it is there |
| no threads, no several CPUs | **not thought of.** Open for us as well |
| a note needs room; the running task does not show for whom | **intrinsic** |

**Can it be evolved with what is known today?** *In part it has been, without our having set out to:* the word in the task, set aside and brought back, is what R, M and C use; the small build has a number in it in place of an account. **What we left out is the one thing it was made for:** to give back what a program had on record *when that program can not do it itself.* Part 1 can; the small build and AROS can not.

> **H, [weighed since](record-and-recovery.md):** *a voluntary record of a run, in the place of 1997, with what the startup code and the C library have opened themselves, gone through by a component that stays.* It would not see what a program opens by its own calls, so the classic contract stands. **What may refute it:** what is on record is reached through code or memory that has gone; H5, if a note needs room; a use that goes on in a thread. *If it needs an account of ownership after all, that is an argument for part 1.*

## 4. What stays necessary of the earlier work

| | | Why |
| --- | --- | --- |
| **needed** | R, M, E as facts; a block that knows its pool; H1 to H9 as criteria; the tests; parts 1 and 2 as the reference | each was left out once, and its failure came |
| **needed, but smaller** | the news of ends: hooks that exist, called outside the lock | [run](one-mechanism.md); *not on several CPUs* |
| **needed only if H1 stays** | holders in `lddemon`; owners that outlive their module; most of part 1's account | nothing else asks for them any more, *in what was run* |
| **not needed for its first purpose** | return addresses (genmodule, step 3); the closing in `dos` by place of call; `TOK_HELD` for rule Q | the fact is said by who knows it |
| **not shown either way** | the account as protection when a task is removed or crashes | *nobody else can give back what such a program had.* Part 1 can; the small build can not |

## 5. Hypotheses refuted, or narrowed

| Hypothesis | |
| --- | --- |
| "libraries that outlive something justify a common layer" | **refuted** for rule Q, and for threads that outlive their program |
| "the simple form needs nothing common for threads" | **refuted too.** Counting alone, inside `libpthread`, fails in the *model*: code that says "I have gone" is still running |
| "a shared account makes sure that nothing goes too early" | **refuted as stated:** only if every closing asks it |
| "`libpthread` says no, that is enough" (our own first form) | **refuted:** nothing ever came back, and the Shell unloaded the code all the same |
| "equal results in the suite, equal architecture" | **refuted** again: it sees neither F104 nor a surviving thread |
| "the regression at the start without memory is the small build's own" | **corrected:** the fault is upstream's; the small build only met it earlier |
| "the wrong level explains our complexity" | **narrowed:** half of it |

## 6. Alternatives that deserve to be opened again

1. **Exec tells that a task has stopped, on every CPU, before its memory goes.** [Tested since, unchanged AROS](what-only-exec-knows.md): exec keeps to it itself, but for F105. Only two things need its word: records in the memory of a task that is removed by others, and the end of a task that ends by itself.
2. **`dos` tells that it has left a program's code.** One word in this test; the general form is a small counter of users, as in run-down protection. *Who else needs it:* the five components that ask "has my worker left my code for good?" ([identity and ends](identity-and-ends.md#4-the-components-one-by-one)). **H:** the same guarantee, not the same place: they are not called by `CallEntry()` of a program.
3. **H1 with the fact from `lddemon` and the policy in `stdc`,** *beside* the examination whether H1 is a need.
4. **A place for a task's words that can not be missing.** Today the first use may have to ask for memory, *also in the middle of a call through a base,* where no answer is possible (F104). Exec could give it at the birth of the task. *A contingent limit in the sense of principle 16.*
5. **A program that takes over `posixc`'s bases** in place of exchanging them. The exchange was the one extra duty that the statement had to undo.
6. **What to do when nobody can say anything any more** (`RemTask()`, crash): the account of part 1, the voluntary record of [section 3](#the-initiative-of-1996-to-1998-three-questions), or as today. *A question of contract, before one of mechanism.*

**Order proposed, by what decides most about borders:** 1 (done, tests only), then 6 with the record of 1997 (done with test programs: [a removed program](record-and-recovery.md#6-tried-a-program-that-was-removed)), then 2 and 3. *Before each: which duty, whose, what a classic program could see, what would refute it.*

## 7. What this page can not say

- Nothing of the small build has run on several CPUs, m68k or AArch64. The *model* of the last user assumes one order of memory seen by all.
- We came to these borders from failures of the CRT. That is a bias. `bsdsocket` (F102) and `dnssd` are the only cases from outside, one of them by reading.
- One run for most cases.
