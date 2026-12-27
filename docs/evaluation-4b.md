# Evaluation at the end of stage 4B

2026-12-27. For the owner's deliberation on line M, before any definitive implementation. The [closed list](contract-decisions.md) is worked through; each question ends as *shown*, *not met* or *a decision of the owner*. **4C is not begun, nothing goes upstream.**

## In short

- **Recommendation: confirm M as the direction, with one test before any other code of 4C.**
- **The largest unknown is answered.** Who created a thread, who is responsible for it and for whom it works *can* be kept apart within M, for threads of `libpthread`, without a statement by the library.
- **No result of 4B refutes M.** One condition under which it would fall is *not refuted either*: a library's files are closed while others are kept from running ([A below](#what-can-still-compromise-the-architecture)). It should be tested first.
- **What M cannot do**, and no way within it is known: keep a block that a client got from its own `malloc()` and that a library uses after the client's end.
- **All this rests on a prototype, our own test library, and x86_64 with one processor.**

## How far the evidence reaches

| | |
| --- | --- |
| **Reference** | hosted x86_64, one processor, `5e07+close1`, throw-away prototype |
| **All changes of 4B together** ([w](s5-results.md#whose-is-a-thread-that-a-library-creates)) | the whole suite gives the same verdicts as M.2-b, one run, without the "share" libraries and T08 "a half" |
| **m68k** | the core works ([A5](a5-m68k.md)); *not qualified*: damaged memory of undetermined origin, with the control too |
| **Several processors, AArch64** | nothing |
| **Real libraries** | none with state or threads of its own has run. *Mesa's form* is the form of its linking, not Mesa |

*Runs are few*, one to six for each case. They show that something can work or fail; they are no statement about rare failures.

## List 1: guarantees shown

*On the prototype. "By" says who makes it true: the **system**, or the **contract** only, which a library has to follow.*

| Guarantee | By | Evidence |
| --- | --- | --- |
| A library's memory and files stay after the client that caused them (G3) | system | [G3](s5-results.md#the-rest-of-s5-g3-and-g4), 20 of 20 |
| A block that a library gave to one client reaches a later one, *also when the library is unloaded* (*h2*) | system, for clients that use the C library | [S2](s2-holders.md) |
| A block that the library allocated, copied or reallocated itself is the library's | system; *that it does so:* **contract** | [memory](memory-handed-over.md), 18 of 18 |
| A client's memory is back when it ends, *also while a thread of the library lives* | system | [w](s5-results.md#results), 3 of 3 in both forms |
| A library's thread goes on after its client, with its own memory and files | system, for `pthread_create()` | the same |
| It never reaches another client's files | system | T31 *c, g* |
| It can work for different clients | **contract:** the library copies the descriptor in the client's call | T31 *c2, e2, pc* |
| The client and the library never have the same number; `select()` works for a library's files, *old binaries included* | system | [S3](s3-numbers.md) |
| A program that ends by `SIGINT`, `abort()` or CTRL-C leaves nothing behind (G2) | system | T25 *b* |
| No state of an unloaded library shows in its successor | system | [S4](s4-end-of-a-library.md), 25 of 25; m68k too |
| Constructors before `main()`; two libraries that use each other | system | T33 *p*, T32 |
| The tests notice two faults put into M (G4) | - | [G4](s5-results.md#the-rest-of-s5-g3-and-g4) |

## List 2: insufficiencies

**None of these is accepted by being listed.**

### What can still compromise the architecture

| | Not met | Why it matters | What would settle it |
| --- | --- | --- | --- |
| **A** | **Nobody waits under `Forbid()`.** M closes a library's files when it is unloaded, and `Close()` waits | It was named beforehand as a condition under which **M falls**: closing cannot be put off to somebody who may wait. In the case tested nothing broke, *by the order of steps in `genmodule`*. No other way was tried | a prototype that closes before the end is decided, or hands the files to a process that may wait. *First of all* |
| **B** | **A client's plain block, used by a library after the client's end, is lost** (*m0*, now *m* too) | the contract asks for it where the interface says so. M cannot see it happen. With *w* it is lost also while a worker lives, where it survived before by accident. *Programs that work today could stop working* | the owner's [question 2](#list-3-questions-for-the-deliberation); a look at real libraries |
| **C** | **A task that was not made by `pthread_create()` has no known responsible.** A process without a CLI that opens the C library is taken for a thread and crashes ([T24 *b*](s5-results.md#t24-b-a-process-that-opens-the-c-library-itself)); a library's `CreateNewProc()` cannot be told from the program's | the crash is in the base already. The guess must not pass into definitive code, *and what replaces it is a change of behaviour* for processes that rely on borrowing | [question 3](#list-3-questions-for-the-deliberation); then a test of its own |
| **D** | **The order between a client's end and a thread that works for it** | designed, not shown: no run is known to have hit the moment | a test that stops the thread exactly there; several processors |
| **E** | **No real library** has profited from M. The reason for M is a library with state of its own | if there are few, a smaller change might do. If they rely on B, M breaks them | one with state and one with threads, *early in 4C* and not only in 4D |
| **F** | **QA-107:** a program whose thread computes and never waits does not end | the same on every system tested. It does not speak for or against M; **the limit is not accepted** | no safe means is known in AROS |

### Prerequisites outside M

- **Slots** (F25): M reads slots at every call, and [is affected](slots-and-m.md). The repair exists as a candidate and is not qualified. *For a later integration it depends on F50*, for with it the crash of F50 comes more often.
- **`libpthread` keys** (F23, F24): not begun.

### Matters of implementation

*Unmet too, but another construction within M can meet them, as far as we can tell.*

| | Seen | Asked for |
| --- | --- | --- |
| Memory held for a forgotten block of 100 bytes (M4) | 16.7 KB; m68k 28 to 42 KB in 25 rounds | 5 KB |
| Fixed cost of a library in use, form *one* (M6) | 30 KB | 8 KB |
| Opening fails late: memory lost (S4) | 12 KB each time, base 0.2 to 4 KB | 0 |
| `malloc()` in a library | about 1.75 times the base's time, M.2 | not set |
| Unloading while a thread of the library lives | cancels the thread | refused (U1, U3) |
| Generated start code called the C library before it was open | crash on m68k, corrected | never |

*Way for M4 and M6:* one pool for all modules with a list of blocks for each. **Not run.**

### Of undetermined origin

- **m68k:** [damaged memory](a5-m68k.md#not-explained-memory-is-damaged-after-fetchgone) (F53). Must be cleared before m68k counts.
- **T24 *b* on s5b** does not crash, and nobody knows why. It is counted as no evidence.

## What the system enforces, and what it only asks for

One memory is shared by all in AROS. M decides **who owns** memory and files, and **when they go**. It cannot prevent wrong use.

| The system makes it true | Only the contract asks for it |
| --- | --- |
| owner and end of what the C library gave out | nobody uses a block whose owner has ended |
| a number leads to its owner's file, or to an error | a library copies a descriptor that it wants to keep |
| state of a run is withdrawn before the next begins | a library owns what it keeps beyond a client |
| a thread's default responsible, by the code that started it | a library forgets a client's functions when the client closes it |

**Who breaks the right column can damage others**, with M as today. M makes some of these mistakes *visible earlier*, for memory really goes.

## M against its conditions

Set in the [evaluation of maturity](prototype-m2-maturity.md#what-can-still-compromise-the-architecture), before the runs.

| | M falls if | Now |
| --- | --- | --- |
| **S1** | slots cannot be guaranteed empty | candidate repair works in first runs; not qualified |
| **S2** | every rule that keeps *h2* holds memory without a limit | **does not hold:** it all comes back with the client. The *amount* is over the limit |
| **S3** | neither way to `select()` is acceptable | **does not hold:** a third way needs neither |
| **S4** | closing cannot be put off to somebody who may wait | **open** (A) |
| **S5** | creator, responsible and beneficiary cannot be kept apart by any means within M | **does not hold** for threads of `libpthread`; for other tasks a statement at creation is needed (C) |

## Recommendation

**Confirm M**, neither as final nor without conditions.

- **Why not revise or abandon:** three of five conditions are cleared by experiments, two of them against my own earlier doubt. What fails is mostly construction. R would lose a library's own memory and files by its definition; nothing in 4B makes that better.
- **Why not without conditions:** A is untested and was declared decisive before. E means that the benefit is shown for our own library only.

**Proposed order, if you authorize 4C:**

1. **A**, on the prototype, with a prediction first. *If closing cannot be put off, M comes back to you before anything else is written.*
2. **One real library with state of its own and one with threads**, on the prototype (E, B).
3. Qualification of the slot repair.
4. Then the parts as [planned](stage-4-proposal.md#4c-definitive-implementation): identity and end of a run, memory, files and numbers, libraries, threads.

*The prototype does not become the code.* Steps 1 and 2 write no definitive code.

## Risks

| | |
| --- | --- |
| **Reach** | M touches `genmodule`, `lddemon`, `dos`, `stdc`, `stdcio`, `posixc`, `libpthread` and now `fd.library`. Large for upstream, which wants small independent changes |
| **Compatibility** | libraries with a base for each client have to be linked again (D8). `dup2()` to a number held by a library is refused, where today it succeeds and mixes the files |
| **Selection of tests** | one library, written by us, by the same hand that wrote the prototype |
| **Several processors** | the prototype counts and searches in places that are not safe there |

## List 3: questions for the deliberation

1. **The direction:** confirm, revise or abandon M? *I recommend confirming, with step 1 as a condition.*
2. **A client's block kept beyond the client (B):** is the rule *"what a library keeps beyond a client it has to own: allocate, copy or reallocate"* acceptable, knowing that nothing enforces it? The alternative is a call by which the library declares it. *I recommend the rule, and the call only if a real library is found that needs it.*
3. **Plain processes (C):** shall *thread* be only what was created as one, so that every other process that opens the C library gets files of its own? It changes behaviour for processes that borrow their creator's files today. *I recommend yes, after a search for such processes.*
4. **Numbers:** is refusing `dup2()` to a library's number an acceptable price? And may D5's restriction to newly compiled modules be dropped, since the numbers no longer need it? *I recommend yes to both.*
5. **Memory:** do the limits M4 (5 KB) and M6 (8 KB) stay as goals for 4C? *I recommend yes.*
6. **QA-107:** it stays mandatory and not met. *Nothing to decide now;* it needs your answer by name in 4D.
7. **4C:** do you authorize steps 1 and 2 only, or the whole order?
