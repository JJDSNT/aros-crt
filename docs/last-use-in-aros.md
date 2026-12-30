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

> **Interrupted on 2026-12-30: the disk of the host was full.** And one mistake of ours, found from the manifests afterwards: from 04:41 UTC on, the system that we called "ring" held the kernel with the *search*. **Speed in AROS and the suite were therefore never run with the ring.** What is below says which one was run.
>
> *Complete:* the 21 kinds of end (both), the test on the build machine (both). *Partial:* the suite (search only). *Missing:* speed and suite of the ring in AROS.

[Output](evidence/part-2/last-use-in-aros.txt). In AROS: [`lastuse`](../tests/part-2/lastuse.c), whose judge knows no places: *each run once; nobody works in it afterwards; not before `TNA_RUNENDS`; first task right; a removed task is in no list of exec any more.*

| | |
| --- | --- |
| **the 21 kinds of end** | ring: 21 right. Search: 21 right, with the same counts. Before: the message does not exist, all fail |
| **the decision alone, random lives** | 532,763 runs told, once each and at the right moment; 209,271 of them had their record handed on; 4,687 makers were removed in the middle of making. Address checks clean. Same for ring and search |
| **planted faults** | 9 for the ring, 8 for the search: each found |
| **suite** | **partial, search only.** Three tables complete, one run each: 130 verdicts as before, among them the same failures; one reported number differs (T16, 51 bytes instead of 52). The fourth table stopped at 98 of 110 entries and is not judged. Ring: not run |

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

**4. Simplicity and cost.**

| | Before | Ring | Search |
| --- | --- | --- | --- |
| an empty program, median of 9 | 3.98 us | *not measured* | 4.28 and 4.15 us (two series) |
| a thread made and joined, median of 9 | 156.5 us | *not measured* | 158.0 and 158.5 us |
| leaving, 64 places in the system (build machine) | - | 2 ns | 86 ns |
| entering or offering, the same | - | 92 ns | 81 ns |
| state for each place | - | two pointers more | - |
| lines of the core, without empty ones | - | 77 | 72 |

*The differences between threads are smaller than those between runs.* With the search a program costs 0.2 to 0.3 us more than before. The two series of the search differ by 0.13 us: a difference between ring and search smaller than that could not be seen this way.

**5. Independence from J.** Nothing of J is in it, and the message is right without it. What J would need, a record that is handed on, is there for one field of our own.

## 4. Is the ring needed?

**Not for correctness:** L4 and the first half of L5 hold. *That its gain is hard to measure in AROS is not shown,* for the ring was not measured there. The pointers of the ring save a look through the list when somebody leaves. But entering needs that look as well, to find who is there already. So the ring takes away about half of the looking, by the numbers of the build machine: tens of ns with 64 places.

| Needed for the responsibility | Not needed |
| --- | --- |
| a place for each worker, *before he runs* | the ring |
| somebody who answers for a worker that is removed | a count |
| one keeper of what is known of the run, *as soon as there is something to keep* | a record of J |

**We lean to the search for the steps that follow** (*provisional; open until the ring is measured in AROS*): the same guarantee with less state. The time under the lock grows with the number of tasks (1,024 places: 4.7 us each time). If a measurement asks for more, the ring can come back behind the same three functions.

## 5. What does not fit well yet

*By the criterion of the owner: many special rules are a sign that a duty lies in the wrong place.*

1. **A plain task has no place,** so there is one rule for it alone (`tr_Plain`). Nobody makes a place for it, for `AddTask()` knows no run.
2. **A thread is recognized by its `tc_UserData`,** because `CreateNewProc()` can not be told for whom a task is made.
3. **Two records in the same frames:** `TaskProgram` and `TaskPlace` say partly the same (task, run). `tp_Users` counts the threads in the code of a program, which is close to the same fact.

*Our reading, not shown:* 1 and 2 come from one thing, that a task has no place **from birth** in `exec`'s own record. That is the room which the last step is to try. It would take both rules away. 3 can be joined before that.

## 6. Limits

| | |
| --- | --- |
| **not run** | speed and suite with the ring; the rest of the suite with the search. *To resume: build both kernels, compare their sums before the runs* |
| **H6, H8** | as before: no room is reserved, no holder is noted. *Nothing in this step mends them* |
| **growth, for H5** | a place has 96 bytes on x86_64, 46 on m68k. In existing requests: a thread's record in `libpthread` once, `vfork()`'s twice. In frames on the stack: `RunCommand()`, each process, the end of a library, `RemTask()`. *Not judged here* |
| **several CPUs** | read only. The lock is that of the task lists. A task that starts before its launch is finished takes its place itself (in the test of the build machine). *Not run* |
| **m68k** | the core compiles; not run |
| **68k programs in the emulation** | not run; the gap stays |
| **a worker in a job for a client; detaching by the classic way** | as before: not known to the run |
| **a program that stands still after a crash** | not over, by contract |
| **programs with an old `libpthread`** | their threads have no place: the end of the run is told too early and more than once. *Nobody acts on the message yet, so nothing breaks.* To be treated before somebody does: they must not fail silently. [Not a criterion for the choice](contract-decisions.md#2026-12-30-the-ring-in-an-experimental-copy-of-aros) |

**Our own faults on the way,** both found before they could count: `vfork()` made its offer while the parent worked in the child's name, so the end would never have been told (reading); a plain task removed while it makes a thread, the same (a planted fault that was not found showed that the test never had that case).
