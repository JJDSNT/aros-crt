# Rights before mechanisms

2026-12-29. By the [owner's word](contract-decisions.md#2026-12-29-rights-before-mechanisms-the-memory-of-the-vfork-child-f113-may-be-tried) on [the three slices](three-slices.md). **Experiment and reading; nothing here is a contract.** Section 1 was written before the runs.

## 1. Predictions

| | Case | Predicted |
| --- | --- | --- |
| **R1** | `keepx g`: D asks for a block and lends it to C. C only *enlarges* it with `realloc()` and ends. D lives, the library is unloaded | with [`realloc()` as a word for transfer](transfer-and-loans.md#4-how-a-transfer-is-said): **lost to D, whose block it is** |
| **R2** | `keepx G`: the same, enlarged so that it stays in place | the same |
| **R3** | both, if `realloc()` keeps the right as it was | whole |
| **R4** | `keepx t`, `r` (a transfer "said" by `realloc()`) with R3 | lost again: the word is gone |
| **R5** | `keepx c`: D makes a copy on receipt | whole, in every version |
| **L1** | a copy of a client's output, loan over, console or shared file | goes on through a handle of its own |
| **L2** | the same, output by `>`, next client has the same address | `EBADF`; *no line in the next one's output* |
| **L3** | a file that the client opened itself | whole, as before: that is no loan |
| **L4** | the client lives | nothing is different |
| **N1** | `fd.library` taken away: the library keeps a copy (3), the client opens a file (3) and gives the number | **the line goes to the wrong file** |
| **N2** | with it | right |
| **P1** | `updatestdio()` after `dup()`, place and object apart | the copy stays with the first output |

**Results.** [Output](evidence/part-2/rights-before-mechanisms.txt); hosted x86_64, one run each, others where named.

| | |
| --- | --- |
| **R1, R2** | **held:** lost, 20 of 5000. *The owner's objection is right by a run, not only by reasoning* |
| **R3, R4, R5** | **held**, also on m68k, AArch64 and the PC |
| **L1, L2, L3, L4** | **held** ([5](#5-the-end-of-a-loan-is-not-the-end-of-the-resource-f113)). By `>` run on hosted only |
| **N1, N2** | **held:** without `fd.library` the client's line went to its *standard output*, its file stayed empty, and success was reported |
| **P1** | **held** |

## 2. What the operations mean, and what they do not

Yesterday's page put six ways side by side as "words for a transfer". Most of them say something else.

| Operation | What it does | What it does **not** say |
| --- | --- | --- |
| `realloc()` | *replaces* an object: the old one ends, a new one is in its stead | whose it is. **The right goes over unchanged from the old one** |
| `OpenLibrary()`, kept open | *access*, and with it that the giver stays | that a certain block is mine. It holds *everything* that library gave, to anybody |
| `dup()`, `DupLock()` | a *second, independent* right to the same thing | that the first one has ended. Nobody loses anything |
| a copy | a *new thing*, mine from the start | anything about the old one |
| `OpenFromLock()`, `NP_CloseOutput`, `AllocVec()` handed on by agreement | **a transfer:** one right, one duty to give back, another one who has them | - |
| a handle given for a run | a *loan*: use, without the duty to give back | how long the thing itself lasts |

**Only the fifth row is transfer.** In classic AROS it exists where the interface says it, for the kinds of thing that nobody else keeps an account of.

**`realloc()` as a word for transfer is withdrawn.** It had turned an effect into a meaning. A program that enlarges a string for somebody else became its owner, and the owner lost it when that program ended. The branch now keeps the right on every path, moved or in place, `realloc_nocopy()` too. *Before, slice 3 had this fault already where the block moved: found by the owner's question, not by a test.*

**So for memory of C there is no word for transfer, and none is needed to be safe:** who receives a block and does not know how long its giver lives makes a copy (R5). That is independence, not transfer, and costs the copy.

## 3. The rights we want to keep

Said without *open*, *ask*, *name*, *load* or any function:

> **R-1.** What was given to me to keep is mine until I give it back or end. That the giver goes away does not end it.
> **R-2.** What was lent to me is good for as long as was agreed. After that I may not use it, *whether it still exists or not*.
> **R-3.** Who hands on gives what he has: a loan does not become a gift by passing it on.
> **R-4.** To replace, enlarge or look after a thing for somebody does not make it mine.
> **R-5.** Nothing is kept for somebody who has no right to it.

**All five begin with a giving, and the system does not see it.** In one address space no trace is left. So a contract needs two more things, and they should stand apart from the rights:

- **what the system takes as a sign** of a giving, and
- **on which side it errs** when the sign is wrong.

## 4. G3, H1 and H8 in this light

H1 is headed *"Who may hold"*, not "who holds". It was a cautious assumption from the beginning. We had read it as the right itself, and then offered another sign in its place.

| Block after its library has gone | Has a right? (R-1) | "asked for" | "opened", as H1 | both |
| --- | --- | --- | --- | --- |
| the client asked, and has it | yes | kept | kept | kept |
| D got it from a stock; asked for in C's call | yes | **lost** | kept | kept |
| D got it from C, D had opened the library | yes | **lost** | kept | kept |
| A got it through X, never heard of the library | yes | kept | **lost** | kept |
| a library X keeps it, got it in a client's call | yes | **lost** | **lost** | **lost** |
| a program that opened it and was given nothing | no | goes | *stays too long* | *stays too long* |

*"Both" run today with value 14; "asked for" with value 10; "opened" [before](slice-3.md#92-runs), but for the stock, which follows from the rule.* In `play`, "both" keeps 24 blocks of 24 that only a third one could have held; "asked for" none.

**Neither sign is the right.** They err to different sides:

- **too short** breaks R-1: a program loses what is its own, silently;
- **too long** breaks R-5: memory stays for a while.

**We take back what we recommended yesterday:** to put "for whom it was asked" in place of "who opened" in H1. It reads better and needs less, *and it loses blocks that somebody has a right to.* That it suits our implementation was a reason for suspicion, and we had said so ourselves.

**For deliberation, not proposed as decided:**

| | Now | Said as a right |
| --- | --- | --- |
| **G3** | everybody who opened the library keeps | **R-1.** *Opening is one sign of it* |
| **H1** | who opened may hold | stays what it is, a cautious assumption, and is *named* so. "For whom it was asked" is a second sign that it lacks (row 4) |
| **H8** | exact at all times; nobody who did not open | the part on safety stands: *missing memory never shortens a right.* The part on excess is R-5, and can only be as exact as the sign |

**What is really open** is one question: *may memory stay a while for somebody who has no right to it, so that nobody loses what he has a right to?* The price is known: room at each opening (H5, H6, F87), and blocks that stay until the last opener ends. A narrower sign might cost less and is **not run**: only who had the library open *at or after* the time the block was made can have been given it.

Row 5 is lost under every sign. There the library that keeps the block has the right, and it acted in its client's name when it got it: a wrong name, not a wrong rule (F99).

## 5. The end of a loan is not the end of the resource (F113)

Four facts, and each has its own witness:

| Fact | Who knows |
| --- | --- |
| the loan is over (R-2) | `dos`: the program it was made to has ended |
| the handle is closed | who closes it, and nobody else |
| the file, the console is gone | its handler |
| somebody still has a copy | the CRT |

**The experiment** (branch `slice-3`, `posixc` alone; `dos` not touched). The CRT notes for whose run a handle was lent. When that program ends, whoever else still has a copy gets, *if DOS grants it*, a reference of his own by `DupLockFromFH()` and `OpenFromLock()`, or `Open("*")` for a console; else the copy answers `EBADF`. **It never asks whether the handle or the file still exists.** It could not know, and it need not: the right is over, and a right of one's own takes its place or not.

| Library keeps a copy of A's output, A ends, B calls | Before | Now |
| --- | --- | --- |
| `>` | **the line lands in B's file** | `EBADF`, B's file clean |
| `>>` | **the line lands in B's file** | **at the end of A's file, where it belongs** |
| console | in B's output | A's console, by a handle of its own |
| a file that A had opened itself | whole | whole: no loan |
| while A lives | right | right |

On m68k `>>` the same. **On AArch64 and the PC `>>` gives `EBADF`:** the file system of those guests has no `ACTION_FH_FROM_LOCK` (F114). So the result depends on what DOS can grant there, *and it is honest in each case.*

> **Verified and corrected the same day** ([slice 4](slice-4.md)): the loss below is real, and it was a fault of the experiment: the loan had been ended with the borrower, while the lender lived. It now goes back to the lender, and the line arrives. The statement under *Not covered*, that the CRT is not told of the return of the program, was wrong too.

**What can be observed to differ (principle 12):** a library that writes on, through a copy, into the output of a *living* script that was started with `>`. The handle still exists, but the loan was to the program. Today that line arrives; now it is an error. *By reading, not run:* our script case did not show where the output went. Also a handle of one's own has a position of its own.

**Not covered:** the loan is ended when the last thread of a program has gone, while the Shell closes the handle as soon as `main()` is back. A thread that goes on writing to number 1 after `main()` still uses a closed handle; the same for a child in the background that inherited it. *The right moment is the return of the program, which `dos` knows and the CRT is not told apart.*

**Nothing of the CRT is in DOS, and no notification of handles was needed.** Whether this becomes the proposal is the owner's.

## 6. `fd.library`: a legitimate duty, and a fallback that is none

**Its duty:** *one space of numbers for modules that do not know each other, and who answers for a number.* It keeps no objects, and says so itself: "retaining the number does not retain or copy its object". That is our own distinction of name and object, made upstream.

**No compensation of ours.** It came in January 2026 and was joined to `posixc` and the sockets in [July](https://github.com/aros-development-team/AROS/commit/90a65b1e26), so that `read()` works on a socket: a need of programs. What a library and its client need in slice 2 is the same duty.

**What is wrong is to go on without it.** `posixc` then uses a private count, silently. Upstream has met the result: `fd.library` was not built for months, and OpenSSL ["talks to stdin/stdout instead of the network and sees garbage rather than an error"](https://github.com/aros-development-team/AROS/commit/bb504e3002). N1 is the same fault between a library and its client.

| Way | Judgement |
| --- | --- |
| `posixc` keeps numbers apart by itself, over all its states | a second authority for the same fact. **This would be a new compensation** |
| **`fd.library` is a requirement:** without it no number above 2 is given out, and the error is said | one authority. *A system without it could open no file by number:* it has to be there as early as `posixc` |

**We lean to the second,** and do not build it here. *Narrowed since: [required at the border between modules, not for `posixc` as a whole](slice-4.md#9-is-fdlibrary-to-be-required).* **Our PC guest lacked the library because we had never built it there; that was a gap of our image, not of the platform.** With it the library got 63 and 62. *So F115 is no fault in the design of slice 2, but a requirement that was not stated.*

**What `fd.library` can not do:** `dup2()` onto a library's number (question 2 of slice 2), and a number says nothing of whose table it is in. That is `posixc`'s.

## 7. State doubled between `posixc` and DOS

| State | DOS | `posixc` | Judgement |
| --- | --- | --- | --- |
| which handle is "output now" | `pr_COS`, `Output()` | number 1 of the table | **two facts, where the program has a C library:** `dup2(f, 1)` moves number 1 and, by POSIX, need not touch DOS. *Legitimate* |
| the same, program *without* a C library | the only one there is | a place kept for it | **a cache, no state.** It was wrong as long as it was believed. Now `dos` is asked in every call, and the cache only spares an allocation |
| buffer, position | in the handle | position beyond the end, lock, count of users | the open file of POSIX, which DOS does not have. *Legitimate* |
| who closes | who opened, `PRF_CLOSE...` | a flag "not ours" | the flag repeats what DOS says at the handing over. *Legitimate, but it lacked its second half: until when.* That is section 5 |
| current directory | process | note for putting it back | not looked at here |

**`updatestdio()` is the compensation in this field:** a public function by which a program tells `posixc` that it has changed something in DOS. One user was found in AROS and contrib, Regina's `RexxMast`. *The duty behind it is real:* after `SelectOutput()` a C program may want number 1 to follow. Which one leads can not be guessed. So it stays, and was only mended: it changes the place, not the object that others share.

**No new compensation was found in the division itself.** What was missing were two statements: *until when* a handle is lent, and *that `fd.library` is required*.

## 8. On record

- **AArch64: 1.2 MB missing** at the end of one of six runs of `crace`, origin unknown (F116). *Not pursued in this step.*
- Suite 2.7 on x86_64, one run: *no verdict differs from slice 2,* 134 pass, 25 fail, the same ones. *It did not see the fault of `realloc()` before, so it says little here.*
- Void: `keepx g` on unchanged AROS crashed, cause not looked for; the `>` case on the three targets wrote to `SYS:c`, which is a directory; a script by `Execute` with `>`.
- **How we came here:** three times in two days a sign was taken for the right: who opened, who asked, who called `realloc()`. The table in [three slices](three-slices.md#4-the-same-mistake-seven-times) has one more row, and it is ours.

