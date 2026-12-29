# Slice 3, prepared: what passes from one holder to another

2026-12-29, prepared on the owner's word. **Preparation only: grounds, hypothesis, predictions and refuting cases. No code has been written, no run made, no contract is changed.** G3, H8 and the heap of the child of `vfork()` are the owner's. This slice can show what each answer brings, *not which one is owed.* Builds on [slice 1](slice.md) and [slice 2](slice-2.md), whose decisions are experimental too.

Marks: **run**, **read**, **derived**, **H** hypothesis.

## 1. The question

*Who made a thing has ended, or has gone. The thing is still there. For whom, and until when?*

Identity finds a state, custody decides its end: so far custody knows one holder, **who had loaded the library**. We took that over from what unchanged AROS does by its side effects. *It has never been confronted with the other possible answers inside this organization.*

| Passing | Maker, then gone | Who may still have it | Now, slice 2 |
| --- | --- | --- | --- |
| **P1** a library gives a block | the library, unloaded | who was given it | kept only if that one had *loaded* the library (G2); else lost (G3) |
| **P2** library Y gives a block to library X, or a driver to Mesa's core | Y, unloaded | X, a *module*, across many clients | kept only if X had loaded Y |
| **P3** the child of `vfork()` makes a block, the parent uses it | the child, ended | the parent | lost (F, T) |
| **P4** a client's block, kept by a library | the client, ended | the library | lost, *accepted* ([F85](handed-on-contracts.md)) |
| **P5** a file of the client, kept by a library with `dup()` | the client, ended | the library | by reading: stays, *but for borrowed standard output* |

## 2. What is known already, and used

| From | What it says here |
| --- | --- |
| **M.2** | noted *in whose name a block was asked for*. Put aside for "who opened" because of a block kept in stock (*h2*); [found again](loading-is-no-ownership.md#3-in-whose-name-it-was-asked-for) as an answer to another question. Its form of memory, block by block, is what makes it affordable |
| **Layer of ownership** | kept G3 whole, with a relation between every opener and library, room before each opening, and records when memory is missing (F87, F91). *It shows that G3 can be had, and what it asks of `lddemon`* |
| **Third line** | nearly all of that served G3 alone. [G1 and G2 need one word](memory-after-a-library.md) |
| **Synthesis** | who counts as holder is a *parameter* of `life_core`: 378 blocks, the same histories, lines differ in that only ([convergence](convergence.md)) |
| **`chain`**, run | **loading gives no right.** The same program keeps or loses its block by who came first, which it can neither see nor influence. *So G2 alone can not be a promise* |
| **2001, 2002** | a common `free()` with the origin in the block, built and taken back "for want of a need". Its limit: way and life were tied ([rules, 4.3](rules-of-state.md#43-who-may-free-a-block)) |
| **2013** | libraries got memory of their own, evenly: **nothing outlives the library**, for thirteen years. G2 came with #1809, in October 2026 ([precautions](precautions-of-2013.md)) |
| **2011, 2013** | the child got a heap of its own on purpose, with a written reason; lost by the split of the library, *not taken back* ([rules, 4.2](rules-of-state.md#42-the-heap-of-the-vfork-child)) |
| **Classic AmigaOS** | exec does not know who has a block; `AllocMem()` memory stays until somebody frees it. libnix: a library's `malloc()` goes with the library (**run**, on 2.0 and 3.1) |
| **Parallels** | *COM:* what is handed out comes from an allocator common to both: **the giver states it.** *RISC OS:* a block in the common area belongs to nobody, freeing across works, *and nobody gives back what was forgotten.* *Plan 9:* each holder attaches himself, so the system knows ([page](parallels-by-question.md)) |

## 3. The hypothesis: one question and not three

**H-1. P1, P2 and P3 are one case.** A party that makes things (a library, a child) ends before the thing, and the system sees no handing on. A child stands to its parent as a loaded library to who loaded it: *born in his call, ended before him.* Then one rule has to answer both, and an answer that needs a word of its own for the child is a compensation.

**H-2. From silent source no rule gives back what was forgotten and keeps what was handed on.** **Derived**, for each pair: to the system the two histories are the same, up to the last use. In the child: [need against transfer](slice.md#63-the-heap-of-the-vfork-child). In a library: H3 against G3. *This limit is intrinsic. It says that a choice has to be made or a word said; not which.*

**H-3. For files the word exists: `dup()`.** It gives a reference of one's own, and the file lives until the last. For memory C has none; the nearest is a copy. *So the asymmetry between P4 and P5 is one of POSIX and C, not of AROS.*

## 4. The answers to be compared

One switch for the holder, in `life_core`, *the same value for library and child.* Everything else stays.

| | Who holds, when the maker has gone | For P3 this means | Even for all programs? |
| --- | --- | --- | --- |
| **N** nobody | 2013, libnix | the child's memory goes: the documented promise | **yes** |
| **L** who loaded, or made, it | AROS today; slices 1 and 2 for libraries | the parent holds: as today | **no** (`chain`) |
| **A** in whose name it was asked for | M.2 | the child's name has ended: it goes | yes, but for a stock |
| **O** every opener | the layer, M.2's `s2` | *the parent opened nothing: no answer by itself* | yes |
| **A+O** | - | as A | yes |
| **S** a word of the giver | 1996 as an idea; COM | the child, or who writes it, says so | yes, for who says it |

**Seen before any run:** slices 1 and 2 answer the two with *different* values, **L** for the library and **N** for the child. *That is the unevenness which H-1 objects to.* No reason was given for it.

**S is not built.** It needs a new interface, which is for deliberation. It is in the table so that the others are measured against it.

**Rejected already:** *stay until freed, whoever forgot it* (against H3); *guess from pointers*; *keep only the last child's memory until the next `vfork()`*: it bounds the need and keeps the transfer for a while, but whether a block is there then depends on something the program can not see.

## 5. Predictions

| | Prediction |
| --- | --- |
| **B1** | With the same value for both, no rule for the child is left in the code; the child's `life` is one with a holder or without |
| **B2** | *Library* (`play`, `chain`): **N** loses G2 and G3; **L** G3; **A** nothing that was asked for in the holder's own call, but the stock *h2*; **O** nothing of openers, but *h* (no C library) unless `dos` tells its end; **A+O** nothing but *h* |
| **B3** | *Child* (`tforkx N F T`): **N**, **A**: 0 KB stay, F and T lost. **L**: 6800 KB stay, F and T whole. *No value gives both* |
| **B4** | *P2*: a block that Y made for X in a call of client C. **A** ties it to **C** and loses it at C's end, *though X keeps it*; **O** keeps it, for X opened Y. **So Mesa's group of modules needs O, or a common allocator as it has now** |
| **B5** | *P5*: a file of the client's own stays with `dup()`. A copy of its *standard output* does not: the handle belongs to the Shell and goes. *Then a write goes through a freed handle.* **A fault to be shown, in unchanged AROS and in slice 2** |
| **B6** | **O** asks for room at each opening (H6, F91); the others do not. Missing memory (`scant`): **O** alone has a new way to lose a block silently |
| **B7** | **N** is the smallest: `life_core` is hardly needed. *If nothing legitimate is lost by it, that counts against all the rest of custody* |

### 5.1 Added before the first run, after the owner's word

[The owner](contract-decisions.md#2026-12-29-slice-2-is-viable-slice-3-one-principle-perhaps-not-one-contract): one principle is worth looking for, *without presuming one contract*; that no user of G3 is known does not decide against it. So H-1 is split:

- **H-1a, the mechanism:** a maker, what it has made, and who holds that afterwards. One organization serves the library and the child.
- **H-1b, the contract:** both are owed the *same* holder. **We now expect this to be wrong,** for a reason of nature and not of cost (**derived**): *the two ends promise different things.*

| | End of a child | Unloading of a library |
| --- | --- | --- |
| **What it promises** | it is the end of a *program*. In C, `malloc()` memory lives until the program ends; `_exit()` is a legitimate way to give everything back. **To leave blocks is correct use** | on AmigaOS a library gives back what it took, in its own expunge; nobody does it for it. **To leave a private block is a fault of the library** |
| **What is left over, then** | mostly things nobody wants | in a correct library, only what it has *given away* |
| **Who decides on the end** | the child itself | memory running short, unseen by everybody |

*So the same leftover means "forget me" in the one and "somebody has me" in the other.*

**Refuted if** correct libraries leave private blocks as a rule, or if real children of `vfork()` hand on as a rule. **B8:** in the runs no single value is right for both, and *any* pair of values is served by the same code, with the holder told by whoever makes the maker.

## 6. What refutes

- **H-1**, if one value is right for libraries and wrong for the child *by a ground that has to do with their nature*, not with the cost. *Candidate:* the parent's code and variables are the child's too, a library's are not its client's.
- **H-2**, if a fact is found that the system sees and that tells forgotten from handed on. *To be looked for in earnest:* the tidy libraries of [the observation](memory-after-a-library.md#2-tried-g1-and-g2-by-stdc-alone) had nothing out at their end but what was given.
- **The organization**, if a holder has to know what a block is for, if identity has to ask custody, or if a value of the switch needs a change outside `life_core`, `stdc` and who says the fact.

## 7. Real cases, looked for before the build

The largest gap in all our earlier work: *no user of G3 was found, and none was looked for outside the tree.*

1. **Libraries that say "release it with `free()`":** which of the ported ones, and is there one whose client may close first?
2. **gnulib's `quotearg.c`**, in `find`, the real case of P3: run as it is, in the four forms.
3. **Mesa and its drivers** (P2): which blocks cross, and who is unloaded first. *Reading; Mesa's context could not be made in our system yet.*

## 8. Order, and what stays with the owner

**Order:** the search of section 7; the switch and B1 to B3; P2; P5; missing memory; then a short matrix. Each with unchanged AROS as control, and what becomes superfluous taken out in the same step.

**Not decided here, nor by the slice:** whether G3 is owed; the sentence in H8; whether a forgotten block of the child or a block it leaves for the parent weighs more; whether a word of the giver should exist. *Nor the four questions of [slice 2](slice-2.md#76-what-this-says-and-what-it-does-not).*

**Where we may deceive ourselves:** we wrote the slices with **L** because it hides the difference to today's system best. A comparison that starts from L will find L natural. So the predictions name what L loses, and **N**, the poorest answer, takes part with equal right.
