# Convergence: equal conditions, what is intrinsic, and a first synthesis

2026-12-29, on the owner's [decision](contract-decisions.md#2026-12-29-the-third-line-is-viable-now-convergence). Three lines: **M** (M.2 with its last experiments, system `M.2-p`), **O** (the ownership layer, parts 1 and 2), **P** (the present investigation). **Not a choice. G3 is open; H1 to H9 are in force as approved.** Hosted x86_64, one CPU, unless said. Marks: **run**, *model*, **read**, **H**.

## In short

1. **The three lines can be compared now by the same histories,** without taking any guarantee for granted. On 378 blocks in 10 histories they differ *in G3 only*: M and O keep it, P does not. **The histories do not see everything:** by own tests M loses blocks of a library that opens its C library a second time, *which the unchanged system keeps* (section 2).
2. **Much of what seemed to tell the lines apart was a decision of the implementation.** O with M's form of memory: 1.9 KB beyond what was forgotten, instead of 38.8. *H9 is no argument between them.*
3. **A first synthesis runs:** P's division of duties, M's form of memory, and O's way of being sure: the rules in one core without AROS around it, checked by a judge. **13 faults put in, 13 found, and a real one that no run had shown.**
4. **In the synthesis G3 is a parameter.** The same core, the same histories: with one value it gives what P gives, with the other what O gives. *So the choice about G3 does not choose the architecture. What it asks for beyond that is room for the notes, which is not built.*
5. **No choice is made, and none is due:** several CPUs, m68k and removal are not on equal terms yet.

## 1. Equal conditions

| Condition | How it is made equal | |
| --- | --- | --- |
| **the same histories** | [`play`](../tests/part-2/play.c): programs open libraries, are given blocks, close, end; libraries are unloaded; by chance, from a seed. Every system plays the same history, step by step | **done** |
| **no guarantee taken for granted** | `play` does not say what is owed. It puts each block in a class by *who still lives*, and counts what was lost there. G1, G2, G3 can be read from it, and so can what no guarantee names | **done** |
| **the same form of memory** | M's form, blocks one by one from the system, put into O as well (branch `layer-small`, [patch](../patches/part-2/experiments/layer-small.diff)) | **done for libraries** |
| **the same missing memory** | [`scant`](../tests/part-2/scant.c), [`words`](../tests/part-2/words.c): each allocation fails in turn | done, two libraries |
| the same base, tools, guest | `5e0716c030`, posixc 0.57, one image; `libpthread` and startup code of each line, as they are part of it | done |
| several CPUs, m68k, AArch64 | only O has run there | **not equal** |
| `Exit()`, threads | in `play`, options `x`, `t` | done |
| removal of a program, crash | P with test programs only, O by its account | **not equal** |

*What `play` can not see:* whether a program had a right to a block; blocks used while another thread frees; memory order. The classes come from exec's facts only, not from any line's own records.

## 2. The same histories on four systems

[Output](evidence/part-2/convergence.txt). 10 histories of 600 to 900 steps, 3 of them with threads, 3 with `Exit()`; 378 blocks. **Lost, of those that came into the class:**

| Who still lives | | Unchanged | M | O | P | synthesis, *loader* | synthesis, *every opener* |
| --- | --- | --- | --- | --- | --- | --- | --- |
| somebody has it open | G1 | [*by option `k`*](precautions-of-2013.md#4-what-was-delivered-run) | 0 of 378 | 0 | 0 | 0 | 0 |
| loaded, nobody has it open | | | 0 of 286 | 0 | 0 | 0 | 0 |
| who was given it, and had loaded it | G2 | | 0 of 9 | 0 | 0 | 0 | 0 |
| who was given it; another had loaded it | **G3** | | **0 of 26** | **0** | **24 of 25** | **24 of 25** | **0 of 26** |
| only who had loaded it | | | 0 of 7 | 0 | 0 | 0 | 0 |
| only a third who had opened it | **H1 by its words** | | **0 of 93** | **0** | **89 of 89** | **89 of 89** | **0 of 93** |
| nobody: *kept too long* | H3, H8 | | 0 of 251 | 0 | 0 of 143 | 0 of 143 | 0 of 251 |

- After all have ended nothing is missing (below 100 bytes); with `Exit()` some 1 KB in *all* lines.
- *The numbers of a class differ where a block was lost before it came there.*
- **Unchanged AROS crashed in all six histories tried in a guest of their own.** *Corrected the same day:* the cause is an act of the test. A program calls its own `free()` for a library's block, and AROS gives it to the wrong pool ([F20](../AI_context/findings.md)). Our lines allow it. **With option `k`, without that act, the unchanged system ends all histories tried, and [there is a column](precautions-of-2013.md#4-what-was-delivered-run).** "Unchanged keeps" and "loses" depend there on who had loaded.
- The class of G2 is small (9). The last but one is the largest: *a third who had only opened the library.* G3 as we speak of it covers both; **they may deserve different answers:** the one was given the block, the other never.

**What the histories do not contain,** a library that closes its C library and opens it again:

| | Unchanged | M | O | P, synthesis |
| --- | --- | --- | --- | --- |
| in its set-up, then unloaded; who loaded it lives (`again` *h*, **G2**) | whole | **LOST** | whole | whole |
| in a client's call; the client ends, the library stays, another has it open (`again` *c*, **G1**) | whole | **LOST** | whole | whole |
| who had opened it has no C library, and another had loaded it (`hand` *h*, G3) | LOST | LOST | **whole** | LOST, *also with every opener* |

*The first two are losses of M against the unchanged system.* Whether that is in the nature of M or can be mended there has not been looked into.

**Missing memory** (`scant`), allocations that refuse a loading: unchanged 7, P and the synthesis 8, M 9, O 12. *One in each line is the test library's own second `malloc()`, by the form of memory.* So beyond the unchanged system: P none, M one, O four. Nowhere was a block wrong afterwards.

**Two faults of ours under "equal conditions", corrected:**

- *A program linked for another line.* Part 1 seemed to damage the system after a refusal. With the same source and the same system, linked with P's startup code `task.resource` is gone afterwards, with the right one it is not (**run**). H: test builds lengthen the same table with different functions, and programs call them by number. *A check by the size of the table does not tell them apart.*
- *A test library older than its source.* `lent` *p* "did not end" on M and on the unchanged system because the library lacked the functions it calls. All histories of M were run again with the right one: the same counts.

## 3. Intrinsic, or a decision of the implementation?

*The test for "contingent":* the property was changed, or can be shown to change, without touching what the line is.

| | Intrinsic | Contingent |
| --- | --- | --- |
| **M** | one place in the C library that hooks into `dos` and `lddemon` and keeps all relations itself. *Exec, `task.resource` and other users of the same facts learn nothing* | whom it notes: M.2 noted who allocated, its later experiment who opened (**run**: G3 kept). *Not placed:* the two losses of section 2 |
| **O** | one core knows owners, contexts and holders of every kind; services are its clients. **One thing that can be checked as a whole.** A new kind of resource has to become its client | 64 KB pools: **run**, 38.8 KB beyond what was forgotten became 1.9. Return addresses in step 3; `dos` closing the libraries. *Four allocations more that refuse a loading* (384, 112, 80, 688 bytes): **H**, they could be part of ones that exist |
| **P** | nobody has the whole. Each component says a fact when it is true; each service decides for itself | that its rules could only be checked by running AROS: **no longer so, section 4**. That it keeps G2 only. `malloc()` in a library slower, *by M's form, so in all three*: 46 ticks unchanged, 58 to 66 with it, 49 in O before it |
| **none of them** | F99: a library that opens its C library in a client's call. *No line has an answer for silent source* | |

**Corrected here:** the [evaluation](viability.md#5-for-the-later-comparison) said that M notes who allocated and keeps neither G2 nor G3. *True of M.2 as closed. `M.2-p` contains the later experiment `s2` and notes who opened.*

## 4. A synthesis, tried

**The idea:** what O has and P lacks is not the common account, but *that the rules of life stand in one place without AROS around them, and can be checked there.* That can be had for each service, without one account for all.

| Part | From | Where |
| --- | --- | --- |
| who runs, who ends, what is loaded, for whom, **who opened** | **P** | `dos`, `lddemon`, `libpthread` say it; `task.resource` carries it |
| how long a memory lives | **O's way of working** | [`life_core.c`](../patches/part-2/experiments/synthesis.diff), 99 lines in `stdc`: no memory asked for, no lock taken, nobody called. *Knows numbers, no programs and no libraries* |
| the form of the memory | **M** | `stdc` |
| **who counts as a holder** | **open (G3)** | *a parameter*, not a property of the architecture: only who loaded the library, or everybody who opened it |

### Checked outside AROS

[`life.sh`](../tests/part-2/host/life.sh), [output](evidence/part-2/life-core.txt). The same file that `stdc` is built from, against a judge that keeps the whole history and answers from the sentence of the contract:

- 4 forms (loader or every opener; passed on or not), a million steps each: nothing too early, too late, or left. Six real threads under ThreadSanitizer and AddressSanitizer.
- **13 faults put in, 13 found.**
- **The judge found a real one:** a loader who had also opened the library was forgotten when his place was passed on. *Seen after 63 801 steps; 20 000 had been clean.*
- Two faults of our own tools, corrected: the core relied on `-fno-strict-aliasing`, which AROS offers but does not use everywhere; and the script had counted a fault that did not compile as found.

### Run in AROS

Branch `synthesis`. Two builds that differ in one definition. All own tests as with P; `play` as in section 2; `growth` 0 a round; `lent` *n* 46 591 bytes for each round (P: 46 528); start and loading with no new refusal.

The suite, one run with *the loader*: no verdict differs from P; T26 *d*, where P had crashed (F50, now and then), ended this time. **With *every opener* the suite has not been run.**

*With every opener:* `lddemon` tells one fact more, "this task has opened that library". Exactly that is what G3 costs in duties. *A program without a C library is not noted in this build (`hand` h: LOST), though H1 means it too:* its end is not told in every case.

### A question it brought to light

A loads library X, X loads library Y, Y gives a block, X goes. **Whose is it?** Unchanged AROS keeps it for A, and so does P. But A never opened Y, and *H8 says that no block stays because of somebody who did not open that library.* The two sentences we hold, "what works today stays" and H8, part here. *Now an explicit parameter; for the owner.*

> **Continued the same day:** [which relation gives a right to a block?](loading-is-no-ownership.md) *Loading does not.* The synthesis has a third form now, "in whose name it was asked for", which keeps G3 for who was given the block and needs no room at the opening.

## 5. Is G3 needed? Apart from every implementation

**What would establish it,** in order of weight:

1. a text of AROS or AmigaOS that promises it, or an interface that can not be used rightly without it;
2. a program that uses a block so, legitimately;
3. an invariant that we hold for other reasons and that contains it.

*State:* 1: none found. 2: none found, in the tree and 19 repositories by text; a weak search. 3: **one candidate:** *the outcome of a correct program must not depend on who else had loaded the library.* With G2 alone it does (`play`, class *opener*: lost; class *loader*: whole; the program did the same in both). *Whether we hold it is itself not decided.* **It is an argument about G2 as much as about G3:** it is met by keeping both, or by promising neither. *It is not in H1 to H9, and we do not add it silently.*

Costs are not listed here on purpose.

## 6. Limits that stay on record

| | |
| --- | --- |
| **H5** | by the point only, one test library and `stdc`, one failure at a time; more than 64 words in a task fall back to a way that can fail. In the form with every opener, **the note of an opener asks for memory at the opening: against H6 and H8.** Where the room comes from is [known in a model](step-5-investigation.md) and not built |
| **H7** | one CPU. The end takes a semaphore, inside a call from `lddemon` that can be under `Forbid()`. Memory is now given back outside the lock. F105 is a condition |
| **H9** | bounded for each library, *not for each block* (32 bytes and rounding) |
| **F99** | open in all lines |
| other | m68k header room, AArch64, long use, tasks without a C library as openers (not noted) |

## 7. APIs and ABIs of the classic components

exec: nothing. `dos.library`, `lddemon`: no public entry changed or added; what they do more is to tell. `task.resource` (AROS only): functions at the end of its table, *test builds, names and number not proposed*. `stdc.library`: none. A block's header keeps its size where there is room (not on m68k).
