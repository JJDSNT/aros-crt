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
