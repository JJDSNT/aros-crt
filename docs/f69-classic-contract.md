# F69 and the classic contract

A library that, while it is set up, waits for a process that opens another library from disk: on m68k neither goes on. The project owner asked on 2026-12-27 whether that is inherited, a fault of AROS, or a chance to do better.

**Answer:** inherited. AmigaOS 2.0 and 3.1 do the same, seen with the same binary. AROS copies it on m68k on purpose, and does not have it on the other targets. It is not a fault against the contract. No way to remove it keeps the classic behaviour whole, so **it stays, documented**. Stage 4C does not depend on it beyond the rule for step 4 that we have.

## What is written

| Source | Says |
|---|---|
| Autodoc `OpenLibrary()` | libraries may be on disk; since V36 tasks may call it too. Nothing about who runs the set-up, or how many at a time |
| Autodoc `InitResident()`, RKRM *Libraries* 3rd ed., ch. 18 (`RTF_AUTOINIT`, `initFunction`) | what the set-up function receives and returns. **Nothing about its process, its stack, or whether it may wait** |
| Autodocs, sample device | `Open`, `Close`, `Expunge` are "guaranteed to be single-threaded", by `Forbid()` in V33/34, "a good chance this will change"; a `Wait()` in them breaks it. `Expunge` "may NEVER Wait()", as the memory allocator calls it |

So the manuals neither promise that a set-up may wait for another opener, nor forbid it. The texts were read in scanned copies (OCR); a statement elsewhere may have been missed. That one process, `ramlib`, sets up every library from disk, one after the other, is behaviour and not text. AROS took it over in `6fc7c72465` (2014): "to match AOS ramlib behavior".

## What happens

[Evidence](evidence/f69-classic.txt), program `tests/reproducers/classic-libinit`. Every wait of a set-up has a limit of 5 s, so that "gave up" can be told from "hangs".

| Set-up of `a` | AmigaOS 2.0, 3.1 | AROS m68k, base | AROS m68k, part 1 + F64 |
|---|---|---|---|
| runs in | `ramlib` | the daemon | the daemon |
| opens `b` itself | right | right | right |
| waits for a process that opens `b` from disk (**F69**) | gave up; the process is served only afterwards | the same | the same |
| waits for a process that opens a library in memory | right | right | right |
| waits for a process that opens `a` | gave up; afterwards the same base | the same | the same |

Circles, and the hang of F64, are [further down](#f64-seen-from-the-same-side).

- x86_64 AROS sets up in the caller's task. There the F69 case is right (R13 of `loadcross`), so the targets of AROS differ from each other.
- Waiting for a process that opens *the same* library cannot work anywhere without giving out a library that is not ready. That is a fault of the library.

## Ways to remove it on m68k

| | Cost | Compatibility |
|---|---|---|
| **1. Leave it, say so** | none | exactly the classic behaviour |
| **2. A process for each request that comes while a set-up runs** (F64 has the hand-over and the records for each library; what is new is when it is used) | a process and its stack, only while that lasts. No way to tell a slow set-up from one that waits, so also where it was not needed | set-ups of *different* libraries may run at the same time, and no longer all in the one process. Not promised in the text, but true on every classic system: old libraries may rely on it, and would fail rarely and hard to find. A second opener of the *same* library still waits |
| **3. Set up in the caller's task**, as on x86_64 | none in memory | the worst on m68k: the stack is the caller's (often 4 KB), the caller may be a task and no process, and the set-up runs with the caller's priority, signals and `pr_WindowPtr`. AROS left this on m68k in 2014 |
| **4. A limit on the time** | small | rejected: a correct slow set-up would fail, and the cause stays |

## Is there a way that keeps everything?

*Asked by the owner on 2026-12-27, with the premise that no modernisation may break the original semantics, written down or not.* **No.** This follows from the situation, not from a lack of ideas:

`a` ends its set-up only after `b` has been set up, and the one process that sets up is inside `a`, in a `Wait()` that is not ours. So `b` must be set up

- **by another process:** the context is another one, and two set-ups are unfinished at the same time, in two processes; or
- **by the same process, from within that `Wait()`:** the context stays, but foreign code is entered at a point where it does not expect it. The signals and the message port of the process (`pr_MsgPort`, which `dos` uses for every packet) are then used by two; `b` has to end before `a` can go on, also if `a` was woken first. Rejected.

Where it really hangs, nothing that works can be lost. **But that cannot be recognised.** A set-up that waits for the process that wants `b`, and one that waits for a disk, a device or the user and will go on by itself, look the same from outside: a process in `Wait()`, and a request in the queue. The second kind works today, and for it any automatic way changes something that can be observed: `b` is set up before `a` has ended, and by another process. Knowing which process started which narrows the guess and does not remove it: a set-up may start a process and not wait for it.

The one way without guessing is that *new* code says so: "I am going to wait, let others go on". Old programs with old libraries would see no difference at all. With one new library in the system, an old library could still be set up while that one is unfinished. So this too is not "everything kept", only limited to who asks for it. Not designed, not proposed; a note for a later day.

**Conclusion: the historic behaviour stays, and the limit is documented.** Alternatives 2 and 3 are withdrawn as candidates for m68k under this premise.

## F64 seen from the same side

The same program, cases 5 to 8:

| | AmigaOS 2.0, 3.1 | AROS m68k, base | AROS m68k, F64 |
|---|---|---|---|
| another process asks for `b` while `a` is set up, then `a` opens `b` itself | **right**, all in `ramlib`: `b` inside `a`, then the other one is served | **hangs** | right, same order; `b` is set up by **another process**, the successor |
| circle, `a` is in the system's list before it opens `b` | **right**, `b` gets `a` | **hangs** | right, the same in every point seen |
| circle that ends by itself: only the first `b` opens `a` | opens; **each set up twice**, two copies stay in the list; `b` gets `a` | **hangs** | opens; each set up once; **`b` gets `NULL`** |
| circle without end | does not come back | hangs | `b` gets `NULL`, both loaded |

1. **F64 is a fault of AROS, not inherited.** Three situations that work on AmigaOS hang on AROS m68k. The reason for a correction is stronger than before.
2. **Refusing circles.** Nothing that works on AROS m68k today is lost, since all of these hang. Measured against AmigaOS, one case differs: the circle that ends by itself. AmigaOS satisfies it at the price of two copies of each library, with data of their own. A library written against that would have to live with two copies; whether one exists is not known. On x86_64 it is less clear: there the base goes into recursion as AmigaOS does, so a circle that ends probably **works today and would be refused**. *Inferred from R3, not run.*
3. **Handing over.** The order in the cases seen is the classic one, and no library is set up twice. Two things differ: the process, and that afterwards the old daemon finishes `a` while the successor may already set up a third library. `ramlib` never has two set-ups running side by side. Only where AROS hangs today; but it is a difference.
4. **I had overlooked an alternative.** `ramlib` seems to need no second process, because who waits for a library holds nothing that `ramlib` needs. AROS takes a lock for each library *before* it asks the daemon, and keeps it while it waits: that makes the circle of waiting. Alternative **f**: do not hold that lock while waiting for the daemon; the daemon loads what it needs itself, one inside the other, and later finds the library in the list for the one who asked. One process, classic order, no successor. Open: what the lock protects besides (loading twice; removal between loading and opening), who opens with the lock already held (the reason why **a** was rejected), 4 KB of stack, several processors. *How `ramlib` works inside is concluded from what was seen, not read.*

**Recommendation.** F64 stays an independent candidate and is **not** ready for the common base. Before that is decided: compare **f** with the present design, first on paper; and refuse only circles that cannot end, or show that refusing the others is acceptable. The present candidate remains useful as a reference, and for tests on m68k that would otherwise hang.

## What it means for our work

- **Stage 4C:** no new dependency. What we add must not wait for a thread inside a set-up, on m68k. The rule for step 4 stands: in a process that sets up a library, an end that may wait goes to a process of its own. That `Expunge` may never wait is written, which supports the same rule for ends in general.
- **A limit for programmers:** on m68k, a library whose constructors start a thread and wait for it hangs if that thread opens a library from disk. POSIX programs may do that. It has to be in the documentation of the threads library.
- **F64:** part 1 does not depend on how it is solved.

**Taken up again** when a real library shows it; when step 4 or `libpthread` needs a constructor that waits; or before m68k is declared qualified. Until then: independent, known, documented.

## What is uncertain

- Two Kickstarts, emulated, one run of each case (0 to 5: two runs). Later versions of AmigaOS and MorphOS: not looked at.
- Why the endless circle stops at the second round on AmigaOS.
- Whether any real library depends on a circle that ends, on being set up twice, or on the process being the same one each time. No search was made.
- The case of a circle that ends, on x86_64 without F64.
