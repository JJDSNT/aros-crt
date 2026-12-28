# Identity and ends apart from the account, tried in AROS

2026-12-28. **Test builds. Nothing here is in our base, proposed or accepted.** Continues [identity and ends](identity-and-ends.md), which had models only. Four questions of the owner: is the independence real, and what does it cost? What do the mechanisms that exist in `task.resource` give? Is F102 real? Which way needs less? Marks: **run** in AROS (hosted x86_64, *one CPU*); *model*; **read**; **H** hypothesis.

## In short

1. **F102 is confirmed on unchanged AROS, without any C library.** Even *two tidy programs* disturb each other. [Section 1](#1-f102-run)
2. **The independence is real, and form B did not have it.** A third form, C, sees only the public side of the lower part, and passes the unchanged tests. The price: two more promises from below, and a lock of its own. [Section 2](#2-form-c-is-the-separation-real)
3. **What exists in `task.resource` goes far.** With one number and one new kind of message, 15 statements, it cures F102 too. [Section 3](#3-what-taskresource-has-already)
4. **It does not carry an account.** It calls under a semaphore, so a listener can not take a listener out, and closing a library may do just that. **Run:** it waits for ever, for itself. [Section 4](#4-where-the-existing-mechanism-ends)
5. **So the smallest step that is known to help several components is not ours.** *Whether AROS needs more than it depends on the heap and on H1, and these are open.* [Section 5](#5-what-this-says-and-what-it-does-not)

## 1. F102, run

[`sockrun`](../tests/part-2/sockrun.c), a program with neither startup code nor C library; [output](evidence/part-2/step-5-f102.txt). Three runs, two of them on unchanged AROS:

| Case | Seen |
| --- | --- |
| a program forgets to close `bsdsocket.library`; the next one in the same Shell opens it | it gets **the base of the dead one**, count 2, **with its open socket.** Its first error is written **to the address that the dead program had given for `errno`** |
| **two programs that do everything right:** one runs the other with `RunCommand()` | both get one base. The inner one sets the place of `errno`, and ends. **The outer one never sees its own error again:** 0 instead of 9. Its errors go into memory of a program that has ended |
| control: the same with a process of its own (`SystemTags()`) | right |
| a process forgets the base and ends; a new one gets the same task address | **it gets the base of the dead one,** in 2 of 3 runs. *In the third, none of 200 processes got that address* |

**Is it a fault, and not only a rule we dislike?** "One base for each task" is written in upstream's source, so the sharing is *known*. That the inner of two correct programs takes away the other's `errno` is promised nowhere (**read**), and writes into memory that is no longer anybody's. And upstream works around it in one place already: `amiga_fdhooks.c` does not keep a base, because *"a later task at the same address would inherit it"*. *By principle 10: a workaround is evidence of the defect.*

**What it is worth:** the same cause as #2100 (*whose is it? The task's*) in a component that neither we nor the C library had a hand in. *One such component is no proof of a general need. `dnssd` is a second by reading only.*

## 2. Form C: is the separation real?

**B was not independent (read, in our own code).** It used the lower part's lock, walked its lists and read its fields. Whoever changes one has to change the other. *We had called the account "a client", and for B that was too much.*

**C** may only include the public side of [`life.h`](../tests/part-2/model/identity/life.h), where the inside of a life can not be named. The compiler watches over it.

| | Part 1 | A | B | **C** |
| --- | --- | --- | --- | --- |
| eight cases of part 1's referee, both sanitizers (*model*) | right | right | right | **right** |
| looks inside the lower part | - | no | **yes** | **no** |
| statements above the lower part | 200, all in one | 147 | 101 | **106** |
| locks for entering or leaving; for finding | 1; 1 | 2; 1 | 1; 1 | **2; 1** |
| a client, x86_64 | 80 bytes | 80 | 96 | **128** |

*A's and B's counts are those of the first page, and C's is counted the same way. The lower part itself grew from 149 to 169.*

**What the independence brought to light,** two promises that B had helped itself to:

1. **A last word for every listener,** also when its life goes without the end having been told. Without it, C kept a list with a client that was gone (*model:* the referee found it).
2. **"Does anybody still know it?"** has to be answered from below.

**Three attempts failed first,** and are part of the result. One index for all clients let *one* program that forgot a client bring down every later search (**run**: a trap in another program). A list for each owner confines that. Going deaf *before* leaving the owner's list was a race; it stays in the tests as a planted fault.

**In AROS** (`patches/part-2/experiments/identity-form-c.diff`, on part 2):

| | Part 2 | With C below |
| --- | --- | --- |
| `ownertest`, `runtest`, `loadtest` | 20, 15, 58 | **20, 15, 58** |
| whole suite, 177 lines of verdicts | | **all the same** |
| F102, with 77 lines in `bsdsocket` as a trial client | wrong | **right in all cases, two runs** |
| begin and end of a run (three runs, alone on the machine) | 340 ns | **560 to 600** |
| the same with one client | 500 to 520 ns | **800 to 880** |
| `CurrentTaskContext()` | 4 ns | 3 to 4 |
| start and end of a program without a C library | 3400 ns | **3600** |

*200 ns more for each program that starts. The aim of part 1 was 2 µs more than the base at most. **No lock on several CPUs was measured, and C takes two.*** [Output](evidence/part-2/step-5-identity-aros.txt).

*So the separation is shown: the C library and `bsdsocket` use one lower part and know nothing of each other.* **What is not shown:** that there is a second client of the *account*. Nobody but the C library asked for it.

## 3. What `task.resource` has already

*Seen as we looked at 1996 to 1998: what was it for, what is a limit of the idea, what only a circumstance?* (**read**, with history)

| Mechanism | Since, for what | What it lacks for a run | Limit of the idea, or circumstance? |
| --- | --- | --- | --- |
| list of tasks, queries | 2015 | tells who is there, not who ended | another purpose |
| hooks for a *kind of start* (`InitTaskHooks()`) | late setting up in the startup code | nothing at the end | another purpose |
| slots, saved and restored | **2012, in `RunCommand()`, around the called program.** In 2023 moved into `NewStackSwap()` | whoever changes stacks is not always a new program: threads and X11 do it too | **circumstance. In 2012 the border was at the right place** |
| **notification hooks** for tasks | August 2026, for `security.library`; now also `dnssd`, audio, two graphics drivers | they know tasks, not runs | **circumstance:** a new kind of message is enough |
| - the hooks are called under a shared semaphore | | nobody can be taken out from inside; no order | **limit of this form**, section 4 |

**Alternative E** (`run-notice.diff`, on *unchanged* AROS, none of our parts 1 and 2): `RunCommand()` gives each run a number and announces its end as a new kind, `TNA_RUNENDS`, to the hooks that exist. No allocation, so no new way to fail. The number lies in `iet_RT`, the field that the resource tracking of the nineties left in each task.

| | E | the lower part with C |
| --- | --- | --- |
| statements in the system | **15**, and 3 new calls | 169, and the account |
| F102, all cases | **right**, one run | right, two runs |
| - with the old `bsdsocket` on the new system (control) | wrong as before, nothing else changes | |
| lines in `bsdsocket` | 89 | 77 |
| whole suite, 177 lines of verdicts | **all as unchanged AROS**, so none of its faults is cured either | all as part 2 |

*That the suite does not move is as expected: E only tells. No C library listens yet. Whether #2100 can be cured on E alone was **not** tried.*

*The trial clients in `bsdsocket` are trials: they close the base of a run that ends. A program that leaves it open on purpose for the next one in the Shell would lose it. **We do not know of one, and have not looked outside AROS's tree.***

## 4. Where the existing mechanism ends

[`hookdead`](../tests/part-2/hookdead.c), **unchanged AROS**, control right:

| | Seen |
| --- | --- |
| **a hook takes another hook out** (`RemTaskNotifyHook()` inside a call) | **it waits for ever, for itself:** it holds the semaphore shared and asks for it alone. *Nothing in the documentation forbids it* |
| a task is removed by another while it is inside a hook | adding and taking out hooks hangs for good; tasks can still be made |

*The second test has to be read with care:* our hook waits, and the documentation forbids waiting for other tasks. The wait only makes the moment easy to hit. A hook may obtain semaphores, so the same moment exists without it; *that was not run.*

**Why the first one matters.** What belongs to a run is mostly closed at its end. `CloseLibrary()` can unload a library, and one that has a hook takes it out then. So **at the end of a run, a hook must not close libraries**, but would have to put it off. Our trial client of E does close, and works only because nothing is unloaded in it.

| Need | E | Would need |
| --- | --- | --- |
| which run; its end | **yes** | - |
| order among listeners (streams before heap) | no | another rule |
| closing libraries at the end | **not safely** | calls outside the lock: the lower part's rule |
| a run that is still held by a thread | no | holds |
| which library, for whom (F99) | no | names of libraries |
| what outlives a library (H1) | no | the relation; *open* |

## 5. What this says, and what it does not

**Shown by experiment:** F102; two different mechanisms cure it; the lower part can be used without knowing the account; separation changes no verdict of the suite.

**Architectural conclusions, open to refutation:**

- **The need "which run is this, and when does it end" is common** and has nothing to do with accounting. *Found in two components that do not know each other.*
- **It does not follow that the larger mechanism is the right one.** For `bsdsocket`, E is enough. *An infrastructure of our own has to give its reasons from needs that E can not meet: order, closing at the end, threads.* These are all needs of the C library.
- **E and the lower part are not two worlds. H** The calls outside the lock could come into the existing hooks: then the evolution of what is there and our lower part would meet. *That is the next experiment, before anything of our own is defended.*
- **Independence costs little code (5 statements above, 20 below), but room and time:** a client a third larger, a second lock at every entry. *If nobody but the C library ever uses the account, B's closeness is a fair choice.*

**Not decided, for the owner:** whether E, the lower part, or their meeting is pursued. Nothing waits for it.

**Not measured:** several CPUs, m68k, AArch64. A real network. `dnssd` as a client.
