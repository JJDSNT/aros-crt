# Part 3: confrontation

Marks as before. **Read** covers `src/` and your pages. When I use a run or model of yours, I say "your run" or "your model"; I have only read its output. I ran nothing. A mark at the end of a paragraph or list item covers all of it.

## 1. Arrived at apart

| Conclusion | Yours | Does the agreement say something? |
|---|---|---|
| **The younger of two parties carries the bit** | J, `step-5-contract` §5 | **Little.** H5, H6 and H8 leave hardly another exact way, and your question 3 asked what information must be there "when". It says that J is the natural answer *to this contract*, not that the contract asks the right thing. |
| **Each pair needs its bit** | `step-5-contract` §3 | Little, for the same reason. You prove it; I only stated it. |
| **The name comes before the relation** | F99, S5, `rights-and-their-ends` §3 | **Much.** I had two histories that look the same to the system. You had a lost block in AROS. The routes were different. |
| **Memory belongs to the loading, not to one opening of the C library** | rule M, S6 | Some. Question 7(b) pushed me there. You came to it through a fault, F98. |
| **A forgotten block and a given one look the same** | `handed-on-contracts`, assessment | Some. It follows from one address space, so anybody careful finds it. |
| **No pool for each library** | `s2-holders`, `memory-within-limits` | Some, but my ground was partly wrong (section 7). Yours is measured. |
| **Exec alone knows when a task has stopped** | `who-is-responsible` §3 | Little. Question 7(a) named the criteria that lead there. |

(comparison: derived)

**One warning about all of it.** `rules-check.md` says that the author of your rules belongs to the same model family as one of the evaluators, Claude (read). I am a Claude model too. If the same family wrote these pages, agreement between us is weaker evidence than agreement between strangers (derived). Agreement with your *runs* is not affected.

## 2. Mine, not yours

**a. H4 contradicts H2 as it is written.** I showed this in part 2 as conflict 1. A program lives on. A library is loaded 1000 times and each time hands it one block that is forgotten. H2 keeps 1000 blocks; H4 says "nothing grows by repetition, neither with loadings...".

Your own source has the missing condition. M2 and M3 in `retention-criteria` hold only "*if client and library give back what they took*". H4 cites M2 and M3 as its ground, but the condition is gone (read). So this is a mistake in wording with a simple repair: put the condition back.

**b. An account can move.** You call the place and life of records "the hardest point" (`step-5-contract` §5). The run's stack block and `IntETask` can go before threads that work in the same name. All your ways keep the *old record* alive.

I found no page that considers the other way, by a search for words, so this is no proof. When a member of a name ends and others remain, its holdings are set for a survivor and then cleared for itself. Then no record has to outlive its task. Section 6 describes it for the referee. (derived)

**c. Rule M keeps memory where nobody has a right.** The library stays loaded, its C library is closed, and every opener has ended. Rule M keeps the blocks until unloading. You name this price for a library that "starts afresh", and leave it open (`rights-and-their-ends` §1).

But the contract I was given contains a later sentence of the owner: "Nor may memory be kept without limit where no right justifies it." I did not find it in your pages. By that sentence M is not finished.

The alternative, *release when closed and no opener lives*, has a price too. A block that the library kept in stock, and has not yet given to anybody, is lost. Your case `hand q` is near to it. So there are two rules with two prices, and the owner has to choose. (derived)

**d. The common core is not neutral about the form of the relation.** See 4c.

## 3. Yours, not mine

| I take over | What persuades me |
|---|---|
| **The pool is made by the first `malloc()`** | A result: all orders of 8 calls with failing allocations, in your model. Also the plain argument that no new call can fail. |
| **Who opens nothing pays almost nothing** (third form of J) | A result, in a model and measured under emulation. My design made every end walk over all parties. |
| **Working for a library and having something from it are counted apart** | A result: the three simpler variants in `ends.c` fail, each in its own way. |
| **A small record asked for before the larger block is never the reason of a refusal** | A proof with a check, and its limits are named. This is the best piece of the pages I read. |
| **A search in steps is not a search in one piece** | A result: the crash with 8 threads. I would have made that mistake. |
| **Mechanism apart from policy** | Only the account of it. It is well argued, but no result depends on it yet. |
| **Lending as a notion of the account** | Mostly the account. The model shows that it *can* be right, not that it is better (4a). |

(judgement: derived)

## 4. Wrong or too strong

**a. `common-core`, "In short", point 2:** *"The synthesis meets the referee everywhere, with 8 threads too. Part 2 as it is does not: F91, F98, F99."*

The three forms do not get the same input. In `loans.c`, form S makes its loan with `loan_new()`, which never looks at `poor`. Its `heap_new()` gets the caller and ignores him: the memory always goes to the library's own account. Form P meets both troubles. (read)

Your output shows what each case does to P in 10,000 lives (read):

| Case alone | P's fault | Does S meet it? |
|---|---|---|
| f, missing memory | 4056 never back | no, assumed away |
| c, reopened in a call | 3992 too early | no, assumed away |
| r, reopened by the library | 22,037 never back | **yes** |

So only F98 is shown to go away by structure. The page says under "Limits" that room and name are assumed, but its summary and table do not. *To show it wrong or right:* let S respect `poor` and the caller. I predict that S then fails in f and c as well.

**b. `common-core` §3, "Coupling":** *"none between the two"* (`stdc` and `lddemon`).

They still have to agree on **whose account is the current one** when `stdc` opens. That agreement is what F99 breaks. The coupling has moved from a key and a sign into the name. That may be better, but it is not none. *Test:* the same run as in a, with case c. (derived)

**c. `common-core` §2, "Limits":** *"the form of the relation stays last."*

In `loan_core.diff` a loan is a record in two lists, freed one by one with `PLACE_FREELOAN`, and one of the five inner rules is that "each loan is in both lists" (read). That *is* the form of plain entries, 40 bytes each. With bits there are no lists, a borrower's end becomes a walk, and that rule has no meaning. With room inside a birth allocation, a loan can not be freed alone. So the core has already chosen, and it inherits the H9 limit of plain entries. *Test:* write S with bits, and count what is left of the core. (derived)

**d. `four-questions` §3:** *"21 older owners who opened it"* as the limit for entries under H9.

The number assumes a pool page of 4096 bytes for each library. Your own experiment p had dropped the pool and measured 2.0 KB a round (`memory-within-limits`, read). That leaves some 3 KB, or about 75 entries. The limit belongs to the pool, not to entries. (derived)

**e. `step-5-contract` §3:** *"This is the one incompatibility found."*

As a report of what you had found, it is true. As a description of the contract it is too strong, because of 2a. (derived)

**f. `resource-tracking-evolved`, "In short", point 3:** *"One trait of 1997 is better than ours: the note is made by the code that asks, not by the task that runs it."*

Your own table in §2 lists "noted for the task that runs" as a *rule of 1997* that has to be replaced. The comment in `track.c` says that 1997 had "whose code asks" for file and line only (read). So the code that asked *wrote* the note, but the task was *charged*. The trait that removes F99 is yours. The credit is generous, but it is not history.

**g. `right-level` §2:** several rows say that a complexity "**goes**", marked **read**.

That the need exists can be read. That it would go after a change nobody has made can only be derived. "About half goes, half stays" rests on such rows. *Test:* your own point 1 in §7.

## 5. Premises

| Premise | Do I share it? |
|---|---|
| **A block stays valid after its holder has closed the library and the library is gone** | I accepted it in part 2 without asking for its ground. **Now I doubt it.** |
| Existing code must be safe without a statement by the library | Yes, as a wish. It is what makes the problem hard. |
| Unloading must stay possible while blocks are out | Before: yes. It is a choice. |
| Openings must succeed and be remembered without memory | Yes, given the first premise. |
| The contract is the judge in every model | Partly. A model then shows agreement with the contract, never the need for it. |

**The first is the strongest.** A library is unloaded only when its count of openings is zero (read: genmodule, `writeexpungelib`). So whoever has *not* closed the library keeps it loaded, and with it the memory. After part 1 a library has an account of its own, so the end of the program that loaded it no longer takes that memory. What is left for the whole relation of holders is **one case: somebody uses a block after he has closed the library, and it has been unloaded.** (derived)

What supports this case as a right?

- **U2 says it**, on the ground of QA-044 and T30. But QA-044 speaks of interfaces where one side allocates and the other releases. It says nothing about the time after closing. T30 is your own test. (read)
- **Classic practice speaks against it.** In your run on AmigaOS 2.0 and 3.1 with libnix, B opened the library and closed it, and the block was lost at unloading (read: `handed-on-contracts`, results 2 and 3).
- **AROS before #1809** gave a library's pool back at its expunge (read: same page, table of C libraries).
- **Today's x86_64 keeps the block** in some cases (your runs of `again` *h* and *m*). By your own hypothesis such keeping is a side effect, two months old.
- I found no page that names a real program that does it.

With *this kind* of evidence the owner accepted the loss in c2 and F85. The same question was not put for a holder who has closed. I do not say that the answer must be the same: he did open the library, and today's behaviour may count as a valid extension. But the two cases were not judged by one measure. (derived)

**Without this premise** a library's memory goes at its unloading. F91, J, plain entries, loans and room at births are not needed. H9 has nothing left to bound. What remains is part 1, one heap for each loading, the name (F99), bases left behind (F72), streams and thread ends. The owner's sentence on closing the C runtime still holds: the memory stays until the library is unloaded. That would be a much smaller project. (derived)

## 6. An alternative not tried: the account that moves

It is for the case that the premise stays. Described for `loans.c` as `FORM == 3`. (derived, whole section)

**Records.** Each run, task, thread and loading is a party with a number, a birth serial and a row of bits, one for each party it may have to remember. Threads of one name are linked in a ring.

**Rules.**

1. *Birth:* the row covers all parties that can still be opened. **A thread's row also covers the unloaded libraries that its ring holds.** If others came meanwhile, try again, as in J.
2. *Opening:* set the bit in the younger of the two. Allocate nothing.
3. *A member ends and others remain:* for each library it holds, set the bit for one survivor, **then** clear its own. In batches, since the set of holders is right between any two steps. The survivor may not end until this is done.
4. *The last member ends:* clear its bits.
5. *A memory goes* when it is closed and has no block, or is closed and no ring holds its loading. A switch chooses whether a loaded library itself counts as a holder (2c).
6. *Each record is freed at once with its task or run.* Nobody ever waits for a record.

**What the referee needs in addition:**

- the memory of a record is given back at the end of its task, so that the address sanitizer sees any late use;
- `poor` applies to every allocation after a birth, in all forms;
- `heap_new()` gets the caller, and a switch says whether the library names itself;
- for rule 5 without the library as holder, "gone" must be remembered. `reopen.c` judges by the present state only, so a memory that was let go and is "held" again later would not be noticed.

**Predictions.** With names: too early 0, too late 0, never back 0. Without names: too early only in case c. Records left: 0.

**Faults to plant:** clear before set; a survivor that ends in the middle; a thread born during a move; a thread's row without the kept libraries.

**Known price.** A thread of a program that holds 500 unloaded libraries carries 500 bits, where your J carries 32. A move is a walk. If the name is not declared for a child process, nothing helps.

**What would end it:** one pair without a bit in any order of events, or more rules to keep than the nine of J.

## 7. Withdrawn or changed

1. **The temporary node on the creator's stack** (part 2, 3.2). You had refuted this form: if the creator is removed, the list points to dead memory. I withdraw it, and with it "no retry is needed".
2. **My reasoning on pools for x86_64** (part 2, 4.1). I described growing puddles and their tails. For managed memory `AllocPooled()` takes another path (read: `allocpooled.c`), and by your pages every target but m68k uses it. My conclusion stands, but on your measurement of 12 to 76 KB for an empty pool.
3. **"One short lock"** (part 2, 7(a)). My search for a number and my walk at an end had no bound. H7 asks for more care than I gave it.
4. **Every task pays a node and a walk.** Your third form shows that this is not necessary.
5. **Emulated 68k programs as "first suspect"** (part 2, section 8). `RunHunk()` always asks for 32 MB (your reading). Withdrawn.
6. **"Physically: in exec"** was too strong. What I can defend: exec must tell the two moments, and the code that releases must never go away. Exec is one place for the account, not the only one.
7. **The run's record inside the stack block** is no longer my preference. Your numbers favour a small block of its own, if the owner accepts that reading of H5.
8. **I took H1 as given.** Question 2 asked for hidden premises, and I listed "opener = possible holder" as "a good choice". I should have asked what is owed to somebody who has closed.

## 8. Next

**1. Does anybody use a block after closing?** Log on the unchanged system, for each library that hands out memory: which blocks are out when its count of openings becomes zero, and which of them a living opener frees or reads after that. Add a reading of the ported libraries' interfaces, asking this question only.

- *None found:* put H1's "closing does not end it" before the owner again, with c2 and F85 beside it. If it falls, step 5 mostly disappears.
- *Some found:* the relation has a real user for the first time, and the interface shows how exact it has to be.

**2. The same input for all forms in `loans.c`.** S and R with failing memory and with the caller's name; S once with entries and once with bits; the moving account beside them.

- *S fails in f and c:* the core solves F98 only, and room and name are the real work.
- *S holds:* I am wrong in 4a.
- *The moving account holds:* the open point of record lifetime is gone for runs and tasks.

**3. How often is the name wrong?** On unchanged AROS and on part 1, note at each opening of the C library whose code called it (`lddemon` can read the return address) and whose account is current. Use the suite and the real libraries.

- *They hardly ever differ:* F99 is a rare case, and a statement in newly linked libraries is enough.
- *They often differ, and the code is right:* naming by code becomes the rule, and it comes before any relation.
- *They differ and neither is reliably right:* H8 can not be kept as a truth, only as a declared rule. Then the contract has to say so.

I would do the first one first. The other two improve an answer; the first decides whether the question is needed.