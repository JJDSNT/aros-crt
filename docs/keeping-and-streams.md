# A library's memory, and whose a stream is

2026-12-30. Fourth step of the [joined build](room-and-last-use.md#7-what-it-means-for-the-joined-build), [authorized by the owner](contract-decisions.md#2026-12-30-the-third-step-is-taken-as-a-base-the-fourth-is-opened). **Sections 1 to 4 are written before any code of this step.** An experiment: no contract is changed, nothing goes upstream.

## 1. What is asked

| | Today, after step 3 | After this step |
| --- | --- | --- |
| **memory** | two settings: a block stays with who *asked*, or while somebody lives who *opened* the library. The first is the usual one, the second uses the relation of step 2 | one rule: **who opened it.** No setting |
| **a stream** | `fputs()` takes the number out of the stream and looks for its holder again. What the stream notes is not asked | the stream is asked, as in the [trial](a-stream-says-whose-it-is.md) |
| **what a stream notes** | the *address* of its opener's state, which can be another's later ([F137](../AI_context/findings.md)) | his *name,* which is never given again |

**Not in this step:** numbers of files (step 5), what a resource is for (step 5), room from birth (step 6), a faster way to a client's results ([for the consolidation](#5-kept-for-the-consolidation)).

## 2. "Two parts", read again

The plan says "a library's memory in two parts": its own, and what is for others. By the relations both parts have **the same holders once the library is unloaded:** those who opened it. They differ only *while it is loaded:* its own part is held by the library too, the other is not.

| | Library loaded | Unloaded, an opener lives | Nobody left |
| --- | --- | --- | --- |
| **its own part** (nothing said) | stays | stays | goes |
| **what is for others** | stays while an opener lives | stays | goes |

- What is for others **has to be said,** and that is step 5. Without it the second part is always empty.
- It also needs a message that does not exist: *the last opener has gone, and the library is still loaded.* `lddemon` tells `TNA_UNHELD` only for a library that is unloaded.

**So this step builds the first part and the one rule. The second part comes with the word, in step 5.** To build it now would be code that nothing can reach. *This is my reading of the plan and a departure from its letter, for the owner to judge.*

## 3. Form

**Memory** (`life_core`, `malloc.c`):

- A module's memory stays while the module is loaded, while one of its openings of the C library is in use, or while somebody lives who opened it *and* a block is out. The question is `LDModuleHeld()`, the news is `TNA_UNHELD`, both of step 2.
- **Goes:** the name of the asker in front of each block, the walk through all blocks at each end, the list of holders with its rule of heirs, the switch with its five values.
- A child of `vfork()` asks in the memory of its program. *So it is in both settings today.*

**Streams** (`posixc`): one function, *whose is this stream*, as in the trial.

- One's own: as ever. Otherwise the holder is looked for **by name,** and the stream has to be in his list. Not found: `EBADF`.
- 0, 1, 2, a child of `vfork()`, and a stream on somebody else's number (`fdopen()`): as today.
- **A right to use, and nothing more** (owner): the stream stays its opener's, `fclose()` closes it in his table, and it ends with him. Whoever was given it can not make it live longer.

### Other ways

| | | Why not |
| --- | --- | --- |
| **a** | keep both settings | the asker is no holder in the sense of H1 when he did not open the library; two rules for one question |
| **b** | check one's own streams too, and keep the address | costs every program time, and an address says less than a name |
| **c** | an identity in each stream | needs a table or a second pointer at the caller; a stream made at the address of a closed one can not be told apart by C's own rules either |

## 4. Predictions

*Before* = step 3, setting "who opened it" where nothing else is said.

| | | Prediction |
| --- | --- | --- |
| **K1** | `openers`, all cases; blocks given back by `free()` after the unloading | right, as before |
| **K2** | the life of a memory against a referee on the build machine, with planted faults | no difference; each fault found |
| **K3** | one block of a library | 16 bytes less on x86_64 |
| **K4** | source of `life_core` and `malloc.c` | at least 100 lines less |
| **K5** | suite, against *both* settings of step 3 | no verdict changes by memory |
| **K6** | **what gets worse:** a client that did *not* open a library, but was given its block by another | against the usual setting: kept there while the asker lives, now only while an opener lives. *By the letter of H1 he is no holder. The case of `gallium`, not seen in the suite* |
| **S1** | cases F1 and F3 to F10 of the trial, in all pairs of forms | as in the trial; F135 right for a `FILE` |
| **S2** | F2, a bare number | refused, unchanged |
| **S3** | T07 *bs each*, old library, 24 runs | never in B's file. *Before: 21 of 24, and lost 3 of 24* |
| **S4** | the stream of a program that has ended, used by one that got the same memory | refused, or his own stream if one was made at that very address |
| **S5** | suite, streams, children, threads | no verdict worse; T07 with a stream and old libraries better |
| **S6** | time of `fputc()` for a program | within 5 % |
| **G1** | steps 1 to 3 (`lastuse`, `onecrt`, `suse`, places for clients) | unchanged; `rom/` and `genmodule` untouched |

**Refuted, or to be stopped, if** a second rule for memory is needed for a single case; a library that is right today loses a block; a stream needs to note more than one name; an operation outside the streams has to know; or anything of steps 1 to 3 has to be changed.

### A regression not yet deliberated: K6

*Put on record by [decision of the owner](contract-decisions.md#2026-12-30-k6-is-a-regression-not-yet-deliberated-no-guarantee-is-dropped-without-a-decision), 2026-12-30, when the case had been run.* A program calls a library that it did not open, in the opening of somebody else, and gets a block. Then the opener ends and the library is unloaded.

| Who asked | Step 3, usual setting | Step 3, "who opened it" | Step 4 |
| --- | --- | --- | --- |
| a C program | **his block stays** until he ends | gone, while he lives | **gone, while he lives** |
| a process without a C memory of its own | gone | gone | gone |

*Run twice on each of three systems, hosted, one CPU ([`openers asker`](../tests/part-2/openers.c)).* The loss is silent: a pointer can not answer with an error.

- **It is a regression** against the usual setting, and no consequence that has been accepted. The words of H1 do not settle it.
- The setting before did it by noting the asker at each block. *That was taken out in this step.* It never covered the second row.
- **For the fifth step:** can *what it is for* or custody say it naturally? Not looked into now.
- *Seen later:* a page of ours [had said the day before](who-asked-and-m.md#2-does-this-bring-m-back) that *who opened* and *who asked* are two questions. It was not used when this step took the second one out.

## 5. Kept for the consolidation

By the owner: noted, **not looked into now.**

**The place for a client's results** is looked for at each call of `gmtime()`, `strtok()` and their like. The architecture asks *for whom*, and not for a search. The most promising way: the start code keeps the address of the place in the client's copy of the library's base, since step 3 tells the C library of each client anyway. *Open:* how it gets to `gmtime()`, which only sees the common base. It would be a second way to a state, next to the present one, and that counts against it. **To be measured first:** what each part of the search costs, and what many clients at the same time do to it, for the list is linear.

## 6. Results

[Output](evidence/part-2/keeping-and-streams.txt), [patch](../patches/part-2/experiments/keeping.diff) on `one-crt.diff`. Hosted x86_64, one CPU, one run each where nothing else is said. *Before* = step 3, setting "who opened it".

**Memory on the build machine:** [the core against a referee](../tests/part-2/host/keeping_test.c) in 200,000 steps, and with four threads: no difference. [Twelve planted faults](../tests/part-2/host/keeping_faults.py): all found. *A thirteenth was no fault:* the question "is it still loaded?" stands twice in the rule.

**Memory in AROS:** `openers`, all cases right. Two loadings at the *same* address did not come up in this step (4 of 4 at another one); in step 3 they did, and were right.

**Streams** ([`streams`](../tests/part-2/streams.c), four pairs of libraries, old and linked again):

| | Before | New |
| --- | --- | --- |
| **F1** X hands its `FILE` to Y | refused in several pairs | **written, all** |
| **F2** X hands its number | as it was | **the same** |
| **F3** X returns its `FILE` to A | refused in most | **written, all** |
| **F4** Y closes X's stream | refused in several pairs | **closed for X too** |
| **F5** an old stream, its number given again | old library: **written into the other file** | used by **another** library: refused, the other file gets nothing. *Used by the one who closed it: written into its own other file, as before* |
| **F10** A hands his stream to another program | refused | written while A lives, **refused when he has ended** |
| **F13** a child of `vfork()` | each in his own file | the same |

**T07 *bs each*, old library, 24 runs:** the library gets an error, 24 of 24. *Before: into B's file 21 times, lost without an error 3 times.* The log itself still ends with A.

**Suite,** 240 verdicts, one run:

| | Against step 3 |
| --- | --- |
| old libraries, against "who opened it" | T07: three from FAIL to pass, none worse |
| old libraries, against the usual setting | T07: four from FAIL to pass, none worse |
| linked again | none differs |

**Time,** three rounds by turns, nothing else running, ticks for a million `fputc()`, median of 15: a program 13 before and new, a library's own stream 16 and 17, its client's 24 and 24. *One tick is 8 % of the program's value, so this shows no difference and does not prove "within 5 %".*

**Size:** `malloc.c` and `life_core` 577 lines before, 411 now.

## 7. The predictions

| | |
| --- | --- |
| K1, K2, K4, K5; S1, S2, S3, S5; G1 | **met.** Two clients in turn on a library's `stdout` (F9) were not run, as in the trial |
| **K3** 16 bytes less for a block | by the structure; *not measured* |
| **K6** | **met, and it is a [regression not yet deliberated](#a-regression-not-yet-deliberated-k6)** |
| **S4** | refused, 24 of 24 and in F10. *A new stream made at the very address of an old one was not tried* |
| **S6** | no difference seen, the clock is too coarse for 5 % |

**One reason to stop did come up:** "a library that is right today loses a block". K6 is that case, measured against the usual setting. The step was finished by decision of the owner, with the case on record; *it is not settled by that.*

## 8. How natural is it?

**For:** one rule instead of five settings, and it asks a question that `lddemon` answers already. No block says who asked for it. A stream keeps one note, as before; the note is a name instead of an address. `genmodule` and `rom/` are untouched, so are steps 1 to 3.

**Against:** the rule is simpler *and gives less* (K6). By the owner's own measure, simplicity has to come from better placed duties and not from guarantees taken away. **So the memory part can not be called natural before K6 is settled.** For streams this reservation does not hold: nothing was lost there.

## 9. Limits

- **One's own streams are not checked** (section 3, way *b*). A library or program that goes on using a stream *it has closed itself* reaches its own next file with that number, in silence, as before (F5, same library twice). C does not allow that use, and no other holder's file is reached.
- Hosted x86_64, one CPU. **Several CPUs and m68k: not run.** Between the look-up of a stream and its use the opener can end, as with any number today.
- **The second part of a library's memory is not built** (section 2). It needs the word of step 5, and a message that the last opener has gone while the library is loaded.
- Numbers of files: refused, as before. H3, H6 and H8 stay short as named in steps 2 and 3.
- `freopen()` of somebody else's stream was left out in the trial and is left out here.
- A result of an experiment, no qualification.

## 10. Incomplete, for the audit at the end of A5

*Listed by [decision of the owner](contract-decisions.md#2026-12-30-the-fourth-step-is-taken-as-a-base-its-memory-on-condition-the-fifth-is-studied-on-paper), who has taken this step as a base, its memory on condition of K6.*

| | What | State |
| --- | --- | --- |
| **I1** | K6 (F139): a block of somebody who did not open the library | **regression; condition on the memory part.** [Ways on paper](what-a-resource-is-for.md#2-k6-custody) |
| **I2** | the second part of a library's memory, *for others* | not built; [what is missing](what-a-resource-is-for.md#5-the-missing-message) |
| **I3** | numbers of files handed on (F135) | refused, as before; [on paper](what-a-resource-is-for.md#4-f135-a-number) |
| **I4** | H3, H6, H8 | short, as named in steps 2 and 3 |
| **I5** | one's own closed stream leads to one's own next file | as before; accepted by nobody yet |
| **I6** | the opener ends between look-up and use of a stream | not tried |
| **I7** | a new stream at the very address of an old one | not tried |
| **I8** | F9 with two clients in turn; `freopen()` of another's stream | not run |
| **I9** | two loadings at the same address | did not come up in this step |
| **I10** | K3, 16 bytes less for a block; S6, within 5 % | not measured; clock too coarse |
| **I11** | the suite | one run |
| **I12** | several CPUs, m68k | not run |
| **I13** | K6 in the form of a chain: X hands A a block of Y | **lost in 7 of 12 histories,** [run later](opened-or-asked.md#k6). *"None worse" in section 6 is true of the suite, that does not contain it* |
| **I14** | a program with a `libpthread` of before step 1 that leaves a thread behind | [loses its blocks in silence](opened-or-asked.md#7-something-known-that-now-bites); known since step 2, not repeated here |
| **I15** | small blocks take more room than on unchanged AROS (H5) | [measured later](opened-or-asked.md#6-h5-what-the-larger-allocation-means); accepted for this phase only, to be judged again in the consolidation |
| **I17** | **step 3 cut a link and we did not list it:** the C library no longer knows through which copy of a library's base a call comes, and so not *which library* is the client | [seen in the trial for one file](after-the-file-trial.md#1-who-is-the-client-in-this-call); the same gap as F135 for numbers |
| **I16** | what a client forgot, the library still open for others | stays, where a base for each client gave it back at his end. [No declaration by the library can change that under H1](purpose-of-a-resource.md#1-when-would-the-word-give-memory-back) |
