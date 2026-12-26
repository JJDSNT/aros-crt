# Second test set: own and shared resources of libraries

2026-12-25. Authorized by the owner after the [first comparison](qualification-1.md). **Expectations, controls and predictions were fixed here before any of this was written or run.** [Results](qualification-2.md). General rules (situation and provocation, verdicts, controls, 5 runs, 60 s, divergences): [first test set](first-test-set.md). Systems, guest and compiler are the same.

## In short

- **One question in the middle:** can *one* library use its own file **and** work on its clients' files, for every client? T07 and T08 ask both of the same library.
- **Two forms of that library**, same source, same promises: *one* base for all (the ordinary form), and a base for *each* client (the form of z1). The expectation does not depend on the form.
- **T01c** and **T18** come from the first comparison: one found by a diagnostic, one known from a probe of R1. Their results are therefore no independent predictions.

## The test library L

Written down before the code; it is what L promises to its clients:

| Function | Promise |
| --- | --- |
| `QOwnOpen(path)`, `QOwnWrite(text)` | L opens a log *of its own*, and writes to *that log*, whoever calls |
| `QOwnStream(path)`, `QOwnPrint(text)` | the same with a `FILE`, written out at once |
| `QOwnNumber()` | number of the log. Only for the test: B puts its own file on the same number in *its* table, which any program may have by accident |
| `QFdWrite(fd, text)` | writes to the descriptor *of the calling program* |
| `QFail()` | calls a C function that fails, returns -1, and *errno tells the caller why* |
| `QFailQuiet()` | the same without errno, for the wrong case |

L keeps its log in an ordinary static variable, as a library author would. It uses nothing internal.

## Tests

**A** loads L. **B** is another program. *Same* or *other* process.

### T07. L's own file (QA-105; after A's end QA-054)

| | |
| --- | --- |
| **Situation** | in A's call L opens its log. B puts a file of its own on the same number, calls `QOwnWrite()`, then writes to its own file |
| **Cases** | *a:* A still runs, B in another process. *b:* A has ended, B in another process. *c:* A has ended, B in the same process. Each with number (*n*) and stream (*s*), and with both forms |
| **Isolation, all cases** | B's file holds only B's text, L's log nothing of B's own |
| **Continuity, case a** | L's text for B is in the log. **In b and c it is reported only** (E4 is open) |
| **Must arise** | log open; B's file on that number; L still in memory |
| **Must pass / wrong case** | A alone does both / B writes L's text into its own file |

### T08. The client's file (QA-043)

| | |
| --- | --- |
| **Situation** | a program writes to its file, lets L write to it, and writes again |
| **Cases** | *a:* A itself. *b:* B in another process while A runs. *c:* as b, on number 1, B's output. *d:* B in the same process after A's end. With both forms of L, and with **z1**: `gzdopen()` on a copy of the number, writing without compression |
| **Expected** | the three texts in the client's file, in order. Nothing in A's output |
| **Must arise** | L in use by A (b, c), or still in memory (d, form *one*) |
| **Must pass / wrong case** | the program writes all three itself / L writes to its log instead |

### T17. The caller reads errno (QA-045, second half of T11)

| | |
| --- | --- |
| **Situation** | errno is 0; the program calls `QFail()` and reads errno |
| **Cases** | *a*, *b* and *d* as in T08, both forms |
| **Expected** | the value that the program gets when the same C function fails in its own code |
| **Wrong case** | `QFailQuiet()` |

### T01c. Output of the next program, a third party in between (QA-001)

| | |
| --- | --- |
| **Situation** | as T01b. Between A's end and B, somebody else opens a file and leaves 5 bytes in its buffer |
| **Expected** | B's line is in B's file; the third file holds its owner's 5 bytes and nothing more; A's file only A's line |
| **Provocation, recorded** | the third file gets the memory of A's handle |
| **Must pass / wrong case** | without the library / B's output is the third file |
| **Origin** | a diagnostic of the first comparison. **T01b stays as it is, with its *inconclusive*** |

### T18. Memory of somebody else (QA-106)

| | |
| --- | --- |
| **Situation** | a process that uses no C library itself opens and closes freetype2, as the Shell or any program may. A command unloads it. An owner then allocates 8 MiB in blocks of 512 bytes, all zero. A program runs, in which `close(999)` fails |
| **Expected** | the owner finds all its memory unchanged. The program reads the errno of its failure |
| **Must arise** | library was loaded and is gone; the owner has its memory; the function failed |
| **Must pass / wrong case** | no library is used / the program writes 4 bytes into the owner's memory |
| **Why it is independent** | the owner looks at *its own* memory. Nothing asks for errno's address, slots or bases |
| **Limits** | a write is seen only if it hits memory that the owner has got again, and changes it. A crash is *inconclusive* |

## Predictions

By reading and from earlier experiments. *f*: known from the finding that led to the test.

| | Upstream | Upstream + R1 |
| --- | --- | --- |
| **T01c** | fail *f* | pass *f* |
| **T07**, one base | a, b pass. **c: fail**, B takes over the base in which the log is | a, b, c pass |
| **T07**, base for each client | **a, b, c fail** with the number: L's number is looked up in B's table and is B's file. With the stream: a uncertain; b, c may crash, since A's base has gone | the same |
| **T08**, one base | a passes. **b, c fail**: b with an error, c into A's output. **d passes** *because of the defect of T01* | a passes. b, c fail. **d fails**: B now has its own base, L still looks in A's |
| **T08**, base for each client, and z1 | a to d pass | a to d pass |
| **T17** | all pass | all pass |
| **T18** | pass *f* | **fail** *f* |

**If this holds, neither form of L can keep all its promises on either system**, and R1 exchanges one failure (T07 c) for another (T08 d). That would be the most useful result of this set. It would say nothing yet about whose fault it is.

## What is judged, and what is not

- **A failure says that a promise is not kept.** Whether the C library, the generated code, or the way L is built is the cause is written *beside* the verdict.
- **L is ours.** The promises of a library that we wrote bind nobody else. T08 therefore has z1 beside it. For T07 there is no real library yet: known ones (Mesa's log) are too large. *This is a limit.*
- B's file on L's number is provoked on purpose. By chance it happens whenever both opened equally many files.

## After this set

Evaluation with the owner, and a proposal how to complete the comparison with the real reference models. Not begun: T05, T06, T09, T10, T13, current upstream, deadwood2's line.
