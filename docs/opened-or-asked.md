# Opened it, or asked for it: the trial for K6

2026-12-30, [authorized by the owner](contract-decisions.md#2026-12-30-the-trial-for-k6-is-authorized). An experiment on the joined build after [step 4](keeping-and-streams.md). **H1 and H8 as [proposed](h1-h8-proposed.md#4-the-proposals) are hypotheses here; the contracts in force are unchanged.** *Sections 1 to 4 were written and pushed before any code.*

## 1. The question

Can [K6](keeping-and-streams.md#a-regression-not-yet-deliberated-k6) be brought back **without losing what step 4 made simpler?** And what does the larger allocation mean for H5?

**In:** a library's memory. **Out, by decision:** the process without a C library (stays open); numbers of files (F135, a known limitation: refused with an error, not in silence); the word for purpose, the return while a library is loaded, several CPUs, m68k.

## 2. Form

**One rule for each block of a library:** it stays while the library is loaded, *or* while somebody lives who opened it, *or* while the one lives in whose name it was made.

- The first two are the same for all blocks, and are asked for the whole memory, as in step 4. **Only when both are over** is each block looked at.
- In front of each block of a library stands the name of who had it made. `realloc()` by somebody else does not change it, as [decided](contract-decisions.md).
- "Does he live?" is asked as before step 4: is there a C memory in his name?
- Who hears that a library is held no more may come under somebody else's `Forbid()` and must not wait. *Before step 4 the walk could wait for the lock of one memory there. Now it does not: it is tried, and done at the next occasion if the lock is taken.*

**What must stay gone** (the gain of step 4): the setting with its five values, the list of holders, the heirs, the child of `vfork()` as a maker, `crt.slice.*`. **What comes back:** the note, the walk, and the function that carries the note over in `realloc()`.

## 3. Predictions

| | |
| --- | --- |
| **Q1** | `openers asker`: a C program keeps its block until its end; *a process does not,* as before step 4 |
| **Q2** | B forgets a block, B and all openers have ended, the library is unloaded, A lives and has one: **B's goes, A's stays** |
| **Q3** | a block made for B and handed to A, who opened nothing: goes with B (*c2*) |
| **Q4** | `realloc()` by A of a block that B had made: it stays B's |
| **Q5** | nobody left: everything comes back; no growth in 60 rounds |
| **Q6** | all other cases of `openers`, `Forbid()` among them, as in step 4 |
| **Q7** | the host test with a referee *for each block*: no difference; every planted fault found; the walk against `free()` in other threads: right |
| **Q8** | `life_core` and `malloc.c` together **fewer than 450 lines** (411 after step 4, 577 before); no setting; `lddemon`, `genmodule`, streams untouched |
| **Q9** | suite: no verdict worse than in step 4 |
| **Q10** | a program's own `malloc()`: no difference. In a library: up to 15 % slower than in step 4 |

**H5, asked for by the owner.** *No additional allocation is not the same as no additional refusal.*

| | |
| --- | --- |
| **R1** | each block of a library takes 16 bytes more on x86_64 than in step 4 (8 with 32 bits, *derived*) |
| **R2** | so there is a request that step 4 can still meet and this can not: when the largest free piece is up to 16 bytes too small. **H5 "by the point" holds, "by the byte" does not** |
| **R3** | for many small blocks the difference is a share of all memory: *to be measured,* also against unchanged AROS |

## 4. What would refute it, or stop the trial

- A second rule, a setting, or a list comes back; `lddemon` has to know who asked; a program's own blocks need the note.
- A block is lost that step 4 keeps.
- The walk is needed for a library that is loaded or still has an opener.
- `Forbid()` of somebody else is broken.
- *Counts as failed for the simplifications* if Q8 is not met.

## 5. Results

[Output](evidence/part-2/opened-or-asked.txt), [patch](../patches/part-2/experiments/asked.diff) on `keeping.diff`. Hosted x86_64, one CPU.

### K6

| `openers asked`, 3 runs each | Setting before step 4 | Step 4 | **This trial** |
| --- | --- | --- | --- |
| a program that opened nothing keeps the block he had made | right | **lost** | **right** |
| another program enlarges it and ends | right | **lost** | **right** |
| what an ended one forgot goes, though others live | right | right | right |
| somebody else frees it after the library has gone | right | right | right |
| a process without a C library | lost | lost | **lost,** as agreed |

**K6 was wider than we had written.** [The chain](../tests/part-2/chain.c), X takes a block from Y and hands it to A, had only been *derived*. Now run, six histories each (who had loaded what, and who still lives):

| | Unchanged AROS | Setting before | Step 4 | **This trial** |
| --- | --- | --- | --- | --- |
| **s** X opened Y in its set-up | lost in 3 of 6 | whole, 6 | **lost, 6 of 6** | **whole, 6** |
| **l** X opened Y late | lost in 2 | whole, 6 | lost in 1 | **whole, 6** |
| **p** a private block, nobody was given it; should go | kept in 3 | goes, 6 | goes, 6 | goes, 6 |
| **q** the same, taken in A's call | kept in 4 | kept in 5 | kept in 5 | **kept in 5:** *the system can not see that it is private* |

*So step 4 lost, for each history of **s**, a block that a program had rightly been given.* Its summary "none worse" was true of the suite, and the suite does not contain this case.

### The simplifications of step 4

| | |
| --- | --- |
| setting, list of holders, heirs, `crt.slice.*` | **still gone** |
| `lddemon`, `genmodule`, `posixc`, streams | untouched |
| a program's own memory | untouched: no note, same size, same time |
| the rule | one, for each block |
| **lines, `life_core` and `malloc.c`** | 577 before step 4, 411 after it, **469 now.** *I had set 450 as the limit: **not met.*** |

By my own criterion this counts as failed on the number. What the 58 lines are: the note and the walk, the function for `realloc()`, and *some 15 for a walk that does not wait under somebody's `Forbid()`,* which the version before step 4 did not have. **Two thirds of what step 4 took out stays out.** *For the owner to weigh; I did not shorten the text to reach the number.*

### On the build machine

[The referee](../tests/part-2/host/asked_test.c) judges **each block**: 1.2 million steps, no difference; the walk against `free()` in 6 and 8 threads: every block given back once, nothing seen by the thread checker. [15 planted faults](../tests/part-2/host/asked_faults.py), all found.

*Two faults of mine on the way:* a list in the referee was left unset (also in that of step 4; repaired, same result there), and the test used a place outside its table, which first looked like a lost block. *One planted fault was not found at first, because the referee asked the question itself; repaired.*

## 6. H5: what the larger allocation means

**Bytes for one block of a library,** many of the same size:

| Size asked for | Unchanged AROS | Step 4 | **This trial** | |
| --- | --- | --- | --- | --- |
| 1 or 16 | 52 | 48 | **64** | +22 % against unchanged |
| 24 or 32 | 70 | 64 | **80** | +15 % |
| 100 | 139 | 144 | **160** | +15 % |
| 1000 | 1062 | 1056 | 1056 | the same |
| 5000 | 5362 | 5120 | 5120 | less |

**With 6 MB left, how many blocks until the first refusal?**

| | Unchanged | Step 4 | **This trial** |
| --- | --- | --- | --- |
| 16 bytes | 119,400 | some 95,000 (*from 8.2 MB*) | **75,600,** 37 % fewer |
| 100 bytes | 39,800 | some 38,000 | **34,300,** 14 % fewer |
| 1000 bytes | 5,440 | some 5,610 | 5,620 |

**The largest request met in the same free piece:** 48 bytes less than the piece now, 32 in step 4, 8,208 in unchanged AROS.

**So:**

- **"By the point" H5 holds:** no allocation is made that the unchanged system does not make.
- **It does not hold in its sense for small blocks.** With little memory left a library with many small blocks is refused *earlier* than on unchanged AROS. For large ones it is refused later.
- **Half of it is not from the note.** Step 4 is already at 80 % of unchanged AROS for 16 bytes, since a library's blocks come one by one from the system and not from a pool. *That was not said clearly before.*
- Of the 16 bytes of the note 8 are filling, for alignment. *A denser form is thinkable and was not looked for.*
- The words of H5 ask that what a grown allocation costs be **"measured and accepted by the owner".** It is measured now, *and [accepted for this phase only](contract-decisions.md#2026-12-30-the-trial-for-k6-is-taken-as-a-base-the-purpose-of-a-resource-on-paper).*

*Unchanged AROS is the central pair of 2026-12-22, a later revision than the base of our build.*

**Time** for `malloc()` and `free()` in a library, median of 15, nothing else running: before step 4 280 ns, step 4 275, now 280. A program 200 to 205, 195, 200. *No difference that this measurement could show.*

## 7. Something known that now bites

A program linked with the `libpthread` of *before* step 1, which leaves a thread behind by `Exit()`, is [taken for ended too early](who-opened-what.md). It was written then: *to be solved before that setting is used outside of tests.* **Step 4 made it the only rule, and I did not repeat the warning.** Run now: with step 4 such a program loses its block in silence, *with the note it keeps those that it had made.* That is help by the way and no repair; it stays on the list.

## 8. The predictions

| | |
| --- | --- |
| Q1, Q2, Q4, Q5, Q6, Q7, Q10 | **met** |
| Q3 | met as far as the system sees it: B's blocks go with B whoever has them. *Handing on itself was not a case of its own* |
| **Q8** | **not met on the lines** (469 for 450); met in all else |
| **Q9**, suite, 240 verdicts, one run | **met:** none differs from step 4, with old libraries and linked again. Against the setting before step 4: T07, four from FAIL to pass, none worse. *It does not contain K6* |
| R1, R2 | met |
| R3 | measured, section 6 |

## For the owner

> **Decided, 2026-12-30:** [taken as an experimental base](contract-decisions.md#2026-12-30-the-trial-for-k6-is-taken-as-a-base-the-purpose-of-a-resource-on-paper). The cost for H5 is accepted for this phase only, and to be judged again in the consolidation (m68k, alignment); the condition on step 4 is met for C programs; the lines are accepted.

**K6 is back for programs, and nothing that step 4 gave is lost.** Open for a decision:

1. **H5:** is the cost of section 6 accepted for the experiment, or is a denser form for small blocks to be looked for first?
2. **The condition on the memory of step 4:** met for programs by this trial?
3. The number of lines, over my own limit.

## 9. Limits

- One CPU. Several CPUs, m68k: not run. 8 bytes with 32 bits are derived.
- *That somebody asked does not say that he was given it* (row **q**).
- If the lock of a memory is taken when a library is held no more, its blocks are looked at the next time the C library is opened or closed by anybody. *Not seen in a run.*
- The process without a C library is pending. F135 for numbers is a known limitation: `EBADF`.
- **H1 and H8 are unchanged. This trial shows that the proposed wording can be met for programs, not that it is right.**
