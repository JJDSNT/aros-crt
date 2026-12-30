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
