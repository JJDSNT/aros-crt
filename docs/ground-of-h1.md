# Is H1 a need, or a premise of ours?

2026-12-28, asked by the owner after the [independent evaluations](evaluation-1.md). **H1 to H9 stay in force as approved, and nothing in AROS was changed.** This page examines two of them. Marks: **read**; *model* (build machine, one thread); **shown** in AROS or on classic systems; **derived**; *open*.

> **Continued 2026-12-29:** [H1 on the second approach](memory-after-a-library.md): three guarantees in one sentence; two of them kept by `stdc` alone, run.

## In short

1. **The part of H1 that costs almost everything has no sufficient ground so far:** *"Closing the library does not end it."* None of the three sources that we cite says it. The step from them to H1 was ours, and it was presented to the owner as if the sources carried it.
2. **The rest of H1 stands:** the system sees openers, not possessors.
3. **As long as somebody has a library open, it can not be unloaded.** So H1 protects one situation only: *a block is used after its user has closed the library, and the library has been unloaded.* No program and no interface that needs this was found. **That is no proof that there is none.**
4. *Model:* without that part, **the core of part 1, unchanged, meets the judge.** No relation, no loans, no room before the opening.
5. *Model:* of the four changes that we called necessary for the design of 1996/97, **three were needed only because of H1.** One is left: a thing is noted for whom the code works, not for who happens to run it.
6. **H4 contradicted H2 as it was worded.** M2 and M3, its ground, have a condition that was lost on the way. [Corrected since](h4-corrected.md). *That was a fault of H4, no argument against H1.*
7. **Dropping that part is not free:** some blocks that unchanged AROS keeps today would be lost. *That is for the owner to decide, with better facts than we have now.*

## 1. Where H1 comes from

| Cited ground | What it says (**read**) | Does it carry "closing does not end it"? |
| --- | --- | --- |
| **QA-044** | memory passes between a program and a library, and is released *by the rule that the interface states* | **no.** Nothing about the time after closing or unloading |
| **E3** | what was handed on is not touched by the end of *the run* it left | **no.** It is about the end of a run, not of a library |
| **U2** | a block given to a client outlives the library | **yes**, and it was accepted. But its own grounds are QA-044 and T30 |
| **T30** | a test of ours. One case closes the library, has it unloaded, and then looks at the block | **circular.** It tests our reading. Its ground is the owner's principle, *"valid while somebody legitimately has to do with it"*. **Whether somebody who has closed still has to do with it legitimately is the very question** |

The owner's first criterion for F91 says "as long as a *legitimate holder* may use it". H1 filled in who that is. *The owner approved H1, but we did not say that this step was a choice.*

**One measure was not applied to all.** *c2* and F85 were accepted as losses because no text promises them, classic practice loses them, and what keeps them came with #1809. **All three hold here too.** One difference is left: this user did open the library once.

## 2. What speaks for it, and what against

| | Evidence | |
| --- | --- | --- |
| **against** | libnix on AmigaOS 2.0 and 3.1: B opened the library, closed it, it was unloaded: **the block is lost** ([runs](handed-on-contracts.md#2-3-the-classic-system-as-predicted)) | **shown** |
| **against** | AROS gave a library's pool back at its unloading from 2013 until #1809 (2026-10-25) | **read**; pools of before #1809 put back: *k* and *K* lost, **shown** |
| **against** | Interfaces in the tree that promise release with plain `free()`: **two found**, `utf8proc_map()` and its relatives, and `lzma_str_from_filters()`. Neither says a word about use after closing. utf8proc even advises its own `utf8proc_free()`, *in case the application is linked to a different C library* | **read** |
| **against** | The code in the tree that opens expat, z1, bz2 or jfif by hand: those looked at release before they close (`readprefs.c`, `dmg.c`, `uvc_jpeg.h`). No caller of the functions of utf8proc named above was found in the tree | **read**, a sample |
| **against** | Libraries that the startup code opens are closed after `main()`, destructors and exit functions of the program (`initexitsets.c`). *Ordinary code of such a program can not come later.* Its threads could | **read** |
| **against** | Where each module has a C runtime of its own, as in one way of building for Windows, the [documentation](https://learn.microsoft.com/en-us/cpp/c-runtime-library/potential-errors-passing-crt-objects-across-dll-boundaries) warns against passing such blocks at all | external |
| **for** | **Unchanged AROS keeps the block in some cases:** *K* on both targets, and *k* on m68k (there for good). Two months old and, as far as we can see, a side effect. *But a program can see it* | **shown** |
| **for** | `AllocMem()` and `AllocVec()` blocks do survive the library. Somebody may expect the same of `malloc()` | **shown** |
| **for** | On systems with one heap for each process, blocks survive `dlclose()` in practice. *AROS has no `dlopen()`*, so such code does not arrive unchanged | external; **read** |
| **for** | A small helper that opens a library, fetches a string, closes and returns the string is easy to write. **It would work for a long time,** as a library is unloaded only later, when memory is short. *A silent fault that depends on the load of the system* | **derived**; none found |

**So: doubtful as a general guarantee, not refuted.** The searches went through the tree by words, not through programs of third parties.

## 3. What hangs on it

*Contract O, for comparison only:* **who has the library open holds its blocks, until he closes it.** The account of openings exists since 1985, as a number, and it is enough: *whoever has not closed keeps the library loaded, and with it the memory.* It also works in a chain. A opens X, X opens Y: a block of Y that X gave to A is safe as long as A has X open, *without A having opened Y.*

*Model* ([`premise.sh`](../tests/part-2/model/premise.sh), [output](evidence/part-2/step-5-premise.txt)):

| Core | Judge | Too early | Too late | Never back |
| --- | --- | --- | --- | --- |
| part 1, **unchanged** | O | **0** | **0** | **0** |
| the same | H1 | 143 344 | 0 | 0 |

*The second line is no fault of the core.* It is the price: all situations of "closed and unloaded" in 1.1 million steps.

| | Under H1 | Under O |
| --- | --- | --- |
| pairs of owner and library, room before the opening (F91, J, entries, loans) | needed | **no object** |
| what an unloaded library may keep (H9), growth over loadings | needed | **no object**; the memory goes with the library |
| when may a closed C library's memory go (rules M, N) | [a study of its own](closing-the-crt.md) | it stays while the library is loaded, then goes |
| `TOK_HELD`, holders in `lddemon`, reserve for unknown ones | about 400 lines in the two commits that brought them | *mostly without use; to be shown* |
| **in whose name is it noted (F99)** | needed | **needed, and now the main question** |
| ends of runs and threads, bases left open (F72), streams, F95 | needed | needed |

**Limits.** One thread, no AROS. F99 is assumed to be solved in both. A program that ends *without* closing leaves the count too high; then the library stays, as in classic AmigaOS, until F72 is dealt with.

## 4. H4, after M2 and M3

| | Words |
| --- | --- |
| **M2, M3** | no growth with the number of runs, or of loadings, *"if client and library give back what they took"* |
| **M4** | forgotten blocks cost what they are, and a bounded addition |
| **owner's criterion 3** for F91 | "nothing grows by repetition" |
| **H4** | "**Nothing grows by repetition,** neither with loadings nor with openings, with memory or without" |

**The contradiction (derived; found apart by two evaluators).** A Shell lives on. A library is loaded 1000 times, the Shell opens it each time, and each loading forgets one block. H2 keeps 1000 blocks. H4 forbids it. *Our own table for the relation showed this growth, and we did not go back to H4.*

**What went wrong:** H4 cites M2 and M3 and drops their condition. The criterion of the owner was about F91, where *our records* and blocks without a holder grew. Read so, the three agree.

**Second proposal, in force since 2026-12-28 by the owner's decision:** [H4 corrected](h4-corrected.md), with the readings and the results judged again. It takes M2, M3 and M4 back word for word where possible:

> **H4. Growth.**
> (a) While client and library give back what they took, nothing grows: neither with the number of runs, nor of openings, nor of loadings, with memory or without. *That includes the system's own records.*
> (b) What was forgotten costs what it is, and a bounded addition for each library that was unloaded (H9). That includes the records kept for it.
> (c) Nothing stays for which there is neither a block nor an opening.
> (d) What stays by (b) goes with its last holder (H3).

| Test of the wording | |
| --- | --- |
| Shell, 1000 loadings, one forgotten block each | allowed by (b): 1000 blocks, and at most 1000 bounded additions. *H2 and H4 no longer contradict* |
| F79, F91: memory nobody has a right to | **forbidden** by (c) and (d). *The criterion of the owner is kept* |
| F98: 78 480 bytes for each loading, for a few forgotten bytes | **forbidden** by (c), as nobody has a right to it any more. *Corrected: we had said by (b)* |
| a tidy program that opens and closes 1000 times | nothing may grow, (a) |

*Our first proposal was wrong in one point:* it said that the system's records never grow. Under H1 each unloaded library with a forgotten block needs a record, so they do. *What is weaker than H4 today:* growth by forgetting is allowed, and named. **M2 and M3 do not speak of a library that closes its C library again and again while loaded;** [proposed apart](closing-the-crt.md#6-the-right-of-the-library-itself), not slipped in here.

*It hides nothing:* under H1, forgotten blocks of a library that is loaded again and again **do** grow while one opener lives. Under O they do not. Without H1 the original H4 can be met to the letter.

**Two smaller faults of wording,** also from the evaluators: H8 says that no block stays because of somebody who did not open the library, *but the library itself keeps its memory while it is loaded.* And H3, "also what the keeping of accounts took", can not mean the note that somebody opened a library that is still loaded: under H1 a later block may be his.

## 5. Between the two

| | Contract | Gains | Loses |
| --- | --- | --- | --- |
| **H1** | until nobody works in the opener's name | safest for old code | the whole relation; private leftovers are kept for people who never saw them |
| **O** | until he closes | simplest; nothing new in the system | the silent fault of section 2 |
| **S** | **the library says "this is mine"**; all else as in H1 | the only way that separates private from given | a new interface; somebody has to read each library; the relation stays |
| **S'** | **the library says "this is given"**; all else as in O | the price is paid by the few who promise more | a new interface; an old library that promises more stays unprotected |
| **L** | a library with blocks still out **is not unloaded** | no relation, no names; even a stranger's block is safe, also functions and constants of the library. *Nothing grows with loadings, as there is only one* | one forgotten private block keeps the code for good: against H3 and H9 |
| **W** | at unloading, wait for everybody who lives | no names needed | kept for people who never opened it: against H8. System tasks never end |

*Two evaluators brought S or its reverse apart from each other, and our pages had put it aside with one line: "no library makes one today". That is a reason for a default, not against the way.* **None of them is proposed here.** New interfaces need a decision of the owner.

## 6. The initiative of 1996/97 in this light

We had written that four of its rules have to be replaced, and that "each one is needed". *The judge was H1.* The same rules and the same 426 968 histories with judge O:

| Rule of 1996/97 | Under H1 | Under O |
| --- | --- | --- |
| noted for the task that runs | has to go | **has to go** |
| the lender does not wait for borrowers | has to go | **can stay.** It was sound: *who has it open keeps the lender anyway* |
| no memory for the note: refused | has to go | no note is needed for what is borrowed |
| one account for each task | has to go | *this model does not ask for a change.* It looks at library blocks only. **For a program's own things the run is still needed:** a Shell runs many programs in one task (**shown**, R0) |

**So its mark "borrowed: not to be freed by you" may have been the right size for the need.** We had counted it as a gap. What its level could simplify, as hypotheses:

- **One account and one kind of note,** kept by whoever takes notes of all: its own things only. Borrowing is no note at all.
- **What it needs from exec** is small: tell when a task ends, and once more when no CPU runs it any more; perhaps room in the task's record. *Whether the account itself lies there is a separate question.* Exec tells such an end today only to a parent that asked for it, and for a task that ends itself while it still runs on its stack (**read**, `exec_util.c`, `remtask.c`).
- **What it does not know:** runs, which belong to dos, and in whose name code works. *These two stay whatever the level is.*

*This does not show that the design of 1996/97 is right, nor that it belongs into exec.* It shows that we had judged it by a demand that is itself in question.

**2026-12-28: the code of 1998 has been run since.** [Which limits are its own, and which came from us](tracking-of-1998-run.md).

## 7. What would decide

1. **Look for the user.** Programs and libraries of third parties for AROS and classic systems: a block of `malloc()` from a library, used after closing it. *One legitimate case found: H1 has a ground, and we learn how exact it must be.* **Begun 2026-12-28:** AROS's tree and 19 repositories, by text. One user of a block after closing, `icon.library`, and that against the text it uses; [no legitimate one](closing-the-crt.md#5-survival-seen-and-survival-promised). *Weak evidence: the search sees only functions that open and close themselves.*
2. **Measure on the unchanged system,** without changing it: which blocks are out when the last opener closes a library, whether they are private or given, and whether anybody touches them later. For real libraries under a normal desktop.
3. **Names** (F99), as it is needed under every contract: who runs, whose code asks, and who is meant. In calls, callbacks and threads.

If 1 and 2 find nobody, it is for the owner to say whether "closing does not end it" is kept as a deliberate protection, *with its price known*, or given up. **Finding nobody does not decide it by itself:** what unchanged AROS keeps today would change ([compatibility](behavioural-compatibility.md)).
