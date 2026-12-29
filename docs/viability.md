# Can our CRT be built on the present approach?

2026-12-29, asked for by the owner. **An evaluation of viability; no qualification, no choice.** M.2, the layer of ownership (parts 1 and 2) and the present investigation stand [side by side](contract-decisions.md#2026-12-29-three-lines-side-by-side-no-guarantee-dropped-for-the-sake-of-one). H1 to H9 are in force as approved. Marks: **run** (hosted x86_64, one CPU), *model*, **read**, **H** hypothesis.

*The present approach in a sentence:* each component says the fact that it alone knows, at the moment when it is true; each service keeps its own policy; there is no common account of who owns what.

## In short

1. **Viable, as far as one CPU can show:** G1, G2 and H3 to H9 hold in what was run. H2 holds for them, but for F99. *That is evidence for building on it, and no proof that it is the best of the three.*
2. **H1 as approved is not met: G3 is missing.** It could be carried, by reading and a model; nothing of that is built. *If G3 is owed, this approach is incomplete today.*
3. **No obstacle was found that is intrinsic to the approach.** The open points are G3, F99, and what several CPUs do.
4. **The classic architecture stands:** no public interface changed, no program has to say anything new, no unloading is refused for the sake of our accounts.
5. **It leans on M.2 already:** the form of the memory is M.2's. *So the three are less separate than their names.*

## 1. The contract

| | State | Ground |
| --- | --- | --- |
| **H1** G1, while open | **met** | **run** |
| G2, afterwards for who had loaded it | **met,** also when a thread loaded it | **run**, [L1, L6](memory-after-a-library.md) |
| G3, afterwards for everybody who opened it | **not met,** as in unchanged AROS | **run** |
| **H2** safety | met within G1 and G2, *but for a library that opens its C library in a client's call* (F99) | **run**; F99 has no answer for silent source in any of our lines |
| **H3** all comes back | met | **run**, to the byte in most cases |
| **H4** growth | met, as corrected | **run** |
| **H5** no new refusal | met by the point: start and loading | **run**, [form of the memory](form-of-the-memory.md); two libraries, one failure at a time |
| **H6** nothing asked for at an opening or an end | met | **run**, **read** |
| **H7** an end comes once, on any CPU | *one CPU only.* The passing on takes a semaphore | several CPUs **not run**; F105 is a condition there |
| **H8** possession does not depend on memory | met for G1 and G2: the holder is one number, noted without memory | **run** |
| **H9** at most 5 KB | met, 1.4 to 1.5 KB for each library | **run**. *Not bounded for each block* |

## 2. Duties and borders

| Component | Says or keeps | Does not have to know |
| --- | --- | --- |
| **exec** | nothing new. *It already keeps to "stopped on every CPU"*, but for F105 | the CRT, programs, blocks |
| **`dos`** | this program begins, ends, was left; it keeps code as long as somebody is in it | what a library is, what the program had opened |
| **`lddemon`** | this module is set up now, and for whom; its code goes now | that there is C memory |
| **`task.resource`** | the word that names for whom a task works; the news of an end | what is done with it |
| **startup code** | what it has itself opened | - |
| **`libpthread`** | this thread works for that program | - |
| **`stdc`** | every block: whose, how many, to whom they pass, in what form | how a module is unloaded |

*What was wrongly placed and is no more:* return addresses as a program's identity; knowledge about C memory in the loader; the closing of a program's libraries in `dos`.

## 3. What it costs, and what it can not do

- Speed of `malloc()` in a library, 24 % slower. Programs keep their pool.
- Nothing knows *all* that a program holds. **After a crash or `RemTask()` only what was put on record comes back** ([shown](record-and-recovery.md#6-tried-a-program-that-was-removed)). The layer of ownership could give more; whether more is *allowed* is open: that a program agrees does not settle the right of a third who has the thing.
- It rests on many places that each keep a small rule. *Nobody sees at one place that all do.* The layer of ownership has one core that was tested against a model in 1.1 million steps. **That is a real advantage of the layer, and we have nothing equal here.**
- Records on stacks: right only if a task that is removed has stopped (F95, F105).

## 4. Could this approach carry G3?

**Nothing here is built.** What is known, from [the bound](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown) and *model* J:

- **The fact** "this one has opened that library" belongs to `lddemon`, which does the opening. **The policy** stays in `stdc`, which would ask at each end whether somebody is left. *That keeps the borders of section 2.*
- **The room,** one bit for each pair, has to be there before the opening (H5, H6, H8). In model J births and loadings bring it. Allocations that exist already could grow: the stack that `RunCommand()` takes for a program, and `lddemon`'s node for a library. **H.** The model needs no owner object, only a record for each run; that record exists now, in the frame of `dos`.
- **Against it, or open:** tasks that `dos` did not start have no such record; a record on a stack has F95's weakness; a library's memory may be made after somebody opened it, so the relation can not lie in that memory; the end of a run has to walk its bits under `Forbid()`, and on several CPUs under a lock.

So the approach does not *exclude* G3. **It would then have a relation, a room brought by births, and ends that walk it: much of what the ownership layer is.** *How far the two still differ in that case is a question for the comparison, and the first place to look for a synthesis.*

## 5. For the later comparison

> **Taken up in [convergence](convergence.md),** which also corrects the line about M: its later experiment notes who *opened*, and keeps G3.

*Agreed: same invariants, same criteria, a synthesis is admitted.* **Not carried out here.** What has to be equal first:

| Criterion | M.2 | Ownership layer | Present |
| --- | --- | --- | --- |
| **G1, G2, G3, one by one** | noted who *allocated* in the library, not who opened it. *Neither G2 nor G3, a third choice* | all three | G1, G2 |
| **H1 to H9** | older than them; **to be run** | H5, H9 known unmet; the form of the memory was never put in | section 1 |
| **the same form of memory** | has it as an experiment | **to be put in, or the comparison measures the form** | has it |
| **Threads, `Exit()`, removal** | hooks; bases stay with a thread inside | threads known, *`dos` closes all the same* | run |
| **Several CPUs** | no | some, in emulation | **no** |
| **m68k, AArch64** | m68k run, with faults | both | **no** |
| **Duties of exec and `dos`; what a classic program can see** | to be judged by the same [questions](responsibilities.md#exec-and-dos-a-stricter-question) | same | same |
| **How the whole can be checked** | tests | tests and a model of the core | tests, small models |
| **What a new kind of resource has to do to take part** | *to be asked* | an object of the core | its own rule, two facts to listen to |

**Three warnings for that day.** (1) *The tests grew with the implementations*; the suite sees neither the loss of G3 nor F104, so equal verdicts say little. (2) The present approach was shaped last and with all knowledge of the others. Its smaller size is in part that. (3) Need first, then cost: G3 has to be judged before the table is read, or it will be decided by the table.

## 6. Open

*For the owner:* G3; whether a program's own word is enough to take back what it had. *For the investigation:* F99; several CPUs, with F105; m68k and AArch64; libraries at work, not only opened; long use.
