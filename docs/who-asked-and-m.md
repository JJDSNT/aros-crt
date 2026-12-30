# One allocation, M once more, and access apart from context

2026-12-30, [asked by the owner](contract-decisions.md#2026-12-30-h1-and-h8-as-proposed-are-hypotheses-one-allocation-m-and-f135-on-paper). **Reading and reasoning. Nothing was built or run, no contract is changed.** The [wordings of H1 and H8](h1-h8-proposed.md#4-the-proposals) are hypotheses for experiments, *not approved*. Marks: **run** (earlier), **read** in the code, **derived**, *open*. X and Y are libraries, A and B programs.

## In short

1. **A record for a pair can not share one allocation with a block** and yet live longer than it. The memory system of our own reference target does not allow it (section 1).
2. **But the fact itself can: in the block.** That is what the setting before step 4 did. It has no allocation that could fail, so the choice between three evils goes away.
3. **Memory by pairs is M's first idea, not a new one.** *Who asked* is what M.2 had, and we have dropped it **twice**. What the guarantee needs is that one fact. M's list, pools and range of numbers are not needed for it (section 2).
4. **I had not used our own page.** [Loading is no ownership](loading-is-no-ownership.md#3-in-whose-name-it-was-asked-for) says since yesterday that *who opened* and *who asked* answer different questions and cover more together. It should have stopped the removal in step 4, and it was missing in both studies of today.
5. **F135: the right to a number is an entry in a table, and it should be given once.** Then nobody has to change in whose name he works. It would need an operation that does not exist (section 3).

## 1. Can record and block come from one allocation?

| | Way | Works? |
| --- | --- | --- |
| **J1** | one `AllocMem()` for both, given back in two parts | **no** |
| **J2** | the record lies in the first block of the pair, and that block's room stays until the record goes | yes, but a block that was freed keeps its room, *whatever its size,* while another of the pair is out. Against H4 (a) |
| **J3** | **the fact lies in each block:** in whose name it was made | **yes** |
| **J4** | the record travels to another block when its own is freed, as the ring of step 1 does | yes, *derived:* every block then has room for a record. More than J3 in memory and in code |

**Why not J1 (read):**

- The classic list of free memory takes back any part of a block. *There it would work.*
- **TLSF does not.** `tlsf_freemem()` ignores the size and frees the whole block that begins at the address; the second part has no head of its own, and to free it is taken for a damaged memory. The hosted systems, `pc`, `arm` and `aarch64` turn their memory over to TLSF at the start. *Our reference target is one of them.*
- **With `mungwall` on** the first part is reported for its size and the second has no wall.

**J3 is the only clean one.** The allocation is one that the unchanged system makes too; it grows by the note. So H5 is met by the point, H6 is not touched, and *a block that exists is noted, always* (H8).

**What J3 costs, from the [run of 2026-12-29](loading-is-no-ownership.md#3-in-whose-name-it-was-asked-for):** 16 bytes for each block of a library on x86_64; 4 million `malloc()` and `free()` in a library 68 to 76 ticks, 62 to 64 without the note, 45 to 57 unchanged. Nothing for a program's own memory.

*For H9:* 16 bytes are far below 5 KB for one block. H4 (b) counts for a library "however many blocks". Whether a note in front of each block is part of the block's own cost, like its head, is a matter of reading. *To be said when H4 is applied.*

## 2. Does this bring M back?

### What was dropped, and when

| | Who may hold a library's block after the unloading | What became of it |
| --- | --- | --- |
| **M, first sheet** | [a memory for each pair](proposals.md) of library and run | dropped for M.2: a pool of 64 KB for each pair |
| **M.2** | [every run in whose name the library allocated](prototype-m2.md#a-memory-that-a-library-allocates), the whole memory | replaced by *who opened*, for a block made for one and given to another |
| **synthesis** | loader or opener, **and who asked, by a note in the block** | run: 0 lost in 11 histories |
| **step 4** | who opened | *who asked* dropped again. **K6** |

**So C3 of my first study today is M.2, and C5 of the second is M's first sheet.** I presented both as new. The reason against the pair, 64 KB, is gone: a library's blocks come one by one from the system since step 4 and before. *The reason against M.2 was right, and never spoke against asking for both.*

**Had we called it unnecessary?** Not the fact, in words: the page of 2026-12-29 kept it. **In deeds yes:** step 4 took it out as part of "two rules for one question". They are two questions.

### What belongs to the guarantee, and what to a form

*The guarantee: a block stays for who opened the library and for who had it made.*

| | Belongs to the guarantee? | M.2 | By pairs (C5) | Note in the block (J3) |
| --- | --- | --- | --- | --- |
| **the asker of a block is known later** | **yes** | for the whole memory | for a group | for each block |
| **the end of an asker is noticed** | **yes** | yes | yes | yes |
| **the openers are known** | **yes** (H1) | no | yes, `lddemon` | yes, `lddemon` |
| **something looks at the blocks once nobody holds the whole** | **yes** | at the end of the list | group by group | a walk through the blocks |
| a record that has to be allocated | *no, form* | yes | **yes** | **no** |
| a list of runs or pairs to be searched at each allocation | *no, form* | yes | **yes** | **no** |
| more is kept than belongs to the asker | *no, form* | **yes, everything** | no | no |
| 16 bytes for each block | *no, form* | no | no | **yes** |
| 64 KB pools, numbers from 16384, hooks around each opening | *no* | yes | no | no |

**What can not be avoided:** one fact for each block, somewhere, and one look at an end. The setting before had it in about as little as it takes. **What step 4 rightly removed stays removed:** the list of holders, the heirs, the five settings. *They belonged to other rules, not to this one.*

**Is it one rule or two?** One, for each block: *it stays while the library is loaded, or an opener lives, or its asker lives.* The first two are the same for all blocks of a library, so they are asked once for the whole; only when both are over is each block looked at.

**Where I stand now: J3 and not C5.** Pairs have a new failure, a look-up under a lock at every allocation, and records outside H9. In exchange they save 16 bytes and a walk that happens only when a library is unloaded and nobody is left who opened it.

*And the return while a library is loaded?* The note serves it too: blocks whose asker has ended, when no opener is left. Section 3 of the [clarifications](h1-h8-proposed.md#3-the-name-of-a-period) holds with a note as well as with groups (*derived*).

### What J3 does not give

- **A process without a C library** (second row of K6). The build before asked whether the asker still lives by looking for *his C memory*. He has none. His end is told since step 1, *but who had ended earlier, while the library was loaded, would have to be asked for, and that question does not exist*. **Open.** The guarantee that we had did not cover him; the proposed H1 (b) does.
- **A block handed on** to somebody who neither opened nor asked: [*c2*](contract-decisions.md#2026-12-28-c2-and-f85-are-accepted-differences), as before.
- **A cache** filled in A's call stays for A after the unloading, though he never had it.
- Sweeping while other threads free blocks was never in the host check. *It has to be.*

## 3. F135: access without a change of context

**What was wrong with "X is asking now":** to let Y reach *one number* X changed for whom everything is done: 0 to 2, new files, blocks, openings, results. The price N8, a block lost for A, was one of these consequences and not a detail.

**What a right to a file is here (read):** an entry in a table of numbers. [A file lives as long as an entry refers to it](rights-to-files-on-paper.md#1-the-three-dimensions-where-they-are-today-read). And the finder looks into *the table of the module whose base is used* before it asks in whose name anybody works.

> **So: X gives Y an entry of Y's own for the same open file, once.** Y uses that number in any call, by any client. Nobody's name changes.

| | X's name around every call | **An entry given once** |
| --- | --- | --- |
| who runs, for whom | changed for the call | **untouched** |
| 0, 1, 2; `umask()`; new blocks and files; openings | X's meanwhile | **as ever** |
| A's number in the same call | refused | **works** |
| later calls | each needs it | **need nothing** |
| Y's source | unchanged | **unchanged:** it is handed a number that is its own |
| a block that Y makes meanwhile and X hands to A | lost for A (N8) | A asked for it, so it stays (with J3) |
| Y closes the number | X's is closed | *Y's* is closed, X's stays |
| X closes his | Y's is dead | Y's goes on |
| an old number | X's table only | Y's own table only. **Never A's or B's** |
| the file lives | with X's entry | **until both have let go.** *Longer than X, because X gave it* |

*It is what `dup()` does within one table,* and what passing a descriptor to another process does elsewhere. The Amiga has it for sockets: `ReleaseSocket()` and `ObtainSocket()`.

**What it needs:**

- **An operation "give this number to that module".** There is none. `dup()` makes its entry in the table of who *calls through his own C library*, so X can not make one for Y, and Y can not see X's number. *Described here, not proposed: the owner has authorized no new interface.*
- To name Y: X has Y's base, and `lddemon` can tell the module from a base (**read,** inside; not offered).
- Numbers of libraries are taken from 63 downward, so that `select()` works. One more is used while both hold the file.
- Y has to have a C library of its own, as every library linked for step 3. *An old library with a base for each client: not examined.*

**With what exists today** three answers remain: hand on a `FILE` (right since step 4); give Y a file that it opens itself; or an error. **X's name around the call is withdrawn as a recommendation for F135.** It would be right only for a library that *really* works as Y's client throughout.

*Is it worth an interface?* No library of the tree was found that hands its own number to another. **I would keep the refusal with an error, put this form on record, and build nothing for it now.** F135 for numbers then stays open for the audit, with its way known.

## 4. What changes in the hypotheses and predictions

**H1 and H8:** their words do not depend on where the note lies and stay as proposed. *Changed are the costs:*

| | As written before | With the note in the block |
| --- | --- | --- |
| missing memory | a new place where H5 or H8 can be broken | **none** |
| for each client | a record | nothing |
| for each block of a library | nothing | 16 bytes on x86_64 |
| each allocation in a library | a look-up under a lock | the note: some 10 to 15 % more in the run of 2026-12-29 |
| a process without a C library | kept | **not kept, unless it can be asked whether a run still lives.** *H1 (b) would then be met only in part* |

**Predictions for E2, in place of the former ones where they differ:**

| | |
| --- | --- |
| **M1** | the C program keeps its block, *the process does not* |
| **M2** | as before: B's block goes, A's stays |
| **M6** | a thousand forgotten blocks: 16 bytes each, no records |
| **M7** | **falls away:** there is no record that could fail |
| **M9** | within the 68 to 76 ticks measured before |
| **M10** | the host check covers sweeping against `free()` in other threads too |
| **M12**, new | openers *and* askers together: in the histories of [`play`](../tests/part-2/play.c) none lost, as in the second form of 2026-12-29 |

**E1** (X's name around a call) **is withdrawn.** For numbers there is no trial without a new operation. **E3** stays, after a decision on the promise.

*Refuted if* the walk is needed at every end of a program and not only for unloaded libraries that nobody holds; if the note is needed for a program's own blocks; or if `lddemon` has to know askers.

## 5. For the owner

1. **K6:** the note in the block, with *who opened* and *who asked* as one rule: is this the form to be tried?
2. **The process without a C library:** leave it as the open part of K6, as before step 4?
3. **F135 for numbers:** keep the error and the described way on record, and build nothing now?

*I recommend yes to all three.* No trial is begun.
