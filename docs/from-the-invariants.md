# Starting again from the invariants

2026-12-28, by the owner's wish: *invariants, not oracles; neither AROS, nor its history, nor our own work. Do not justify the way we came.* **Reading and models. No code in AROS, no alternative chosen, the approved contracts unchanged.** Marks: **F** fact with source; *model*; **H** hypothesis; *open*.

> **Questioned and corrected the same day: [four questions](four-questions.md).** Points 1, 4, 5 and 6 below do not stand as written: I1 to I8 are narrowed or refuted, there are two facts and not two books of one, a library has three ends, and H9 needs no rewording.

## In short

1. **What every kind of ownership needs is little:** parties told apart, two ends, notice to a survivor, nothing needed at the end that can be missing. Only four of H1 to H9 are of that kind.
2. **What makes our problem hard belongs to the C runtime:** `malloc()` does not say for whom. Services such as `dnssd` do not have that difficulty. *They are no evidence for our mechanism.*
3. **Nearly all of J follows from one premise: an opening may not bring memory of its own.** Without it J disappears, not only its bits.
4. **We keep two books of the same fact**, who opened what, and one of them silently loses entries.
5. **We fused the two ends of a library, and then invented a second owner to part them** (`TOK_HELD`).
6. **H8 and H9 can not both hold without limit.** Not a fault of J: of the contract.
7. So the order of steps changes: *first the ends and the one book, on paper; the form of J last, if it is needed at all.*

## 1. What is intrinsic, and what is the C runtime's?

| | Why it is needed, without any implementation | Ours |
| --- | --- | --- |
| **I1** a party can be told from every other, also from a later one at the same address | else the next inherits | - |
| **I2** each thing has a responsible party, *or a named set of them* | else freed twice, or never | - |
| **I3** two ends: **it acts no more**, and **nobody needs what it had** | code can go while its results are in use | - |
| **I4** nothing goes while a legitimate holder has it | use after free | H2 |
| **I5** the end is noticed by somebody who survives it, and takes effect once | who has crashed cannot clean up | H7 |
| **I6** an end needs nothing that can be missing: memory, a wait, the ended one's help | an end can not be refused | H6, H7 |
| **I7** repetition does not accumulate *what nobody has a right to* | follows from I2 and I5 | [H4](h4-corrected.md) |
| **I8** what acts outside is settled at the first end | locks, output | - |

The other five are legitimate, and of another kind:

| | Kind |
| --- | --- |
| **H1** the holders are all who *opened* the library | **C runtime.** A substitute for what `malloc()` does not tell. *Whoever names his client does not need it* |
| **H3** what was forgotten comes back | **choice** for this domain. Classic AmigaOS leaves what a program forgot |
| **H8** exact also without memory | **choice.** I4 alone would allow "too late" |
| **H9** at most 5 KB | **quality** of an implementation |
| **H5** no new refusal | **compatibility.** It protects programs, not ownership |

*They stay approved.* The difference matters for one question only: **a shared mechanism may contain I1 to I8, and has no business with H1.** That corrects [our earlier page](who-is-responsible.md), which would have given the relation of holders to the shared account.

## 2. Self-criticism: `dnssd`

*It was written in this project's circle, by its owner. It is not an independent witness, and we counted it as one.*

| What we said | What the source says |
| --- | --- |
| it needs the end of the **run**, so it speaks for a shared account | **Refuted.** Its own contract names the **task**: *"Opens a session of the calling task"*, *"Only the task that opened the session closes it"*. The end of the task is what it promised |
| it needs an infrastructure | **Not shown.** It has a second way without one, a look at intervals by task number, *"as recovery"*. With it, the hook only makes things faster |
| the hook solves it | **Half.** Server side comes back. What the library allocated *for the client*, session, message and port, stays: nobody frees it when the task is removed (*read*) |

**What it really shows about our decisions:**

- *The mechanism shaped the contract.* Ends of tasks could be observed, so sessions were given to tasks. For a program run from a Shell that means: a forgotten session stays until the Shell ends. There are 16 places **for the whole system**. *By reading: sixteen such programs, and nobody gets a session. Not run.*
- **The same happened in the CRT:** `pr_ReturnAddr` could be compared, so it became "the program".
- *It did one thing better than M:* the client is **named** in each request, and a number tells it from a later one. No guess, no set, no pairs.

**The others.** `security`, `v3d` with `vc4`, and `audio_esys` have authors independent of us. The first two name their client and need the *event* only. **What is common to them is I5, not our owners, contexts or holders.** The earlier "three of four alike" is withdrawn as evidence for a shared account.

## 3. Natural duties, and compensations

| Piece | Natural to | Is it a compensation? |
| --- | --- | --- |
| *current party* of a task | whoever starts something in it: dos, `lddemon` | no |
| comparing `pr_ReturnAddr` in the CRT | - | **yes,** for dos not saying it |
| hooks in front of exec's `RemTask()` | - | **yes,** for exec not telling |
| noting openings in `lddemon`, for `Exit()` (`tcx_Openings`) | the loader sees them | no. *But without memory an opening is not noted, and nobody hears of it* |
| **noting holders in `lddemon`, too**: a second book, 149 lines, asking for the library **by name** | - | **yes, ours:** for the CRT not knowing its clients |
| **`TOK_HELD`** | - | **yes, ours,** see below |
| the C library *beginning a context* to get an owner | - | **yes, ours,** for want of a way to make one |
| late pool, room at births | - | **yes,** for allocations that we added |

**`TOK_HELD`.** By I3 a library has two ends: unloaded, and its results no longer needed. In part 1 `TOK_MODULE` got *one* end, at unloading. Step 4 needed the other one, and since "a drop never ends an owner" was a rule, it made a **second party** that ends by drops. **H:** if the module's party had had both ends from the beginning, the holders would hold *it*. *Against:* the rule had a reason, clients that may wait. Such work belongs to the first end; nothing of the second needs to wait. *Not modelled.*

## 4. J: inherent, or from a premise?

| Complexity | Comes from | Inherent? |
| --- | --- | --- |
| a *set* of holders | `malloc()` does not say for whom | **yes,** in this domain |
| an exact relation of pairs | H1, H3, H8 | **yes,** given these |
| **room before the opening** | *"an opening may not need memory"* | **no: a premise** |
| room at the birth of *every* owner and task | follows from that | no |
| size depends on how many others live; try again | same | no |
| places, their use again, lists in order, walks | bits instead of entries | no, [shown](plain-entries.md) |
| an owner for tasks that never open anything | same premise | no |

### Without the premise

[`entry.h`](../tests/part-2/host/entry.h): each opening brings one entry of 40 bytes. If there is no memory, **the opening is refused.**

| *Model, x86_64* | J, third form | Plain, room at birth | **Entry at the opening** |
| --- | --- | --- | --- |
| statements | 180 | 104 | **86** |
| rules to keep | 9 | 5 | **3** |
| nothing opened: 1000 owners, 200 libraries | 125 600 bytes | 8.1 million | **only the fixed records: 48 000** |
| owner with 0, 3, 9 openings | 40, 79, 172 ns | 37, 70, 155 | 16, 81, 255 |
| new allocation at a birth, for the relation | room in the record | the same | **none** |
| exact against the referee | yes | yes | **yes,** also with 10, 30 and 100 % of openings refused: 7.7 million orders, 8 threads |
| 5 KB for a kept library passed at | some 40 000 owners **alive** | 127 **alive** | 128 that **really opened** it |
| **an opening without memory** | **succeeds** | **succeeds** | **refused** |

**The last line is the whole price, and it decides.** *Two of our own findings pull apart:*

- **Against the entry.** Kickstart 2.0 and 3.1 open again without any allocation (*shown*, three libraries). H5 forbids a new refusal. **Under the approved contract this form is not admissible.**
- **Today's AROS refuses there already** (F90, *shown*, seven libraries). By the point, a larger allocation at the same place would be no new refusal. *Two flaws:* two tasks that open the same library at the same moment share one entry, and the second has no allocation today. And whoever repairs F90 would make the refusal ours.
- *Open:* the three libraries tried hand out nothing from a C runtime. **Any library may refuse in its own `Open` code; that is classic.** Whether classic libraries that do work there refuse without memory was not measured.

*We do not ask to relax H5.* We had put this aside in one line, "ties us to a defect". **It deserved more: it is the premise on which everything that is hard about J stands.**

### A place that we had not considered

**H:** the *library's own* open code could keep the book of its clients. It is generated by `genmodule`, runs in the opener's task, and the C runtime inside is the only one who needs it. `lddemon` would not have to ask by name. *For it:* I2, the one who hands out knows to whom he opened. *Against:* libraries not linked again would not take part; the refusal is the same; how it is told of an opener's end needs I5. **Named, not judged.**

## 5. H8 and H9

An exact relation takes at least one bit for each possible holder ([bound](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown)). 5 KB are 40 960 bits. **So no way at all satisfies H9 for every number of owners.** J comes near the limit, entries do not. *In practice 40 000 owners do not occur; 127 on a busy desktop might.* H9 should therefore say for how many owners it holds. **That is the owner's to word. Nothing is changed.**

## 6. What would we build, if none of it existed?

*Derived from I1 to I8 and the contracts. A sketch to compare with, not a proposal.*

| Notion | Rule |
| --- | --- |
| **party** | a run, a module, or a task that is neither. Has **two ends**. Others can hold it between them |
| **current party** | a word for each task. Who starts something sets it, *with room that he has himself*, and puts it back. **No allocation** |
| **fact** | written down **once**, by whoever sees it happen |
| **notice** | whoever keeps something for a party is told of each of its two ends. Dos, `lddemon` and exec are the ones who tell, each of what it alone knows |
| *C runtime* | a heap that belongs to a party; for a library, to it *and those who opened it* |

**What would be missing in it:** `TOK_HELD`, the second book, a context made to get an owner, a record for every task from birth. **What stays open in it, and is the real problem:** the fact "opened", when there is no memory to write it down. *There, and only there, something like J is an answer.*

*What of part 1 the sketch confirms:* context and owner as two things; dos says when a run begins; libraries as parties; notice in an order. *So it is not a reason to begin anew.* **What it puts in doubt:** one end for modules, two books, `task.resource` as the place, allocations at each start.

*Bias:* we drew it knowing part 1. A sketch by somebody who does not know it would be worth more.

## 7. The next steps, in a new order

| | Before | Now |
| --- | --- | --- |
| **1** | events of the end of a task and of a run | **the two ends of each kind of party**, and who tells. Paper, against I1 to I8; includes removal by others and SMP |
| **2** | where the account stands | **one book of openings:** by `lddemon`, by the library itself, or with room at birth. Can one book serve both `Exit()` and the holders? |
| **3** | does each owner need a record from birth? | **measure the premise:** do classic libraries that work in their `Open` refuse without memory? Which of ours do? *A test on Kickstart, and reading* |
| **4** | H5 with handlers that judge by size | *stays*, only for runs, after 1 |
| **5** | - | **only then** the form of the relation: J, plain entries, or none of them |

**Stopped until then:** tuning of J and of plain entries, sizes in `IntETask`, room beside the stack. **Goes on in any case, whatever is chosen:** late pool (problem *b*), F95 and F96 as defects of ours. *Red tests for F91 stay valid: they ask for results, not for a way.*

## 8. Refuted, and open

**Refuted:** `dnssd` as evidence for a shared account; three outside users needing what the CRT needs; the relation of holders as a duty of shared infrastructure; J's complexity as inherent; H8 with H9 for any number.

**Open:** whether a module's one party can have both ends without weakening part 1's rules; the library as keeper of its own book; what classic libraries do; whether H9 gets a number; where the notion of a party lives, exec or beside it. *I1 to I8 were drawn by us from our cases. To be tried on files, locks and signals, where part 3 will need them.*
