# H4 corrected: what it said, what it says, what follows

2026-12-28. **Decided by the owner.** *This corrects how M2 and M3 were carried over into the contract. It loosens no guarantee that resources come back.* **H3 and H9 are unchanged, word for word.** Marks: **run** in AROS (x86_64, hosted, one CPU, one run each); *model*; **read**; *derived*.

## 1. The two wordings

**Before,** in force from the approval of H1 to H9 until this correction:

> **H4. Nothing grows by repetition,** neither with loadings nor with openings, with memory or without. *(Ground: owner, criterion 3; M2, M3)*

**Now:**

> **H4. Growth.**
> (a) While client and library give back what they took, nothing grows: neither with the number of runs, nor of openings, nor of loadings, with memory or without. *That includes the system's own records.*
> (b) What was forgotten costs what it is, and a bounded addition for each library that was unloaded (H9). That includes the records kept for it.
> (c) Nothing stays for which there is neither a block nor an opening.
> (d) What stays by (b) goes with its last holder (H3).

**How three words are read,** so that nobody can use them to loosen it:

| Word | Reading |
| --- | --- |
| *a bounded addition* | the limit of [M4](retention-criteria.md): at most **5 KB for each unloaded library**, however many blocks. H9 says it for a forgotten block. **Where the two differ, the stricter one counts** |
| *an opening*, in (c) | one that still counts under H1: the library is loaded, and somebody in whose name it was opened lives. After the unloading, only a block can justify anything |
| *with memory or without* | holds for (a) to (d). Missing memory excuses no growth (H8) |

## 2. Why

1. **The source has a condition, and we lost it.** M2: *"no growth with the number of runs while a library stays, if client and library give back what they took"*. M3: the same for loadings, *"under the same condition"*. H4 cites both and leaves the condition out (**read**).
2. **Without it, H4 contradicts H2** (*derived*, found by two evaluators apart). A Shell opens a library that is loaded 1000 times, and forgets one block each time. H2 keeps 1000 blocks; the old H4 forbids that they add up. No implementation could meet both.
3. **The owner's criterion 3 was about F91:** memory and records *nobody had a right to* grew. (c) and (d) say just that.
4. **M4 already had the rule for what is forgotten.** (b) repeats it.

## 3. Is it a loosening? Tried on purpose

**One thing is allowed that the old letter forbade:** blocks that were forgotten add up while somebody lives who may have them. *H2 demanded that already, so it was never free to choose.* Everything else:

| Attempt to use the new wording as an excuse | Answer |
| --- | --- |
| "our records grow, but only a little" | (a): not at all, if all was given back |
| "78 KB stay for 100 forgotten bytes; forgetting is allowed" | (b): 5 KB at most |
| "it stays, because somebody might have it": the unloaded library's last holder has ended | (c), (d), H3: all of it goes |
| "there was no memory to note who holds" (F91) | (c), H8 |
| "a library that closes its C library again and again is not in H4" | **True, in both wordings.** But H9 applies: each forgotten block costs 5 KB at most. See 5 |

## 4. Consequences for criteria of acceptance and for tests

[`growth`](../tests/part-2/growth.c) is new and asks each part by itself. [Output](evidence/part-2/step-5-h4.txt).

| Part | Test | Unchanged AROS | Part 2 (`03504414`) |
| --- | --- | --- | --- |
| (a) openings | `growth` *o*, rounds 50 to 1000; `hand` *p* | 0 | **0** |
| (a) loadings | `growth` *l*, rounds 5 to 25; `hand` *e* | 0 | **0** |
| (a) without memory | `hand` *s*, *d*, `births` | *has not these allocations* | **red** (F91, F93) |
| **(b)** | `growth` *b*; `hand` *g* | 0, *but the block is lost: against H2* | **red: 78 782 bytes for each unloading, for 100 forgotten** |
| (c) | `growth` *x*; `again` *s* | 0 | *x* **0**; *s* **red** (F98) |
| (d) | `growth` *b* after A's end | 0 | **0** |

- *With [rule Q](closing-the-crt.md#rule-q-run), a test build, `again` s is 0 too; `growth` b stays red, 78 776 bytes.*
- **No test turns green by the correction.** All that was red stays red. *That is the check that it is no way out.*
- **No existing test, limit or verdict is changed.** The suite has no expectation that names H4.
- **What is new for acceptance:** (b) has to be shown by its own number, not only "it grows" or "it does not"; and (a) needs a client *and a library* that give everything back. `givethree.library` got a function for that.
- **Not measured:** (a) and (b) on m68k, AArch64 and several CPUs with `growth`.

## 5. Earlier results that rested on H4, judged again

| Result | Rested on | Now |
| --- | --- | --- |
| [Step 4 "fails H3, H4, H8"](step-5-contract.md#5-the-alternatives-against-the-contract) | blocks that never come back | **stands:** by (c) and (d) |
| F91, F98: "H3, H4 violated" | memory with no holder left, after each loading | **stands:** by (c). *Not by (b) alone, as we had written: at that point nobody has a right to it any more* |
| [One bit for each pair of owner and library](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown) has to be remembered | "H1 to H4 and H8" | **stands, and H4 was not needed.** The proof uses H2, H3 and H8 |
| The same section: H5 by the byte is *"the one incompatibility found"* | the old H4 | **was wrong as it stood:** H2 and H4 contradicted each other, and we had not seen it. *With the corrected H4 that contradiction is gone. A proof that no other is left does not exist* |
| J and the other exact forms: "0 kept, 0 never back" | the referee counts blocks and holders | **stands for (c) and (d), says nothing on (a) and (b).** The model counts no bytes |
| [Resource tracking of 1996/97, evolved: "H3, H4: yes, *model*"](resource-tracking-evolved.md#5-against-h1-to-h9) | the same kind of model | **narrowed:** (c) and (d) yes; **(a) and (b) not shown** |
| [Rules S, P, L, M](rights-and-their-ends.md#the-rules-against-the-contracts): "M is the only one that meets H2, H3 and H4" | the same | **stands for H2 and H3, and (c).** For growth in a library that stays loaded **M fails H9:** 78 KB for each block forgotten at a reopening |
| [Rule Q](closing-the-crt.md#6-the-right-of-the-library-itself): "H4 does not speak of closing the C library" | the old and the new H4 | **stands. We had overlooked that H9 does** |
| [The contradiction with H2 as an argument about H1](ground-of-h1.md) | the old H4 | **falls.** It was a fault of H4 and must not be counted against H1. *What stands: under H1 forgotten blocks of unloaded libraries add up, under O they do not. H1 stays open* |
| M4 "not met yet, 78 KB" | M4, H9 | **stands** |
| The evaluators' package has the old H4 | - | stays as they had it. Their verdicts are not touched up |

**In one sentence:** *no conclusion that something is violated falls; three claims that something is met become narrower; one claim of ours, that the nine were free of contradiction, was wrong.*
