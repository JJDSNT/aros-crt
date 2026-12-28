# Resource tracking, completed: does the idea of 1996 stand?

2026-12-28. The owner's question is not who had an idea first, but **whether that architecture can carry what we need**. So it is treated here as a hypothesis like our own, and attacked in the same way. H1 to H9 and all implementations are untouched. Marks: **read**; *model*; **shown** in AROS; **H** hypothesis; *open*.

Below, **T** is that idea, completed. **P** is part 2 as it is, with its known faults repaired.

> **Continued: T and part 1 have [a common core](common-core.md). The opposition of T and P in section 7 is not kept up.**

> **Corrected:** points 2 and 3 are too strong. The judge was H1. If a right ends with closing the library, [three of the four changes are not needed](ground-of-h1.md#6-the-initiative-of-199697-in-this-light). And in 1997 the code that asked *wrote* the note, while the *task* was charged: noting for whose code asks is a step of ours.

*2026-12-28: [the code of 1998 was run](tracking-of-1998-run.md). It notes openings of libraries, which this page did not weigh; and what we call its limits below is in part H1's.*

## In short

1. **No contradiction was found between the intention and H1 to H9.** What fails are single rules of the *mechanism*, and each has a replacement that keeps the rest.
2. **Four such changes are needed, and each one is.** *Model:* of all combinations of four traits, exactly one meets H2, H3 and H5.
3. **One trait of 1997 is better than ours:** the note is made *by the code that asks*, not by the task that runs it. Tried in AROS, **it removes the loss of F99.**
4. **One wide reading does not stand:** free *everything* a program has left, for all programs. That would break legitimate ones. *Taking notes of all is not affected, and the version of 1997 asked each program first.*
5. **T goes on as an alternative, on equal terms.** Much of part 1 would fit into it. *Not chosen, not shown to be simpler in the end.*

## 1. What the design was

Taken from the code and texts of 1996 to 1998, without what we would like to see there:

| Trait | Source |
| --- | --- |
| **R1** *"The OS takes notes about allocated resources"* | manual. On its first day the note was **in exec itself**, in `AllocMem()` and `FreeMem()` ([630461a3a3](https://github.com/aros-development-team/AROS/commit/630461a3a3)) |
| **R2** the notes hang on exec's record of the task | `iet_RT` |
| **R3** one form of note for all kinds; for each kind a table of functions: get, free, find, check | `RTDesc` |
| **R4** what is left at the end is given back, in an order of kinds (windows before screens) | `RT_IntExitB()` |
| **R5** a thing may be noted as *borrowed*: to be used, not to be freed | `RTNF_DONT_FREE` |
| **R6** the note is made in the code that asks, and knows file and line | the macros |
| **R7** each use can be checked against the notes | `RT_Check()` |

**A correction of ours.** We had written that only programs compiled for it *could* take part, and that this was the design. The manual says otherwise: *"It could be built into the OS, too, but it would be hard to gather the information where an error occurred."* **It was a choice for the sake of better messages.** And in 1998 its being switched off was entered as a *bug* ([BUG000037](https://github.com/aros-development-team/AROS/commit/28767cb71a)), not as a decision.

## 2. What was a limit of the design, and what was not

| Limit | Kind | Why |
| --- | --- | --- |
| nothing is freed after a crash | **incomplete** | the data could be reached from outside; the step was announced |
| the functions that free are in the program | **placement** | in the system they outlive it, as in the first version |
| no locks, fixed list of kinds, order by kind only | **implementation** | nothing rests on them |
| tracked nothing after 2000 | **circumstance** | generated headers |
| **one account for each *task*** | **rule of the design, replaceable** | a Shell runs many programs in one task |
| **noted for the task that runs** | **rule, replaceable;** R6 has the remedy | a library runs in its callers' tasks |
| **the lender does not wait for borrowers** | **rule, replaceable** | R5 marks them, and nothing counts them |
| **a note is allocated when a thing is got, and if that fails, the thing is refused** | **rule, replaceable at a price** | against H5. *For memory the note can be part of the block. For an opening it can not* |
| a raw address can be passed on unseen | **intrinsic, to every alternative** | why H1 names openers, not possessors |
| who asks can not be seen from exec, if the code does not say so | **intrinsic for old binaries,** to every alternative | *open:* the return address, which `lddemon` notes already for programs that start |

## 3. Refutation by trying all

[`track`](../tests/part-2/model/track.c), [output](evidence/part-2/step-5-track.txt): every history of up to 10 events, 426 968 of them. Two programs one after the other in a Shell, one in a task of its own, a library loaded up to twice.

| Account of | Noted for | Borrowed, until | Without memory | Lost, by H1 | There for nobody | Refused |
| --- | --- | --- | --- | --- | --- | --- |
| **task** | **who runs** | **not counted** | - | 3696 | 8728 | 0 |
| run | who runs | not counted | - | 20 632 | 0 | 0 |
| run | whose code | not counted | - | 15 992 | 0 | 0 |
| run | whose code | the library is closed | room before | 15 992 | 0 | 0 |
| run | whose code | the borrower ends | *refuse* | 0 | 0 | 12 010 |
| run | whose code | the borrower ends | *not noted* | 6792 | 0 | 0 |
| *task* | whose code | the borrower ends | room before | 0 | 8728 | 0 |
| **run** | **whose code** | **the borrower ends** | **room before** | **0** | **0** | **0** |

*First row: 1997, completed as planned. Last: all four changed.* **Take back any one of the four, and it fails.** With *who runs*, borrowing can not help: the library's account does not have the block.

**Mind what this shows.** The judge is our own contract, so it was to be expected that something meets it. *What was not known beforehand is that nothing else of 1997 has to go.* No threads, several CPUs, order of ends or costs are in it.

## 4. R6 against F99, in AROS

[F99](rights-and-their-ends.md#1-closing-and-opening-again): a library opens its C library in a call by A, so the memory is noted for A, and B loses his block. `again` *x* is the same, but the library *says for whom* it opens. It uses what part 1 has already; nothing in AROS was changed. x86_64, one CPU, hosted.

*Predicted before the run:* the block stays whole, and F98 shows in its place, as `lddemon` does not know the new memory either.

| | B's block after unloading | Stays for good |
| --- | --- | --- |
| *u*, noted for who runs | **lost** | 0 |
| *x*, **noted for whose code** | **whole** | **78 480 bytes: F98** |

**Both came true.** So the wrong name is the cause of F99, and F98 is a fault of its own. *In a library that is compiled anew, the C library's own startup code could say it. An old binary keeps today's behaviour.*

## 5. Against H1 to H9

| | T, evolved | Rests on |
| --- | --- | --- |
| **H1, H2** | yes | *model;* old binaries that open in a call: no, *as with P* |
| **H3, H4** | H3 yes; of [H4 as corrected](h4-corrected.md) (c) and (d) yes, **(a) and (b) not shown** | *model; it counts no bytes* |
| **H5, H6, H8** | only with *room before*. That is the question of J and of plain entries, **the same one as ours** | *model;* open in AROS |
| **H7** | the walk over the notes at the end allocates nothing (**read**). What must wait, a file, has to be apart, as in part 1 | *open:* several CPUs |
| **H9** | as for the form of the relation. T neither helps nor harms | [reasoning](four-questions.md#3-what-the-bound-says-and-what-h9-says) |

**The other troubles of the C library:** bases left by `Exit()` are notes of what is one's own (F72). F91 and F98 are borrowed notes that are missing. *Not touched by T:* `vfork()`, streams that have to be written, F95.

## 6. The one contradiction found, and its reach

*"The OS closes resources if they are no longer used."* **For memory of exec, nobody can know that,** and the end of the program does not say it:

- a program sends a message that it allocated, and ends; the receiver frees it. Legitimate;
- a program installs a patch and leaves it in memory. Legitimate, and common on the Amiga.

An automatic end for *all* resources of *all* programs would break these: against our invariant of compatibility. **What stays possible:**

- *noting* everything, and freeing only what has an owner by contract. `malloc()` has: C ends it with the program;
- freeing for those who asked for it. **That is what 1997 did.**

*So the contradiction hits a scope, not the architecture. It hits P just the same, if somebody widened it.*

## 7. Simpler than ours?

**Set side by side, much of part 1 is already of this kind:** an account, notes with a function for the end, the present account at the task, *even in the same field*.

| | P | T, evolved |
| --- | --- | --- |
| Account of a run or module | `TaskOwner` | the same |
| A thing of one's own | `OwnerClient`; openings at the start in a table of their own | **one kind of note** |
| **Borrowed** | *built out of other things:* an artificial owner (`TOK_HELD`), holder, holder's note, reserve for unknown ones, sign for `lddemon`. Some 220 lines there, 36 in `stdc` | **a second kind of note, and a second count in the account** |
| For whom | the task that runs | whose code asks |
| Library's memory | found once, at the end of the setup | noted when made. *So F98 can not arise* |

- **What speaks for T:** borrowing becomes a notion of the account, instead of a construction beside it. This is what [`ends`](../tests/part-2/model/ends.c) had found from the other side: *one record, two counts*.
- **What we can not say:** that it is simpler once built. The 256 lines do not vanish: the pairs, the room for them and the locks remain. *No line of T exists in AROS.*
- **T against P is not old against new.** Both need the same four rules. P has two of them (account of the run; until the borrower ends) and lacks two (whose code; room before). **The true difference is one: is borrowing part of the account, or built beside it?**
- **A danger of T:** its generality. Files, windows and checks of each use are not needed for the C library, and would be a new front. *T is considered here for the C library only.*

## 8. How to refute T next

1. **Whose code:** find who acts for whom in calls, callbacks, threads made in a call, `vfork()`. *If one common case can not name itself, R6 falls as a rule.* Try the return address for old binaries, and expect it to fail where a stub lies between.
2. **Two counts, with threads,** missing memory, removal by others, F98 and F99: T and P under the same judge.
3. **Rings:** two libraries that borrow from each other. In `ends` it held only if a borrower lets go at his *second* end. T must do the same.
4. **A library with one base for each opener:** the borrower has something from *one* base (S6).
5. **Size:** T's core written out as a model and counted, and P repaired and counted, by the same rule. *If T is not smaller or clearer, its main reason is gone.*
