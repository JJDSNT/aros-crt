# Fourth test set: T05, T06, T13, the rest of T17, and the start state

2026-12-26. Authorized by the owner after the [third set](qualification-4.md). **Expectations, grounds, controls and predictions are fixed here before the code is written or run.** Rules: [first test set](first-test-set.md); meaning of a pass: [decisions](contract-decisions.md). Systems: **upstream** and **r1** only, on the [common base](third-test-set.md#systems). 5 runs for each case; T06: 3.

This completes the set planned at first. **It does not show that the set is enough**; that is examined apart, in a review of coverage.

## T05. A program ends although its thread is blocked (QA-036)

Situation, expectation and ground: [first set](first-test-set.md), unchanged. *a:* thread in `read()` on an empty pipe whose writing end the program holds. *b:* thread waits for a mutex that `main()` holds. *c:* thread waits on a condition.

- **Situation arises** when each thread says that it is about to block, and half a second has passed.
- **Judge:** a separate process, 10 s after that. Two properties: **ends**; **file**: a file that `main()` left open can then be deleted.
- **Must pass:** `main()` first releases the thread and joins it. **Wrong case:** released and joined, but `main()` never returns.
- **Predicted**, both systems: **a and b do not end, c ends.** `__pthread_Exit_Func()` marks each thread as cancelled, sends it a break signal and waits without limit. A condition reacts to the signal; `ObtainSemaphore()` does not. That a read from `PIPE:` does not either is the less certain part.

## T06. Copying a number while it is closed (QA-081)

As in the [first set](first-test-set.md). Copier: copy *n*, write one mark through the copy, close it. Other thread: open F as *n*, close it, free a lower number, open G, write, close.

- **Judged:** a mark in G. *Not judged, recorded:* marks reported as written that are not in F. Two handles that append to F at once can lose text for another reason.
- *a:* `fcntl(F_DUPFD)`, the main case. *b:* `dup2()`, with POSIX of 2017 and 2024 as ground.
- **Must pass:** a lock around both sequences. **Wrong case:** the copier sometimes writes its mark to G itself.
- **Rounds:** fixed after one trial for speed with the *must pass* case, about 30 s for a run.
- **Verdicts:** mark in G: *fail*. None: ***not reproduced***, never *pass*. A crash: *inconclusive*, unless its way is shown.
- **Predicted:** possible, rare; I expect *not reproduced*. `duplicate_fd()` reads the file record from the old descriptor, then waits for a free number, and only then counts itself as a user of the record.
- **Probe, apart:** a posixc.library with a wait at that place. It shows whether the test *would* see the fault. No evidence against upstream.

## T13. Memory between program and library (QA-044): report, no verdict

L gets three functions: `QAlloc()`, `QFree()`, and `QFreeNot()` for the wrong case. 1000 rounds in each direction, 16 to 2000 bytes, contents checked by the side that did not write them. Free memory is read before and after, once 1000 rounds have warmed up.

*a:* the program that loaded L. *b:* another process, while the first still uses L. *w:* a pthread of the loading program. Both forms of L.

- **Must pass:** the program does both sides. **Wrong case:** L frees nothing.
- **Predicted:** *a*, *w* and *b each* hold. ***b one* does not:** `free()` returns the block to the pool of the calling program, but L allocated it from the pool of the program that loaded L. Loss or damage; a crash is possible.
- QA-044 is *preserve*, an assumption, and speaks of "a library that this program opens". A loss is a matter for a decision, not a violation.

## T17, the rest. A pthread reads errno after a call of a library (QA-045, QA-025)

Main sets errno to 77. A pthread calls `QFail()` and reads errno; it ends; main reads its own.

- *w:* the loading program. *x:* another process, while the first uses L. Both forms.
- **Expected:** in the thread the value of its own direct failure; in main still 77.
- **Wrong case:** `QFailQuiet()` in the thread, and main fails in between. Both have to be reported.
- **Must pass:** the thread fails in its own code, without L.
- **Predicted: pass**, everywhere. errno belongs to the task. Less sure for *each*: a thread has no base of L of its own and is led to its parent's.

## T19. A program starts as C prescribes (QA-003)

**Not a new guarantee.** QA-003 has it, grounded in C99; in the [last results](qualification-4.md) I proposed it as if it were missing. The owner asked for wider executable coverage instead.

A sets everything, uses `freetype2.library`, which stays, and ends. B, in the same process, reports before it sets anything.

| Property | Expected in B | Ground |
| --- | --- | --- |
| **errno** | 0 | C99 7.5 |
| **locale** | "C" | C99 7.11.1.1: at startup `setlocale(LC_ALL, "C")` is executed |
| **signal** | default, although A ignored it | C99 7.14.1.1: "the equivalent of `signal(sig, SIG_DFL)`" or ignored, as the implementation defines. A may not decide it, for A and B are not related by `exec()` |
| **random** | the first `rand()` as in B alone | C99 7.20.2.2: without `srand()` the sequence of `srand(1)` |
| **exit** | A's exit function has run once, before B begins | C99 7.20.4.3 |

*a:* A, then B. *n:* A runs B with `RunCommand()` while A itself is still running; here without **exit**.

- **strtok(), named in QA-003, is left out:** C does not define a first call with NULL, so there is nothing to expect.
- **Must pass:** B alone. **Wrong case:** B does A's acts itself first, exit function included.
- **Predicted, upstream:** *a:* errno, locale, signal and random **fail**, exit passes, for B is given A's retained base. *n:* **errno fails** (seen in a diagnostic), the others pass. **r1:** *a* passes; *n* as upstream, for the errno slot is the task's.

## Changes before the first run of a subject

One run of the controls alone came first. Expectations and predictions above are unchanged.

- **T05, file:** on the hosted file system an open file can be deleted, so the property saw nothing. The file is now in `RAM:`.
- **T06, wrong case:** it ran without the lock, so it contained the very race that is tested. **It crashed in 3 of 4 runs**, in the handler of `RAM:`, on a write. It has the lock now. *T06 is therefore no longer blind: the prediction "not reproduced" stays as published, and I now expect a crash.* By the rule a crash alone is *inconclusive*; its way has to be shown.
- **T06, rounds:** 6000, about 30 s with the lock.
- **T19, random:** B *alone* gives another number in each run. stdc sets the start value from the time of day (`rand.c`), while C99 7.20.2.2 asks for the sequence of `srand(1)`. That is a finding about every program and has nothing to do with a program before it. Judged is what QA-003 is about: **B does not go on with A's sequence.**
