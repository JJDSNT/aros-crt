# S3: numbers of a library's files

2026-12-26, stage 4B. *Written before any run.* **Throw-away code, no proposal.**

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
