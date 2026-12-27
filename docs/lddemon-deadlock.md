# F64: `lddemon` waits for a task that waits for `lddemon`

*Independent front, authorized by the project owner on 2026-12-27, for this repository only. Not part of the common base; that is decided after the results. Nothing goes upstream.*

## What happens

*Shown on a ROM without our patches by [`loadrace`](../tests/part-1/loadrace.c), [run](evidence/part-1/loadrace.txt).*

On m68k a library is loaded *and set up* in the daemon; elsewhere the daemon only loads it, and the caller sets it up. Whoever opens a library holds its lock until the open function has returned.

1. Task A asks for `l0`, takes the lock of `l0`, and waits for the daemon.
2. The daemon is setting up `l1`, for somebody else. `l1` opens `l0`, so the daemon waits for A.

Nobody goes on, and nobody will ever load a library again.

## What has to hold

From the documented use of `OpenLibrary()` and the comment in `lddemon` itself ("it also handles circular dependent libraries (won't deadlock)"):

| | |
| --- | --- |
| **G1** | libraries that do not need each other in a circle can always be opened, by any number of tasks, in any order |
| **G2** | libraries that do need each other in a circle: the opening that closes the circle fails, `NULL`. It neither hangs nor goes on for ever. *Our reading: no document says what should happen* |
| **G3** | whatever happens to some libraries, others can still be loaded |
| **G4** | a library is set up once, by one task; on m68k in a process of the system, as today |
| **G5** | where nobody has to wait, nothing gets slower or larger |

## Alternatives

| | | |
| --- | --- | --- |
| **a** | the daemon serves the request for the library it needs first (*what I had proposed to the owner*) | **rejected.** A may have `l0` already and be in its open function, which opens `l2`: the queue has a request for `l2`, not for `l0` |
| **b** | while it waits, the daemon serves all requests, one inside the other | **rejected.** A third library that needs `l1` would be set up *on top of* the unfinished `l1`, on the same stack: it waits for something that can only go on when it has ended. A new deadlock, without any circle. And the daemon has 4 KB of stack on m68k |
| **c** | the caller sets up, as on the other targets | not chosen: it changes who runs old Amiga libraries' start, perhaps a task that is no process. Simple, so to be remembered |
| **d** | a process for each library | works; every load pays for it (G5) |
| **e** | **the daemon that would have to wait hands over.** It starts a successor for the port, waits, finishes *its* library, answers, and ends | **chosen.** A process only if there is something to wait for; no nesting |

**Later, 2026-12-27:** AmigaOS solves the situation in one process, without a successor. An alternative **f** follows from that and has to be compared before this is decided; and refusing *every* circle is stricter than AmigaOS. [Evaluation](f69-classic-contract.md#f64-seen-from-the-same-side).

## Design

- **Handing over.** Only in the daemon, only if the lock is not free at once. The successor takes over the port with all waiting requests, in their order. One daemon reads the port at any time. The old one keeps nothing but the request it is working on.
- **Reentrance.** A library opened while another is set up is loaded and set up by the same process directly, as today. "Am I the daemon" becomes "am I one that sets up", so this holds after handing over too.
- **Circles.** Each lock says which task holds it and which process sets it up; each waiting task, for which lock. Before waiting, one follows the chain: lock, its worker, the lock that one waits for. If it leads back to oneself, the opening fails. All of it under the one semaphore of the list, so also with several processors. The same check serves the targets where the caller sets up.
- **No memory for a successor:** the opening fails. No hang.
- **Not changed:** an opening inside the library's own open function, if the library is in the system's list; the lock nests where the caller has it.

## Predictions, before any run

`loadrace` stays as it is. `loadcross N` has the other cases, *each in a guest of its own, since a hang takes the system along*. "Base": 5e0716c030 without part 1.

| | Case | m68k base | m68k corrected | x86_64 base | x86_64 corrected |
| --- | --- | --- | --- | --- | --- |
| R0 | `loadrace` | hangs (seen) | both open | both open (seen) | same |
| R1 | the holder is in the open function of `l0`, which opens `l2` | hangs | both open | both open | same |
| R2 | false nesting: `l1` waits for `l0`; meanwhile `l2` is asked for, which needs `l1` | hangs | all open | all open | same |
| R3 | circle, one task: `l1` opens `l0`, which opens `l1` | hangs | inner one `NULL`, the rest open | goes on for ever, or crashes | as m68k |
| R4 | circle, two tasks, from both ends | hangs | none hangs; at least one inner `NULL` | hangs | as m68k |
| R5 | after R3 and R4 another library can be loaded (G3) | no | yes | R4 yes | yes |
| R6 | six tasks, four libraries that need each other without a circle, many rounds | hangs | all rounds, no `NULL` | all rounds | same |
| R7 | no memory for the successor | - | `NULL`, system goes on | - | - |

**Order of the proof:** first on the base without part 1, then with part 1, so that their effects can be told apart. Then AArch64 with four processors.

## Results

*2026-12-27. [Runs](evidence/part-1/loadcross.txt), [tests](../tests/part-1/loadcross.c), [patches](../patches/lddemon-deadlock/README.md). m68k in Amiberry, x86_64 hosted with one processor. **Not run yet: AArch64 with four processors, the whole suite, the cost where nobody waits (G5).***

| | m68k base | m68k corrected | x86_64 base | x86_64 corrected |
| --- | --- | --- | --- | --- |
| R0, R1, R2 | hang | right | right | right |
| R3, circle, one task | hangs | refused once | goes on until the test stops it | refused once |
| R4, circle, two tasks | hangs | refused, none hangs | **hangs** | refused, none hangs |
| R6, six tasks | hangs after 9 of 240 rounds | right | right | right |
| R7, no memory once | - | right | - | right |

As predicted. R4 on x86_64 shows that the circle is no m68k matter.

### Added after questions of the owner: what is left behind, and how many daemons

| | Case |
| --- | --- |
| R8 | a circle of two tasks, 100 times; both libraries stay |
| R9 | the same; the library that is refused another one fails and has opened a third one before |
| R11 | R8 while three tasks keep `dos.library` busy |
| R12 | control: 100 loads without a circle, also on the base |

Right on both targets, alone and with part 1: one daemon before and after, never more than two in R8 to R11, up to four in R6. x86_64: 0 bytes missing each time. m68k: between -72 and 96 bytes for 25 circles, without a trend; 0 in the control. One allocation lost with each circle would be at least 200.

### What was wrong in the first version of the correction

- **Daemons without end.** The condition for handing over was "I am the daemon". Each new process opens `dos.library` before its own code runs. If that one was busy, the successor handed over too, before it had begun, and so did the next one. All of them then waited at the same port. Seen as three daemons too many in R8, then in one start of eight (at least 16 daemons, 22 handovers), then forced: R11, **1131 handovers**, no end. Now the daemon hands over only *while it serves a request*, so each request in work accounts for one handover at most.
- **The port named the old daemon until the successor ran.** If the old one ended before, a request would have signalled a process that is gone. Found by reading, never seen. The port changes hands together with the role.

### Corrections to the tests

- R6 expected no `NULL`. A round may unload a library between another task's loading and opening it. All 20 `NULL`s of a traced run were that; none was a refusal. Now such an opening is repeated, and counted.
- R8 first counted only one of the two places where the refusal can happen, and so proved nothing.
- R11 waited without limit for a library that had never left; see the next point.

## How many successors there can be

Only where the daemon sets libraries up: **m68k, one processor**. On all other targets, so on every SMP target of today, the caller sets up, and no successor is ever made. There the circle check is all that changes.

A daemon that has handed over works on one request, and the task that sent it waits for the answer. So there are at most as many as tasks that wait for a library, plus one. Each takes a process and a stack (8 KB: `dos` raises the 4 KB asked for). *There is no lower limit*, on purpose: a limit would have to refuse or to wait, and waiting is the deadlock.

## What a refused opening leaves behind

- **`lddemon`:** lock, count and waiting record are undone before `NULL` is returned.
- **A library that fails because of it:** its segments are freed by `lddemon`, as for any failed start. What it opened before is its own to close. Libraries made with `genmodule` do so (`_set_libinit()`, read, not run here). With part 1, what is registered with its owner ends as well.
- **A library that goes on without the other one** stays, as if the other one were not on the disk. A later opening does not repair that.
- **An old library that does not clean up when it fails** loses its memory, as for any missing library today.

## A limit: waiting that `lddemon` does not see (F69)

R13: a library, while it is set up, starts a process and waits for it; the process opens another library from disk. On m68k the process waits for the daemon and the daemon for the process, **with the correction too**: it hands over when it waits for a lock of `lddemon`, not when foreign code waits for something else. On x86_64 it is right, base and corrected. Alternative **d**, a process for each library, would cover this.

**Put off by the project owner, 2026-12-27; it stays a known insufficiency.**

- *Impact:* m68k only. Nothing is damaged, but no library can be loaded from disk any more while the library waits; for ever, if it waits without a limit. A library that is there already can still be opened. No real library is known that does this; several modules start a process while they are set up, *not checked one by one*.
- *Step 4 must not add cases of its own.* Today an end runs in the task that unloads the module. If that is the process that sets up a library (it closes another one, or its own start fails), an end that waits for a thread would be exactly this case. **Rule for step 4:** there, an end that may wait goes to a process of its own, as it already does under `Forbid()`. Red first, on m68k.
- *Inherited:* AmigaOS 2.0 and 3.1 do the same, seen with one binary; [contract, alternatives and costs](f69-classic-contract.md).
- *To be taken up:* when a real library shows it; or if that rule turns out not to be enough; in any case before m68k is declared qualified, and before F64 is proposed for the common base or upstream.

## Open

- With part 1, segments that could not be released for lack of memory are held by the old daemon until it ends, and then go to the successor. Late, not lost. Not tested: it needs both at once.
- **Part 1, not F64:** `RemLibrary()` leaves a library where it is, without a word, while another task holds the list of `lddemon` (R11: 17 times on x86_64, 38 on m68k; without part 1: 0). Allowed, since a library may always stay, but `LIBF_DELEXP` is not set either, so nobody tries again. Now F66: more than a delay, some callers rely on the removal. *Corrected in part 1; R11 then left it there 0 times.*

## Dependencies

`0001` needs nothing of ours. `0002` is the same correction on top of part 1, where the code around it differs; it is not independent of part 1. Part 1 does not need the correction to be right, but two of its uses on m68k can hang without it, as they do without part 1.
