# Fourth test set: results of T05, T06, T13, T17 and T19

**Accepted by the owner, 2026-12-26.** [QA-044 raised](contract-decisions.md#2026-12-26-after-the-coverage-review): where the interface promises it, T13 *b one* is a failure.

2026-12-26. [Design, grounds, predictions](fourth-test-set.md), published first. [Evidence](evidence/qualification-5/README.md). Upstream and R1 on the common base. *Pass* means: observed in the valid runs made. No ranking, no choice.

**With this the set planned at first is complete.** Whether that is enough is a question of its own: [coverage review](coverage-review.md).

## In short

- **A program does not end while a thread of it reads from an empty pipe or waits for a mutex** (T05). It keeps its files.
- **Closing a number while another thread copies it crashes the system** (T06), in every run. Cause shown: `close()` takes the number out of the table last.
- **A library with one base cannot exchange memory with a client in another process: crash, 5 of 5** (T13). Either direction is enough.
- **A pthread reads the right errno after a library call** (T17), with both forms of library.
- **Start state** (T19): upstream, the next program finds the errno and locale of the one before; R1 repairs that. In a nested program errno is the caller's on both.
- Two defects that have nothing to do with the architecture were found on the way: `rand()` does not start as C says; `pthread_sigmask()` is not implemented.

## Results

5 runs for each case, T06 3. Every pass and fail was unanimous. 366 runs, 22 crashes, all in T06 (12) and T13 *b one* (10).

| | | upstream | r1 |
| --- | --- | --- | --- |
| **T05** QA-036 | a, thread in `read()`: ends / file free | **fail / fail** | **fail / fail** |
| | b, thread waits for a mutex | **fail / fail** | **fail / fail** |
| | c, thread waits on a condition | pass / pass | pass / pass |
| **T06** QA-081 | a, `fcntl()`; b, `dup2()` | judge: *inconclusive*, crash 6 of 6. **With the cause shown: fail** (below) | the same |
| **T17** rest, QA-045, QA-025 | loading program and other process, both forms: thread / main | pass / pass | pass / pass |
| **T19** QA-003 | a, next program: **errno, locale** | **fail** | pass |
| | a: signal, random, exit | pass | pass |
| | n, nested program: **errno** | **fail** | **fail** |
| | n: locale, signal, random | pass | pass |
| **T13** QA-044, *reported* | a, loading program; w, its pthread; both forms | nothing lost, contents intact | the same |
| | b, other process, *each* | the same | the same |
| | **b, other process, *one*** | **crash, 5 of 5** | **crash, 5 of 5** |

## Causes

**T05.** `__pthread_Exit_Func()` sends each thread a break signal and waits for it without limit. Neither `ObtainSemaphore()` nor the read from the pipe reacts. Read in the source, consistent with a, b and c; not isolated. *Limit: 10 s were waited. By the source there is no later end.*

**T06.** `close()` closes the DOS handle, which waits for the handler, and frees the record. Only then is the number taken out of the table. Until that moment another thread can still copy it and gets a closed handle.

| posixc.library | T06 with legitimate copies too, 6000 rounds, 10 runs |
| --- | --- |
| unchanged | 9 crashes; in the tenth 52 of 109 copies could not be written |
| number taken out of the table first | 0; 36 to 52 copies in each run, all of them written |
| the same, and look-up and counting in `dup()` in one step | 0; 29 to 56 copies |

- So the order in `close()` is the main cause. In a weaker diagnostic the library with only that change crashed once in 6. By the source a second, smaller gap is in `dup()`; **that is an inference, not shown.**
- No mark was ever found in G. *What is violated is that a copy is either good or refused; not that data went to a foreign file.* That stays possible by the source, and unobserved.

**T13.** `free()` gives a block to the memory pool of the program that calls it. With one base, L allocates from the pool of the program that loaded L. The same two processes without an exchange: no crash, 3 of 3. Only from L: crash, 3 of 3. Only to L: crash, 3 of 3.

**T19.** `errno` is that of the first base opened in the task, and locale belongs to the record of the program's memory; both are held by the library that stays. Handlers and the random sequence are in stdc's base, of which *each opener* has one; the program's own ends with it.

## Predictions

| Predicted | Observed | Class |
| --- | --- | --- |
| T06 *not reproduced*, rare | crash in every run | **prediction.** I had examined `dup()` and not `close()`. Not blind any more after the controls, which was noted before the campaign |
| T19 a, upstream: signal and random fail | pass | **prediction.** I took stdc for one base for each program; it has one for each opener |
| T13 *b one* loses or damages memory, may crash | crash each time | held |
| all others | as predicted | held; most were read from the source, so this is weak confirmation |

**A pattern worth noting.** Twice in two days (errno in T10, now T19) our prediction failed because *we* transferred what holds for posixc to stdc. State of one program is attributed in at least three ways today: by task, by opener, by program. An alternative that is described with a single word such as "base" hides this.

## What the failures mean

| | Bears on the architecture? |
| --- | --- |
| **T19** errno, locale; **T10** errno | yes: task or run |
| **T13** *b one* | yes: whose memory is it, and how does a block find its pool? The same pattern as T08 for descriptors |
| **T05** | no: libpthread and interruptible waits. *But* an architecture that waits for threads at the end of a run inherits it |
| **T06** | no: an order of steps in `close()` |
| `rand()`: start value from the time of day (`stdc/rand.c`), C99 7.20.2.2 asks for that of `srand(1)` | no |
| `pthread_sigmask()`: "not implemented", ENOSYS | no; QA-100 cannot be met until it exists |

## Limits

- T05: one thread; not a socket, a timer or a computation. T06: files in `RAM:`, no sockets, no `vfork()` at once.
- T13: `malloc()` and `free()` only. A later client in the same process was not tried.
- T17 with a descriptor instead of errno, from a pthread, was not run (QA-043).
- One CPU, hosted x86_64.

## A question for the owner

**QA-044 is *preserve* and an assumption.** An interface that says "the caller frees this" makes an offer to each client, as QA-043 says of descriptors: *what an interface offers has to work for each client, the first or a later one, however many bases the library has.* By the same ground T13 *b one* would be a failure, not a report. I recommend to raise QA-044 to mandatory **for memory whose exchange the interface states**, and to leave the rest of AQ-07 open. By our rules this comes before any alternative is judged.
