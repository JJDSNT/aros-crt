# Three proposals on paper

2026-12-26. Stage 2 of the [roadmap](roadmap-2026-12-26.md): one sheet for each line, with the [six entries](roadmap-2026-12-26.md#the-sheet-of-a-proposal-stage-2). **No architecture is chosen. Nothing here is implemented or authorized.** Predictions were written before the results of T21 to T27 were looked at; those of T20 *o* and *r* upstream had been seen in part.

Based on the [compositions](compositions.md) with their [changes](compositions-modified.md). Where a sheet goes beyond them, it says **new**. What is new has been read by nobody else and is a hypothesis.

| Line | Composition taken | Idea in one sentence |
| --- | --- | --- |
| **R, by run** | AC1′; AC4′ and AC6′ differ in how a deviation becomes known | what is created belongs to the program that is running |
| **M, by run and module** | AC3′; AC5′ stands between M and O | what a library creates is held by it *and* by the run |
| **O, by opening** | AC2′ | what is created belongs to the opening through which the call came |

## What all three need alike

Found by putting the sheets side by side. It is no fourth line.

1. **errno for each thread *of each run*.** Task alone is wrong (T10, T19), run alone is wrong (T11).
2. **A way from a block to its pool that does not depend on who calls `free()`** (T13 *b one*). A header before each block can carry it. O as defined refuses this; it can be added to O.
3. **The end of a run seen by somebody other than the program's own end code** (T16, T25).
4. **Threads join the run of their creator**, in both forms of linking (T20 *r*).
5. **References that notice when their object has gone** (T18, T22, T26).

## The bare number

A descriptor is a small integer. It carries nothing, and each run has numbers of its own. When code of a library says `write(5)`, is it the client's 5 or its own? This was the question that no line answered.

**Facts.** `open()` has to return the *lowest* free number of the process (POSIX). `fd_set` in our SDK has 64 bits, and it is part of the binary interface ([list](evidence/baseline/interfaces.txt)). `fd.library` registers numbers for the whole system, but posixc tables may hold the same number at once.

**New, a possible answer.** Descriptors that a *library* creates for itself get numbers from a range that no program's table uses, each number once in the whole system. Then a number alone says where to look, whoever asks: below the range the running program's table, in the range the library's.

| | |
| --- | --- |
| Gained | a library's number never leads to another program's file (E1), and goes on working (continuity). A client's number works inside the library |
| Price | `open()` in a library no longer gives the lowest number. `select()` refuses numbers from 64 on, so such a library cannot use `select()` with them, or `fd_set` grows and the interface breaks. A register and a lock for the whole system |
| Needed | the C library must know that a *library* calls: a module of its own in `posixc`, which has one base for all in a run today. Hence new linking |
| Not solved | numbers 0 to 2. A library that creates a descriptor *for its client* silently (as `zlib` with a path) hands out a high number; that works, but the file is not closed at the client's end |

It fits M directly. In R it needs the statement "for myself", in O the client's numbers need the door as well.

## R, by run

1. **Owner.** The run whose record the task carries, also for what a library creates silently. Otherwise: "for myself" and "end" in the library; a block or file can be handed to a library; a program says "I go on in that process".
2. **Library and client.**
   - *Descriptors:* one table for each run, so the client's always work. A library's own needs the statement. **A silent library's number is looked up in the next client's table: a violation of E1 that belongs to the line**, unless high numbers are added.
   - *Memory:* the block's header names the account. Freed by anyone. A silent cache dies with the client that filled it: **use after free, in a library that did nothing wrong by today's documents.**
   - *errno:* cell for each thread and run; the caller sees the library's error.
3. **Run.** A record with a number never used again, created by whoever starts the program (`RunCommand()`, new process). The task carries a pointer; new processes and threads get the creator's. A nested run has a record of its own, the old one is put back.
4. **End.** Return, `exit()`, `Exit()`: seen by the starter. `RemTask()` of a task: hook for the end of tasks. Parts that go on *without* statement lose memory and files; with it, the end is that of the named process. *AC4′ sees such parts itself, at the price that one permanent part keeps everything.* A detached program: `detach.c` tells it.
5. **Locks and waits.** One lock for each table, account and the list of runs. Closing files may wait for DOS: done by the starter on the program's process, where that is allowed. The end does not wait for other tasks; a file in use is closed by the task that uses it. *Point of danger:* the hook at the end of a task runs where waiting is forbidden, so it can only give back memory.
6. **Authors.** Every library that keeps something says so. Drivers and residents say that they stay. Relinking for constructors and `detach.c`. **How many libraries keep something is unknown.**

**The line ends if** silent libraries turn out to be many and cannot be changed; or if no place exists that sees every start and every end.

## M, by run and module

1. **Owner.** A program's things: the run. **Memory from a library during a run: both, it goes when neither is left.** Files: the run (AC3′), or, **new**, the library with a number from the high range. A block can be given to one of the two.
2. **Library and client.**
   - *Descriptors:* client's numbers as in R. The library's own with the high range. Without it, the same violation as R.
   - *Memory:* the header names the account of the pair. Silent caches stay valid. **Results that a client forgets remain until the library goes.**
   - *errno:* as R.
3. **Run.** As R; also the module, told by the opening of the C library. In `posixc` each module needs a thin base of its own before common state. **Whether that can be done without breaking the interface is not shown.**
4. **End.** As R for the run. For the pair: the later of the two ends. Parts that go on keep the library's memory only.
5. **Locks and waits.** As R, and one lock for the list of pairs. The last end of a pair gives back memory only, without DOS, so it can happen during unloading. *A library's own files must be closed before that, by the library.*
6. **Authors.** Nothing for memory, nothing for the library's own files with high numbers, except `select()`. Libraries that want a file closed with the client say so. All libraries linked again. **Costs:** a pool for each pair; the present pools take 64 KiB each.

*AC5′ instead:* memory by opening, so a library opened anew for each use loses its cache; less has to be recorded.

**The line ends if** the module cannot be known at `posixc` calls within the present interface, or if growth by forgotten results is not acceptable to the owner.

## O, by opening

1. **Owner.** The opening ("door") through which the call comes. A library is always itself. Otherwise: the library *names* the client's door.
2. **Library and client.**
   - *Descriptors:* the library's own work without further ado. **The client's do not:** number 5 is looked up behind the library's door. The author has to name the client's door at each such place.
   - *Memory:* each door has a pool. Freeing through another door is undefined; with a header (addition) it works.
   - *errno:* one cell for each thread, whatever the door.
3. **Run.** Not known as such: it is what the start code opened. A nested program has doors of its own.
4. **End.** The keeper closes. After `Exit()` nobody does until the process ends: files stay locked, memory stays while the Shell lives. **Needs an addition, or T16 fails.** A detached program opens its doors in the second process.
5. **Locks and waits.** One lock for each door. No waiting: whoever closes knows that nobody is inside. The start code ends threads before. The library closes its doors when it is unloaded; *DOS may be needed there, where waiting can be forbidden.*
6. **Authors.** Every library that works on objects of its clients names their door. With one base for all clients it must first be built otherwise. Everything linked again.

**Evidence that exists:** deadwood2's published line is close to O. In the [third comparison](qualification-3.md) it failed T08, T17 and T11 and passed T07. It is a relative, not this proposal: T11 fails there for another reason.

**The line ends if** an unchanged library has to be able to do what its interface offers (QA-043, QA-044): **by its own definition it cannot.** That is a contradiction with a mandatory entry, not a fault of a prototype.

## Predictions

Library L and all programs linked again, their **source unchanged**, unless noted. "Fail" where a mandatory guarantee is not met. **I**: independent repair, the same for all lines.

| | R | M with high numbers | O |
| --- | --- | --- | --- |
| **T01** output, **T02** rights, **T04** foreign file | pass | pass | pass |
| **T03** memory of ended programs | pass | pass | pass |
| **T05** blocked thread at the end | fail, I | fail, I | fail, I |
| **T06** close and copy | as the base | as the base | as the base |
| **T07** library's own file: client runs | pass | pass | pass |
| T07, after the client's end: isolation | **fail**; pass with the statement | pass | pass |
| **T08** client's file; z1 | pass | pass | **fail**; pass if L names the door |
| **T09** `exec()` | pass if N1b is done, else I | the same | the same |
| **T10** after a nested program | pass | pass | pass |
| **T11**, **T17** errno | pass | pass | pass |
| **T12** Shell | pass | pass | pass |
| **T13** *a, w, b* exchange of memory | pass | pass | **fail**, also *a*, which works today; pass with a header |
| **T14** `vfork()` | pass | pass | pass |
| **T15** library's own libpthread | 0 bytes | 0 bytes | 0 bytes |
| **T16** loss at `Exit()` | 0 bytes | 0 bytes, unless a library allocated | **loss as today** |
| **T18** foreign memory | pass | pass | pass |
| **T19** start of a program | pass | pass | pass |
| **T20** *o, r* threads | pass | pass | pass |
| T20 *l* client's file from a thread | pass | pass | **fail** |
| **T21** *p, q, f, t, r* | pass | pass | pass |
| T21 *k*, **T22** *a, b* keys | fail, I | fail, I | fail, I |
| T22 *c* slot numbers | pass only if entry 5 of the common needs is met | the same | the same |
| **T23** *p, n* | pass | pass | pass |
| T23 *c* two clients | pass | pass | **fail** |
| **T24** *a* detach | pass | pass | pass |
| T24 *b* part that lives on (reported) | no difference | no difference | no difference |
| **T25** *e, u, s* clean next program | pass | pass | pass |
| T25 *l* directory, lock, data, file | pass | pass | pass |
| **T26** *a, d* | pass | pass | pass |
| **T27** *m* library's memory (reported) | **lost** | intact | *one* intact, *each* lost |
| T27 *x, q* callbacks (reported) | no difference | no difference | no difference |
| **P1** | I | I | I |
| **B1** | no regression | no regression | *regressions likely* where a library uses a client's objects |

**No line passes everything with unchanged source**, not even on paper: R fails for a library's own file, O for the client's file, M rests on an idea that nobody has tried.

*Reading this table:* its many "pass" are claims about a definition by its author. The compositions were made to satisfy these guarantees, so agreement is worth little. Weight lies on the entries that say "fail", and on what a prototype shows that is not in the table.

**A limit from upstream**, learned after the predictions: new public functions or packets of dos.library [are not wanted](upstream-prs-2026-12-26.md#what-the-closed-ones-were-told). R and M need a notice of start and end from there, by private or existing means.

## Undetermined in all lines

What the end of a run means if parts go on (AQ-02); how long a library's own memory should live (E4); whose voice a library uses (E5); whether `RunCommand()` and process creation see *every* start; how libraries that are not linked again fare; more than one CPU; m68k, where memory and registers are short.

## After the results, 2026-12-26

*The sheets and predictions above are unchanged.* [Results of T20 to T27 and B1](qualification-6.md). They concern the present system; no line has been tried.

**What they add to the common needs:**

- *Need 4 is confirmed and worse than expected.* With `relbases.o` a stream of a thread crashes the system when the program closes it.
- *Needs 3 and 5 have a case on the unchanged system.* `Avail FLUSH` alone can stop it: a library's base writes to the output of a process that has ended. **This bears on M most:** a module's state is meant to live longer than a run there, so it must not hold the output of the run that happened to open it. For R the base goes with the run, if entry 4 works. For O it goes with the opening, and `png.library` shows that an opening too can outlive its opener.
- *The directory is a second such object:* it belongs to the process, and the base restores it in whichever process closes.

**Recommendation: two steps, one shared core.**

1. **R, as the smallest prototype:** record of the run, notice of its end by the starter, threads that join, errno for each thread and run, a header that lets `free()` find the owner of a block. All three lines need nearly all of it, so the work is not lost if R itself is not chosen. It fails T07 after the client's end, by its own sheet.
2. **M on top of it, only if step 1 holds.** Begin with one question, asked by itself: *can a bare number say whose it is?* ([the idea](#the-bare-number) conflicts with `select()` and with the rule of the lowest free number.) If not, M loses its advantage over R, and this is known early and cheaply.
3. **No prototype of O.** By definition it fails T08, T13 and T23 *c*, which are mandatory. The published release of deadwood2's line already shows its behaviour in our tests. *Its solutions stay in view* ([C1 to C5](../AI_context/findings.md)).

**What speaks against this:** R and M then share their core, and a mistake in it would look like a property of both. Stage 3 therefore has to test the core by itself. And O is left out by reading and by a neighbour's implementation, not by one of ours.

This is a recommendation to experiment, not a choice of architecture. **The owner decides.**
