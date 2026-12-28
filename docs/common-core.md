# A common core: lending as part of the account

2026-12-28. The owner: *do not set T against P too early; look for a core that keeps what part 1 has achieved and takes in what was valid in the initiative of 1996/97, above all lending as part of the account. Lines are not the only measure of simplicity.* H1 to H9 and all implementations are untouched. **Everything here is a model on the build machine.** Nothing is chosen.

> **Corrected after the [independent evaluations](evaluation-1.md#3-claims-of-ours-that-fall-or-shrink):** point 2 is too strong. The synthesis was given the right name and the room, part 2 was not. With both, part 2 fails only on F98. And the form of the relation can not simply wait: with the room inside a record, this core touches freed memory.

## In short

1. **There is a common core, and most of it is part 1.** Its account already has the three moments that lending needs. One thing was missing: *that somebody else may have something of it.*
2. **The synthesis meets the referee everywhere, with 8 threads too.** Part 2 as it is does not: F91, F98, F99.
3. **It is not the only way.** Part 2, *repaired as well as we could*, is right too, but for one small lateness. **So correctness does not decide between them.**
4. **What decides, if anything, is structure:** in the synthesis, one party has to know about lending. In the repaired form three have to agree on it.
5. **Writing it found a mistake in the synthesis itself,** which our reasoning had not seen.

## 1. The core

| Notion | From | |
| --- | --- | --- |
| **account:** a run, a module; *not a task* | part 1 | unchanged |
| **note** of a thing of one's own, with a function for the end | both, independently | unchanged |
| **three moments:** it ends; nobody works for it; nobody needs it | part 1 had two of them | the third is new *in the core* |
| **loan:** *he may have something of mine* | 1997 marked borrowed things. *That the lender waits is new* | **new:** a list and a count in the account |
| **in whose name** | 1997: the code that asks says it | possible already with part 1's functions; [tried](resource-tracking-evolved.md#4-r6-against-f99-in-aros) |

**The rules of lending, all of them:**

1. *Lend:* once for each pair. It allocates nothing; the room is there.
2. A borrower gives up all loans at his **second** moment, when nobody works for him.
3. A note may be marked *lent*. It then goes at the lender's **third** moment: nobody works for him, and nobody borrows.
4. When nothing lent is left, the loans go, too.

*The kind `TOK_HELD` goes, with its rules in three functions of the core, and with it the holder, the holder's note, the reserve for unknown ones and the sign between `stdc` and `lddemon`.*

## 2. Three forms, one referee

[`loans`](../tests/part-2/model/loans.c), [output](evidence/part-2/step-5-loans.txt). Random lives of libraries, programs, threads; memory missing; the C library opened again; tasks removed by others; libraries that open each other. 6.66 million steps each. After every step all memory, all code and the number of records are compared.

| | **P**, part 2 as it is | **R**, repaired | **S**, synthesis |
| --- | --- | --- | --- |
| memory gone too early | **13 418** | 0 | 0 |
| memory too late; never back | **1 226 463; 146 126** | 0; 0 | 0; 0 |
| code | right | right | right |
| records too late | not compared | **7465 steps** | 0 |
| 8 threads, sanitizers | *not run:* faulty already | clean | clean |
| faults put in on purpose | - | 5 of 5 found | 7 of 7 found |

- **P without the special cases is exact,** and each case brings its own fault: missing memory F91, opened again F98, in a call F99. *So the model behaves as AROS did, and part 2's foundation holds.* A first version accused P without reason; the fault was in our adapter.
- **R** is our own work, to be fair to P: *one* artificial owner for each loading. Its lateness: a holder that has ended while a thread of it goes on keeps two small records longer. No memory of a library is concerned.
- **S had a mistake, found by the referee:** a library had ended, a thread of it went on, and the last `free()` did not give the memory back at once. *The memory goes with the last block; its note may wait.* Repaired in the client, and one condition in the core.

**Limits.** "The room is there" is *assumed*, for R and S: the form of the relation stays last. For S and R whose code asks is assumed to be known. No `Forbid()`, no interrupts, no measure in AROS, no weak memory order.

## 3. Simplicity, by more than lines

| | R | S |
| --- | --- | --- |
| **Separation:** who has to know about lending? | `stdc` makes an artificial owner; `lddemon` finds it and makes holders; the account has a special kind | **the account.** `stdc` says *this note is lent*; `lddemon` says *he opened it* |
| **Coupling** | `stdc` and `lddemon` have to agree on a key, a sign and a moment. **F98 was a fault of just this agreement** | none between the two |
| **Special cases in the core** | `TOK_HELD`: can not be joined, ends by itself, takes no client that waits | a lent note goes later |
| **Records for each pair** | two, which release each other from both sides | one, in two lists |
| **Who starts the end** | an artificial owner has none, so the last block, the last holder and the unloading each may | always the last one who lets go |
| **Rules inside, that can be tested** | spread over three components; *we wrote none down* | five, below |
| **The core itself** | as it is | **larger:** some 100 lines, 1000 bytes of code, 56 bytes for each account |

**The five rules inside the account,** looked at 29 million times without a fault: the count is the length of the list; each loan is in both lists; it is *settled* exactly when nobody works for it; it waits only if there is a borrower *and* something lent; whoever is settled borrows nothing.

*These are reasons for S, not proof.* A larger core is a price for everybody who has an account, also for a program that never lends. **And both need more than P:** as any library may open a C library later, *every* opening has to be noted, not only those of libraries that have one now. *That cost is not measured, and could change the picture.*

## 4. T and P after this

**The opposition does not hold.** T, thought through, *is* part 1 with loans; P, repaired, comes near to it from the other side. What each has given:

- **part 1 and 2:** accounts of runs and modules, the order of the moments, ends exactly once, removal by others, code that goes without waiting for memory, H1 to H9;
- **1996/97:** one form of note for all, *using is not owning* as a mark in the account, the code names itself;
- **neither:** the lender waits, and room before the opening. That came from the contract.

## 5. How this could still fall

1. **Cost of noting every opening,** in time and room, x86_64 first, m68k too.
2. **Who acts for whom:** if common cases can not name themselves.
3. **A library with one base for each opener** lends from *one* of them. The account is coarser than need be.
4. **The room:** the premise that openings must not be refused, and the forms of the relation.
5. **In AROS:** a lent note is released under `Forbid()` and in the task of whoever let go last. H7 has to be shown there.
