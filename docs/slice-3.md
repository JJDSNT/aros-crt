# Slice 3: what passes from one holder to another

2026-12-29, prepared on the owner's word. *Sections 1 to 8 were written before any run, 5.1 after the owner's word and before the first run; the results are in [section 9](#9-results). No contract is changed.* G3, H8 and the heap of the child of `vfork()` are the owner's. This slice can show what each answer brings, *not which one is owed.* Builds on [slice 1](slice.md) and [slice 2](slice-2.md), whose decisions are experimental too.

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

## 9. Results

Branch `slice-3`, [`slice-3.diff`](../patches/part-2/experiments/slice-3.diff): `stdc` only; the value is chosen at run time by [`holder`](../tests/part-2/holder.c). Hosted x86_64, one CPU, one run each ([output](evidence/part-2/slice-3.txt)). *The suite was not run on it, nor another target.*

### 9.1 In short

1. **One mechanism serves both (H-1a, run).** A child of `vfork()` is to custody what a library is: a maker that ends before what it has made. The rule for the child is gone but for the one value that leaves it out, kept to compare with slice 2.
2. **One principle may serve both as well, with different outcomes:** *what was made lives with the one in whose name it was asked for.* **(Narrowed in [section 11](#11-to-ask-to-hand-over-to-transfer): a default, not the principle.)** A library in a call works in its client's name, so its block stays with the client. A child works in its own name, so its block goes with it.
3. **So the difference between the two contracts need not be written anywhere. It follows from who acts for whom.** *That is a hypothesis with one series of runs behind it.*
4. **G3 has a legitimate intention and a poor measure** (9.4).

### 9.2 Runs

| Who holds | nobody (0) | who had it made (1) | **asked for in whose name (2)** | who opened (4) | 2 and 4 (6) |
| --- | --- | --- | --- | --- | --- |
| **`chain`**: block handed to A, 5 ways, 6 histories each: whole | 0 of 30 | 18 | **30** | 23 | 30 |
| private block of X that nobody was given, taken in X's set-up: *whole is too long* | 0 of 6 | 3 | **0** | 0 | 0 |
| the same, taken in A's call | 0 of 6 | 4 | 5 | 5 | 5 |
| **`play`**, 3 histories: lost of who had loaded it (G2) | 4 of 4 | 0 | **0** | 0 | 0 |
| lost of who was given it, somebody else had loaded it (G3) | 15 of 15 | 15 | **0** | 0 | 0 |
| kept though only a third one lives, who had opened it but was not given it | 0 of 28 | 0 of 32 | **0 of 39** | *all 39* | *all 39* |
| kept for nobody; missing in the end | 0; 0 | 0; 0 | 0; 0 | 0; 0 | 0; 0 |
| **child**: 200 children forget 30000 bytes each | 0 KB stay | **5996 KB** | 0 KB | 0 KB | 0 KB |
| block of the child used by the parent (F, T) | lost | **whole** | lost | lost | lost |
| **`keepx e`**: X took Y's block in its set-up, closed Y | lost | whole | whole | whole | whole |
| **`keepx l`**: the same, in the call of a client that ends | lost | lost | **lost** | **lost** | **lost** |
| **`keepx h`**: C asks, gives the block to D, ends; D had opened Y | lost | lost | **lost** | whole | whole |

*The kept blocks of the row "a third one" are owed by H1 as it is worded. Whether anybody has a use for them is 9.4.* `realloc()` of the parent's blocks, exit functions, `exec()`: right under every value.

### 9.3 The predictions

| | |
| --- | --- |
| **B1** | **held:** without the value that leaves the child out, the code has no rule for it, only the word *who had it made* |
| **B2** | **held** |
| **B3** | **held** |
| **B4** | **refuted.** We expected "who opened" to save a block that X keeps for itself. It does so only if X opened Y in its set-up. *In a client's call X opens in the client's name too* (F99 once more), and no value helps. What helps is the oldest means of all: X keeps Y open while it uses its block (G1) |
| **B5** | **held, and worse than expected.** A library that keeps a `dup()` of a client's output writes, after that client has gone, through a handle that was given back. In slice 2 the line *appeared in another program's output*; in unchanged AROS it vanished, and success was reported. New: F113 |
| **B6** | *by reading only:* "who opened" asks for memory at each opening; the number of "asked for" lies in the block |
| **B7** | **the condition does not hold:** N is the smallest, but G2 is lost by it, which AROS keeps today |
| **B8** | **half refuted.** *If the promise of `_exit()` counts,* one value is right for both: "asked for". *If blocks for the parent (F, T) are owed,* then none is |

**The suspicion of 5.1 was right, and its conclusion too quick:** the contracts differ, but they need not be two rules.

### 9.4 G3: intention, legitimacy, coherence

*That no user is known is left out of account here.*

**Intention.** A program has been given a block and told: it is yours, release it with `free()`. It has done nothing wrong, and the block must not vanish by something that it can neither see nor influence. **We find this legitimate,** on three grounds: the interface gives the block away (QA-044); a block from `AllocVec()` given in the same way does survive the library ([shown](ground-of-h1.md#2-what-speaks-for-it-and-what-against)); and *when* a library is unloaded depends on how short memory is, so the fault would be silent and rare.

**Against it** stands: no text promises it; libnix loses such a block; from 2013 until October 2026 AROS did too; and a program can protect itself by not closing the library. *These speak about what was, and about a way out. None says that the intention is wrong.*

**What is contingent is the measure, "everybody who ever opened it".** It was taken because openings can be counted. It fits the intention badly on both sides:

| | |
| --- | --- |
| **too narrow** | A is given a block of Y by X and has never heard of Y: lost (`chain s`, 0 of 6) |
| **too wide** | a block stays for who opened the library and was never given anything (39 of 39) |
| **its price** | room at each opening, a relation, exactness without memory (H6, H8, F87, F91): *most of what made G3 look like a burden belongs to the measure* |

**"In whose name it was asked for" is nearer to the intention,** exact without asking for memory, and has one gap: who hands on to a third (`keepx h`). There the system sees nothing in any design; "who opened" helps only because D happened to open Y as well.

### 9.5 What the earlier lines contribute

| | Its piece |
| --- | --- |
| **1996-97** | the note belongs to the one *for whom* the code works, and what is only borrowed is marked. *Its limit, one account for each task, fell with the name of a run* |
| **2001-02** | the block says *where it is from*, so anyone may free it. *Its limit: way and life were tied. Here they are apart: the way is in the block, the life in custody* |
| **2013** | a module has state of its own; nothing outlives it (value 0) |
| **M.2** | noted in whose name a block was asked for |
| **Layer of ownership** | that a right must not depend on memory being there, and that the asked-for name alone misses who hands on |

*None of them had both halves, where from and for whom, together with a name that is not the task.* That is a reading of ours, not something their authors said.

### 9.6 For the owner, nothing decided

1. **Is the ground of G3 the giving, rather than the opening?** Then the sentence of H1 would say *"for whom it was asked"*, and that of H8 "no block stays because of somebody it was not asked for". *A change of approved contracts; we only show what it would bring:* case II whole, the third ones no longer served.
2. **Who hands on to a third** (`keepx h`): is that the giver's care, who can keep the library open, or the system's?
3. **The parent of a `vfork()` child** (F, T): the promise of `_exit()` and the need speak for losing them; thirteen years in which it worked speak against.

### 9.7 Limits, and where we may deceive ourselves

One CPU, one run, test libraries of our own. *The value we now favour is the one that needs least of us; that is a reason for suspicion.* To be tried against it: a store filled in one client's call and used by all after the library is gone; threads that ask in a program's name after its end; `gnulib` in the real `find`; the suite; missing memory. The search for real cases ([section 7](#7-real-cases-looked-for-before-the-build)) went once more through the AROS tree by words and found no new one; *programs outside it were not searched, so nothing follows from that.*

## 10. F113: a place, an object, and a loan

The [owner's question](contract-decisions.md#2026-12-29-to-ask-in-somebodys-name-to-hand-over-and-to-transfer-custody-are-three-relations): *do we confuse the identity of the call with the rights in an object acquired earlier?* **10.1 and 10.2 were written before the runs.**

### 10.1 What the code does (read)

Three things are called "file 1", and `posixc` keeps the first two in one structure:

| | What it is | Whose, and until when |
| --- | --- | --- |
| **place** | "where output goes now": 0, 1, 2 | of the program of the moment; found anew in each call |
| **object** | an open file with its position, shared by all numbers that `dup()` made | of who has a number for it, until the last one closes |
| **loan** | the handle behind it, when the Shell opened it | of the Shell, which closes it when the program has ended. *Nobody who has the object is told* |

- **a. The object outlives the loan.** `dup()` counts one more user of the object, as it should. At the end of the program the Shell closes the handle, and the object goes on pointing to it. *Upstream too.* Here identity is right, and **a right ends without a word.**
- **b. The place writes into the object.** For a program without a C library, slice 2 puts the output of the moment *into the object* in each call. Whoever had acquired a copy earlier has the same object. **So the dynamic identity of the call changes something acquired before.** *That is the confusion the owner asked about, and it is ours.*

### 10.2 Predictions

| | Unchanged | Slice 2 |
| --- | --- | --- |
| **F1** the library keeps a copy of A's output, A ends, B calls: the handle behind the copy is the old address; if B's output has the same address, the line lands with B | as said, by chance | as said, by chance |
| **F2** as F1, but a file that A itself *opened* | whole, *if the number is found at all* | whole |
| **F3** program without a C library: copy kept, then `SelectOutput()`: the copy should go on to the first output | - | **goes to the second one** |

**Remedy to be tried, in this experiment only.** *Place:* if the output of the moment is another one, and somebody else has the object, the place gets a new object. *Loan:* the object knows who had borrowed the handle; when that program ends, copies that are left lose it and say `EBADF`. No attempt to keep the file open: it was never ours. *Alternatives:* refuse the `dup()` (it is legitimate while the client lives); open the file again for the copy (another position, impossible for a pipe); lead it to `NIL:` (reports success, and hides the loss).

### 10.3 Results

[Output](evidence/part-2/slice-3-places.txt), [`muse`](../tests/part-2/muse.c). Hosted x86_64, one CPU, one run each.

| | Unchanged AROS | Slice 2 | Place and object apart (branch `slice-3`) |
| --- | --- | --- | --- |
| **F1** the client that lent its output has ended | the copy points to the *loader's* output, as every file 1 there; 7 bytes "written", seen nowhere | the copy still has the old address; the next client's output got the same one; **the line lands there** | the same: *not repaired* |
| **F2** a file that the client had opened itself | not reached (-1) | **whole:** both lines in the file | whole |
| **F3** copy kept, then the client selects another output | - | **the copy follows to the second one;** when that is closed, the next line *crashes the RAM handler*, with the client alive | **stays with the first,** no crash |

**So the answer is yes, in one of two halves.**

- **b was that confusion.** A *place* is dynamic: it is found by who works now. An *object* has an identity of its own from the moment it is acquired, and no later call may change it. Slice 2 kept both in one structure. **The correction is small and adds no mechanism:** the place gets another object. *The same pattern stands in the public `updatestdio()` of upstream (read, not run).*
- **a is something else.** There the identity is right, and *a right has ended without anybody saying so.* It is the counterpart of G3: there the thing vanishes while the right goes on; here the right vanishes while the thing goes on.

### 10.4 The remedy for the loan, refuted before it was built

10.2 proposed to end the loan with the client. **That would have been wrong:** without a redirection the client's output is the one of the Shell, *which lives on.* Run: after the client has ended, the handle behind the copy is still that of the living Shell, on unchanged AROS and on ours. A library that writes there works today, legitimately.

*The end of the program is again a circumstance that mostly coincides with the end of the right.* It is the mistake of "who opened it" once more, and we were about to repeat it. **Only who closes the handle knows that the loan is over:** that is `Close()` of dos, or the lender who calls it.

| Way | For | Against |
| --- | --- | --- |
| the lender's side tells: `Close()` lets those know who had asked for it | the one who knows says it; nothing is guessed; not only for the C library | touches dos, in a function that everybody uses. *Needs the owner* |
| the borrower does not lend on: `dup()` of a borrowed handle is refused to a library | small, honest | takes away what works while the client lives |
| nothing, written down: a copy of a borrowed output is valid as long as the lender keeps it open | it is the classic rule for a handle that is passed on | the error stays silent, and in another program's output |

*Not chosen. None is needed for the rest of the slice.*

## 11. To ask, to hand over, to transfer

Three relations, and a fourth that they are measured by:

| | What happens | Who knows of it | Can the system see it? |
| --- | --- | --- | --- |
| **asking** in somebody's name | a call is made while working for A | who makes the call | **yes**, by the name |
| **handing over** | a pointer or a number reaches B, who may use it | giver and receiver | **no** |
| **transfer of custody** | B now answers for its end, and the giver does not any more | both, *by the interface* | **no,** unless it is said. `free()` by B shows it, too late |
| *opening* | A may call the library | exec | yes. *It says none of the three* |

**Where they come apart, in cases already run:**

| Case | Asked for | Handed to | Custody | What is owed | "asked for" (2) gives | "opened" (4) gives |
| --- | --- | --- | --- | --- | --- | --- |
| `chain s, l, b, o` library answers its client's request | A | A | A | whole | whole | in part |
| `chain q` X keeps it for itself, during A's call | A | nobody | X | *goes with X* | too long, until A ends | too long |
| `chain p` the same in X's set-up | X | nobody | X | goes with X | right | right |
| `keepx l` X keeps it for itself, and closes Y | C | X | X | whole while X is there, *or X keeps Y open* | **lost** | **lost** |
| `keepx h` C hands on to D | C | D | D | *open* | **lost** | whole by chance: D had opened Y |
| lent only: FreeType's memory, a string of the library | A | A | the library | *nothing* after closing | whole: longer than owed | the same |
| `lose`, F85: a client's block kept by a library | client | library | *not said* | accepted as lost | lost | lost |
| `png_data_freer()` | client, *through the library's function* | library | library | whole | *not run* | - |
| child of `vfork()`, forgotten | child | nobody | child | goes | right | right |
| child of `vfork()`, F and T | child | parent | *not said* | *open* | lost | lost |

**What this shows:**

1. **"Asked for" is an approximation as well.** Better than "opened", as in the ordinary call all three relations coincide; but it is the name of a *request*, and the right comes from the *handing over*. We had called it the principle in 9.1. *That went too far.*
2. **Its errors are of two kinds and of different weight.** *Too long* costs memory until a program ends. *Too short* loses a block, and happens exactly where custody passes to somebody other than who asked.
3. **Too short has one form only in this table: a transfer to a third that nobody has said.** No rule can close that from outside (H-2). Every wider rule, "opened" too, buys single cases by chance.
4. **So what a coherent organization owes is a default and a way to say otherwise.** *Default:* what was made stays as long as the one for whom it was asked. *To say otherwise exists for some resources already:*

| Resource | How a transfer is said today |
| --- | --- |
| file | `dup()`: a reference of one's own. *Whole for a file that the client had opened (F2)* |
| memory of exec | `AllocVec()` and `FreeVec()`: belongs to who has it. *The classic way, and it outlives everybody* |
| memory of C | **nothing.** Or the library's own function, as in libpng |
| library | keep it open (G1) |
| state of a library | the declared form in its `.conf` |

*That memory of C has no such word is no fault of AROS;* a program in C is one world with one end. **Whether AROS should have one is a question of an interface, for the owner, and not needed to go on.**

**What would the reworded G3 be?** *For examination only; H1 and H8 stand as approved:* "A block stays as long as the one for whom it was asked, also when the library has gone. Who passes it on to somebody else takes care that it lasts." The second sentence puts the duty on the only party that knows. *Against it:* it asks something of programs that nobody has ever been told.

## 12. The child of `vfork()`: three things to be kept apart

| | What | Evidence | What follows |
| --- | --- | --- | --- |
| **The contract as intended** | the child is a program, with an end of its own; its heap goes at `_exit()` | exchange of the heap in 2011; written down in August 2013, with its reason (programs made for `fork()`) | default: it goes. *One rule with the library's, 9.1* |
| **Historical adaptation** | since the split of September 2013 the child uses its parent's heap; ports use `vfork()` because there is no `fork()` | no word that the promise was taken back; git leaves three calls out *because they would stay in the parent* | evidence of a need, a child with a state of its own. **Neither a right to the parent's heap nor proof against one** |
| **Legitimate transfer** | the child makes a thing *for* its parent, and both know | in memory: none found that is meant so. `quotearg.c` (F) comes nearest: *its author wrote for a copy and expects nothing back.* Files and pipes: always by number, by both | would need to be *said*. By number it is, for files |

> **Overtaken the same day:** the real `find` crashes with a memory of the child's own, also under "asked for". The first row of this table is no longer our reading: for memory the child is its program ([run](transfer-and-loans.md#5-the-child-of-vfork-our-rule-is-refuted-by-a-real-program)).

**So F is an accident of shared memory and no transfer (reading of `quotearg.c`),** but an accident that must not crash: after F the parent has a pointer to memory that is gone. *That is worse than what `fork()` would have given, where the parent keeps its old block.* The duty of principle 12 stays, and the choice is the owner's.

## 13. State, and what is next

> **Done since:** [how a transfer is said, and how a loan ends](transfer-and-loans.md), with the matrix; then [the three slices together](three-slices.md).

**Suite 2.7** with "asked for" as the built-in value, one run: *no verdict differs from slice 2* (134 pass, 25 fail, the same ones). *It does not tell these rules apart well, so that shows no regression and no more.*

| | |
| --- | --- |
| **Holds** | one mechanism for library and child; the default "stays with the one for whom it was asked" in all cases where asking and handing over coincide |
| **Taken back** | that this is *the* principle (9.1). It is a default, and an approximation of the handing over |
| **Corrected in our code** | place and object, F113 b |
| **Open, for the owner** | the wording of G3; whether a transfer needs a word, and whose duty it is; the loan, F113 a; F and T |
| **Next** | a store filled for one client and used by others; `gnulib` in the real `find`; missing memory; `updatestdio()`; the short matrix. *Then what slices 1 to 3 say together, before slice 4* |
