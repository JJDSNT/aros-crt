# Guarantees of the earlier lines: what is back, what is not, and why

2026-12-30, asked by the owner. **From evidence on record; nothing was run for it, no plan or contract changes.** It brings [section 4 of the judgement](judgement.md#4-does-it-bring-back-what-m-had-shown) up to date with [stage A5](closing-the-evolution.md).

**How to read it.** *The architecture today* is the four slices as in `experiment-1`. What only an experimental copy or branch shows is not counted as incorporated. Everything is hosted x86_64 with one CPU and mostly our own test libraries, many cases run once, unless said.

**M and J are not the same kind of evidence.** M was a prototype in AROS, and its guarantees were seen in runs. **J was a model on the build machine and never code in AROS.** It shows that the exact relation of owners and libraries is possible, not that AROS has a place for it.

## 1. Back in the architecture

| Guarantee of M | Evidence on the slices |
| --- | --- |
| a library's memory stays after the client that caused it | shown; library with one base |
| a client's file is reached through a library | shown, both forms |
| `Exit()`, `exit()`, `abort()` leave next to nothing | shown, 48 to 60 bytes; M 51 to 54 |
| **the same after a break** | T25 *b*, as on M |
| **a library's thread goes on after its client,** with the library's memory and files; the client's memory comes back meanwhile | T31 *a, a0*; one base. *With a base for each client it crashes at loading, on M too* |
| **that thread works for several clients,** when the library copies the descriptor in the client's call | T31 *c2, e2, pc* |
| **no state of an unloaded library in its successor** | S4, 25 of 25 |
| **two libraries that use each other; constructors** | T32, T33 *p* |
| **`select()` on a library's file; no common number** | S3; one base |

*Bold: "not run" or "rule only" in the judgement of 2026-12-29, seen since.* None needed M's bases for each module, its range of numbers or its exchange of bases.

## 2. Back in part

| Guarantee | There | Missing | Kind |
| --- | --- | --- | --- |
| **a library's own files** (T07) | one base. With a base for each client only in experiments: the copy *own* passes 6 of 6 kinds, 3 of 3 | the slices as they are fail all six; and *own* gives **everything** to the library, also what clients forget (27 KB for each) | **architecture:** *for whom* is not said |
| **a client can not replace a library's number** | one base | a base for each client: accepted without a word. M refused it | implementation; follows from the row above |
| **a block reaches a later client** (*h2*; H1) | with the setting "opened" | the default loses it; the setting asks for memory at the opening (H6) and does not note everybody (H8); a base for each client | **three kinds,** see 4 |
| **a library's thread uses a client's plain number** while he lives | as a copy | the bare number: refused (F129). M and unchanged AROS serve it | **architecture** for the number; implementation for a function of the program (*f*) |
| **what a client forgets comes back** (H3, H4) | the slices as they are | lost again in both attempts to repair T07 by form: *own*, and one C library for the module (46 KB a picture, 312 KB a file) | **architecture:** the same missing word |
| **the resource keeps its identity through a second library** (F135) | a client's own number or stream | a library's own stream or number is refused. *M was not tested for this* | stream: implementation, [trial running](a-stream-says-whose-it-is.md), **not counted here**. Number: architecture |

## 3. Not back, or not shown

| | State | Kind |
| --- | --- | --- |
| **nobody waits under `Forbid()`** when a library's files are closed | shown on M with one more process; nothing on the slices (F56) | **implementation** |
| **H1, H6 and H8 together** (J) | model only | see 4 |
| **a plain process finds the files of its maker** (F128); **a block made for one** (F125) | unchanged AROS has both. *No guarantee of M* | **contract;** F128 has a direction by the owner |
| a client's plain block that a library keeps (F85), or enlarges (*mgrow*) | gone with the client. *mgrow* was whole on M | **contract, decided:** accepted; the price of `realloc()` is known |
| a thread that computes can be ended (QA-107) | on no line | limit of AROS, *not accepted* |
| several CPUs; real libraries with state and threads; m68k in full; more openings refused than on unchanged AROS (H5); a client's end at the very moment a thread works for him | not run, or a first look (F116 open) | **verification only.** *M had not shown them either, but for m68k in some cases and a few real libraries* |

## 4. What really stands in the way

*[Made more exact since](h1-and-what-is-left.md#3-what-depends-on-for-whom): these are two words, and the isolation in T07 needs neither.*

**One architectural obstacle, seen in four places.** *Nobody says for whom a resource is made or a job is done.* T07 with its return of forgotten things, F129's number, new files' `umask()` and end, and new blocks of a library with a base for each client all wait for it. M did not solve it: it gave everything to the module, or copied in the client's call. **It can not be recovered from M, because M never had it.** Only the author knows. *Where it is said is a question of contract; whether an existing word such as `BeginTaskRun()` is enough has not been tried.*

**H1 is three obstacles, not one:**

| | Kind |
| --- | --- |
| which library made a block, with a base for each client | architecture, *the same as T07* |
| the bit for each pair has to exist before the opening; nobody sees all births of owners and libraries; a plain task of `exec` has no place for it; a program's record in `dos` ends before its name | architecture *for exactness only* |
| is exactness worth a mechanism that no other guarantee needs? | **contract, the owner's.** H1, H6 and H8 stay in force |

**No obstacle found in the division of duties itself.** What is missing is a fact, a decision, code or a run. *That is a judgement from what was tried, not a proof.*

## 5. What earlier mechanisms could give back

| From | Gives back | Touches the present organization? | Before it could be taken |
| --- | --- | --- | --- |
| **M: a process that may wait does the unloading** | nobody waits under `Forbid()` | **no.** ~~It changed `lddemon` only, and~~ *(Corrected 2026-12-30: the patch changes `posixc` and `stdc` too, [why it still fits](h1-and-what-is-left.md#5-what-can-be-used-again).)* And the first unloading problem with a file system that waited for itself went too | a run on the slices; about 25 KB; a library with `stdcio` and no `posixc` is not seen; one that never ends holds up later ones |
| **M: two facts it kept apart,** *a thread's own base is no reason to refuse*, and *`dos` began a program here* | F129 *f*, F130 | **no,** it puts back facts that we merged | [one rule on paper](declarations-on-paper.md#4-one-rule-tried-on-all-known-cases); **one case gets worse** (a base opened by hand, client a plain process). *"The base first, always" was tried and refuted* |
| **M: a library's files are the module's in every form** | T07, and the replaced number | in access and duration no; **in ownership yes, if taken alone** | the word *for whom*. Without it forgotten things stay |
| **The setting "who opened"** (later experiment on M; built in the slices) | *h2* for most clients | no | known to break H6 and H8. *An improvement and no fulfilment; the owner's* |
| **J** | H1, H6, H8 exactly | adds places, an order of births and a search for one guarantee | its two open conditions. **Not recommended now,** as [before](h1-on-paper.md#8-what-is-left) |

**Not to be brought back:** M's own range of numbers, its exchange of bases around a program, its list of bases, and its guess of a thread's client by who made it. *The first three are not needed for what is back; the fourth lets one fact stand for another.*

## 6. In short

- **Most of M is back:** nine rows, six of them seen only since the judgement.
- **What is not back is mostly one missing word,** and that word was missing in M too.
- **Two things can come back from M without harm to the organization, by reading:** unloading without waiting, and the two merged facts. *Neither was run on the slices.*
- **J answers whether, not where or whether it is worth it.**

**Against this page:** many rows rest on one run each. "By reading" was wrong several times in this project. And our own test libraries say little about the real ones.
