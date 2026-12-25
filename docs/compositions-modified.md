# Modified compositions AC1′ to AC6′

Date: 2026-12-25. On paper only; nothing is chosen. Each is the [composition](compositions.md) of the same number **with the changes named here, and nothing else**. The originals and their [verdicts](confrontation-results.md) stay as they are. A property that comes from a change belongs to the modified composition only (rule R8).

Origin: the owner's decisions of 2026-12-25 on the open answers N1 to N5. **O**: decided; **A**: content added by the author in carrying it out. *Nobody has read the additions before the evaluators.*

| | N1 | N1b | N2 | N3 | N4 | N5 |
| --- | --- | --- | --- | --- | --- | --- |
| **AC1′** | | x | | | | x |
| **AC2′** | x | x | | x | | |
| **AC3′** | | x | | | | x |
| **AC4′** | | x | x | | | x |
| **AC5′** | | x | | x | | |
| **AC6′** | | x | | | x | |

> **Judged** in the [supplement](confrontation-supplement.md), **before** the correction that is marked in N1b. Those verdicts stand for the text as it was. The second phase uses the corrected text.

## Facts used

Read at `5e0716c030`; they describe the present system and are no merit of a composition.

- `exec()` calls `RunCommand()` on the task that runs the old program (or the child's process), and leaves by `_Exit()` when it comes back. If `RunCommand()` cannot start the program, it returns -1 before any code of it has run.
- `RunCommand()` knows nothing of the C libraries. Today the new program's `posixc` base finds the old one through a storage slot of the same task, and a flag tells it to take values over.
- While a task runs as `vfork()` child, `posixc` already sends *that task only* to another descriptor table.
- The thread library calls registered functions at the beginning and end of each pthread, on the thread. `posixc` opens a base for it there, and notes on the task that a *thread* is opening. **Whose** thread it is, is not noted. The thread library is linked into the program or library that uses it.
- `detach.c`, early form: the second process gets handles of its own; `detach.c` closes them, and `Input()` and `Output()` are none, *before* the C libraries are opened there. Form with `Detach()`: the C libraries are opened on those handles, and `Detach()` closes them later.

## N1b: how inherited state reaches the new program (O: the need; A: the answers)

**What** is inherited is the common table of the original, section 2. Here: how it passes the start. In all of them the old party ends only when the new program *has begun*; if it cannot be started, nothing has changed.

| | Answer | Follows from |
| --- | --- | --- |
| **AC1′, AC3′, AC4′** | `exec()` marks the record that the task carries: "hand over". The starter creates the new record, sees the mark on the outer one, and calls the C library's function, which copies the inherited values and descriptors into the new record; then it ends the old one. So also for programs without C | the starter sees both records. **One answer for three**, since they share the record; it counts once |
| **AC2′** | `exec()` notes its door on the process. The first door that a *program's* start code opens there takes values and descriptors over, and the C library then closes the old one | knowledge comes with opening. It needs the process as the place of the note: a second exception beside N1 |
| **AC5′** | `exec()` puts the old number into a further registered slot, which `RunCommand()` does *not* empty. The first opening of a C library on empty slots takes over from it, clears it and ends the old number | the beginning is the first opening |
| **AC6′** | the same slot; the program's first code takes over, or the first marked entry on empty slots | the beginning is the program's first code. **Same mechanism as AC5′**; counts once |

- **Correction (O, 2026-12-25, after the supplement), for all six:** the descriptors that `exec()` must close (close-on-exec) are closed by the old program's `exec()` **before the new program starts**, as a step of its own, whoever takes over the rest and whether or not anybody does. The words "the old party ends only when the new program has begun" hold for everything else. This is a correction of the text; that the mechanisms satisfy the guarantee is not shown by it. **Open:** what holds for these descriptors if the new program cannot be started after all; when the note or slot is cleared then.
- **Limit of AC2′, AC5′, AC6′:** a new program that opens no C library takes nothing over; its directory, variables and handles are those of the process all the same. The old party then ends when `RunCommand()` comes back to `exec()`.
- **Price:** AC1′, AC3′, AC4′: one more call from dos.library into the C library. AC5′, AC6′: one more slot with a rule of its own.

## N1: the `vfork()` child in AC2′ (O)

From `vfork()` to `exec()` or `_exit()` the C library sends the calls of **this task** through the program's door to a new door, the child's. It has copies of descriptors, umask, ids, path mode and signal mask; memory stays the program's door's. The other threads keep the program's door. **Keeper of the child's door is the C library:** it closes it at `_exit()`, or at `exec()` after the handing over (N1b). A failed `exec()` leaves it. A library that the child calls uses its own door as ever.

- **Additional dependence:** the C library must know the calling task.
- **Against the original idea:** AC2/5 says that the task plays no part. In AC2′ it does, for this time. The door in the call then no longer says alone who is meant.

## N2: a detached program in AC4′ (O)

`detach.c` states to the record: *the main code goes on in that process.* It does so while the first process still waits. The return of the first process is then no end. The first end is due when the main code in the second process ends, by any way; that process's first code in dos.library carries it out. If the process cannot be created, nothing is stated.

- **Consequence for the character of AC4:** here it does not observe, it is told, as AC1 is. Everything else that goes on (other processes, kept code) is still observed. Programs that detach must be linked again.

## N3: a thread's own opening, in AC2′ and AC5′ (O; A: *whose*)

`pthread_create()` notes the creator's party on the new thread before it runs. The opening that the thread library's function makes for the thread takes it from there.

- **AC2′:** the party is the door through which the module works that called `pthread_create()`. The thread's opening leads to *that door*, and opens none of its own; closing it at the thread's end closes no door.
- **AC5′:** the module says whether it is a program or a library, since the thread library is linked into it and its start code differs. A program's thread: the opening counts for the program's account. A library's thread: for the account of the library's opening. F and S follow the number in the slots, as in the original.
- **Reach:** threads made by `pthread_create()` in modules that are linked again. **Not covered:** processes and tasks made directly (`CreateNewProc()`, `NewAddTask()`) that open a C library themselves; modules not linked again. *What holds for them stays open:* the opening counts as in the original, that is, as an opening of an unknown kind.
- **Not part of N3:** who closes the program's own bases if it is linked with a base for each thread, since its start code closes none. In AC5′ they are then left over, and AC5/6 applies as after `Exit()`: `RunCommand()` gives them to the cleanup function. In AC2′ the program's door is closed by the start code as in the original (AC2/6), which needs a changed `relbases.c`.

## N4: marks between programs in AC6′ (O)

The pointer to a task's marks is one of the registered slots. `RunCommand()` puts it aside with the others, gives the new program an empty one, and puts it back in the end, also after `Exit()`. A program's last code first drops all marks of its run. A run therefore begins without marks, whatever party started its process: the run goes before the lowest mark that a new task receives.

A mark that passes the caller's party on names no number of its own. While a task is a `vfork()` child, such marks lead to the child's number.

- **Limit:** after a `longjmp()` out of a client's function *inside the same program*, marks above stay until the next marked entry, as in the original.
- **Price:** one slot.

## N5: streams 0 to 2 of a detached program in AC1′, AC3′, AC4′ (O; A: details)

The record begins in the Shell's process, but **its streams 0 to 2 are filled only when the first C library is opened, from the handles of the process in which that happens.** For a detached program this is the second process.

- *Early form:* there are no handles then (facts). 0 to 2 are put on `NIL:`.
- *Form with `Detach()`:* 0 to 2 are on the second process's own handles, which belong to `detach.c`. Before it closes them, `Detach()` puts 0 to 2 on `NIL:`.
- **Responsibility:** the Shell's handles are never used by the run after the split. The second process's handles are opened and closed by `detach.c`. The run closes only what it opened.
- **Limit:** output of a detached program goes nowhere unless it opens something. AC2, AC5 and AC6 begin after the split; for them the general start content of the original applies unchanged.

## Libraries that are not linked again

Section 4 of the original lists what works without linking again. For libraries this was a prediction. **It is withdrawn as a statement of the definition** (owner's decision, 2026-12-25): compatibility with libraries that are not linked again is *not shown*, in none of the six. It excludes none of them. Recorded apart: what must be linked again, what must be changed in the source, and what is owed to others meanwhile. Isolation of other programs is owed in every context that a composition supports.
