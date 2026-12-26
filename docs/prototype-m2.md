# M.2: two corrections of M.1

2026-12-26, **before any code**. On [M.1](prototype-m-results.md) (patches of R.1 and M.1). Authorized by the owner, still *an experiment*. Two corrections, nothing else.

**The principle, as the owner put it:** shared memory has to stay valid as long as somebody legitimately has to do with it, *and* it has to come back when nobody has any more.

## A. Memory that a library allocates

*M.1:* it is the library's alone and goes when the library is unloaded, though a program may still use a block it was given.

*M.2:* it is held by the library **and by every run in which the library allocated**. The library's pool notes the run whenever it allocates in it. It goes when the library is unloaded and the last of these runs has ended, whichever comes later.

| Looked at | Why not |
| --- | --- |
| A pool for each pair of library and run, as in the [sheet](proposals.md#m-by-run-and-module) | 64 KB for each program that calls a library, kept while the library stays. One pool with a list of runs keeps blocks valid just as long. *Difference:* after unloading, all of it waits for the last of several running clients |
| Hand the block to the program when it is returned | the C library cannot see what is returned |
| Free what a program forgot when it ends, as R does | cannot be told from what the library keeps for itself (T27 *m*): purpose cannot be seen ([interface](binary-interface.md#22-for-whom)) |

**So one thing remains by definition of line M:** what clients forget to give back stays *while the library stays*. It comes back at unloading. T30 *e* measures it.

*Not covered:* a program without a C library (nothing to note it by); a block that the library allocated during one program and gives to another.

## B. The 46 KB after `Exit()`

*Cause:* `Exit()` leaves without closing the libraries that the start code of the program had opened. The core ends files and memory, but the bases stay: one of `posixc`, and those of `stdc` and `stdcio` that belong to it and to the program.

*M.2:* whoever started the program closes for it **what its own start code had opened, and only that**. This is known: `__posixc_startup()` enters the program's `stdc` and `stdcio` into its `posixc` base, `__posixc_shutdown()` takes them out again, and `__stdc_program_startup()` names the program's `stdc` base. If the entries are still there after the return, the program did not close.

- It is one closing for each opening of the program. A library that opened the same base keeps its own opening, so nothing is freed under it.
- Closing is done by `dos`, after the hooks have returned, so that no C library unloads itself while its own code runs.
- With a thread still inside, nothing is closed; the bases stay, as in M.1.

*Not covered:* other libraries that the program had opened (`Exit()` leaves them open today as well); programs linked with `relbases.o`; `RemTask()`.

## Predictions

Suite 2.5, against M.1. *Not named: no change.*

| Test | M.1 | M.2 |
| --- | --- | --- |
| T30 *v*, both forms | fail | **pass** |
| T30 *u, e*: comes back | pass | pass: *the part that could be lost by this change* |
| T30 *e*, record: bytes while the library stays | 35 KB | the same |
| T16, bytes after `Exit()` | 46 KB | **below the base's 12.7 KB**; hoped for 0, *less sure*: other libraries of the program stay open |
| T27 *m*, T07, T13, T18, T03 | pass | pass |
| T25, T26, T04, T01 | pass | pass; *most at risk by B* |
| own test `outlive` | lost | whole |
| own test `cycle` | 0 | 0 |
| B1 | 130 of 131 | the same, `random_state_release` still says FAIL |

**What would refute A:** memory that does not come back although library and runs are gone. **What would refute B:** a base that is closed while somebody uses it.

## `random_state_release`

The owner agrees *provisionally* that it depends on the earlier mechanism, on two conditions: its original result is kept, and the guarantee behind it is shown to hold. The result stays in the [tables of B1](evidence/prototype-m/m1-final/b1.tsv) as a failure. The guarantee, from the head of the test: *a library that stays after its first program does not reach into that program's C library, and can be unloaded after the memory was used again.* It gets a test of its own that looks at behaviour, with a program that leaves its bindings behind on purpose as wrong case; the wrong case has to be noticed on the base.

## What runs

By the [rule](suite-versions.md#what-has-to-run-again-since-2026-12-26): own tests and the tests named above, two runs. At the end the whole suite with five runs and B1 for M.2 only. Base and R.1: T30 only.

## Corrections noted during the work

The text above is unchanged.

- **`cycle`: predicted 0, seen 78 KB for each round** (`M.2-a`). A program that loads and unloads a library again and again kept a pool for each time until its own end. *Two causes.* (1) *This implementation:* the pool stayed even when no block of it was left. Corrected in patch 0006, which counts the blocks of a library: with the last one, the pool goes. (2) *The prediction:* the test library forgets a block of its own, and once the library is gone nobody can tell it from a block that the program was given. So 0 was never owed there. The new test `tidy`, where the library gives back what it keeps, has 0; and what `cycle` holds back is all there again when the program ends.
- **Fault f3 (a base closed twice) was noticed by no test**, neither suite nor own. Closing a base that nobody else holds twice only writes into freed memory. The own test `n` was added: it counts the openings of the C libraries and has `z1` open at the end. It tells the fault from the correct form.
