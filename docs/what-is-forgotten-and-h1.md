# What a client forgets, and H1: do the contracts answer already?

2026-12-30, question of the owner. **By reading the contracts and the evidence on record. Nothing was run; no contract is changed or widened.**

**Yes, they answer.** *A block that another holder of H1 may have stays. What was forgotten comes back when there is none left.* We had called this a contradiction in the contract. **It was none, and we had been [corrected on it](for-whom-a-resource-is-made.md#in-short) the day before.**

## 1. Between what and what?

| Text | State | Says about a block that A forgot, or gave to B |
| --- | --- | --- |
| [**H1, H2**](step-5-contract.md#2-the-contract-complete) | in force | it stays whole for everyone in whose name the library was opened, until nobody works in that name |
| **H3** | in force | it comes back when the library is unloaded **and** the last of H1 has ended, or with the last block |
| **H4** (b), (d) | in force | what was forgotten costs what it is, and goes *with its last holder* |
| [criterion 2](contract-decisions.md#2026-12-28-f91-is-a-mandatory-requirement-of-step-5-and-step-4-may-close) | in force | everything comes back *after the last possible holder has ended* |
| [return is a guarantee to recover](contract-decisions.md#2026-12-29-z1-and-png-as-builds-of-our-own-what-is-forgotten-stays-a-guarantee-to-recover) | in force | what a client forgot comes back. *It does not say that it does so at that client's end* |
| "a resource ends with the one for whom it was made" | **our rule on paper, experimental** | it goes with A, whoever else may have it |

**Only the last line disagrees with H1, and it is no contract.** All approved texts name the same moment: the last holder's end.

*It is the second time.* The former H4 [seemed to forbid what H2 demanded](h4-corrected.md#2-why); there too the condition "nobody may have it any more" had been lost.

## 2. Return on condition that nobody else holds

It is the approved reading and not a new one. Three questions, each with its own answer:

| | Question | Answered by |
| --- | --- | --- |
| **ownership** | for whom was it made: the library, or a client? | the author. *Not known today* |
| **custody** | who may still hold it? | H1: who opened, and lives |
| **duration** | until when? | **follows from both:** the library's own, until it lets go or goes; a client's, until the last of H1 has ended |

**The first still matters.** While the library is loaded, it may itself use a block that it made in A's call. Without the word, a block with no holder left can not be told from the library's own, and has to stay. *So the word permits a return; it never brings one about against H1.*

**One thing goes beyond the contract:** H3 asks for the return only once the library is unloaded. To give back earlier, while it stays loaded, is what `z1` does today by its form. It is a behaviour worth keeping, *and no approved text demands it*.

## 3. Is the circle gone?

**Yes.** What H1 covers does not depend on the word. The order is now one way:

> contract (there) → who opened → for whom → return

**A new dependency shows instead:** before anything is given back while the library is loaded, it has to be known *that nobody else opened it*. We had put the word before H1's relation. For the **return** it is the other way round.

## 4. What it means for an implementation

| | |
| --- | --- |
| **needed** | who opened, for libraries with a base for each client too; one look at that at each end; then a walk through the blocks asked for by whoever has no holder left |
| **there** | `lddemon` tells every opening; each block of a library with one base notes who asked; ends are told |
| **not there** | the word; the relation, exactly and without memory at the opening (H6, H8) |
| **what must not happen** | **an incomplete relation now does harm on the other side.** Today a missing note loses a block after the unloading. If a return relied on it, a block in use would be lost *while the library is open*. The setting "who opened" leaves out openers without a C library and openings without memory. *In doubt the block stays:* safe by H2, and short of H8 |

**An experiment needs no J:** it can take the notes that exist and keep in doubt. *For an exact fulfilment the two [open conditions](h1-and-what-is-left.md#the-two-open-conditions) stay.*

## 5. What it means for memory

Sizes from the [experiment](shared-opening-client-state.md) with `z1` and `png`, where nothing came back before the library went.

| Case | Original `z1`, `png` | By the contracts |
| --- | --- | --- |
| A forgets; nobody else has opened the library | back at A's end | **back at A's end,** if the word is said |
| A forgets; B has opened it too, and lives | back at A's end | **stays until B ends:** 46 KB for a picture, 312 KB for a packed file |
| ten such programs, B lives on | 0 | adds up, some 3 MB for ten files; all of it back at B's end |
| the library is opened by something that never ends | 0 | **does not come back before the library's end** |
| openers follow each other without a gap | 0 | the same, as long as there is no gap |
| A gives the block to B and ends | **B's block is lost, in silence** | whole |
| client and library give everything back | 0 | 0 (H4 a) |

- **It is allowed growth,** by H4 (b). *But it is more than these libraries hold today,* and [principle 12](behavioural-compatibility.md) asks that it be named. The gain against it is the row before the last: today that is a silent fault.
- *How often a library as `z1` has an opener that never ends was not counted.* On that depends whether the return is felt at all.
- Later openers count too, by the words of H1. To leave them out would be a narrower H1. **Not proposed.**

**Files are not decided by this.** H1 and H2 speak of blocks. A file that a client left open has a lock that others feel, and a number can answer with an error where a pointer can not. *When such a file ends stays a question of its own.*

## 6. What this changes in the order for A5

[The order given today](h1-and-what-is-left.md#7-what-is-left-of-a5-and-in-which-order): **step 3, the decision, is not needed;** the contracts give it. The word (4) splits:

- **own files kept and isolated:** needs neither word nor relation;
- **return of what was forgotten:** needs both. So the paper on the relation (6) comes *before* this half, not after it.

*No plan is changed by this page.*
