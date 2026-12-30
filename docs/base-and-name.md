# When does the name go before the base? Two trials that observe

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-two-trials-that-observe-what-a-stale-number-is-and-is-not). They follow from [the right to use a file](rights-to-files-on-paper.md#3-a-right-that-was-said-and-is-ignored). **The code of the systems compared is not changed.** Sections 1 and 2 were written and published before any run.

**The question:** in which situations does the identity of who runs override, wrongly, the access that the base of the library had already set?

**Systems:** unchanged AROS (`5e07`), and the branch `evolution`. Hosted x86_64, one CPU. Programs are linked for each system.

## 1. The trials

| | Test | What it does |
| --- | --- | --- |
| **1** | [`twobase`](../tests/part-2/twobase.c) | a process of the program opens `posixc` itself, *and* calls through the program's base. Kinds: *p* plain process; *c* with a CLI; *n* without an own library; *t* a thread of `pthread_create()` |
| **2** | [`byhand`](../tests/part-2/byhand.c) | [a library](../tests/part-2/byhandlib.c) calls `OpenLibrary("posixc.library")` itself in its first client's call and keeps that one base. Client B calls while A lives (*a*), and after A has ended (*first*, then *b*) |

**The program's umask is 9 and the process's 27, A's 9 and B's 27** (decimal). So `umask()` tells whose state answers.

## 2. Predictions

*By reading.* -1 is an error.

| | Case | Unchanged | `evolution` |
| --- | --- | --- | --- |
| **B1** | *n*: program's base, program's number, umask | right, 9 | right, 9 |
| **B2** | *p*: program's base, **program's number** | right | **-1** |
| **B3** | *p*: program's base, umask | 9 | **27** |
| **B4** | *p*: a file opened through the program's base | the program can use it | **the program can not;** it is gone when the process closes its library |
| **B5** | *p*: own library closed, then as B2, B3 | right, 9 | right, 9: *the same call through the same base answers otherwise than a moment before* |
| **B6** | *p*: own base, program's number (F128) | works, a loan | -1 |
| **B7** | *c* | as *p*, but B6 gives -1 | as *p* |
| **B8** | *t* | right | right, one state for all |
| **C1** | the library's base is A's own base | yes: one base for each task | yes. *Then nothing in the base tells the library from the program* |
| **C2** | B's call, **B's number** | **-1**: A's table | right |
| **C3** | B's call, A's number | works, a foreign file | -1 |
| **C4** | B's call, the library's log, opened in A's call | right | **-1** |
| **C5** | B's call, umask | 9, A's | 27 |
| **C6** | A again, after B | right | right |
| **C7** | A has ended, B is the next program in the Shell | *not sure:* the base stays, held by the library | as C2 to C5 |

**What would refute the hypothesis of section 3 there** (a base that the program opened leads to the program): C1 and C2 together. The library then calls through a base that the *program* opened, and the name is needed to serve B.
