# Complementary round: results of T20 to T27, and the baseline B1

2026-12-26. [Design, grounds, predictions, review](complementary-test-set.md), published first. [Evidence](evidence/complement/README.md). Upstream and R1 on the common base. *Pass*: observed in the valid runs made. No ranking, no choice.

**Violation shown** and **difference detected** are kept apart, as the owner asked: *fail* is used for grounded, mandatory entries; *differs* for assumptions and open questions.

## In short

- **Threads of a normally linked program share its state** (T20 *o*). **Linked with `relbases.o` they do not:** umask, random sequence, handlers and exit functions are separate, and a stream opened by a thread **crashes the system** when `main()` closes it after the thread's end.
- **What a program leaves behind reaches outside as long as a library holds its base:** its directory, its file lock, unwritten data, the file itself (T25 *l*). On both systems.
- **A program after one that left by `Exit()` or left a base open** finds its umask, errno and locale upstream (T25 *e, u*). R1 repairs that.
- **Keys and slot numbers used again show old values**, or crash an unrelated library (T22). On both.
- **Two clients of one library with one base:** the second is served, the first one's descriptor is not (T23 *c_one*).
- **Several copies of a program at once, and a program that detaches, work** (T23 *p*, T24 *a*).
- Unloading by another process **changes that process's directory** (T26 *d*), and in 3 of 40 runs the file handler crashed.

## Results

5 runs for each case. All verdicts are the same in every run unless noted. 870 runs in the campaign.

| | | upstream | r1 |
| --- | --- | --- | --- |
| **T20** *o* | all eight properties | pass | pass |
| *r0*, no thread | stream at exit | **fail** | **fail** |
| | the other seven | pass | pass |
| *r* | descriptor, locale | pass (d) | pass (d) |
| | **mask, random, handler, exit function** | **fail** (d) | **fail** (d) |
| | **stream** | **fail**, crash (d) | **fail**, crash (d) |
| *l_one, l_each* | client's descriptor from a thread | pass | pass |
| **QA-041** | the two forms of linking agree | **fail** (d) | **fail** (d) |
| **T21** *p, q, f, t* | memory; destructor | pass, 0 bytes for each of 5000 | the same |
| *k* | foreign process with a key | **fail**, 528 bytes each | **fail** |
| *r* | `relbases.o` | **fail**, 33 KB each | **fail** |
| **T22** *a* | new key reads NULL: other task, `main()` | **fail** | **fail** |
| *b* | after a reload | **fail** | **fail** |
| *c* | slot number passed to another library | **fail**, crash (c) | **fail**, crash (c) |
| **T23** *p* | three at once | pass | pass |
| *n* | nested: **errno** | **fail** | **fail** |
| | nested: the other six | pass | pass |
| *c_one* | descriptors of two clients | **fail** | **fail** |
| *c_each* | all; own mask and errno also in *c_one* | pass | pass |
| **T24** *a* | returns, works on, end, other | pass | pass |
| *b*, reported | process that outlives its program | crash 5 of 5 | crash 5 of 5 |
| **T25** *e, u* | mask, errno, locale | **fail** | pass |
| | handler | pass | pass |
| *s* | `_exit()` | pass | pass |
| *l* | directory, lock, data, file | **fail**, all four | **fail**, all four |
| **T26** *a* | all six | pass | pass |
| *d*, reported | directory of the process that unloads | **differs** | **differs** |
| **T27** *m*, reported | library's memory after its client | no loss seen | no loss seen |
| *x_one*, reported | status after a callback that uses L | **differs** | **differs** |
| *x_each, q*, reported | | as expected | as expected |
| **P1** | `pthread_sigmask()` | **fail**: -1, ENOSYS | **fail** |

**(d)** The judge says *inconclusive*, since the program crashes before it ends. The verdict rests on a [diagnostic](evidence/complement/README.md) made *after* the campaign: the same program with either the descriptor or the stream, 5 runs each on both systems. Without the stream it ends, and all other properties can be read. With it, it crashes in `fclose()`, 10 of 10. By source the `FILE` lies in the pool of the thread's base, which is deleted with the thread. *Shown for the stream: where. Read: why.*

**(c)** Second form of the test, see below.

## A fault of ours, found after the campaign

**T22 *c* passed at first, on both systems, and should not have.** We freed the slot number that the next library uses *first*. The generated code is vulnerable at its *second* one. The original probe has a switch for that, and the design overlooked it. Neither reviewer saw it, nor I, although the controls worked: **they only showed that a planted value is noticed, not that the case is reached.** It came out because the pass contradicted a published prediction. Repaired and run again with controls: crash, 5 of 5 on both.

*This change was made after a result was known.* The expectation is unchanged; the first result stays in the evidence.

## Predictions

| Predicted | Observed | Class |
| --- | --- | --- |
| T22 *c* fails | passed, then failed | **test**, above |
| T20 *r*: stream passes | crash | **prediction.** I had written myself that the `FILE` lies in the thread's pool, and did not apply it |
| T25 *e, u* upstream: handler fails | passes | **prediction.** The same mistake as in T19: handlers belong to stdc's base, which each opener has for itself |
| T26 *a* upstream fails | passes | **prediction.** The base that B uses is still open when the library goes. *Read, not isolated* |
| T27 *m_one* in r1 lost; *m_each* lost | no loss seen | **insufficient evidence.** The program filled memory, but nothing shows that it got the block. Not "kept" |
| T27 *x*: no difference; after the controls: differs | *one* differs, *each* not | half |
| T24 *b*: no difference, or a crash | crash | held; it had been left open |
| all others | as predicted | held. Weak confirmation, most were read from the source |

## Causes worth keeping

- **T26 *d*, T25 *l*, directory:** `chdir()` keeps the former directory in the base, and puts it back when the base is *closed*: in the process that closes. That process gets the program's old directory, and the lock of its own is given up. **The rare crash** (1 of 10 in the campaign, 2 of 30 in extra runs) is at the same place in the file handler as that of the [late `Flush()`](#b1-the-state-before-any-change). *Probably the same cause; not shown for this case.*
- **T24 *b*:** a process whose code goes on after its program has ended uses the program's variable with the C library's base. That base is no longer valid. *This is the case of drivers and residents; the answer belongs to E6.*
- **T27 *x_one*:** the second exit function asks the base that is current *now* for the status. L has changed what is current.

## B1: the state before any change

131 of upstream's own tests, 3 runs each, on three systems. Recorded, not judged. [Table and log](evidence/baseline/README.md).

- **130 give the same result in every run on all three.** 106 of them report no failure; 24 fail, or do not end, everywhere: these are upstream's state today, or by design (`abort`, `assert`, `raise` end the guest). A later difference here can be attributed.
- **`norootreltest` did not end in every run**, on two of the systems.
- Left out by name: 13 tests that need a keyboard, a terminal or a helper of their own.

**`norootreltest` led to a cause.** It looked like a regression of the `close()` candidate: 0 of 3 ended, against 2 of 3. With 20 runs each it is 7 without, 7 with the same source rebuilt, 6 with. The test forces unused libraries out of memory, and so does `Avail FLUSH`, which alone is enough **on an unchanged system**: 5 of 16 ended. Going library by library, every failure was at `png.library`. Its posixc base was opened by a process that has ended; `close()` then calls `Flush()` on that process's output. **Without that one call, 24 of 24 ended; with it, 13 of 24** ([evidence](evidence/late-flush/README.md)). It is the foreign flush of [ISSUE-0003](../AI_context/issues/ISSUE-0003.md), until now seen only in our own test programs. Not repaired: what belongs there depends on whose output it is, which is the question of the architecture (T07, T25).

## The repair of `close()`

[Candidate](../patches/posixc-close-race.patch), local, against posixc 0.57 of `a6367f8b2c`. It makes four operations one step each under the table's lock: taking a number out (before the handle is closed), looking up and counting for a copy, exchanging in `dup2()`, and copying the table for `vfork()`.

| Gap | Unchanged | With the candidate |
| --- | --- | --- |
| order in `close()`, T06 | crash | none in 20 runs under load; 1029 copies made during a close, all correct |
| the same in `closedir()` | crash | none in 10 |
| `dup()`: between look-up and counting | crash, with a wait put there | none, with the same wait |
| `vfork()`: copying the table | crash 2 of 3, with a wait | none in 4, with the wait |

**Regression.** All of T01 to T27 on upstream and on R1, each with the candidate, 868 runs: **the same verdicts as without it**, except T06, and T01 *b*, which used to crash now and then and passed in these two runs.

**T06 in its published form gives *invalid*, not *pass*.** The candidate refuses the copies that T06 hopes for, so (almost) none is made, and the judge does not take that as proof. The proof is the diagnostic form D06, the same program with legitimate copies too: the first line of the table. *T06 should take that form for good; that changes a test, so it is proposed, not done.*

 B1: no difference that comes from it.

One run of T23 *c_each* was *inconclusive* with the candidate. A line was missing in our log: two processes append to it without a lock. Both programs had ended normally; 80 further runs on four systems lost none. A fault of our log, not repaired.

**State: qualified for hosted x86_64 with one CPU, as an independent repair.** Its cause is shown, it has no regression of its own, and the failures in its tests have a determined origin. *Not covered:*

- other targets and SMP: **not run**. By our rules it may not be proposed upstream before;
- F05 and F06: a descriptor used by `read()` or `write()` while it is closed, and `utimes()`. The candidate does not claim them;
- together with upstream's #2922, which changes the same area;
- waits were put in by us for two of the four gaps. That these also happen without a wait is likely, not shown.

**The reference configuration stays the original.** The corrected base would be called `5e07+close1` (posixc sha256 `8a312dc072bb…`). Whether all lines are built on it is the owner's decision. *I recommend it:* otherwise T06 stays a crash for each of them, and says nothing about their design.

## Is the set sufficient to compare?

By the four [criteria](coverage-review.md#7-when-it-is-enough) fixed before this round:

| | Met? |
| --- | --- |
| **1** a valid result for each test, or a gap accepted by name | **yes, if the owner accepts the gaps below** |
| **2** each wrong idea caught by a test that has been seen to fail | **seven of ten by a real system; two only by a wrong case; one half** (table) |
| **3** a judged test for each responsibility A to J, a reported one for K | **yes** |
| **4** B1 stored | **yes** |

| Wrong idea | Seen to fail |
| --- | --- |
| what is left is lost | T15, T16 (r1) |
| references outlive their object | T18 (r1), T22 |
| everything belongs to the opening | T08, T17 (dw2) |
| state belongs to the task | T10, T19 *n*, T23 *n* |
| each worker has a state of its own | T20 *r* |
| the end is noticed only by the program's own end code | T25 *e, l* |
| one state for all | T07, T10 |
| everything ends when the Shell's call returns | T24 *a*, **only by its wrong case** |
| client's state switched on and not put back | T23 *c*, T27 *q*, **only by their wrong cases** |
| the run is recognised by its code or return address | return address: T01, T25 *u* upstream. **Code shared by several runs: not caught** |

**My assessment: sufficient to compare prototypes, not to accept a solution.** Needed for that is the owner's acceptance of four gaps, by name:

1. **code shared by several runs** (T23): no supported way to build such a C program on x86_64 is known to us;
2. **end by a signal or a break** (T25);
3. **memory of a library after its client** (T27 *m*): the test can show loss, not that nothing was lost;
4. two wrong ideas are caught by wrong cases only: a prototype that has one of them would be the first real system to try the test.

*What speaks against my assessment:* I wrote the tests, and in this round again a fault was found only because a result surprised me. A fault that agrees with a prediction would not have been noticed. Prototypes should therefore be looked at beyond this set.
