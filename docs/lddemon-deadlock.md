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
