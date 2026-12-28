# Step 5: the contract first (F91)

2026-12-28. **For the owner's deliberation. No mechanism is chosen and none is implemented.** [The owner's terms](contract-decisions.md#2026-12-28-step-4-is-closed-step-5-begins): first the contract, then tests, then code; a mark in the owner is one candidate among others. Marks: *shown*, *read*, *predicted*, *open*.

## 1. The question, without a mechanism

A library hands out a block. The system does not see to whom. It knows only who *opened* the library. So for each block there is a set of owners who **may** have it. Two things are asked of that set:

- nobody who may have the block may be missing from it: or a block is lost that is in use;
- it has to become empty when the last of them has ended: or memory stays for good.

**Every way of keeping account is a set that contains the true one.** Too small is an error. Too large costs memory for a time. *Too large for ever* is F91. The ways differ in how much too large the set is, in what it takes to enter somebody, and in who does the work at the end.

| Today | The set | Too large by |
| --- | --- | --- |
| with memory | the owners who opened it, one record each | nobody |
| without memory | "somebody" | **everybody, for ever** |

## 2. The contract

| | Guarantee | Ground |
| --- | --- | --- |
| **H1** | **Who may hold.** Every owner in whose name the library was opened, from that opening until nobody works in that name any more. Closing the library does not end it. Who never opened it does not count | U2, E3, QA-044; *c2* accepted; M5 |
| **H2** | **Safety goes first.** A block stays whole and in place as long as one of H1 lives, whatever could not be allocated | owner, criterion 1 |
| **H3** | **Everything comes back** when the last of H1 has ended, or with the last block, whichever is first. Also what the keeping of accounts took | owner, criterion 2; M1, F79 |
| **H4** | **Nothing grows by repetition,** neither with loadings nor with openings, with memory or without | owner, criterion 3; M2, M3 |
| **H5** | **No opening is refused that succeeds on the unchanged system under equal conditions.** "Equal": the same allocation fails, or the same amount is free | owner, criterion 4 |
| **H6** | **Falling back needs no memory.** Neither does an end. What can fail is done before something has been handed out | follows from H2 and H5: a way out that allocates is no way out |
| **H7** | An end comes once, does not wait and may come under `Forbid()` and on any CPU, also when several end at the same time | guarantees of part 1, `TOK_HELD` |
| **H8** | **Too much is allowed for a time, not for good, and the text says for how long and because of whom.** While memory is there, the set is exact | M5; proposed here |
| **H9** | What a forgotten block costs while it stays is bounded: at most 5 KB beyond it | M4 |

**H8 is the one point where the contract leaves room, and it is for the owner to say how much.** Read strictly, H1 asks for the exact set always. Then a way that keeps a block because of *another* owner than those of H1 fails, also if it is only under missing memory.

**Inherent, and so not promised:** which of its holders really has a block; that a forgotten block goes before its possible holder ends; *c2*. **Not inherent, and so owed:** that it goes after that.

## 3. Whom does H1 mean if there is no owner yet?

A run of a program always has one: `dos` makes it before the program starts, and refuses to start it otherwise (*read*). A plain process or task gets its owner when it is first needed (*read*, `CurrentTaskContext(TRUE)`). If that fails, there is somebody who may hold, and nothing that names him. These are allocations 3 and 4 in the tests.

So whatever is chosen has to name a *task* here. What is there without an allocation: the task itself with its number; one word in it that `task.resource` owns; and its end, which `task.resource` sees through `RemTask()`. *That this suffices is open*, above all when a task gets an owner later and has to take its obligations along.

## 4. The alternatives

What we have already said about each is in the [first assessment](holder-without-memory.md); **new here: F, G, H, I.**

| | The set | Entering needs | H2 | H3, H4 | H5 | H7, contention | Fixed cost |
| --- | --- | --- | --- | --- | --- | --- | --- |
| **today** | exact, else everybody for ever | 2 allocations | yes | **no** | yes | shown | 96 bytes for each library |
| **A** refuse the opening | exact | 2 allocations, else refused | yes | yes | **no** | as today | none |
| **B** his record in the entry `lddemon` allocates for each opening | exact | none of its own | yes | yes | *no, narrowly:* that allocation gets larger, and may fail with the smaller one still fitting. Ties us to F90 | as today | none |
| **C** room for some records in the owner | exact until full | none, until full | yes | until full | yes, until full | as today | some 200 bytes for each record, in every owner |
| **D** a mark in the owner | all marked owners | none | yes | yes, late: a marked program that lives long keeps what others forgot | yes | one place for all marked; ends on several CPUs meet there | a word |
| **E** try again at his next opening | as the one it is added to | - | - | only if he comes again | yes | - | none |
| **F** keep the library loaded | - | none | yes | H4 for loadings yes; **H3 no**: neither library nor blocks come back | yes | none | none |
| **G** wait for all owners that live when the library ends | everybody who lives at that moment | none, not even a note | yes | yes, late: *the Shell never ends* | yes | one number | a number |
| **H** a **place number for each owner,** and in each library that hands out memory one bit for each place | **exact, always,** up to N owners alive at the same time | **none, with or without missing memory** | yes | yes | yes | one table; each end looks through the libraries that hand out memory | N bits for each library, 16 bytes for 128 |
| **I** the overflow of H: all owners beyond N share a place, in two generations | those without a place who lived when the library ended | none | yes | yes, late, but not kept alive by newcomers | yes | as H | two counts |

**Judged by the contract, before any test:**

- **A** fails H5. **F** fails H3. **G** keeps blocks because of owners who never opened the library: against H1, and with a Shell in practice for ever. *Rejected as solutions.*
- **B** is exact and small. It rests on an allocation that classic systems do not make (F90). Whoever repairs F90 takes its ground away.
- **C** and **E** do not end the case, they make it rarer. Only as an addition.
- **D** meets H2 to H6. Its set is too large while it matters most: under pressure many are marked, and one of them that lives long keeps the blocks of all others. It passes only if H8 is read generously. *It also has to be told when a mark may go:* never before its owner ends, though the library that caused it is long gone.
- **H** asks another question: not "what if the record can not be allocated" but **"why does the relation need a record at all"**. The two things that it joins exist already, and each has room. F91 would go because its cause goes, not because of a way around it. It would also save two allocations for each pair of opener and library that are made today *with* memory, 208 bytes on x86_64.

*So H, with I behind it, is the strongest on paper. It is not shown, and these can still refute it:*

| What could refute H | How to see it |
| --- | --- |
| the end of each owner looks through all libraries that hand out memory: time under a lock that all share | count and time with 1, 10, 50 libraries; m68k; limit: 5 % for start and end of a program, as set before |
| a place is given to a new owner while a library still has the bit of the old one | the end has to clear all bits *before* the place is free; host test with threads and faults |
| N too small: how many owners live on a real system? | count on an idle and a busy system. I is needed whatever the number |
| a task without an owner (section 3) has no place | the place would have to belong to the task then; *open* |
| the library ends, its bits are read, and an owner enters or leaves at that moment | the order has to be shown on several CPUs, not only read |
| it changes what was shown in step 4 for the case *with* memory | all of step 4 runs again; no result carries over |

## 5. A correction of ours

The first assessment said that allocations 8, 9 and 16 of the *loading* could be made earlier, so that their failure refuses the loading "as happens today". **Under H5 that is not enough:** a loading that succeeds today with that allocation failing would be refused. Allocation 16, the reserve, goes away with H. For 8 and 9, the owner of what is handed out, the ways are to have it in the memory that the base of `stdc` needs anyway, or to show that the unchanged system refuses at the same point. *Open.*

## 6. Tests, red before any code

New cases of [`hand`](../tests/part-2/hand.c), [output](evidence/part-2/step-5-red.txt), x86_64, one CPU:

| | Asked | Step 4 as closed | Unchanged |
| --- | --- | --- | --- |
| *s3* to *s6*: ten rounds, that allocation of the opening fails, A forgets a block and ends | 0 each | **78 672 each, 787 KB after ten. Red (H3, H4)** | *does not have these allocations;* with all memory its blocks are lost |
| *s1*, *s2* | - | *s1* refused | both refused |
| *d3*, *d5*, *d6*: P is not noted and lives on; ten others forget a block each | what the ten forgot is shown; after P 0 | the ten 0 (noted, exact); **78 672 stay after P. Red (H3)** | P's block lost |
| *d9*: the same, nothing fails | after P 0 | 0. *Instrument right* | P's block **lost** |
| *q*, *z*, *j*, *v*, *y* | blocks whole; 0 after the end | *q*, *z* red | |

**To be written before code, for any way:** P and the ten all without memory (tells D from H); a task without an owner that gets one later; more owners than N; ends of holder, block and library at the same time under missing memory, on several CPUs; on the build machine the rules with faults put in, as for part 1; each opening that succeeds unchanged with *k* bytes free succeeds with ours (H5).

## 7. Beside it: the form of the memory

F91 says how long something stays, the form says how much (H9: 78 KB today for 20 000 forgotten bytes, limit 5 KB beyond them). The two are independent, and *a smaller loss is no solution of F91*. Asked of the form, from earlier decisions: [M4 and M6](retention-criteria.md), single blocks where a pool is dear ([question 5 of the design](design-part-2.md#5-where-do-the-bytes-come-from)), and room for one block to change its owner or be let go alone, with no new interface. *A pool on m68k can not let go a single block to another owner without a copy; that conflict is not resolved.* It gets its own page after this contract.

## 8. Asked of the owner

1. **The contract H1 to H9**, and above all H8: may a block, *under missing memory only*, stay for a time because of an owner who did not open that library? If no, D is out, and I has to be made exact or N has to grow.
2. **Tests and a model of H (with I) and of D on the build machine**, to compare them by section 4. No change to AROS yet.
