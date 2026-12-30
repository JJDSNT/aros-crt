# H1, model J, and what is left of A5

2026-12-30, questions of the owner after the [guarantees recovered](guarantees-recovered.md). **Reading and evidence on record; nothing was run, no mechanism, contract or plan changes.** *Read* means: in the source of `slice-4`.

## In short

1. **Nothing intrinsic keeps H1, H6 and H8 apart,** by all we know. The information needed is known, and so is one way to keep it.
2. **J's two open conditions are both about the *record* of an owner:** a place from birth for every one, and a record that lasts as long as its name. *The names are there; the library's side has an answer, by reading.*
3. **Most of what is left does not need H1 solved.** ~~It needs one sentence from the owner: *does H1 also cover a block that a library made for one client only?*~~ *(It does, [by the contract in force](what-is-forgotten-and-h1.md).)*
4. **Three statements of ours were wrong** (section 6).

## 1. H1 and J

### The two open conditions

| | Condition | Why | Today |
| --- | --- | --- | --- |
| **C1** | **every possible owner has a place from birth,** also a task that never opens anything | the younger brings the bit. Whoever gets his place only at his first opening would need room just then: against H6 | a *name* is given when first asked for, without memory. No room comes with it |
| **C2** | **both records lie in allocations that are made anyway, and last as long as what they describe** | else a birth can be refused anew (H5), or the bit goes before the right | **library: yes, by reading,** if `lddemon`'s entry for the loading stays. **Owner: no,** see below |

A third one, time under one lock, was open in the first form of J and [is met in the model](step-5-investigation.md#5-several-at-the-same-time-and-h7) since: 16 entries at most.

### Births and ends of owners: what can be seen

| Owner | Birth | End | Record |
| --- | --- | --- | --- |
| **program,** `RunCommand()` | `dos` gives the name, *tells nobody* | told, once | in the frame of `dos`. **Goes before the name if threads go on** |
| **plain process** | told as a task, by AROS as it is | told, once | the same |
| **plain task of `exec`** | **told, by AROS as it is** (`TNA_ADDED`), to whoever has asked | told (`TNA_REMOVED`) | **none** |
| **thread** | works in its maker's name: no owner of its own | `dos` or `task.resource` tells `libpthread` | the program's |
| **child of `vfork()`** | known to `posixc` only | known to `posixc` and `stdc` only | theirs |
| **68k program in the emulation** | as a program: it gets a name | told | **none** |
| **loaded library** | known to `lddemon`, *tells nobody* | told | the entry of the loading, *freed today* |

**What is really not observable:**

- **the last use of a name.** When a program has returned and threads go on, its end is told at the return. That the last thread has gone is known to `libpthread`, for its own threads. *H1 says "until nobody works in that name any more", and no part of the system says that.*
- **a task that stops for ever without being removed,** after a crash. *It is not over, by contract too.*

**All else is seen by somebody.** For tasks the difficulty is not to see the birth, but to have room: `TNA_ADDED` comes before `exec` has made its record, and a listener can not add to it. So C1 for plain tasks needs `exec`'s own record to carry the place. *That is outside the CRT.*

### What has become easier

| | Before | Now |
| --- | --- | --- |
| identity of an owner | an object with an allocation, F93 | **a number, no memory, can not fail** |
| who opened | noted at the opening | **told by `lddemon` each time** (`TNA_OPENED`) |
| ends | hooks of the CRT | told by `dos`, by `lddemon`, by `task.resource` |
| plain processes | "no record" | have one |
| which library made a block, with a base for each client | not known | **known in two experiments,** where the module has one C library. *Not in the slices* |
| pool of `stdc` for each library, H9 | open | [met since](form-of-the-memory.md) |

**Not easier:** plain tasks, a name that outlives its record, several CPUs, and what a program pays that opens nothing (215 microseconds in the model on an emulated m68k).

### What can be used of M and J

- **M:** nothing for the exact relation. Its note of who opened asks for memory, as the setting in the slices does. *The form of its memory is in the slices already.*
- **J:** the rule *the younger carries the bit*; the three questions that make a place safe to use again; the order of unloading; and **the model with its faults as a test** for any other way. *Its code is a model and is not to be copied into AROS.*

### Is there an intrinsic obstacle?

**None that we know,** by information: one bit for each pair is enough, and it can be there before the opening. What is intrinsic is the price: **one bit for each pair, brought by births.** No way around it exists; this is shown for the general case.

Two limits, neither of them an obstacle to the three guarantees: H5 *by the byte* can not be had with them, and the owner chose *by the point*. And that all this holds in AROS is **not shown**: J has never run there.

## 2. What kind of complexity is J?

The owner is right, and it corrects us: [we had counted against J](h1-on-paper.md#7-in-the-light-of-the-purpose) that no other guarantee asks for it. **That is no argument.** A legitimate guarantee may need a duty of its own.

| Part | Kind |
| --- | --- |
| one bit for each pair; room before the opening; births and ends have to count | **inherent** in H1 with H6 and H8 |
| a record that goes before its name; births that are known and not told | **distribution of duties.** *It is ours: we introduced the names. It would be a fault without J too* |
| additional allocations at births (F93) | **implementation,** ours; [independent of J](step-5-investigation.md#6-f91-and-f93-three-problems) |
| places, order of births, search, batches | **circumstance:** the one way we found. The bound asks for the bits and not for this |

**So J is mostly inherent complexity in one possible form.** It is no compensation.

**Would it harm the organization?** *As far as can be read, no: it adds a duty.* It knows names and openings, neither blocks nor files, so it is no common account of resources. The duty *who may still hold something from this library* lies near `lddemon`, who sees loading, opening and unloading.

**It would harm it if** a rule about memory of the CRT went into `exec` or `dos`; if `exec` were changed only to suit us ([principle 16](limits-of-aros.md)); or if births that nobody told were guessed.

**What remains against adopting it now** is therefore only: C1 and C2 are open; the price for programs that open nothing; and no evidence in AROS. *Whether the guarantee for everybody who opened is needed is a question of its own, and is [not answered by its cost](memory-after-a-library.md#4-g3-what-is-left-to-decide).*

## 3. What depends on "for whom"?

*Two words were taken for one in the last evaluation:* **for whom a resource is made,** and **for whom a thread works in this job.** The second can be said already (`BeginTaskRun()` in the slices), or avoided by a copy made in the client's call.

| Depends on *for whom it is made* | Does not |
| --- | --- |
| what a client forgets comes back **while the library stays**, once files and memory are the module's | **a library's own files are kept and isolated,** in every form: shown in the experiment *own* without the word |
| `umask()` and end of a file that a library makes for a client | a client can not replace a library's number |
| which blocks of such a library follow H1, *if* the answer to section 4 is that H1 does not cover all | results and places (`gmtime()`, `strtok()`, `getenv()`) |
| | a stream handed on (F135) |
| | a thread that calls a function of the program (F129 *f*), F130 |
| | unloading without waiting |
| | H1 for libraries with one base |
| | F125, F128: they need a decision |

**So the word stands before one guarantee, the return of what was forgotten,** and not before T07 as a whole.

## 4. Is there a circle?

> **Wrong, corrected the same day:** there is none. The first sentence below was an experimental rule of ours and no contract; [the approved texts agree](what-is-forgotten-and-h1.md). What was forgotten comes back when no holder of H1 is left. *The text stays as it was given to the owner.*

**One, and it lies in the contract, not in the code.**

- The return of forgotten things says: *what was made for A goes with A.*
- H1 says: *a block of a library stays for everybody who opened it.*
- If A hands such a block to B, who has the library open, and ends, the two [ask for opposite things](for-whom-a-resource-is-made.md#7-where-it-meets-h1).

Today the form of the library hides this: one base follows H1, a base for each client does not. **Whoever repairs the form has to answer it.** So the word can not be finished without knowing what H1 covers, and what H1 covers can not be said without the distinction that the word makes.

**It opens with a sentence and no mechanism.** The owner has said that *for whom* does not by itself decide how long a thing lives. What is left to say is which of the two goes first in this one case.

*No other circle was found.* The rest runs one way: records of owners before J; one C library for a module before the word is of use; results and places before a real library can share its C library.

## 5. What can be used again

| From | What | As it is? |
| --- | --- | --- |
| **M, last form** | a process that may wait does the unloading | **the idea and its tests; the code in part.** `lddemon`'s share is separate. *It also asks `posixc` whether a module has files, through M's lists; the slices would answer from their own table* |
| **M** | one C library and one memory for all copies of a library's base | the idea, *without M's list.* Shown in our test library |
| **M** | *a thread's own base is no reason to refuse*; *`dos` began a program here* | two facts to keep apart. [Rule on paper](declarations-on-paper.md#4-one-rule-tried-on-all-known-cases), one case worse |
| **J** | rule, faults, referee | as model and test |
| **AROS** | `TNA_ADDED`, `TNA_REMOVED` | as they are |

## 6. Corrections to what we said

| Said | Right |
| --- | --- |
| unloading without waiting "changed `lddemon` only" ([judgement](judgement.md#4-does-it-bring-back-what-m-had-shown), [recovered](guarantees-recovered.md#5-what-earlier-mechanisms-could-give-back)) | **the patch changes `posixc` and `stdc` too.** It is still independent of the word and of H1, *but it is no transfer of one file* |
| "somebody has to see all births of both kinds, which nobody does today" ([H1 on paper](h1-on-paper.md#5-can-h1-h6-and-h8-be-had-together)) | tasks are announced by AROS as it is. *Room is missing, not sight* |
| one missing word stands before T07, F129, new files and new blocks | two words; and T07's isolation needs neither |

## 7. What is left of A5, and in which order

[A5 is done](closing-the-evolution.md#4-steps-proposed) when each guarantee is *shown*, *shown to need another fact*, or *a question to the owner with its consequences*. It does not ask for finished code.

> *Corrected the same day:* row 3 is [answered by the contracts](what-is-forgotten-and-h1.md#6-what-this-changes-in-the-order-for-a5); the return in row 4 needs row 6 first, own files do not.

| | Gap | Difficulty | Why here |
| --- | --- | --- | --- |
| **1** | the stream, F135 | small, *under way* | adds nothing, uses what is there |
| **2** | results and places of a module's work for one program | **medium.** One mechanism whose simplicity is still to be shown | without it no real library can share its C library: wrong times with `z1` and `png` |
| **3** | the sentence of section 4 | **no code; a decision** | it opens the circle. *Everything about lifetime rests on it* |
| **4** | the word, with T07 whole: own files kept **and** forgotten ones back, in both forms | **the largest of A5.** Known to be needed, not known where it is said | needs 2 for real libraries and 3 for its meaning |
| **5** | the two merged facts, F129 *f*, F130 | small to medium | touches the same look-up as 4; before it, it would be done twice |
| **6** | H1: C1 and C2 on paper | medium on paper | needs 3, to know which blocks it is about. *Building it is no condition of A5* |

**Independent, at any time:** unloading without waiting; no fact is missing, so it belongs to consolidation. **Later:** several CPUs, m68k, real libraries.

**How far is it?** *A judgement.* Of the six, one is under way, one is a decision, two are small or on paper. **The real uncertainty lies in 2 and 4.** If 2 needs a second mechanism, or 4 a rule for each library, the division of duties is to be looked at again, and this order falls.

## 8. Are the obstacles architectural?

| | |
| --- | --- |
| **architectural, not solved** | **one:** where a library says for whom it makes something |
| **architectural, a way is known** | the relation for H1: room for plain tasks, a record as long as the name |
| **contract** | ~~the sentence of section 4;~~ F125, F128; whether everybody who opened has to keep |
| **implementation, a way was run** | T07's isolation, unloading |
| **implementation, a way on paper** | F129 *f*, F130, results and places |

**For most of it we know enough. For the word we know what it must say, and not yet who offers the place to say it.**
