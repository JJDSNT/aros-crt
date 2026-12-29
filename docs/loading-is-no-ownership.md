# Loading, opening, asking: which relation gives a right to a block?

2026-12-29, asked by the owner after the [convergence](convergence.md): X opens Y *in the name of A*; X opens Y *for itself* and later hands something to A; A *only loaded* X. And: can "a correct program must not depend on who loaded a library first" be the ground of G3? **H1 to H9 are unchanged. H8 and G3 stay open on these points.** Hosted x86_64, one CPU. Marks: **run**, *model*, **read**, **derived**, **H**.

## In short

1. **The hypothesis holds: loading gives no right to what the loaded library uses.** Where AROS keeps a block of Y for who had loaded X, *the same program loses it as soon as somebody else had loaded X or Y before* (**run**).
2. **The apparent contradiction between H8 and compatibility comes from putting three situations into one.** In the first there is none. In the third nothing legitimate is lost. **Only the second is a real question,** and there *opening* is as poor a measure as *loading*.
3. **There is a fourth relation, which M.2 had and we had put aside: in whose name the block was asked for.** It tells a block handed on from a private one without a new interface. Now in the synthesis as an option, **run**.
4. **The principle does not carry G3 alone.** It says that all users are to be treated alike, not how well. *It does refute G2 without G3 as a guarantee to programs.*
5. No text was found that promises G3. The one that seemed to, AROS's own on `malloc()`, **is no ground**: for 13 years it carried a note that excluded libraries.

## 1. The experiment

[`chain`](../tests/part-2/chain.c), [output](evidence/part-2/loading.txt). A opens X, gets a block, closes; X and Y are unloaded; A lives. *Is the block whole?* Six histories that A can neither see nor influence:

**1** A loads X, and with it Y. **2** P had loaded X and has ended. **3** the same, P lives. **4** P had loaded Y only, and has ended. **5** P had loaded X *and made the first call*, and has ended. **6** the same, P lives.

*W* whole, *-* lost, histories 1 to 6 in order:

| | | Unchanged, and P's rule: **who loaded**, passed on | O, and synthesis with **who opened** | M, and synthesis with **in whose name asked** |
| --- | --- | --- | --- | --- |
| **I** | X opens Y in A's name; A has the base and closes it | `W W W - - W` | `W W W W W W` | `W W W W W W` |
| **II** | Y opened in X's set-up, block handed to A | `W - W - - W` | `- - - - - -` | **`W W W W W W`** |
| **II** | the same, but X opens Y late, in A's call | `W W W - - W` | `W W W W - W` | **`W W W W W W`** |
| **III** | a private block of X in Y, taken in X's set-up | `W - W - - W` | `- - - - - -` | `- - - - - -` |
| **III** | the same, taken late, in A's call | `W W W - - W` | `W W W W - W` | `W W W W - W` |
| control | a block of X's *own* `malloc()`, given to A | `W - W W - W` | `W W W W W W` | `W W W W W W` |
| control | as II, and A opens Y itself too | `W - W - - W` | `W W W W W W` | `W W W W W W` |

*In III, W is no merit:* the block stays although nobody was given it. Everything comes back after the end of A and P, in every cell. *P as it was before the synthesis (`small-memory`) loses II and III in history 1 as well, if X is unloaded before Y: not looked into further.*

## 2. The three situations

| | Whose right, and from what | H8 | Compatibility |
| --- | --- | --- | --- |
| **I. In A's name** | A's, by A's own opening: A has the base and has to close it. *It is an accident that X's code made the call* | **no conflict.** A did open Y | unchanged AROS keeps it in 4 of 6 histories. Nothing would be lost by keeping it always |
| **II. For itself, then handed on** | A's, **by the handing on**: X's interface says so (QA-044). *Not by loading, and not by opening Y, of which A knows nothing* | **its words forbid it, its purpose does not.** Its ground is M5: who has nothing to do with a library pays nothing for it. A has something to do with this block | kept in 3 or 4 of 6 |
| **III. Only loaded** | **nobody's.** X was the only user, and X has gone | no conflict: it has to go | kept in 3 or 4 of 6 by unchanged AROS. *No program was given it, so no legitimate behaviour is lost.* What can be seen to differ: memory comes back earlier |

**Why loading can not be the measure (derived, and run):**

- It is an accident of time. A library stays after use until memory is short; who comes next has not loaded it.
- It says nothing about use: II and III are the same to it, row for row.
- Passing it on along a chain gives A a right in a library that A has never named.

**Why opening alone is not enough either (run):** in II, *who opened* loses the block always if X opened Y early, and keeps it if X opened late, *unless somebody else made the first call.* So it depends on X's inside and again on who came first. And A can not tell II from the control: whether X's block came from X or from Y is not in X's interface.

## 3. In whose name it was asked for

M.2 noted the program *for which a library allocates* (**read**). [`s2`](s2-holders.md) replaced that by who opens, because of *h2*: a block made for one client and handed to another. *The finding was right; what we did not see is that the two answer different questions.* Both together cover more than either.

**In the synthesis, option `MADE`:** a block of a library carries the number of the run in whose name it was asked for. After the unloading it stays as long as that one lives, *or* as long as there is a holder by the other rule.

| | |
| --- | --- |
| **H5, H6, H8** | nothing is asked for at an opening: the number lies in the block. *A block that exists is noted, always* |
| while the library is loaded | nothing changes: all its blocks stay. *A private store filled in A's call is safe when A ends* |
| private, but taken in A's call | stays until A ends, not longer. **The system can not see that it is private** |
| cost | 16 bytes more for each block of a library on x86_64; time: 4 million `malloc()` and `free()` in a library 68 to 76 ticks, 62 to 64 without the number, 45 to 57 unchanged (three runs each) |
| checked outside AROS | [`life.sh`](../tests/part-2/host/life.sh), 8 forms, a million steps each: nothing too early, too late, left. **19 faults put in, 19 found.** *Sweeping against `free()` in other threads is not in this check* |

[`play`](../tests/part-2/play.c), 11 histories, two forms:

| Who still lives, library unloaded | *asked for* + who loaded | *asked for* + every opener |
| --- | --- | --- |
| who was given it, and had loaded | 0 lost | 0 |
| **who was given it, another had loaded (G3)** | **0** | **0** |
| who had loaded, another was given it | 0 | 0 |
| only a third who had opened | **all lost** | 0 |
| nobody: kept too long | 0 | 0 |

**The first form keeps G3 for everybody to whom the block was given in his own call, and needs no room for notes.** That was the open cost of the second.

**What it does not cover, both run or known:** a block that the library had prepared *before* and gives to A later (a stock, *h2*); a client without a C library (`hand` *h*: lost in both forms). For the stock, only who opened helps, or a word of the library.

*A fault of our instrument, found here:* `play` took a block for kept if its contents were whole. A hole that nobody used again looks whole too. Now exec is asked (`AllocAbs()`). *It could only report too much kept, so the earlier zeros stand.*

The suite, one run with the first form: no verdict differs from the synthesis without it. *The second form has not been through the suite.*

## 4. Is the principle a ground for G3?

**The principle, worded without any mechanism:** *whether a block is there for a correct program must not depend on facts that it can neither see nor influence:* who loaded a library, who called first, how a library got what it hands out.

| Question | Answer |
| --- | --- |
| Does it follow from what we hold already? | **derived:** a contract speaks to a program about what the program does. A condition that it can not test is no promise to it. *This is not a new wish but what makes a guarantee usable* |
| Does it demand G3? | **No.** Two contracts satisfy it: *everybody who was given a block keeps it* (G2 and G3), and *nobody after closing* (neither) |
| What does it exclude? | **G2 alone.** No program can know that it was the one who loaded. *As a promise, G2 is empty. What is left of it is a behaviour of unchanged AROS that somebody may have seen* |
| Is it circular? | It would be, if we said "a program that uses the block after closing is correct, so it needs G3". **Whether it is correct is the question** |
| What would complete it? | a ground that the block belongs to *who was given it*, not to the library's being open |

So: **principle + "what works today stays" gives G3,** if what works by chance today counts as legitimate. **Principle alone gives "alike".** Which of the two premises holds is the owner's decision, and it is the same one for G2.

**Grounds looked at for the missing premise:**

| | |
| --- | --- |
| AROS's text on `malloc()`: if you do not free it, it "will be freed for you when the application exits" | **no ground.** Written 1996, for a program's own C library. **From 2000 to 2013 the same text said "must not be used in a shared library"**; the note went when memory moved to a base for each opening. The sentence was not looked at again (**read**) |
| QA-044: released by the rule that the interface states | *for the premise in part:* an interface that says "release it with `free()`", and nothing about closing. *Two such in the tree, none with a user after closing* |
| Before 2013 AROS's C library had one base for each task | *memory went by who called.* The authors kept libraries out of it: **a warning against "asked for" as the only rule**, not a ground |

**State of G3: open.** Stronger than before: G2 can not stand without it. *Not stronger:* that either is owed.

## 5. What this means for H8, without changing it

H8 holds two things: possession is exact and does not depend on memory (*nothing here touches that*), and "no block stays because of an owner who did not open that library". In II the second sentence takes the opening for the relation. Three ways, none proposed yet:

| | II handed on | III private | Costs |
| --- | --- | --- | --- |
| **a** the sentence stays by its letter | lost, *or by accident not* | goes | X has to hand on copies of its own; each author has to know |
| **b** *opened it, or was asked for in his name* | stays | goes | one private block taken in A's call stays until A ends |
| **c** the library says what it gives | stays | goes | a new interface, sources to be read |

**Whatever is chosen, passing on by loading is not needed for any of them.** *What would then differ from unchanged AROS:* a block that X took from Y in its set-up and hands to A **later** is kept there in half of the histories, and would not be.

## 6. Next: a narrow reading of older contracts

Asked by the owner: do AROS of 1996 and 1997, the classic system and others help to tell *who asks, who owns, who uses, who has to release*? **Assessed as useful, if narrow and with the questions written first.** What we read already is in [other systems](other-systems.md), [the convergence of 1997](convergence-1997.md) and [the code of 1998, run](tracking-of-1998-run.md); not to be repeated.

**Order, revised after questions of the owner the same day:** first AROS's own history of `malloc()`, then classic AmigaOS, then what is left open in RISC OS and Plan 9. *NetWare and COM had been named from memory, without showing a gap that the others leave. They wait until one is shown.* **Shown since, and read: [parallels by question](parallels-by-question.md);** RISC OS of point 3 as well.

1. **AROS's own `malloc()`.** The trail exists (**read**, history of the repository; *first look, not yet the investigation*):

   | | | |
   | --- | --- | --- |
   | 2000-05-24 | [4f1d775ab6](https://github.com/aros-development-team/AROS/commit/4f1d775ab6) | one pool in each program's startup code; the note "must not be used in a shared library" comes in. *The message gives no reason* |
   | 2001, 2002 | [fdb65cc756](https://github.com/aros-development-team/AROS/commit/fdb65cc756), [50c2934aeb](https://github.com/aros-development-team/AROS/commit/50c2934aeb) | another process may free a block while its owner lives; taken back a year later: "wasn't the correct one anyway" |
   | 2011-09-04 | [02ce3fcdd0](https://github.com/aros-development-team/AROS/commit/02ce3fcdd0) | `arosc.library` no longer depends on fields in the task |
   | 2013-09-08 | [8c3271ac59](https://github.com/aros-development-team/AROS/commit/8c3271ac59) | **the intention, in words:** not linked to modules by default, "but because these libraries are now peropenerbase they can be added to libraries **when certain precautions are made**" |
   | the same day | [64c5a8be60](https://github.com/aros-development-team/AROS/commit/64c5a8be60) | `malloc()` moves to `stdc.library`, a base and a pool for each opener; the note goes. *The message does not mention it.* It went from about half of the functions that had it; 18 files have it today |
   | 2026-10-25 | [5e23fd2970](https://github.com/aros-development-team/AROS/commit/5e23fd2970) (#1809) | one pool for each program, for memory "crossing the program, posixc, stdcio and pthread worker bases". **Libraries are not mentioned** |

   **Followed up: [what 2013 wanted, gave, and could not do](precautions-of-2013.md).** *Was open:* which precautions; whether the note was removed on purpose function by function; whether anybody discussed libraries at #1809. **H:** in 2013 *who opens the C library owns what it asks for,* so a library's block was the library's own; #1809 changed that for libraries without meaning to.
   *This would speak against G3, not for it:* by the design of 2013 a library's blocks went with the library.
2. **Classic AmigaOS:** contracts of handing on, not of memory only. Messages, `tc_MemEntry`, pairs of get and release in libraries. *Does release need the library open?*
3. **RISC OS and Plan 9, only what we left open.** RISC OS: the *source* of its C library for modules, which we could not fetch; to whom belongs a block that a module asks for in a client's call? Plan 9: nothing new expected on blocks, [its answer needs a statement by the user](f79-other-models.md).
4. AROS 1996 to 1998 and ARP: only the passing on of a resource.

*Written before reading, what would speak against us:* a classic contract by which something handed over ends with closing the library (against G3); one in which who asks and in whose name it is asked differ, and the system goes by the first (against section 3). **It can not decide G3 or H8 by analogy.**

## 7. Limits

One CPU; no m68k, no AArch64; one order of unloading (X, then Y); chains of two; no callbacks and no tables of functions, *where in whose name the code works is F99.* No real library was found yet that hands on a block of another library's `malloc()`: situation II is constructed. Situation III is common: `freetype2` with `z1` and `png` (**read**, build files).
