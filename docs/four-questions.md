# Four questions to our derivation

2026-12-28, asked by the owner about [Starting again from the invariants](from-the-invariants.md). H1 to H9 are untouched, nothing is implemented, nothing chosen. Marks: **F** fact with source; *model* ([output](evidence/part-2/step-5-ends.txt)); **H** hypothesis; *open*.

## In short: what was wrong

| We had written | Now |
| --- | --- |
| "we fused the two ends of a library, then invented `TOK_HELD`" | **Half wrong.** Part 1 has two ends already. The *third* one was missing |
| "two books of the same fact" | **Refuted.** Two facts, seen at the same moment |
| "no way at all satisfies H9 for every number of owners", so it needs a number | **True only in the letter. The conclusion is withdrawn** |
| I1 to I8 are what every ownership needs | **None holds as it was worded.** Four are narrowed, four refuted |

## 1. Phases of one entity, and `TOK_HELD`

**A library has three ends, not two:**

| | Meaning | What may go | In part 1 |
| --- | --- | --- | --- |
| **E1** | it acts no more | nothing yet; others are told | `OCP_END` (**F**) |
| **E2** | nobody works in its name any more | its **code**, what it had opened | `OCP_GONE`, `OCP_FREE` (**F**) |
| **E3** | nobody can need what it handed out | the **memory** | *nothing; hence `TOK_HELD`* |

*They are phases of one entity:* always in this order, and each only once. **So `TOK_HELD` does not follow from the problem. It follows from a core that counts one kind of holding,** where two exist: *working in its name* and *having got something from it*.

**Can it go without losing a guarantee?** One record for each library with **two counts** was played against the core of part 1, compiled as it is, with `TOK_HELD` and the two records of `lddemon`. 80 000 random lives, 9.7 million comparisons:

| Guarantee | |
| --- | --- |
| blocks whole while a holder lives; back after the last | the same at every step |
| code goes without waiting for the memory | the same at every step |
| the last `free()` gives the accounts back too | the same; in 0.4 % of the steps the *present* form keeps them **longer**: a holder has ended, a thread of it goes on. *Every one of these cases has that cause* |
| libraries that open each other | nothing left |
| a drop never brings E1; E3 never waits | by construction: E1 comes at unloading only |

**In the model, yes.** Three simpler ways were tried, *and none does:*

| | What goes wrong |
| --- | --- |
| hold the library's owner as it is, without `TOK_HELD` | code stays too long at 25 % of the steps; two libraries that open each other never go. **So `TOK_HELD` was no whim: that core needed it** |
| only *two* ends, code and memory together | code late at 12 %, and memory that never comes back |
| a holder lets go only at its own E3 | 2138 memories never back: circles. **It has to let go at its E2** |

> *Corrected: the present form does not work as this paragraph says. [What was really found](rights-and-their-ends.md#1-closing-and-opening-again): two faults of ours, F98 and F99. S1 to S3 of section 4 are narrowed there, too.*

**Where the two are not the same.** A library that closes the C runtime *while it stays loaded*, and opens it again. `TOK_HELD` lets the first memory go when *its* holders have ended; one record keeps it until unloading. H3 speaks of unloading, which fits the second. H1 names *every* opener, also one who came after the first memory was closed; the present form does not count him for it. *Open: whether a library does that at all, and whether blocks are valid after closing the runtime.*

**What it would save:** a kind of owner with three special rules, a second owner for each library, a context begun only to get it. **What it would not:** the pairs. That problem is the same. *Not shown:* threads, missing memory, `Forbid()`, AROS.

## 2. `tcx_Openings` and the holders

| | `tcx_Openings` | Holders |
| --- | --- | --- |
| **What it says** | *a debt:* this must still be **closed** | *a claim:* he may still **have** something |
| Whose | the **context** of a starting program | the **owner**, threads included |
| Which libraries | all | those that hand out memory |
| How often | counted, with the place of the call | once |
| Closing the library | takes it off | **changes nothing** (H1) |
| Written | until the C runtime runs | the whole life |
| Settled | *before* E1, by dos | at E2 |
| If it is missing | a base stays open | memory lost, or never back |

*Model,* all 191 718 histories of up to 7 events: **13 states of the openings are the same for a holder and for one who is none;** "is a holder" goes with 202 different states of the openings. **Neither can be had from the other.**

So a common record would hold *both* sets of fields, for the longer of the two lives. It saves a place, not knowledge. **What is common is the moment:** both are learned in `OpenLibrary()`. *Whether one entry with two parts is simpler stays open.*

**Found on the way, F97, ours:** without memory an opening of the startup code is not noted, and after `Exit()` its base stays open. The code says so in a comment; the ledger of F72 does not. *By reading.*

## 3. What the bound says, and what H9 says

**The bound is about the whole system:** what is remembered *somewhere* must tell all possible sets of holders apart. H9 is about what one unloaded library **keeps**. Between them lies a question that we skipped: *where* the information is.

| Case | Kept by the library | |
| --- | --- | --- |
| 1000 openers **younger** than the library | **56 bytes** (entries), **84** (J), as for one | *model.* They carry the pairs, and their room is there anyway |
| openers **older** than the library | 40 bytes each (entries), one bit (J) | here our 127 came from |

**Does the impossibility reach H9?** H9 is measured over many rounds, for each unloaded library (**F**, M4). Let *m* owners live on, *k* libraries be kept, and *s* bits for each owner be free in memory that exists anyway. Then the *k* libraries together need at least *km* - *sm* bits. **So yes, in the letter,** if all of this holds at once:

- more than **40 960 owners alive** that could all have opened them;
- the holders are an arbitrary half of them. *Three holders among 1000 are told by 28 bits, not 1000;*
- it is repeated until *s* is used up.

A run has a stack of at least 40 KB: that is some **1.6 GB of stacks**. **For one library, or a few, there is no impossibility.** *Withdrawn: "No system in our scope meets this limit. H9 does not have to be reworded for it." Modules have no stack of their own, on m68k it is 16 KB, and a cost is no bound ([evaluations](evaluation-1.md#3-claims-of-ours-that-fall-or-shrink)).*

**But the forms we studied are worse off than we said.** M4 words the 5 KB as *"one page for a pool, and what describes it"*. The page takes 4096. If some 900 bytes remain for the relation:

| | Limit |
| --- | --- |
| J | 6560 **older owners alive** |
| entries of 40 bytes | **21 older owners who opened it** (room at the opening) or were alive (room at birth), *not 127* |
| bound | 7200 |

*A way not looked at before:* once a library is unloaded, its set of holders **can only shrink**. So it can be written shorter, in its own place, without an allocation. With one number of 8 bytes for each holder, 107 fit. *Calculated, not modelled.*

## 4. I1 to I8, attacked

Against files, locks, signals, messages, devices, windows, sockets. Sources: AROS's own texts, unless said otherwise.

| | Counterexample | Verdict |
| --- | --- | --- |
| **I1** parties can be told apart | `lib_OpenCnt` works without knowing anybody, *as long as each closes.* A public port found **by name**: a successor is meant to be taken for the former one | **narrowed:** needed where somebody *else* has to act on an end |
| **I2** each thing has a responsible party | `AllocMem()` with no owner; a patch by `SetFunction()`; a resident driver: *meant* to stay, and nobody has to answer | **narrowed:** whoever wants something **back** must know from whom |
| **I3** two ends | a signal bit has one. Our library has **three.** A TCP connection goes on after its program has closed it | **refuted as a number.** What stays: *different claims end at different times* |
| **I4** nothing goes while a legitimate holder has it | a disk is taken out: `ERROR_NO_DISK`. `dnssd` answers `STALE` | **narrowed to raw addresses.** Behind a handle, a thing may go, *if the holder is told and does not crash* |
| **I5** a survivor notices, once | a lease ends by time, and nobody has to notice: the second way of `dnssd`. An end that may be done twice need not be done once | **narrowed:** needed where the end is an event |
| **I6** an end needs nothing that can be missing, and can not be refused | `CloseScreen()` returns FALSE while windows are open. A device: *"You still have to do a `WaitIO()`"*. `Close()`: *"the final write may fail"* | **refuted** |
| **I7** no accumulation, as it follows from I2 and I5 | a Shell answers for everything and lives on: both hold, and it grows | **refuted as a consequence.** A requirement of its own |
| **I8** what acts outside is settled at the first end | unsent data of a socket. A lock left by `Exit()`: documented | **refuted as general.** Right for exclusive things that others wait for |

**I6 and I8 contradict each other.** Writing out what is buffered *is* settling at the first end, and it waits, needs memory and can fail. `Close()` shows the way out in one sentence: *"may return an error. The file is closed in any case."*

> **What survives, as hypotheses, to be attacked in turn:**
>
> - **S1** *Withdrawal can not fail; completion can.* At its end a thing can no longer be used by the ended one, whatever happens. The rest may wait and may fail, and then says so.
> - **S2** *Whoever reaches a thing gets it whole, or an answer that it is gone.* With a raw address only the first is possible. **That is why memory is the hard case, and why the CRT needs holders where services do not.**
> - **S3** *Whoever is to act on somebody's end has to know who it is, and has to learn of it:* by an event, or by time.
> - **S4** *Claims of different kinds are counted apart.* That is section 1: working for a library, and having got something from it. *And section 2: a debt and a claim.*

*S4 was found twice, in different places, on the same day. That is a hint, no proof.* **S1 is new for us:** `OCP_END` with `OCF_MAYWAIT` allows waiting, but nothing reports a failure. *To be looked at in part 3, with files.*

## 5. What follows for the next steps

1. **Ends, on paper, as before, but by claims and not by a fixed number:** for run, module, task, thread: which claims are there, what may go when each has ended, who learns of it.
2. **One record with two counts** for a library: worth a second model, with threads, missing memory and removal by others. *No decision against `TOK_HELD`.*
3. ~~One book of openings.~~ **Dropped as a goal.** Instead: can the *moment* be shared?
4. **The premise of J:** do classic libraries refuse to open without memory? *Unchanged.*
5. Form of the relation last. The remark on shrinking sets belongs there.
