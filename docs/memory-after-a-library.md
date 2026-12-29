# Memory that outlives a library: H1 on the second approach

2026-12-29. Agreed with the owner: *what is intrinsic, what is the CRT's alone, what depends rightly on the system, what came from our earlier implementation, and are the invariants kept without deforming the classic architecture.* **No implementation is an oracle, part 2 included. H1 stays as approved; this page examines, it changes nothing.** Before: [is H1 a need?](ground-of-h1.md), [rule Q in the CRT](rule-q-in-the-crt.md). Marks: **read**, **run**, *model*, **H**.

## In short

1. **H1 is three guarantees.** While a library is **open** (G1); afterwards for the program that had **loaded** it (G2); afterwards for **everybody who ever opened** it (G3).
2. **G1 and G2 are kept by `stdc` alone,** with 88 lines and one fact more that `lddemon` had already. No relation, no owner object, nothing at an opening. *That is what unchanged AROS gives, in all that was run.*
3. **Nearly all infrastructure of part 2 for H1 served G3.** Neither AROS nor libnix gives it, no text promises it, and no user was found. *That describes its cost and its evidence; it is no ground to drop it.*
4. **Not met by this build: H5** (loading asks for a memory of its own) **and H9** (the price of a forgotten block). *Both by our form of the memory, not by the division of duties:* [met since](form-of-the-memory.md) with the form that M.2 had found.
5. **Open for the owner: G3.** H1 is not changed by this page.

## 1. H1 holds three guarantees, not one

| | A block that a library gave stays | Ground | Needs to be known |
| --- | --- | --- | --- |
| **G1** | while somebody has the library **open** | the classic contract: who has it open keeps it | *the count of openings, since 1985* |
| **G2** | after that and after the unloading, **for the program that had loaded it,** if that uses the C library itself | none written. *Unchanged AROS does it since #1809* (`hand` *n*, `again` *h*) | one word: who loaded |
| **G3** | the same **for everybody who ever opened it** | **ours:** H1. Unchanged AROS and libnix lose it | a relation, one bit for each pair, before the opening |

*The three were one sentence in H1, so that G3 looked as necessary as G1.*

## 2. Tried: G1 and G2 by `stdc` alone

Branch `loader-keeps`, on `exit-statement`. **Hosted x86_64, one CPU.** `stdc` keeps one memory for each loaded library (rule Q). New: it notes in it **who was at work when the library was set up**. When the library goes and blocks are still out, the memory passes to that one's memory and goes with it, or with its last block.

- *What `lddemon` tells more:* the number that was put aside for the set-up. The same record in a frame that `dos` uses for programs. No allocation.
- *What `stdc` counts more:* blocks, for otherwise an empty memory would be kept (H4 a).

**Expected, written before any run:**

| | | |
| --- | --- | --- |
| **L1** | `again` *h, x*; `hand` *n* | whole after the unloading, as unchanged |
| **L2** | `hand` *h* (B opened, A had loaded) | LOST, as unchanged. *This is G3* |
| **L3** | `growth` *o, l, x* | 0 for each round. *b*: **some 78 KB for each round, against H9:** the memory comes in pieces of 64 KB |
| **L4** | everything of `again`, `qgrow`, `qrace`, `exits`, `reap`, whole suite | as before; T30 *v_one* may turn right |
| **L5** | nothing kept for somebody who did not open the library (H8) | who loads it opens it |
| **L6** | a library loaded by a *thread* | **LOST, unlike unchanged:** the thread has a number of its own |

**Run** ([output](evidence/part-2/step-5-after-library.txt)):

| | Unchanged | `exit-statement` | **`loader-keeps`** |
| --- | --- | --- | --- |
| **L1** the program that loaded it: `again` *h*, `hand` *n*, `lent` *m* | whole | LOST | **whole** |
| **L6** the same, loaded by a thread, `lent` *t* | whole | LOST | *first* LOST, *as expected;* **whole** since the thread says for which program it works |
| **L2** the library had been loaded by somebody else, `hand` *h*, `lent` *s* (G3) | LOST | LOST | **LOST** |
| **L3** tidy client and tidy library, each round (`growth` *l*) | - | 0 | **0** |
| a library that forgets 40 000 bytes of its own in each loading, its user another 5000 | 48 742 | 0 | **78 016** |
| **L4** own tests; the suite, 177 lines, one run | | T30 *v_one* wrong, 2 lines | **no verdict worse, T30 *v_one* right.** *The suite does not see the loss of G3* |
| **L5** comes back when the program that loaded it ends | | | **to the byte** |

*The unchanged system keeps what a forgetful library left just as long:* the 40 000 bytes go into the memory of the program that loaded it. **So G2 brings no new kind of retention, only a dearer one.** With pieces of 4 KB for libraries it is 58 560, and a library's `malloc()` some 20 % slower in one test; *not taken.* **H9 is met by neither.**

**An observation we had not looked for.** 41 libraries of the system were opened and closed, and 35 of them unloaded. 11 of the unloadings were of libraries with memory of their own in `stdc`, *and in all 11 no block was out* when the library had done its own closing. Only our forgetful test library left two. *So where a library is tidy, what is out at its end is just what it has given away.* Private and given need no new word from the library then. **Limit:** they were only opened and closed, no function was called.

## 3. The five questions

### What is intrinsic

1. **A pointer that is handed over is not seen by anybody.** Who may have a block can only be bounded from outside. *No system and no place for the record changes that.*
2. **What is to outlive its library needs another keeper, and that one's end.** The only question is who.
3. **Everybody who ever opened it, exactly,** costs one bit for each pair, before the opening ([shown](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown)). *Intrinsic to G3 alone, not to the problem.*
4. **A block has to say where it belongs,** or a legitimate `free()` strikes the wrong memory.

### What is the CRT's alone

Which memory a block comes from; that closing the C library is not the end of the library that used it (rule Q); how many blocks are out; to whom they pass; what it costs. **All of it lies in `stdc`.** *No other component needs to know that there are blocks.*

### What rightly depends on the system

| Fact | Whose | New for it? |
| --- | --- | --- |
| somebody has it open | exec | no |
| this module is set up now, **and for whom** | `lddemon`, which does it | it set that number aside already; now it can be read |
| the module's code goes, told while it is there | `lddemon` | from rule Q |
| this program begins, ends, was left | `dos` | from the identity of a run |
| this thread works for that program | `libpthread` and `posixc` | they arranged the shared memory already |
| *who ever opened it* | *only G3 asks for it; `lddemon` would have to keep it* | |

### What was contingent

| | Of whom |
| --- | --- |
| H1 as one sentence, so that G3 was built for the sake of G1 and G2 | ours |
| the relation in `lddemon`, its reserve, room before the opening (F91); most of 1039 lines | ours, **a consequence of G3 only** |
| the common owner object as the holder of memory | ours. *Neither G1 nor G2 has a use for it* |
| 64 KB pieces: what one forgotten block costs (F98, H9) | ours |
| that G2 exists at all, and depends on who came first | upstream, a side effect of #1809. *Its mirror, a client's block kept by a library, was accepted as lost (F85) on the same grounds* |

### Do the invariants hold, and does the classic architecture?

| | G1 and G2 by `stdc` | |
| --- | --- | --- |
| **H1** | **G1 yes, G2 yes, G3 no** | the open point |
| **H2** | yes for G1 and G2, but for a library that opens its C library in a client's call (F99), as before | |
| **H3** | yes, in what was run | |
| **H4** | (a), (c) and (d) yes; (b) but for the price | |
| **H5** | **no:** each library with a C library asks for a memory of its own at loading, as in rule Q and part 2 (F93). *Unchanged takes the loader's* | to be repaired whatever is decided |
| **H6** | an opening asks for nothing | |
| **H7** | the passing on asks for nothing, but takes a semaphore | several CPUs not run; F105 is a condition there |
| **H8** | yes: the holder has opened it, and is always known | |
| **H9** | **no**, 33 KB instead of 5 | |

**The classic architecture:** no change in exec, `dos` or any public interface for this step. A library is unloaded as before, nobody is refused, no program has to say anything. *The relation of part 2 had put knowledge about C memory into the loader of libraries; here it is gone from there.*

## 4. G3: what is left to decide

No legitimate user of G3 was found, no text promises it, and neither libnix nor unchanged AROS gives it. **That it has no user is not shown.** What speaks for it: a silent fault that comes only when memory is short.

| Way | Gives | Price |
| --- | --- | --- |
| **G1 and G2 only** | what AROS gives today, and never less in what was run | the second opener loses the block, *as today* |
| **G3 by a relation** | H1 whole | what part 2 has, in whatever place: a bit for each pair, before the opening |
| **the library says that a block is given** | exact, only for those who say so; may even be freed by nobody else | a new interface; old sources unprotected. *The voluntary way, as in 1996* |
| blocks that are out stay until they are freed, as with `AllocVec()` | also those who never opened it | what a library forgot stays for good: against H3 |

*The last is excluded by H3.*

**Corrected the same day.** This page first ended with our view that G3 is no part of what a CRT on this approach needs. *That judged a guarantee by the approach that lacks it.* By the [owner](contract-decisions.md#2026-12-29-three-lines-side-by-side-no-guarantee-dropped-for-the-sake-of-one): whether G3 is needed is judged apart from what it costs in any implementation. **H1 stays as it is, G3 is open.** What bears on the need, and not on the cost:

| For | Against |
| --- | --- |
| the fault is silent, and shows only when memory is short | no text promises it; classic practice (libnix) loses the block |
| the second opener can not know that somebody else had loaded the library. **With G2 alone the same program is right or wrong by who came first** | that is so today; G2 itself is a side effect of #1809 |
| `AllocVec()` blocks survive the library | *no user found; none looked for outside the tree* |

*The second line is the strongest we know, and it cuts both ways:* it asks for G3, or for G2 to be no promise either.

*Can this approach carry G3?* See [the evaluation](viability.md#4-could-this-approach-carry-g3).

## 5. The same border as in the recovery

[A program that is removed](record-and-recovery.md#6-tried-a-program-that-was-removed) and a library that goes raise one question: *may what somebody left be taken, though a third may have it?* The consent of the one who leaves does not answer it, for **it is not his right alone.** Three classes, with a different answer each:

| | A third party's right | |
| --- | --- | --- |
| nobody else can have it (openings, files of its own) | none | may be given back once the last use has ended |
| `malloc()` memory after the end of the program | none **by the text of C**, but a removed program did not *end* in that sense | open |
| what a library gave to one who has it open | **yes** | not to be taken while G1 holds, whoever consents |

*The recovery that was run touches the third class only through the program's own openings: it closes them, and a library that others have open stays.* So what was shown there is that recovery is **feasible**; that it respects everybody's right is shown for the first class only.

## 6. Not shown

Several CPUs, m68k (a block's header has no room there for its origin), AArch64; libraries at work and not only opened; a chain of more than two libraries; the last block freed under `Forbid()` while others wait.
