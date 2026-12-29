# A library closes its C library: which rights stay, and until when?

2026-12-28. The owner: *closing the C library (CRT) must not by itself end legitimate rights to memory handed out before. Nor may memory be kept without limit where no right justifies it. Both, without loosening the contracts.* H1 to H9 and the implementations are untouched.

> *This page takes H1 as given. [Its ground is under examination](ground-of-h1.md); without that part of it, the question of this page mostly goes away.*

## In short

*Corrected on 2026-12-28, after the objection of the architectural evaluator. **Rule N is no longer recommended.***

1. **The objection is right.** A library takes a block, closes its C library, stays loaded; the loader ends; *later* the first user comes and gets the block. **Under N it is gone:** 24 809 situations in the model. Our first model could not show it, because there the first user had always loaded the library.
2. **We had even demanded the opposite ourselves.** `hand` *q* is this case. That the block was lost there was our finding F87, and we repaired it.
3. **No rule can have both:** *whoever gets it later finds it whole*, and *nothing is kept while no holder lives*. In the gap, a history in which the block will be handed out and one in which it never will look the same.
4. **So a question of contract is behind it, not one of mechanism:** does a library that closed its C library keep a right to its blocks while it is loaded? [No text answers it](#5-survival-seen-and-survival-promised). *For the owner.*
5. **An opening counts from its beginning,** under every rule. That stands.

| Rule | who gets it later | kept without a holder | grows if a loaded library restarts its C library |
| --- | --- | --- | --- |
| **M** as long as the library is loaded or a holder lives | **never lost** | 29 700 | yes, by what it forgets each time |
| **N** as long as a holder lives | **24 809 lost** | 0 | no |
| **V** as N, but a memory closed before anybody ever opened the library waits for the first one (*the evaluator's way*) | 1 401 lost: somebody opened it, got nothing, ended; then the next one came | 1 439 | little |

*Model, 658 262 states, [output](evidence/part-2/step-5-closing.txt), last part.* Under the contract "who has it open holds it" ([O](ground-of-h1.md#3-what-hangs-on-it)) M is the natural rule: the library is loaded, so its memory is there.

## 1. The rules, against every history

*First form of the model: the library is always loaded by its first user. For what is lost **after** the closing, the table above holds.*

[`closing`](../tests/part-2/model/closing.c), [output](evidence/part-2/step-5-closing.txt): every history of up to 11 events, two programs, one library, three memories one after another. *A model.*

| Closed memory | lost for one who had it before the closing | lost for one of H1 | **kept though nobody of H1 lives** | lost for one who was given it only *after* a time when nobody of H1 lived |
| --- | --- | --- | --- | --- |
| **U** goes at closing (unchanged AROS, if nobody shares that memory) | **112 304** | 555 853 | 0 | yes |
| **M** as long as the library is loaded, or a holder lives. *Ours until now* | 0 | 0 | **39 985** | no |
| **N** as long as a holder lives | **0** | **0** | **0** | yes |
| **F** as N, but only holders from before the closing | 0 | **28 733** | 0 | yes |
| **n** as N, but an opening counts only when it is over | 0 | **88 394** | 0 | yes |
| **E** one account for the loading; opening again gives the library its old memory back | 0 | 0 | **12 407** | yes |

*E was proposed by two of the [independent evaluators](evidence/evaluation-1/protocol.md), who did not know of N or M. Both also said, in words, what N says about a CRT that stays closed.*

**Repeated closing:** memories left after 10, 100, 1000 rounds of open, forget a block, close:

| Who uses the library | M | **N** | F |
| --- | --- | --- | --- |
| nobody | 10, 100, 1000 | **0** | 0 |
| one after another, with gaps | 10, 100, 1000 | **1** | 1 |
| one after another, overlapping | 10, 100, 1000 | 10, 100, 1000 | 2 |
| one that stays for good | 10, 100, 1000 | 10, 100, 1000 | 10, 100, 1000 |

## 2. What AROS does today

[`again`](../tests/part-2/again.c) *h, i, j, l:* the set-up takes a block and closes the CRT, opens it again; a program gets the *first* block only afterwards. **Shown**, x86_64, one CPU, unchanged AROS:

| Who loaded the library | The first block |
| --- | --- |
| a program with a CRT of its own | whole, also after that program has ended |
| a program without one | **gone.** *The second block lies at its address* |

So its life depends on **who happened to load the library.** A correct program can not rely on that. *By our [wording](behavioural-compatibility.md) it is therefore no legitimate behaviour;* the owner decides if in doubt. N gives more than unchanged AROS in the second case. In the first it gives less in one case: the loader has ended, and for a moment nobody was there.

## 3. What went wrong on the way

- **A test of ours passed for the wrong reason.** Both blocks are filled with the same bytes. When the first was gone and the second lay in its place, *both looked whole.* Now the addresses are compared. **What `again` *h* had reported before was right, but could not have shown the opposite.**
- **Two predictions of ours were wrong** before that was seen: that *i* would lose the block, and then that *l* would.
- **The referee gave memory back to life** when somebody came after it had gone. That made N look as bad as M in one row.

## 4. What is not settled

1. **A block that was never handed out** looks like one that was. Closing the CRT gives it back today at once; under N it waits for the holders. *That is a difference that can be seen, and it follows from H1 and H2, not from N.* Two of the evaluators call it the real conflict of the contract.
2. **In whose name** the CRT was opened (F99) is assumed to be known.
3. **Growth with a user that never ends,** like Workbench. H4 speaks of loadings and openings; closings of the CRT are not in its words.
4. **The form.** *Tried in the [common core](common-core.md):* one operation, *"I have closed, this is no longer mine"* ([`loan_closing.diff`](../tests/part-2/model/loan_closing.diff)). 3.3 million steps against the referee and 8 threads, sanitizers too: clean. **The first form was wrong:** exact with one thread, *memory corrupted with eight.* An owner that was already ending was held once more and ended twice. Repaired by one condition. *Put back on purpose, that fault was not found in the short run of the [fault script](../tests/part-2/model/loans_closing_faults.py), only in two runs before it: the race is rare, so clean runs are weak evidence here.* Every order of three actors has to be played, as was done for J.
5. m68k: part 2 only. AArch64 and several CPUs: not run.

## 5. Survival seen, and survival promised

The owner's distinction: *that a block was found whole does not make it a right.* Asked of each case: who allocated it, whose is it, who has to free it, does it depend on the library staying loaded?

| | Allocated by | Belongs to | Freed by | Depends on unloading? | Promised? |
| --- | --- | --- | --- | --- | --- |
| **the evaluator's case,** `hand` *q* | the library, with its own C library | the library until handed out; then what its interface says | what its interface says | *on the closing of its C library* | **No text.** `malloc()` says: freed for you *"when the application exits"*. A library is no application. *Unchanged AROS:* whole on m68k, lost on x86_64 when the loader had no C library of its own. **Survival by accident, on some targets** |
| `icon.library`, picture of a PNG icon (`ReadMemPNG()`) | `icon.library`, `AllocMemIcon()` | the icon | with the icon | **no.** *A copy is made, and the original freed, before `png.datatype` is closed* | **yes,** and correct |
| the same function, the `icOn` chunk it returns by the way | **`png.datatype`**, `AllocVec()` | the caller | the caller, by `PNG_FreeChunk()` *of the datatype* | by the text yes: *"Keep the datatype open until its handles have been released"*. **In fact no,** `AllocVec()` is exec's | **no.** *It is read after the closing, and never freed* (F101) |
| password of `diskimage` | the caller itself | the plugin that asked | that plugin, `FreeVec()` | no | yes; `requester.class` only fills it |
| YAM, text for its server | the program | the program | the program | no | yes |
| **a font,** `OpenDiskFont()`, then `diskfont.library` closed: three programs | `diskfont.library`, from the file | **`graphics.library`'s list**, with a count of users | `CloseFont()`, of graphics; the memory by diskfont when it gets short | the font does not. *If diskfont is unloaded before, nobody is left to free it* (**read**) | **probably:** it is given back to another library that stays. *AROS's text says nothing about closing* |

**What this shows.**

- *Of all places read, one uses a block of the closed library,* and it does so against the text. **No legitimate case for H1 found.**
- **It works because the memory is exec's.** With `malloc()` from a pool that goes with the library, the same mistake would be a crash once the datatype is unloaded. *So such mistakes exist, and stay unseen. That is a reason for care with old software, not a right.*
- **The font shows the clean form of "outlives the lender":** the thing is handed to somebody who stays, with a count and a function of its own. *Nobody has to know who borrowed.*

**Limits.** Search by text for functions that open *and* close a library themselves: AROS's own tree and 19 repositories ([list and counts](evidence/part-2/step-5-after-close.txt)). Libraries opened in one function and closed in another are not seen. Of what was listed, the likely ones were read, not each one. Nothing here was run in AROS.

## 6. The right of the library itself

2026-12-28, for the owner's question: *keep the legitimate rights of the library while it is loaded, without unjustified retention.*

**The ground.** A block that a library took is *its own*, not borrowed. `malloc()` promises to free what is left *"when the application exits"*: at the end of the life of whoever took it. For a library that is its **unloading.** Closing the C library ends a *use*, not a life. *An application of the text by analogy, no quotation. It does not depend on H1:* what is one's own is another matter than what is lent, and it holds under contract O as well.

**What can not be had.** Whether the library still knows the address of a block, nobody else can see. So a block that it forgot, and one that it keeps for its first user, are treated alike. *"Unjustified" can only mean what can be seen from outside:*

| Retention | Justified? |
| --- | --- |
| blocks not freed, while the library is loaded | **yes** |
| the same after the unloading, for nobody who has a right | **no** |
| the C library closed and no block left | **no:** the memory goes at once |
| **a new pool for each time that the C library is opened again,** the old one kept for one small block | **no.** *This is how our part 2 does it* (**read**, `malloc.c`): up to 64 KB for 100 bytes |

**So a rule Q,** better than M: *as long as the library is loaded, the memory that it did not free stays, and there is **one** memory for each loading. Who opens the C library again gets it back.*

| | lost for a later user | memories after 10, 100, 1000 rounds of open, forget, close | forgotten blocks |
| --- | --- | --- | --- |
| **M** | 0 | 10, 100, 1000 | 10, 100, 1000 |
| **N** (withdrawn) | 24 809 | 0 to 1000 | 0 to 1000 |
| **Q** | 0 | **1, 1, 1** | 10, 100, 1000 |

Q takes "one memory for each loading" from the evaluators' rule E, and the library's own right from M. *For what is lost it is M; its row follows from its definition and was not run on its own.* The forgotten blocks stay, by M4: they cost what they are.

**What can be seen to differ from unchanged AROS:** where the library had its C library for itself, its forgotten blocks go back at the closing today, and would stay until the unloading. *In return the block that it keeps for somebody is whole, whoever loaded it.* **To be decided before anything is built:** the right itself. *Then Q, and a test with `again` and `hand` q.*

### Rule Q, run

2026-12-28. **The owner has authorized the experiment, not the rule.** A test build on part 2, 50 lines in `stdc` ([`rule-q.diff`](../patches/part-2/experiments/rule-q.diff)). Hosted x86_64, one CPU. [Output](evidence/part-2/step-5-rule-q.txt).

| [`qgrow`](../tests/part-2/qgrow.c): a loaded library closes and opens its C library | Unchanged | Part 2 (as M) | **Q** |
| --- | --- | --- | --- |
| forgets 100 bytes each time, 100 rounds | 0 | 7.8 MB | **under 1 page seen** |
| the same, 1000 rounds | 0 | **78 MB** | **139 264 bytes,** 139 for each |
| forgets nothing, 200 rounds | 0 | 78 560 once | **0** |
| the block that its set-up keeps | **lost** | whole | **whole** |
| it opens the C library in its user's name (F99) | 0 | 78 304 once | 78 320 once: *no change* |

| Tried against it | |
| --- | --- |
| another task frees the last block *while* the library closes and opens ([`qrace`](../tests/part-2/qrace.c), 53 815 blocks, three unloadings in the middle) | no block wrong, 0 bytes missing |
| `again`, 14 cases | the same, but **F98 is gone: 78 480 bytes for each loading become 0** (*s, g, x*). *We had not predicted this.* Cause: there is one memory, so none is left without a note |
| F99 (`again` *u*), F91 (`hand` *s*, *d*) | **still there.** Q is about the library's own memory, not about names or missing notes |
| whole suite, 177 lines of verdicts | all the same |

**H9 demands it, whatever H4 says:** a forgotten block may cost 5 KB at most. Under M it costs 78 KB here, under Q what it is. *We had asked whether the contract covers this case, and overlooked H9.*

**What it costs, and what would be seen to differ:**

- **Compared with unchanged AROS,** what a library forgot before it closed its C library stays until the unloading: 139 bytes for each 100. Unchanged AROS frees it, *also when it is still in use*.
- While such a block stays, `stdc.library` itself can not be unloaded. *So it is in part 2 already.*
- Set aside with it: up to one pool, 78 KB here, for a library with one small block. *That is the form of the memory (H9), still to be done, for Q as for everything else.*
- **Not shown:** several CPUs, m68k, AArch64; a real library that does this.

> **Approved by the owner on 2026-12-28 for the experimental branch of part 2 only** ([decision](contract-decisions.md#2026-12-28-rule-q-on-the-experimental-branch-first-the-convergence)). *H9 is not met by it, and several CPUs are not shown.*

**Conclusion as it was put to the owner:** Q keeps what M keeps, costs what M4 allows, and removes one of our own faults. *No case was found where it is worse than part 2 as it is.* What stays a decision is the right behind it: that closing the C library does not end a loaded library's right to its own blocks.
