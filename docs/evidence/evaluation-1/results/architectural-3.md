# Report, part 3: confrontation

Marks: **[R]** read (`src/` and `ours/`), **[D]** derived, **[K]** known from elsewhere, **[G]** guess. I ran nothing. For your results, [R] means that I read the page or the output, not that I repeated the run.

**Short answer**
- We agree on much, but the contract led both of us to a good part of it.
- Your best result against me is the measured cost of pools: it refutes how I met H9 on x86_64.
- My main objection is that nobody has tried to let a library say which blocks are **its own**. You looked only at statements that make a block live longer.
- "The synthesis meets the referee everywhere" is true, but part of its lead over part 2 was given to it as input.

## 1. Arrived at apart

| Conclusion | Yours | Does the agreement say something? |
|---|---|---|
| One bit for each pair of living owner and library, reserved before the opening | `step-5-contract` §3 | **Little.** It follows from H2, H3, H6 and H8. It shows that the deduction can be repeated, not that the design is good. |
| "The younger of the two pays", old bits made harmless by birth numbers | `step-5-contract` §5, J | **Some.** The bound forces the time, not this form. But it is close to the only simple answer. |
| Runtime, code and handed-out memory end at different times | `four-questions` §1 | **Some.** But question 7(b) of part 2 pointed there. |
| One set of holders for each loading | `rights-and-their-ends` §1, rule M | **Some.** I chose it for the record's life; you by playing four rules. Your ground is better. |
| A wrong name makes an exact account exactly wrong | F99; my hard case 6 | **Yes.** I got it by reading, you showed it in AROS. The contract only says "in whose name". |
| The block names its heap, in the spare room of the header | `design-part-2` §1 c | **Little.** Both read the same header. |
| Facts come from who knows them; the C runtime should not keep the relation | `right-level` §4 | **Some.** Question 7(a) invited it. |

**A warning about all of these.** Your evidence folders hold earlier reviews under `results/claude` [R]. I am a Claude model too. Agreement between us is not agreement of independent witnesses [D].

## 2. Yours, not mine to claim; mine, not yours

**2.1 H2 and H4 collide, and your own table shows it.**
- `plain-entries` §3: "500 rounds, each leaves one forgotten block, one owner lives on", 1656 bytes a round for plain entries and 88 for J [R]. That is growth by loadings.
- H4 says: "Nothing grows by repetition, neither with loadings nor with openings".
- H4 names M2 and M3 as its ground. Those carry a condition: "*if client and library give back what they took*" (`retention-criteria`) [R]. **H4 lost the condition on the way.**
- `four-questions` §4 sees the fact for I7: "a Shell answers for everything and lives on: both hold, and it grows". The step back to H4 is missing.

So either H4 gets its condition back, or no design without help from the library meets it [D].

**2.2 A statement that makes life shorter.**
- `design-part-2` §2 dismisses way d, "statement by the library", with: "exact | no library makes one today". That is a reason for a *default*, not against the way.
- `f79-other-models` lists give, let go and hold. Each lets a block live longer or change hands.
- The "keeps" mark in `compositions` protects a cache from its client's end.
- I found no page that studies the reverse: *this block is mine, no opener can have it.* It is the only statement that attacks 2.1. Section 6 makes it exact.

**2.3 Who holds closed memory while the library is loaded?**
- H8 says that no block stays "because of an owner who did not open that library, not even for a time". The library did not open itself.
- Yet the referee keeps its closed memory: `held = mainw[i] || ...` (`loans.c:125`), and `reopen.c:19` does it with `s->up` [R].
- H3 allows this and H8, by the letter, does not. You name the price for libraries that "start afresh", but not this contradiction.

**2.4 The ground of H1 is thinner than its weight.**
- "Closing the library does not end it" rests on U2, E3 and QA-044. U2 itself cites QA-044 and T30.
- QA-044 speaks of "`asprintf()` style interfaces" and of release "by the rule of release that the interface states" [R]. It says nothing about use after closing *and* unloading.
- T30 is your own test program.
- In the pages I read I found no real program that needs this. I did not read all pages.

## 3. Ours, not yours: what I take over

| What | What persuades me |
|---|---|
| **A pool is dear with TLSF**: an empty one costs 12 KB on x86_64 and 104 bytes on m68k (`design-part-2`). Library blocks taken one by one cost 2.0 KB a round (`memory-within-limits`) | **A result**, measured. It refutes me; see section 7. |
| **A borrower must let go at its second end, not its third.** Otherwise 2138 memories never came back, in rings (`four-questions` §1) | **A result**, in a model. My rule happens to do the same, but I had not seen the danger. |
| **The bits buy room, "not correctness and not time"** (`who-is-responsible` §5) | **A result**, in a model. I had presented bits as if they were the idea. |
| **The late pool** (`step-5-costs` §1) | **A result**, in a model. |
| **Opening and unloading do not exclude each other on several CPUs** (F86) | **A result**, in emulation. My opening rule relied on that exclusion. |
| **Lending as a part of the account** (`common-core`) | **Partly the account of it.** The model shows that it can be right. That it is clearer is an argument, and I find it good. |
| **Account low, name high** (`right-level` §3) | **The account of it**, but it fits my case 6 and your F99. |

## 4. Wrong or too strong

**4.1 `common-core`, "In short", 2:** "*The synthesis meets the referee everywhere, with 8 threads too. Part 2 as it is does not: F91, F98, F99.*"

Two of these three differences are inputs of the model, not achievements of S [R]:
- **F99.** `heap_new()` receives `caller`. P uses it (`loans.c:72`). S ignores it and always enters the library's own account (`loans.c:40`). S is *given* the right name.
- **F91.** P's `room()` may fail (`loans.c:49`). S's `loan_new()` never does (`loans.c:38`).

Only F98 is a difference of structure. Your "Limits" admit both assumptions; the summary does not. The comparison of S with R is fair, as both get the same gifts.

*How to show it:* let S enter the heap in the caller's account when `caller` is set. I predict "too early" above 0 with `CASES=c`. Then give P the right name and safe room. I predict that only `CASES=r` still fails.

**4.2 `common-core` §2, "Limits":** "*'The room is there' is assumed, for R and S: the form of the relation stays last.*"

The two can not be separated so cleanly. In `loan_core.diff`, the new `owner_Drop()` calls `owner_Finish()` on the lender, which frees the lender's record, and only **then** calls `PLACE_FREELOAN()` on the loan [R]. By "the younger pays", the loan lies *inside the lender's record* when the lender is the younger. The code would then touch freed memory [D]. In `owner_Finish()` the loan is also released after the lock is given back; if it lies in the borrower's record, a borrower that ends meanwhile may already have freed it [D].

This is no fault of the model as it runs, because there each loan is a block of its own. It is a fault of the claim that the form can wait.

*How to show it:* place the loans inside the records, let `loan_free()` write a mark into them, and run with the address sanitizer.

**4.3 `who-is-responsible` §3:** "*Exec is the only one who knows when a task has stopped for good, and it tells nobody.*"

- Exec tells the parent, if the child is a process created with `NP_NotifyOnDeath`. `Exec_CleanupETask()` then puts the child's `ETask` on the parent's port and keeps it (`expunge = FALSE`) [R `src/rom/exec/exec_util.c:352-390`].
- Your own `limits-of-aros` knows this: "a child that reports its end keeps its record until `ChildFree()`".
- What remains true: for a task that ends itself, this comes *before* it has left its stack [R `src/rom/exec/remtask.c:156-200`].

So the sentence should be: exec tells only the parent, only on request, and in one case too early. That matters, because a record that outlives its task already has a precedent.

**4.4 `four-questions` §3:** "*A run has a stack of at least 40 KB: that is some 1.6 GB of stacks. ... No system in our scope meets this limit.*"

- On m68k the minimum is 16 KB: `AROS_STACKSIZE` is `0x4000`, and `RunCommand()` raises only to that [R `src/arch/m68k-all/include/aros/cpu.h:120`, `src/rom/dos/runcommand.c:125`].
- Owners are also modules, which have no stack of their own, and plain tasks, which may have small ones [D].

The conclusion is probably still right in practice, but this argument does not carry it.

*Small, same section:* "Three holders among 1000 are told by 27 bits". There are 166,167,000 such sets, and 2^27 is 134,217,728. It takes 28 [D].

**4.5 `resource-tracking-evolved` §3:** "*With* who runs*, borrowing can not help: the library's account does not have the block.*"

This is not found by the model but written into it. `kept()` in `track.c:18` returns before it looks at borrowing if the note is made for who runs [R]. The sentence may be true, but the run is no evidence for it. The same goes for the need of the fourth trait as a finding: those 20 combinations with "who runs" are one rule played many times.

**4.6 What the referee does not ask.** In `life()`, `there[i]` is never set back, so each library is loaded at most once in a life [R]. An opening needs `mainw[q]`, so a thread never opens anything after its program's `main` has ended [R]. With threads, libraries are loaded again, but lateness is looked at only at the end. So H4, "neither with loadings", is not judged step by step by any of the three forms.

## 5. Premises

| Premise | Shared by me? |
|---|---|
| **P1** A block may be used after its receiver has *closed* the library and it was unloaded | Before: yes, without asking. Now: doubtful as a general right. |
| **P2** Who opened may hold *everything* the library allocated | Before: yes, though I called it doubtful. Now: only as a default for libraries that say nothing. |
| **P3** Forgotten memory of a library has to come back | Yes. It is a promise of the C runtime, not of exec. |
| **P4** An opening may never need memory | Yes. Kickstart supports it for three libraries (`holder-without-memory` §1) [R]. |
| **P5** The judge is the project's own contract | Unavoidable, but it means that a clean run shows agreement with H1 to H9, not that they are right. |
| **P6** The solution must work without a word from the library | Now: doubtful as a rule for *new* code. |

All judgements are [D].

**The strongest is P1.** Take it away: whoever closes a library gives up what he got from it, unless the interface says otherwise. Then:
- the openings that are still open are the holders, and `lib_OpenCnt` counts them already;
- a library that is unloaded has no legal holders, so its heap may go with its code;
- the pairs, the bits, the loans, `TOK_HELD`, F91 and most of F93 have no object;
- what remains is F72, F99, streams, threads, and the few interfaces that promise more.

The investigation would then be about *names* and *ends of runs*, which are its best parts.

I do not claim that P1 is false. `AllocMem()` blocks of a library do survive its unloading, as your classic runs show. But libnix blocks do not, not even for someone who opened and closed the library (`handed-on-contracts`, results 2 and 3) [R]. **So for `malloc()` your own classic evidence speaks against P1, and P1 carries nearly the whole construction.** It deserves a page of its own.

## 6. An alternative not tried seriously: the library says "mine"

**The idea.** Each library has two heaps. The **lent** heap is what you have now. The **own** heap is for blocks that no client ever gets. An old library puts everything in the lent heap, so nothing changes for it. A rebuilt library sends its caches and tables to the own heap. Openers do not count for that heap; it goes when nobody works for the library, or when the library closes the runtime, as today.

**Why it differs in principle.** All your forms guess the holders from outside. This one asks the only party that knows. The question is also the easy one: not "who has it?" but "did I ever give it away?"

**For the referee**, form S, in a copy of `loans.c`. Nothing in `loan_core.diff` has to change:

1. Add `int says` to `struct lib`, and `int own` to `struct heap`. Add `static struct heap O[NL][NH]`.
2. In `lib_load()`, set `says = R(2)`. Wherever `H[i][k]` is made, also make `O[i][k]` if `says`. For an own heap, `heap_new()` sets `oc_Flags = 0` in place of `OCF_LENT`. Part 1's core then releases it at the library's second end.
3. In cases 6 and 7, if `says`, half of the blocks go to the current `O` heap. Case 8 may free from either.
4. When the library itself closes the runtime (case 11), an own heap calls `heap_done()` at once, with blocks or without. `lib_unload()` does **not** close own heaps; they wait for the second end, because a thread of the library may still use them.
5. Referee for an own heap: `gone = closed || !ALIVE(i)`. For a lent heap: as now. The value `left`, and with it the expected number of loans, counts lent heaps only.
6. **A long-lived opener.** Program 0 never quits. Allow `there[i]` to be set back after an unloading, with the old memories moved to a list that `compare()` still walks. Each loading makes one private block that is never freed. Count the memories that are left after 100 loadings.

**Predictions [D]:**

| | Memories left after 100 loadings | Too early or too late |
|---|---|---|
| S as it is | 100 | 0 by today's referee |
| two heaps, library says | **0** | 0 |
| two heaps, old library | 100 | 0 |
| fault on purpose: a given block put in the own heap | 0 | **too early, above 0** |

**What it costs.** The last line is the honest price: a wrong statement loses a block in use. So the default must stay "lent", and the word must be about single blocks. One function can return a string *and* fill a cache in the same call; your own case CS11 says so. It also needs a new interface, and your decisions ask for the owner's deliberation first. Ported libraries call `malloc()` everywhere, so somebody has to read them.

**What it also gives.** The price of rule M, that a library which closes the runtime to "start afresh" no longer gets its memory back, disappears for own blocks.

## 7. Withdrawn or changed

1. **The cost of pools. Withdrawn, and this is my worst error.** In part 2 I "corrected" part 1 by saying that `CreatePool()` makes only a small header "in the normal case". That holds for unmanaged memory. In managed memory the full block is made at once [R `src/rom/exec/createpool.c:134-143`], and x86_64 converts its memory to TLSF unless told not to [R `src/arch/all-unix/kernel/kernel_startup.c:180-243`, `src/arch/all-pc/kernel/kernel_mmap.c`]. I had read those lines and called the main target the exception.
2. **H9 "met with a puddle of one page". Withdrawn** for TLSF. My figure of about 6,000 owners falls with it. Single blocks in a list are the better form there.
3. **The owner record in the stack block, moved to a surviving task when `main` returns. Withdrawn.** Your record that the last holder frees needs no move. Your model also lost 1677 blocks when the record lay beside the stack and tasks removed themselves (`record-room-and-life` §4). The open price is one more allocation, and so the reading of H5.
4. **"The opening is safe under lddemon's lock." Withdrawn** for several CPUs, because of F86.
5. **"Runtime closed and no holder alive: the heap can go." Changed.** A library may close the runtime in its setup, before anybody has opened it, and give the block to its first opener. That is your F87, and unchanged m68k keeps that block. The heap may go only after at least one holder has existed and the last has ended. Even then a later opener could be handed an old block. It is a choice for the owner, not a consequence.
6. **"Enter both, when the name is unclear." Changed.** It breaks H8, as I said then. Your step 0 found the caller's code in all 83 kinds of openings tried, so the unclear case is rarer than I feared. But the same page shows that the code alone does not decide who is responsible. My rule 3 is therefore too simple in both directions.
7. **Exec as the place of the accounts. Weakened.** Exec's own are the two moments of a task's end. Where the account stands is open.

**Kept:** the conflict of H2 with H4, the bound, and W1, now in the sharper form of section 6.

## 8. Next: three that decide most

**1. Is P1 real?** Take the libraries of the tree that hand out C runtime memory; your census counts at most 28 on m68k. For each, read the interface: who frees, by which function, and may the block be used after closing? Then log on a desktop how often a block is touched or freed after its receiver closed the library and it was unloaded.
- *Some interfaces promise it:* H1 stands, and gets a ground better than a test program.
- *None does, and no use is seen:* the owner should decide on H1 again before anything is built. Most of step 5 may not be needed.

**2. Two heaps against the long-lived opener.** Section 6 in the model. Then, for five real libraries, count how many of the blocks left at unloading were ever given away.
- *Mostly private blocks:* the present default keeps mainly what nobody can have, and "mine" is worth an interface.
- *Mostly given blocks:* I am wrong about the size of the problem, and the loans alone are enough.

**3. Names, on a real desktop.** At every `OpenLibrary()` log three things: the running owner, the module of the calling code, and who a human reader holds responsible. Cover calls, callbacks and threads made in a call.
- *The first two nearly always agree, or the code is right when they differ:* old binaries can be served, and S becomes a real candidate.
- *They often differ and neither is reliable:* exactness for old binaries is an illusion. Then H8 can be promised only for libraries that name themselves, and the contract should say so.

If only one can be done, do the first. It is mostly reading, and it can remove more work than the other two can improve.

**My three weakest points here:** I have not read all of your pages, so something I call missing may exist. The use after free in 4.2 is derived for a form that nobody has written yet. And my doubt about P1 rests on not having found a case, which is no proof.