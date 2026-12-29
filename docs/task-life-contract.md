# Contract of the life of tasks

2026-12-26. Decision D6 of the [passage to stage 4](contract-decisions.md#passage-to-stage-4-owner-2026-12-26). **In force since 2026-12-26, by the owner's decision**, with the precision in E2 and the condition on L1. It says what is owed; that something meets it is another matter. The first version (commit `863cf95`) is replaced after five remarks of the owner; [what was wrong in it](#what-the-first-version-had-wrong).

Three things are kept apart throughout: **what is owed** (the contract), **what AROS cannot give today** (limits), and **what could do it** (possible mechanisms, none chosen).

## Words

- **Run:** a program from the moment `dos.library` enters its code. Commands of one Shell are different runs, though the task is the same.
- **Four questions about a task**, whose answers may differ: who *created* it; who is *responsible* for it, that is, ends it; on whose *behalf* it works now; in whose *context* it runs. **The creator decides none of the others.**
- **Known task:** the C library has been told of it or has seen it enter.
- **Legitimate user** of a resource: its owner, or somebody to whom it was handed or lent and whose time is not over.

## Part 1. What is owed

### The end of a run

| | Rule | Ground |
| --- | --- | --- |
| **E1** | A run ends in **three steps, that need not fall together:** | [principle 4](ownership-principles.md#2-principles), refined |
| | **1. Logical end.** `main()` has returned, or `exit()`, `_exit()`, `Exit()`, `abort()`, a break. The result is fixed. Nothing new can be begun in its name | C 5.1.2.2.3 |
| | **2. Withdrawal.** Its state can no longer be *found* by anybody who has no right to it. **Complete before another run begins in the same task**, whatever step 3 is waiting for | QA-001 to 006, 009 |
| | **3. Release**, for each resource by itself: when its last legitimate user is gone. *Not earlier, and then really* | QA-007; the owner on memory, M.2 |
| **E2** | What acts outside (locks, current directory, unwritten output, settings of the console) ends with **step 1**. *Not touched:* what was legitimately handed on, lent or shared, as long as the responsibility for it lasts. **This protects what somebody active still uses. It is no reason to keep the state of a run that is over** | principle 5; owner |
| **E3** | What was **handed on** has left the run and is not touched by its end: a block that a library gave or got by its interface; a descriptor passed on by `vfork()` or `exec()`. What was **lent** goes back. What is **shared** ends with the last one | principle 2; QA-044, 019, E2 |
| **E4** | **Detaching** by the documented way is no exception: *the logical end moves* to the end of the second process | QA-069 |
| **E5** | Exit functions and writing of streams: for `return` and `exit()` only | C 7.20.4.3, 7.20.4.4 |

### Tasks at the end of a run

| | Rule | Ground |
| --- | --- | --- |
| **T1** | **A program ends in bounded time.** Its threads end with it | QA-036; POSIX |
| **T2** | No state is taken from under a task that lives and is a legitimate user | principle 4 |
| **T3** | A task that lives on and is a **legitimate user** keeps the **memory** it uses (step 3 waits). *Whether the C library can see it is no condition of this, but a limit (L2).* Files that were not handed to it are closed; its calls on them fail cleanly. **Made precise for `Exit()` on 2026-12-29:** the files of the program stay usable for its threads and are closed after the last; without threads, at once ([rules of state](rules-of-state.md)) | E1, E3; QA-014 |
| **T4** | `RemTask()` on a thread or a crash of it does not stop the run from ending, and nothing is freed twice | QA-037, F29 |

**T1 and T2 can collide**, when a thread cannot be made to end. Then *T2 goes first, and T1 is not met*. That is a **limit, not a fulfilment**: see L1.

### Whose is a task

| | Rule | Ground |
| --- | --- | --- |
| **W1** | Each task has **one responsible**: a run or a library. He ends it before he himself is gone | principle 1 |
| **W2** | A task may work **on behalf of** a run for a time that the interface of the library fixes: a call, or from an opening function to a closing one. *Meanwhile it may use what the run handed over; afterwards not* | QA-050 |
| **W2a** | **On whose behalf is asked for each piece of work, not once for a task.** A worker that was made during a call of A may work for B next | owner, 2026-12-26; pools of workers |
| **W2b** | **A copy of a descriptor is no owner by itself.** `dup()` in a client's call makes a second reference; *whose* it is has to be settled as for any other: does it live on when the client ends, who closes it, and is it counted as the library's? Only a reference that the library has really *acquired* stays valid after the client | E1, E3; owner |
| **W2c** | **A function that a program gave** (callback) is lent like everything else: its code, its data and the run it belongs to have to be there. *That the library's thread lives on is no leave to call it after its program is over.* While it runs in the library's thread, it is the program's code: it works with the program's things | U1 the other way round; owner |
| **W3** | **A library's task goes on when the client ends**, and has the library's own memory and files | QA-056, 053 |
| **W4** | While a library's task still works on behalf of a client, the library is a legitimate user of what was handed over. Memory stays (E1, step 3). *When its client ends, the library has to deal with that, and touches nothing any more that is no longer its to use* | E3, T3 |
| **W5** | Its settings (umask, directory, locale) are not those of whoever happened to load the library | QA-055 |

**Two kinds of thread in a library, one rule:** the worker of a decoder that runs a client's job, and the mixer that serves everybody, *both* have the library as their responsible. They differ in W2 only.

### Unloading

| | Rule | Ground |
| --- | --- | --- |
| **U1** | **A library is not unloaded while anything still depends on its code or on state inside it.** A client that has it open; a task of its own; a call in progress; a function that will be called later (exit function, destructor of a key, hook); an opening or closing under way | QA-080, 056, 057 |
| **U2** | **Who depends only on data with an owner of its own does not hold the library:** a block given to a client outlives it | QA-044, T30 |
| **U3** | Refusing is immediate. Nobody waits in a sweep, and between the question and the unloading nothing new may begin | QA-080, A6 |
| **U4** | A library that is refused again and again shows by whom | D7 |

### `errno`

| | Rule | Ground |
| --- | --- | --- |
| **N1** | **One `errno` for each task *in each run*.** Two threads of a program do not share it, nor do two runs in one task | C11, POSIX; QA-010, 025; [T10](qualification-4.md) |
| **N2** | A nested run begins with 0. Afterwards the outer run finds its own, **value and address** | C 7.5; QA-010 |
| **N3** | A library called by a program sets the `errno` of its caller | QA-045 |
| **N4** | A library's own task has one of its own; an error in it reaches a client only by the library's interface | QA-050 |
| **N5** | The address of an ended run's `errno` is written to by nobody | QA-106, F15 |

### Always

**A run that is over never changes the state of a later one.** Damage by memory that somebody uses without a right to it is outside (E7).

## Part 2. What AROS cannot give today

**A declared limit is not an accepted one.** Each needs the owner's name in 4D.

| | Limit | Which rule is not met | Why |
| --- | --- | --- | --- |
| **L1** | A thread that computes and never comes to a point of cancellation holds its program for ever. So does one that waits by a function of `exec` or `dos` directly | **T1** | one memory for all: removing it leaves locks held and lists half changed. `pthread_cancel()` acts at points of cancellation only, *also for a thread that asked for the asynchronous kind* (read) |
| **L2** | A legitimate user that the C library has never seen cannot be kept in view: **T3 is then not met** | T3 | a plain task that borrows bases tells nobody |
| **L7** | A library that calls a function of a program that is over calls code that is no longer there. The C library does not see the call | W2c | *the library has to forget such functions when the client closes it; a client that left without closing is not announced to it* |
| **L3** | Whether `CreateNewProc()` was called by a library or by the program cannot be seen | W1, for such tasks | same function, same task |
| **L4** | On whose behalf a thread works cannot be seen at all | W2 | it is a matter of meaning |
| **L5** | Hooks, interrupts and callbacks that a library has handed out are not visible to the C library | U1 | *the library has to keep itself open; the means exist* |
| **L6** | A client that closes the library while a call of its own is still going on | U1 | breaks the rule of `CloseLibrary()` |

**On L1.** QA-036 names threads that wait on a condition, a mutex or a pipe. For these T1 is owed in full, and *today it fails* (T05). For threads that compute there is no scenario; **[QA-107](qualification/catalogue.md#qa-107): *mandatory* and *not met, limit L1***. So it can never be counted as shown. *The owner has not accepted this limit as a final solution: its way stays open and visible until the evaluation of acceptance.* What can be asked for even so: the program *says* which thread holds it; the thread ends at its next call of the C library; a user can see that the program is over logically.

## Part 3. What could do it

*Nothing chosen. Only to show that no rule asks for the impossible without saying so.*

| For | Possible |
| --- | --- |
| T1 | make waiting in the C library a point of cancellation; a second look at the asynchronous kind, where the thread itself has promised to hold nothing |
| W1 | `libpthread` is part of each module, so the code that called `pthread_create()` is known. That names the **creator**. It gives a *default* for the responsible, no proof, and says nothing about the beneficiary |
| W1, L3 | a statement by the library for `CreateNewProc()` |
| W2 | *by default* a thread made during a call can use the client's numbers **until that run ends**, then they lead nowhere. Would serve QA-050 and QA-056 without a statement. **Not shown, and wrong for a pool of workers (W2a):** the worker's next job is for another client. A library can also take a reference of its own while the client's call is going on, for then the client is known; *possible, not shown*; settings (W5) speak against taking everything over |
| U1 | the count of openings, and a count of own threads and registered functions; `lddemon` already spares a library with an opening under way |

**If the default for the responsible is wrong:** a thread wrongly taken for the library's keeps memory too long. One wrongly taken for the program's loses its state in the middle of its work. *So a library's thread counts as the library's until something else is said.*

## Decided

The five questions of the draft were answered with yes (owner, 2026-12-26): T1 as a guarantee with L1 *not met*; three steps of an end; the library as the responsible of its threads; U1 with U2 as its border; N1 to N5. **Also accepted:** a surviving task keeps its memory, but its calls on files that were not handed to it fail; a library that works for a client has to deal with the client's end.

In the [catalogue](qualification/catalogue.md): QA-107 new. QA-014 and QA-034 are grounded by this contract. **QA-014 and QA-056 are *mandatory* without a condition** (corrected the same day; for an hour they were conditional on what the C library can see, which is a property of an implementation). That only pthreads are tested makes the *coverage* partial, not the guarantee.

## What the first version had wrong

| | |
| --- | --- |
| "`errno` is always the task's own" | contradicted our own T10 and the finding that a task and a run are not the same |
| L3, "a pthread belongs to whoever created it" | took the creator for the responsible, against our principle 1 and the table of five attributes |
| Q1, "it is the program's fault" | presented a limit of the system as if the guarantee were met |
| L6, L7 | one end for everything; detaching as an exception |
| L9 | protected pthreads only |

## What it does not say

How a run or a library is recognised; constructors of a library; groups of libraries (QA-067); `chdir()` and `setenv()` between threads; `exit()` in a plain process (QA-035); keys and their destructors in plain tasks (QA-039); `exec()`.
