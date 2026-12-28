# A library closes its C library: which rights stay, and until when?

2026-12-28. The owner: *closing the C library (CRT) must not by itself end legitimate rights to memory handed out before. Nor may memory be kept without limit where no right justifies it. Both, without loosening the contracts.* H1 to H9 and the implementations are untouched.

> *This page takes H1 as given. [Its ground is under examination](ground-of-h1.md); without that part of it, the question of this page mostly goes away.*

## In short

1. **Both can be had, by the contract as it stands.** What kept memory without a right was **ours:** our rule M counted *the library, while loaded,* as a holder. H1 does not name it.
2. **Rule N:** *closing ends the library's own right, and nobody else's.* The closed memory stays as long as one lives in whose name the library was opened, and goes at once when nobody does, *also while the library is still loaded.*
3. **An opening counts from its beginning.** Else a set-up that closes the CRT loses what it is about to hand out.
4. **One kind of growth remains, and it is the contract's own:** users who overlap without end, or one that never ends. Only a narrower H1, or a word from the library, could change that. *Not proposed.*

## 1. The rules, against every history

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
