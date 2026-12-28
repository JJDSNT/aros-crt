# Plain entries: the simple form of J, explained and measured

2026-12-28, questions of the owner. [`plain.h`](../tests/part-2/host/plain.h) against [`younger3.h`](../tests/part-2/host/younger3.h), models on the build machine, 64 bit. **No AROS, no choice.** [Output](evidence/part-2/step-5-plain.txt).

> *The premise behind both forms, room before the opening, is [examined here](from-the-invariants.md#4-j-inherent-or-from-a-premise).*

**In one paragraph.** It is simpler, as exact and as fast. **As it stands it does not satisfy H9, and near births it is harder to bring under H5 than the bits.** The bits buy room, some 19 times less for a kept library in a system with 40 owners. Neither is out of the race; neither has won.

## 1. Where the entries come from, and where they go

An entry says *"this owner holds this library"*. It stands in two lists: the owner's and the library's.

- **Where from.** The record of an owner, or of a library, has a row of entries at its end, made in **one piece with it**. At birth it gets as many as there are *loaded libraries* (for an owner) or *living owners* (for a library).
- **Who gives.** At an opening the **younger** of the two gives its next unused entry. No allocation, no search for a free one.
- **How they come back.** An owner that ends takes all its entries out of both lists. The room itself **is not used again and not freed alone**: it goes with the record it is part of. An owner's when the owner ends; a library's when it is unloaded and its last holder has ended, or its last block is freed.
- **Why it is always enough.** The older partner must have been there at the younger's birth, or it would not be the older. It was counted then. And a pair is entered once.
- *Is a record ever freed while an entry in it is still in a list?* No: an owner ends by emptying its own list, which has all its entries, whoever gave them; a library goes only when nobody holds it, or empties its list first.

## 2. The guarantees

| | How | Shown | Not shown |
| --- | --- | --- | --- |
| **H5** no new refusal | an **opening** allocates nothing. A **birth** needs room for the row | in the model: "no room" 0 in every run | **the birth is not solved by this form.** It only makes the request larger, see 3 |
| **H6** nothing depends on memory still to be found | entries exist before the opening; ends only unlink | same | - |
| **H7** an end comes once, waits for nobody, on any CPU | an entry leaves both lists in *one* hold of the lock; who takes the count to zero, and only that one, frees. What is being freed is noted in the owner, so that somebody else can finish an end broken off | 17.7 million orders with two and 1.1 million with three interruptions; ends broken off at random; 8 threads, thread sanitizer: twice 0 | other CPUs' memory order: the model has one lock. AArch64 and `Forbid()` in AROS: not run. *Length of a hold:* unlinking stops after 16, but **the search at an opening has no limit** (61 seen) |
| **H8** possession exact, whatever memory does | entry there = holds. No estimate, no substitute mode | against the referee: too early 0, too late 0; 6 faults planted, all found (the last one by a crash) | that a birth can always get its row: H5 again |

## 3. Memory in the worst case

An entry is 40 bytes, the fixed part 56. *J: 80 bytes fixed, and one **bit** for each partner.*

| Bytes | Plain | J, third form |
| --- | --- | --- |
| owner born with 9, 28, 100 libraries loaded | 416, 1176, 4056 | 84, 84, 96 |
| library loaded with 40, 126, 127, 1000 owners alive | 1656, 5096, **5136**, 40 056 | 88, 96, 96, 208 |
| nobody opens anything: 24 owners, 28 libraries | 29 792 | 4368 |
| 100 owners, 50 libraries | 208 400 | 13 200 |
| 1000 owners, 200 libraries | **8.1 million** | 125 600 |
| 500 rounds, each leaves one forgotten block, one owner lives on | 1656 a round | 88 a round |
| the same with nothing forgotten | 0 | 0 |
| after all have ended | 0 | 0 |

**The worst case has no fixed bound.** It is *40 bytes × living owners × loaded libraries*, and once more for each library that is kept: 40 bytes for every owner that was alive when it was loaded, **opened or not**. J has the same formula with a bit in place of 40 bytes, so it has no fixed bound either; it reaches 5 KB at some 40 000 owners, plain entries at **127**.

- *Corrected later: [with the page of the pool the limit is about 21, and it concerns owners older than the library only](four-questions.md#3-what-the-bound-says-and-what-h9-says).*
- **H9 is violated from 127 living owners on.** If the row came in pieces and the unused ones went back at unloading, only real holders would count. **Correction of what we wrote earlier: that would lessen it, not mend it.** With 127 or more *living holders* it is still beyond 5 KB. *Pieces not modelled.*
- **For H5** the size matters where room is limited. A row of 28 entries does not fit the entry that `task.resource` keeps for a task (at most 672 bytes on 64 bit). A fixed reserve of 64 bytes would serve J for 512 libraries, and plain entries for one. **So for tasks the simple form makes the open question of births harder.**

## 4. How much simpler, really?

| | J, third form | Plain | |
| --- | --- | --- | --- |
| statements | 180 | 104 | **42 % less** |
| functions | 16 | 9 | |
| lists | 4, two of them in order of place, with marks of walkers in them | 1 for each owner and library, in no order | |
| states of a walk that somebody else may have to finish | 3 | 1 | |
| time, owner with 0, 3, 9 openings | 40, 79, 172 ns | 37, 70, 155 ns | |
| loading and unloading with 100 libraries | 278 ns | 50 ns | |

*Statements are counted by semicolons: a rough measure.* What counts more are the rules that have to hold at every moment:

| Rule | J | Plain |
| --- | --- | --- |
| the younger carries the pair | yes | yes |
| room at birth for all of the other kind; if more came meanwhile, again | yes | yes |
| the count of a library is the number of its holders, and one while it is loaded | yes | yes |
| what is being freed can be found by somebody else | yes | yes |
| a pair is entered once | by the bit itself | **by a search** |
| no two living have one place | yes | - |
| a place is used again only if an old bit can not be taken for a new one: *numbers of birth and of closing* | yes | only the number of birth |
| lists stay in order of place; the lowest free one is found by a walk that others may change | yes | - |
| owners wait without a place until the next loading | yes | - |
| a walk's mark stays valid while others work | yes | - |

**Nine rules against five.** The four that go are those about places, and there lay the [errors that were hard to find](step-5-investigation.md#7-refuted). *Not simpler:* births, and everything outside this relation: who is told, when, by whom.

## 5. What remains open

1. **Which cost is acceptable** is the owner's question, and H9 is a criterion already set. We do not propose to change it.
2. A mixture: bits where the *library* is the younger (kept long, H9), entries where the *owner* is (short lives). It would bring back places for owners, and so most of the rules. *By reasoning, not modelled; it does not look attractive.*
3. Whether owners need a record from birth at all. If only those that may *open* a library that hands out memory counted, the numbers in 3 would fall for both. That is the question of [who is responsible](who-is-responsible.md) again, and comes first.
4. A search at an opening that is bounded.
