# The last use of a run, in an experimental copy of AROS

2026-12-30, first step of a joined build, [authorized by the owner](contract-decisions.md#2026-12-30-the-ring-in-an-experimental-copy-of-aros). Branch `experiment/last-use` on `slice-4`. **Not a proposal, no contract changed, nothing upstream.** The C library does not act on the new message yet, and no room is reserved.

## 1. Before the runs

### The responsibility, without a mechanism

**Say once, when nobody works in a run any more, that this was so.** Today only the *return of the program* is told (`TNA_RUNENDS`), and threads can go on after it. Contract E1 asks for both moments.

It follows from the kinds of life, not from a ring:

| Who works in a run | How it begins | How it can end |
| --- | --- | --- |
| program under `RunCommand()` | by its caller, in his task | returns, `Exit()`, removed |
| process | `CreateNewProc()` | the same |
| thread of a program | made *for* the run by one who is in it | returns, removed before or while it runs, its making fails |
| child of `vfork()` | two tasks, one after the other | `_exit()`, `exec()` |
| plain task | `AddTask()` | returns, `RemTask()` |

The run of a loaded module is not among them: its end is that of its code, and `lddemon` tells it.

### What every solution needs

1. **Each worker is known from before he runs** until after his last act. So who makes a thread has to say for which run, *before* it exists.
2. **Memory for that which can not fail.** It is there: frames of `dos.library`, and what the maker of a thread has for it.
3. **An end that the worker does not reach himself:** `RemTask()` by another.

### Alternatives

| | Is somebody else there? | |
| --- | --- | --- |
| **ring** | the place has a neighbour | two pointers for each place |
| **search** | look through all places for the same run | no more state; time grows with the tasks of the system, under `Forbid()` |
| **count** | a number | it has to live somewhere: with one of the workers, who can go first. Then an heir has to be *found*, so it needs a ring or a search as well. **Not a third way; not built** |

Ring and search are built from the same source (`PLACES_SEARCH`), and get the same tests.

### Predictions

| | |
| --- | --- |
| **L1** | for each kind of life above: one message, after the last worker's last act, and after `TNA_RUNENDS` where that comes |
| **L2** | number of the run and first task are the same in the message, whichever task had the record |
| **L3** | `RemTask()` by another: told after exec has removed the task, also if it never ran, also under `Forbid()`. No memory, no wait, no semaphore |
| **L4** | ring and search give the same answers |
| **L5** | the ring is *not* needed for correctness. Its gain is time when leaving; as the other operations look through the list too, we expect it to be hard to measure |
| **L6** | no other test changes its verdict. One visible difference: a thread does not tell `TNA_RUNENDS` for a run of its own any more, that nobody ever used |

**What would refute it:** a message missing, twice, or before the last act; a case that needs memory or has to wait; a need of a record of J.

## 2. What was built

[`last-use.diff`](../patches/part-2/experiments/last-use.diff) on `slice-4`. Hosted x86_64, one CPU.

- **A place** (`struct TaskPlace`): one who works in a run for longer than a call has one. It lies in a frame of `dos.library` (`RunCommand()`, a process), in `lddemon`'s frame for the end of a library, or in what `libpthread` and `vfork()` have for a new task in any case.
- **An offer:** who makes a task for a run enters its place *before* the task exists. The task is given the run at its launch, before it runs.
- **One of the places keeps the record.** Who leaves hands it on. The record says who was first, and nothing of model J.
- **A new message,** `TNA_LASTUSE`, beside `TNA_RUNENDS`, that keeps its meaning.
- What decides is in one file without lock, memory or call, `places_core.c`. The [test on the build machine](../tests/part-2/host/places_test.c) compiles the same file.

Only `task.resource` tells the end. It holds its short list lock for a few pointers, never while somebody is told.

## 3. Results

[Output](evidence/part-2/last-use-in-aros.txt), with the sums of what was run. In AROS: [`lastuse`](../tests/part-2/lastuse.c), whose judge knows no places: *each run once; nobody works in it afterwards; not before `TNA_RUNENDS`; first task right; a removed task is in no list of exec any more.*

> **A mistake of ours, corrected.** In the night of 2026-12-30 the system called "ring" held the kernel with the *search* from 04:41 UTC on. What was measured then as "ring" is not used, or counted for the search, that it was. The ring's kernel was built again from the committed source: *bit for bit the one of the first valid runs.* The script now refuses a kernel whose sum does not belong to its name.

| Configuration | Kernel, SHA-256 | |
| --- | --- | --- |
| Slice 4 | `69fd1f70fcab5eb6` | the reference, no message |
| ring | `f0bff7811fd8537d` | |
| search | `c8ba6947ae5322b7` | differs from the ring in one option of the compiler, `PLACES_SEARCH` |

`dos.library`, `lddemon`, `posixc.library` and all programs are the same files for ring and search. Slice 4 has its own three, and the same programs.

### The five points of the owner

**1. Identity.** Number and first task are the same in the message, whoever kept the record at the end. *Handing on is ordinary, not rare:* also after `pthread_join()` the thread is often still on its way out of `dos.library` when `main()` returns.

**2. Once, and at the right moment.** Shown for all kinds above. The moment is *later than the return of the program* when a thread is still on its way out. That is what the contract asks.

**3. `RemTask()` and `Forbid()`.** The mechanism asks for no memory, does not wait, and takes no semaphore. If a task removes another one, it stands in for it, place by place, in its own frame, and leaves when `exec` has removed it.

**But who hears the message can not always wait:**

*(Counted with the search; for the ring from the source, that is the same there.)*

| The last one | How the message comes |
| --- | --- |
| program, process, plain task that returns | not under `Forbid()` |
| thread | under the `Forbid()` with which `libpthread` leaves its code. `dos.library` waits there today as well (it closes streams), and the code that it guards has been left |
| **removed by another task** | **under the `Forbid()` of a stranger. To wait there would break it** |
| end of a library | under that of `lddemon` |

*So the C library can not simply close files when it hears this.* For a removed task somebody else has to do the waiting part. **That is no fault of the ring; it is a condition for the next step.**

**4. Simplicity and cost:** [section 4](#4-ring-search-slice-4).

**5. Independence from J.** Nothing of J is in it, and the message is right without it. What J would need, a record that is handed on, is there for one field of our own.

## 4. Ring, search, Slice 4

> **Decided afterwards, 2026-12-30: [the ring](contract-decisions.md#2026-12-30-the-ring-is-taken-for-the-experiment-the-second-step-is-opened), for the experiment.** The search stays as a reference. Next: [who has opened what](who-opened-what.md).

*Facts to decide by, as they were put before the owner.*

### Correctness

| | Slice 4 | Ring | Search |
| --- | --- | --- | --- |
| 21 kinds of end | the message does not exist | 21 right | 21 right |
| random lives, build machine | - | 532,763 runs, no error | the same |
| planted faults found | - | 9 of 9 | 8 of 8 |
| suite: 248 cases, 240 verdicts, one run of each case | reference | none differs | none differs |

*Nothing found so far tells ring and search apart by correctness.* The suite is no Green for that: the verdicts that fail in Slice 4 fail in all three. One number was different with the ring (T03b, 32 bytes, inside the margin of 256). Repeated five times on each: it lies between -16 and 32 by chance, in Slice 4 between 0 and 16; nothing is missing after the unloading.

### Time

Hosted x86_64, one CPU, median of 9, three rounds with the systems by turns. *Others:* processes that only wait, each in a run of its own.

| us | Others | Slice 4 | Ring | Search |
| --- | --- | --- | --- | --- |
| an empty program by `RunCommand()` | 0 | 3.98 | 4.00 | 4.10 |
| | 100 | 3.93 | 4.10 | 4.63 |
| | 1000 | 3.98 | **4.10** | **12.85** |
| a thread made and joined | 0 | 156.5 | 154.0 | 153.0 |
| | 100 | 163.0 | 164.5 | 165.0 |
| | 1000 | 343.5 | 350.5 | 353.0 |
| offering a place and leaving it, alone | 0 | - | 0.07 | 0.07 |
| | 100 | - | 0.41 | 0.75 |
| | 1000 | - | 6.7 | 12.4 |

### Scaling

- **A program:** with the ring its cost does not depend on how many tasks there are. It begins a new run, so it need not look who is there, and its neighbours tell it whether it is the last. **With the search it grows with every task of the system,** about 9 ns for each.
- **A thread, a process:** both forms look through the list when a place is entered. The search does it once more at the end. In a whole thread this is not seen above the noise; Slice 4 itself doubles from 100 to 1000 others, for other reasons.
- **Under the lock:** the longest single hold is one look through the list, *in both.* The search has it more often.

**This corrects what we had expected** (L5: "hard to measure"). It holds up to some tens of tasks. With 100 it can be measured in an empty program (0.5 us), with 1000 it is three times the program's cost. *A real program costs far more than an empty one; that was not measured.*

### Memory

| | Ring | Search |
| --- | --- | --- |
| a place, x86_64 / m68k | 96 / 46 bytes | needs 80 / 38; *as built it carries the two unused pointers* |
| allocations of its own | none | none |
| requests that grow | a thread's record in `libpthread` by one place, `vfork()`'s by two | the same |
| on the stack | one place in `RunCommand()`, in each process, at the end of a library; one for each place taken over in `RemTask()` | the same |
| kernel file, beside Slice 4 | + 6,056 bytes | + 5,824 bytes |

### Complexity

| | Ring | Search |
| --- | --- | --- |
| lines of the core, without empty ones | 77 | 72 |
| decisions in it (`if`, loops, `&&`, `||`, `?`) | 32 | 29 |
| state that must agree | the list, and the ring of each run | the list |
| can go wrong for itself | a place in the list and not in its ring (planted: found) | - |
| interface, users, `RemTask()`, `vfork()`, offer, record | the same | the same |

*The mechanism is 5 lines of about 310. What makes this step large is common to both.*

### What this leaves to be weighed

| For the ring | For the search |
| --- | --- |
| programs do not get slower with the number of tasks | one thing less that has to agree |
| less time under the lock in all | 16 bytes less for each place on x86_64, 8 on m68k |

Needed for the responsibility in either form: a place for each worker *before he runs*; somebody who answers for a worker that is removed; one keeper of what is known of the run. *Not needed:* a count, a record of J.

*Not looked at:* whether entering could do without the look through the list (who makes a thread has a place himself). That would help the ring only. How many tasks a real system has, was not counted either.

## 5. What does not fit well yet

*By the criterion of the owner: many special rules are a sign that a duty lies in the wrong place.*

1. **A plain task has no place,** so there is one rule for it alone (`tr_Plain`). Nobody makes a place for it, for `AddTask()` knows no run.
2. **A thread is recognized by its `tc_UserData`,** because `CreateNewProc()` can not be told for whom a task is made.
3. **Two records in the same frames:** `TaskProgram` and `TaskPlace` say partly the same (task, run). `tp_Users` counts the threads in the code of a program, which is close to the same fact.

*Our reading, not shown:* 1 and 2 come from one thing, that a task has no place **from birth** in `exec`'s own record. That is the room which the last step is to try. It would take both rules away. 3 can be joined before that.

## 6. Limits

| | |
| --- | --- |
| **H6, H8** | as before: no room is reserved, no holder is noted. *Nothing in this step mends them* |
| **growth, for H5** | a place has 96 bytes on x86_64, 46 on m68k. In existing requests: a thread's record in `libpthread` once, `vfork()`'s twice. In frames on the stack: `RunCommand()`, each process, the end of a library, `RemTask()`. *Not judged here* |
| **several CPUs** | read only. The lock is that of the task lists. A task that starts before its launch is finished takes its place itself (in the test of the build machine). *Not run* |
| **m68k** | the core compiles; not run |
| **68k programs in the emulation** | not run; the gap stays |
| **a worker in a job for a client; detaching by the classic way** | as before: not known to the run |
| **a program that stands still after a crash** | not over, by contract |
| **programs with an old `libpthread`** | their threads have no place: the end of the run is told too early and more than once. *Nobody acts on the message yet, so nothing breaks.* To be treated before somebody does: they must not fail silently. [Not a criterion for the choice](contract-decisions.md#2026-12-30-the-ring-in-an-experimental-copy-of-aros) |

**Our own faults on the way,** both found before they could count: `vfork()` made its offer while the parent worked in the child's name, so the end would never have been told (reading); a plain task removed while it makes a thread, the same (a planted fault that was not found showed that the test never had that case).
