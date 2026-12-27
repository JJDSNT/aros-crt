# S3: numbers of a library's files

2026-12-26, stage 4B. *Question and predictions were written before any run.* **Throw-away code, no proposal.**

**Question.** M keeps a library's files apart from the program's. The prototype gives them numbers from 16384 on, and `FD_SET()` then writes outside its set of 64 bits. So far two ways were known, both with a larger set, *and none for old binaries* ([before](m2-directed-checks.md#select-and-the-numbers-is-there-a-way-or-do-we-only-hope-for-one)).

**What had been overlooked:** `fd.library` gives every number above 2 out *once in the whole system*, also today. Two living programs do not share one. So a separate range was never needed to tell files apart: **a number from the same source, and a note of which module it belongs to, says the same.** That is way S4 of the table, without a larger set.

**Experiment** [`s3`](../patches/prototype-m/faults/s3-one-space-of-numbers.patch): `FD_Alloc()` for a module, and a map from number to module. No header changes.

## Predictions

| | M.2-b | s3 |
| --- | --- | --- |
| `select()` for a library's own file, both forms; *the set is the old one, so this is also the answer for old binaries* | number 16384, set for 64 | **fits, answers 1** |
| *clash*: the client's 20 files never have the library's number | 0 the same | 0 the same |
| *clash*: the client asks for that number with `dup2()` | refused, `EBADF` | refused, `EBADF` |
| the library writes to its own and to the client's file | each right | each right |
| T07, T08, T29, T23 *c* | pass | pass |

**Price, by reading:** a program finds numbers taken that POSIX would give it ("the lowest that is free"); *true today as well*, for numbers that other programs hold. `dup2()` to a number that a library holds has to be refused, where POSIX allows it. More than 61 files open in the system, and `select()` is out of the set again, *as in the base*. A number that a socket of somebody else held, and that a program put a file of its own on, could go to a library when the socket is closed: not solved.

## Results

Two runs for each system and form ([own tests](evidence/s3/own-tests.txt)); T07, T08, T23, T29 two runs each on M.2-b and s3 with the test libraries linked for M ([verdicts](evidence/s3/T07-T08-T23-T29.txt)), without the *share* libraries and T08 *a half*.

| | Base | M.2-b | s3 |
| --- | --- | --- | --- |
| `select()` for the library's own file, set of 64 | answers | does not fit (16384) | **fits (3 or 4), answers** |
| client asks for the library's number with `dup2()` | **gets it; the library's next line goes into the client's file, without a word** | refused | **refused** |
| library's and client's file | the library's stays empty | each right | **each right** |
| T07, T08, T23, T29 | - | 50 of 50 pass | **50 of 50 pass** |

**All predictions held.** *Two faults of our own on the way:* s3 crashed in form *each*, for it took the base of `fd.library` before it was opened, corrected ([S4](s4-end-of-a-library.md)); and a first campaign used test libraries that were not linked for M, and counts for nothing.

## What follows

- **Shown, on the prototype:** a library's files need no range of numbers of their own. `select()` works *without a change of a header, also for binaries that exist*, as far as the numbers stay below 64, *which is the limit of today's system*. **D5 is no longer needed as a protection**, and ways S3 (larger set) and "not offered" lose their reason. *For the owner to confirm.*
- **Price:** `dup2()` to a number that a library holds is refused; POSIX allows it. Today it succeeds and mixes the files.
- **Goes with K1:** `fd.library` becomes necessary for a library's files. On the prototype a library cannot open a file without it.
- **Open:** a program's file on a number that a foreign socket had held (above); more than one processor.
