# When does the name go before the base? Two trials that observe

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-two-trials-that-observe-what-a-stale-number-is-and-is-not). They follow from [the right to use a file](rights-to-files-on-paper.md#3-a-right-that-was-said-and-is-ignored). **The code of the systems compared is not changed.** [Results](#3-results). Sections 1 and 2 were written and published before any run.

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

## 3. Results

**All as predicted, on both systems;** three equal runs each ([output](evidence/part-2/base-and-name.txt)). C7, of which we were not sure: B is served as in C2 to C5, on both. *A first run of trial 2 crashed on both systems by a fault of our client, in a print format; it is left out.*

**Trial 1.** A process with a library of its own calls through the **program's** base:

| | Unchanged | `evolution` |
| --- | --- | --- |
| writes to the program's number | right | **error** |
| umask | the program's | **its own** |
| opens a file there | the program can use it | **the program can not** |
| the same calls, after it closed its own library | the same | **right: the answer has changed** |

**Trial 2.** One base, opened by hand by a library in A's call. *It is A's own base, the same address.* In B's call:

| | Unchanged | `evolution` |
| --- | --- | --- |
| B's number | **error** | right |
| umask | **A's** | B's |
| opens a file for B | **B can not use it** | right |
| A's number, given by B | **A's file is written** | error |
| **the library's own log** | right | **error** |

## 4. When the name goes before the base

| Situation | The name first is |
| --- | --- |
| the caller has no state of his own | without effect; the base decides |
| the child of `vfork()` | right: it *said* that name |
| a library with one base, and a number of the client of the moment | **right.** This is what unchanged AROS does not do |
| a process with a library of its own, through the program's base | **wrong** (F130) |
| a function of the program, called by a library's thread | **wrong** (F129, T31 *f*, run before) |
| a library with a base opened by hand, and *its own* file | **wrong** (F131) |

**What the three wrong rows have in common:** whoever calls has a state of his own *for another reason*, and that alone redirects his call. **To have a state is no declaration.** The change of answer in trial 1 shows it best: opening or closing an unrelated library decides where a call through the same base goes.

## 5. The hypothesis is refuted as it stood

> **Corrected on the same day:** "can not be told apart" was too strong. In trial 2 `dos` had *begun a program*, in trial 1 the caller only had a number. The system knows the difference, our implementation merges it ([declarations](declarations-on-paper.md#4-one-rule-tried-on-all-known-cases)). It stays true for a plain process as client B, and for the log (F131).

*"A base that the program opened leads to the program."* In trial 2 the library calls through just such a base. With that rule B's number would fail again, as in unchanged AROS.

**So neither order is right, "name first" or "base first".** Compare the two trials: the caller's name is X, X has a state, the base was opened by P.

| X asks | Trial 1 wants | Trial 2 wants | Can the system tell them apart? |
| --- | --- | --- | --- |
| a number that only X has | X | X | no need |
| a number that only P has | **P,** handed over | P for the log; **an error** for A's file | **no** |
| `umask()`, a new file | **P** | **X** | **no** |

The two calls look the same from outside. What differs is an intention: a *program's* process that shares, or a *library* that serves. **The base opened by hand does not say that a library is calling.** The openings that genmodule writes do say it, on `evolution`.

*This is the owner's distinction once more:* the system can not be asked to deduce what nobody made observable.

## 6. How much this weighs

- **Who opens `posixc` by hand?** In the AROS tree at `5e07`, only the C library itself, the startup code and a test; in the contributions nobody. *Searched for the literal name in the call; a name in a variable would be missed.* Drivers of AHI open `stdc` that way, and `stdc` has no files.
- **F131 is a loss against unchanged AROS all the same,** in a legitimate form, though no user of it is known.
- **F130** is one too. [No process of that kind was found](processes-without-a-cli.md) in the tree.
- T31 *f* is the most likely of the three in real programs: a library's thread that calls back.

**What the trials do not show:** other targets, several CPUs, streams (`FILE`), a library that was given a base by its client.

## 7. What follows, and what does not

- The fault is named more exactly than before: *a state of one's own is taken for a declaration of whom one works for.*
- **For library calls through generated openings** the fact is kept already. Whether it may then decide is a question for the rule of access, not answered here.
- **For a base opened by hand nothing can be decided without a loss on one side.** Which side is the contract's matter, and the owner's.
- *Nothing is proposed for code.*
