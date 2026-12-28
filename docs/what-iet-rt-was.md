# What `iet_RT` was, and what five users of today have in common

2026-12-28, questions of the owner. Reading of history and code; one check with a preprocessor. **Nothing was run in AROS, no choice made.** Marks: **F** fact, with its source; **H** hypothesis; *open*.

## 1. Purpose

**A tool for the author of a program, that was meant to grow into cleaning up after a dead task.**

- **F** The manual of 1997 (`docs/src/devinf_outside.src` in [17f8e04929](https://github.com/aros-development-team/AROS/commit/17f8e04929)) names three aims: take notes of resources, check their use, close them when the program has crashed or forgot them.
- **F** It worked by *macros*: a program defined `ENABLE_RT`, called `RT_Init()` and `RT_Exit()`, and was compiled again. `AllocMem()` then became `RT_IntAdd()` with file and line. That is why it was built into programs: only so could it name the line.
- **F** `iet_RT` held its tables, one set for each *task*. It came on 1997-02-17; the code used it from 1997-04-18 ([941d3703a4](https://github.com/aros-development-team/AROS/commit/941d3703a4)): *"It's now possible (when I've added some more functions) to clean up after a task died."*

## 2. Why it did not become what was meant

| | |
| --- | --- |
| **F** The part for dead tasks is not there | In three revisions looked at (1997-04, 1998-08, 2021-02) only the tracking code and the declaration name `iet_RT`. **Exec's end of a task never looked at it** |
| **F** Its authors said so | same manual: *"The only disadvantage of the current implementation is that the resources won't be freed if the program crashes."* |
| **F** The rest did exist | commit of 1997-04-03: *"RT works now (see demo)"*. *Their statement. The code of 1998 [was run](tracking-of-1998-run.md) on 2026-12-28, on the build machine: it does* |
| **F** Switched off on native systems | 1998-08-29, [fc4fdf0e33](https://github.com/aros-development-team/AROS/commit/fc4fdf0e33): *"(temporarily)"*, with a `FIXME`. It stayed so to the end. **No reason is given** |
| **F** Later it tracked nothing, anywhere | In 1997 `proto/exec.h` and others switched the macros on. On 2000-05-12 ([478baa00d7](https://github.com/aros-development-team/AROS/commit/478baa00d7)) those headers became generated files; the generators that still wrote those lines were removed one by one, the last in 2011. In 2021 **no file switched them on** |

*Checked:* in 1997 the demo's 16 calls for memory, a library and files become tracked calls. In 2021 the same demo keeps `RT_Init()` and `RT_Exit()`, and **not one call between them is tracked** ([output](evidence/part-2/rt-demo-preprocessed.txt)). *Not known:* the day it broke; between 2000 and 2011.

**H** Why the last step was not taken. Nobody wrote it down. What we can say is that this design *could not* have taken it safely: the task's own code did the freeing, so nobody could do it for a dead task; and only programs compiled for it took part. *That is our reading, not their reason.* **[Too strong, corrected](convergence-1997.md#correction-in-their-favour); that only programs compiled for it took part was a choice, [not the design](resource-tracking-evolved.md#1-what-the-design-was).**

## 3. The removal in 2021

- **F** [36d512db33](https://github.com/aros-development-team/AROS/commit/36d512db33), 2021-02-21: *"Removed non-working remains of resource tracking."* No more is said. The check above bears "non-working" out.
- **F** The same day brought several removals of unused parts (gadget classes, a country file). **It looks like tidying.** *(We had written "not a decision against the idea"; the commit does not show that.)* We found no discussion; *mailing lists and forums were not searched.*
- **F** The field stayed, with its comment, and has no user upstream. *Our part 1 took it for the current context.* It should get a name of its own if that place is kept.

**What it teaches.** The state was tied to the task, the clean-up to the program's own code. When the code was gone, so was the clean-up. **Whoever cleans up must outlive the one that is cleaned up after.** *It does not prove that exec has to do it.*

## 4. Do the five users reveal one responsibility?

> **Withdrawn in part the same day:** [`dnssd` is our own work and its contract names the task](from-the-invariants.md#2-self-criticism-dnssd). Finding 1 below does not hold for it, and for `v3d` it is not shown. *What is common is the need to be told of an end, not our account.* The text is kept as written.

`security`, `audio_esys`, `dnssd`, `v3d`, `vc4gallium`. **All by reading.** The last two are the same code twice, so there are **four cases, not five.**

| | What it keeps for a task | What it wants to know | Is "about to end", as today, enough? |
| --- | --- | --- | --- |
| **`security`** | identity, inherited from the maker; login tickets | birth *with the maker*, and the end | **H** not on SMP: if a task is removed by another while it runs, it can ask for its identity after its entry was freed, and gets a *new* one, of nobody, that no end will free |
| **`dnssd`** | sessions, and a borrowed message | the end, *before* the task's port can be freed | yes for that; the same doubt as above for a session opened after the mark. It has a second way, a search at intervals, *"in case a notification is missed"* |
| **`v3d`, `vc4`** | buffers of the graphics processor | the end | it only marks, and sweeps when the next screen is made or closed. **Until then the memory stays** |
| **`audio_esys`** | nothing: it is its *own* task | *"no code of mine runs any more"*, before it is unloaded | yes, when the task ends itself |

**What is common, to three of the four:** *a service keeps something in the name of somebody else, and has to let it go when that one ends, even if it never says goodbye.* **That is the sentence that describes our problem with the memory of a library, too.** `audio_esys` asks something else: to wait for a thread of its own. It should not be counted.

**Two findings against our own first conclusion:**

1. **The event of an ended *task* does not solve it for programs started from a Shell.** `RunCommand()` runs them in the Shell's task. A GL program that ends there without closing leaves its session until the *Shell* ends; `dnssd` likewise. What they need is the end of the **run**. Exec does not know it. *By reading; a test on x86_64 would be possible with `dnssd`.*
2. **Each has to carry its own memory of who holds what,** with its own search and its own failures. `security` *allocates* a message at the end of a task, and drops it without a word if memory lacks (`AuthTaskGone()`). That is what our H6 forbids.

**So, as a hypothesis with better ground than before:**

| Duty | Of | |
| --- | --- | --- |
| tell once that a task has ended, after its last CPU | **exec** | needed by whoever keeps an account; *not sufficient for the services* |
| the account: owner, clients, end in an order, exactly once, nothing allocated at the end; tasks, runs, modules and threads alike | **one shared mechanism** | this is what is common to three of the four and to the CRT |
| the identity of a user, and inheriting it | **`security`** | resembles the membership of a thread, and is not the same: *a process of its own inherits the user, and is no part of the program* |

*Against it:* our mechanism of part 1 is private and has not been tried with any of them. That they *could* use it is shown only when one does. And for `security` the task is the right unit, not the run.

## 5. Open

- What a service may do when it is told: wait, allocate, take a semaphore? Today's hooks may; H7 forbids it for ends.
- The cases marked **H** on SMP: not reproduced. Independent of us, to be registered, not repaired.
- Mailing lists from 1997 to 2004, if the reasons matter further.
