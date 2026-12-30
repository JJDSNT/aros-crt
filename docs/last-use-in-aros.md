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
