# A5, steps 1 and 2: a fact that is kept, and what was never run

2026-12-29, authorized by the owner; [plan](closing-the-evolution.md). Experiment only, branch `evolution` from `slice-4`. `experiment-1` stays as published. **Sections 1 to 3 were written and pushed before any code and any run.**

## 1. T07: where the fact is lost

By reading, before any change. *The plan said that the opening drops it. It is lost at two places:*

1. **Nobody says it.** The generated code of a library opens the C library in the client's name, and tells nothing else.
2. **`posixc` could not keep it.** It has one base for each task and run. The library's opening gets *the same base as the client's own*. So "which module calls", which our rules say is told by [the base of the call](rules-of-state.md#1-three-facts-three-ways), can not be told. *`stdc` gives each opening a base already.*

**And the test needs one thing more to fail:** `fd.library` gives a number once in the system, so B never gets the number of the library's log by chance. B asks for it with `dup2()`.

## 2. Step 1: what is tried, and what is not

**Only the fact:**

- the generated code states *this module makes these openings* while it opens its C libraries;
- `posixc` gives such an opening a base of its own, which notes the module. *State stays where it was: files, `umask` and the rest are the client's, as today;*
- each number that is made through that base carries the note "made by this module".

**Where it is used,** both as a library with one base has it today: a number that a module made means the same file in each of its calls; nobody else puts a file on it.

**Not done:** nothing lives longer or shorter; no file changes its owner; no number is kept back; `stdc`, new blocks and `lddemon` are not touched.

| | Prediction |
| --- | --- |
| **K1** | T07 *each*, client alive (*an*, *as*): isolation **and** continuation pass |
| **K2** | T07 *each*, client gone (*bn, bs, cn, cs*): **isolation still fails.** The file ends with the client, the number goes back, and the note with it. B may take the number, and the library's old number and one that B hands over look the same. *So the fact is enough as long as the file lives, and not afterwards* |
| **K3** | T08, T17, T23, T29 and the rest of the suite: no verdict worse. `exec()` and `vfork()` as before, for the program's own base stays the one that a child inherits from |
| **K4** | *Control:* test libraries linked before, which state nothing, on the new system: as today, T07 *each* fails in all kinds |
| **K5** | Price: one more base of `posixc`, with its `stdc`, for each such library in each client. *Not known how much* |

**It refutes the idea if** *an* or *as* fails; if a rule for this one case is needed; or if a library reaches a wrong file that it reached rightly before.

**Seen beforehand, and left open:** a client that puts a file on a number that *its own* library made, in its own table, is not stopped; whether it may is a question of contract. And a call for B now uses the table of A: if A ends in just that moment, nothing holds it. *A limit of the experiment.*

## 3. Step 2: guarantees of M that were never run on the slices

Tests as they are ([S5](s5-tests.md), [S4](s4-end-of-a-library.md), [S3](s3-numbers.md)), on the clean build of `experiment-1`, linked with its SDK. Nothing is changed.

| | M, last form | Predicted for the slices, by reading |
| --- | --- | --- |
| **O1** T31 *a*, *a0*: worker, its memory, its file after the client; client's memory back | whole; back | the same |
| **O2** T31 *c2, e2, pc*: a copy made in the client's call | right for each client | the same |
| **O3** T31 *c, d, e, g, pass_c*: the client's plain number, *while the client lives* | right file while it lives | **worse: an error from the start.** The worker works in the library's name, and that has no way to the client's table. *Against W2: a worker may use what was handed over for the job* |
| **O4** T31 *f*: a function of the program, called by the worker | works | **worse: the program's number is not found.** The name is the library's, though the code and the base are the program's (W2c) |
| **O5** T31 *m, m0* plain block of the client | lost | lost |
| **O6** T31 *mown, mcopy, mgrow* and with a worker | whole | whole |
| **O7** T31 *b*: unloading while the worker lives | not refused | not refused |
| **O8** T31, form *each* | crash at loading | the same. *Less sure* |
| **O9** T32 two libraries; T33 *p* constructor; T25 *b* ends by a break | right; the worker's line missing | the same |
| **O10** T34 a thread that computes | does not end | the same |
| **O11** S4 *reuse*: nothing of the former loading | fresh 25 of 25 | the same |
| **O12** S4 *nth*: an opening that fails | no crash; 12 KB lost | no crash. *Loss not known* |
| **O13** S3 *select*, *clash* | answers; refused | the same |
| **O14** *h2*, library unloaded (`fetchgone`) | whole | **lost** by the default |

*If O3 and O4 hold, a fact is missing that the plan had called present: for whom the worker works in this job.* `BeginTaskRun()` could say it; no library does.

## 4. Step 1: what came out

Branch `evolution` ([`evolution.diff`](../patches/part-2/experiments/evolution.diff)), hosted x86_64, one CPU, one run each unless said ([evidence](evidence/part-2/a5-t07.txt)).

| | Result |
| --- | --- |
| **K1** | **held.** *an* and *as*: both pass. On the release the same tests, linked with its SDK, fail 5 of 5 |
| **K2** | **held.** *bn, bs, cn, cs*: isolation fails as before |
| **K3** | **held.** 136 pass, 10 fail, 2 inconclusive of 148; the release 132, 14, 2. *The four verdicts of K1 are the whole difference* |
| **K4** | **held.** Libraries linked before: T07 *each* fails in all kinds |
| **K5** | **about 21 KB** more while one client has such a library open; nothing (48 bytes) for a library with one base. One measurement |

**The answer to the question asked:** the fact that was dropped is enough *while the file lives*. It is not enough afterwards, because then the file is gone and the number with it. No mechanism was added for that. What such a file should live as long as is a question of ownership, and it is the owner's.

**The gap that was left open is real:** a client that puts a file on a number of *its own* library, in its own table, is still not stopped (*clash*, form *each*). M refused it.

**What the change needed beside the fact.** The statement itself was small: one record, three functions, no memory, nothing that can fail. *Using* it took three things that look like exceptions: a condition for `posixc` alone in the generator, a search through the tables of other clients, a refusal in `dup2()`. In the light of the [complement to the purpose](purpose.md#complement-coherence-has-to-show-in-the-implementation) that is a sign to be understood. *Hypothesis, not shown:* the library's file still lies in the client's table, and the three make up for that.

*An error of ours on the way:* the first runs used the C library of the release, and then a resource that announced its old size. They were thrown away; none is counted here.

## 5. Step 2: what came out

Nothing was changed ([evidence](evidence/part-2/a5-m-guarantees.txt)). Forms *one* and *mesa* of T31 gave the same in all 30 cases.

| | Result |
| --- | --- |
| **O1, O2, O5, O7, O9, O10, O11, O13** | **as predicted.** O5: *m* and *m0* are not only lost, they crash. O13 holds for form *one*; in form *each* the clash is accepted, which is T07 |
| **O3** | **held: worse than M and than unchanged AROS.** The worker gets an error for the client's number, also while the client lives (*pass_c, c, d, e, g*). In *e*, unchanged AROS serves A and refuses only B; the slices refuse both |
| **O4** | **held: worse than both.** The program's function runs, but its `write()` to the program's own number fails |
| **O6** | **refuted in part.** *mown, mcopy, wown, wcopy* are whole. *mgrow* is damaged and *wgrow* crashes. Whole on M and on unchanged AROS |
| **O8** | **held:** form *each* crashes at loading in 29 of 30 cases, one did not end |
| **O12** | no crash. Form *one*: 30 KB lost over 15 failed allocations, at most 12.7 KB at one of them. Form *each*: 4 KB |
| **O14** | **not kept, and the test shows it only sometimes.** Form *each* in one Shell: lost 6 of 6, *also with the library still there*. Library unloaded: form *one* whole 3 of 3 in one Shell, 2 of 3 from another process; form *each* 3 of 3 from another process. Memory that was given back can still hold its old bytes, so "whole" here is no proof of a right |

**O6 follows from a decision, and our prediction overlooked it.** `realloc()` [does not transfer ownership](rights-before-mechanisms.md); so a block that the library only enlarges stays the client's and goes with the client. *What can be observed to differ from today:* a library that keeps a block which it was given and then enlarged. It has to copy it. That price of the decision had not been written down.

**O3 and O4 are one gap (F129).** The base of the call says *which module*; for a worker nothing says *for whom in this job*. The plan had listed that fact as present. `BeginTaskRun()` could state it, no library does. *Nothing is proposed yet.*

## 6. For the owner

1. **A file that a library made in a client's call** (K2): should it live as long as the client, or as long as the library?
2. **`realloc()` in a library** (O6): does the decision stand, now that its price is known?
3. **A library's own worker** (O3, O4): may it use the number that a client gave it for a job, while that client lives? Today it may.

## 7. Do the three exceptions come from one misplacement?

Asked by the owner. **By reading and arithmetic; nothing was run for it.** The library with one base, whose state is its own, serves as the comparison.

| Exception on the branch | With one base | Where it comes from |
| --- | --- | --- |
| search through the tables of other clients | not there: the library looks in its own table first | **the misplacement.** The file lies with the client |
| own refusal in `dup2()` | a refusal exists there too, `__posixc_fdofmodule()` | **half.** The second check is due to the misplacement. *That there is a refusal is not:* one range of numbers for the system, a table for each holder |
| condition for `posixc` in the generator | not there | **another cause.** `posixc` gives one base for each task and run. That rule let a program's openings share state; since the slices the state for files is no longer in the base |

*Clash* fits too: the client may replace the number because it lies in his own table.

**But moving the file into the library's one state is not the answer either.** A `gzFile` of `z1` rightly ends with its client; a log that all calls share does not. A place in a table says three things at once: who may use the number, whose file it is, when it ends. For memory the slices already keep these apart; for files they do not.

**The 21 KB.** Sizes of the bases as built: `posixc` 6488 bytes of jump table; `stdc` 5720 with its data; `stdcio` 1416; and `stdc` once more, because `stdcio` opens its own. That is 19,344 of the 20,896 measured; the data of `posixc`'s base has to fit in the rest and was not measured by itself. **About 15,600 are copies of jump tables.** Neither the files' state nor the memory pool is doubled. So the price is the strategy's, not the guarantee's: the guarantee needs the note *which module*, and a base is today's way to carry it.

**A number that is no longer valid.** Its file and its number need not end together. If the number stayed taken for the library after the file has gone, it would give an error. *Not run; numbers that a library never closes would add up until it is unloaded.*

