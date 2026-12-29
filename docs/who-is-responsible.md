# Who should be responsible for the life of an execution context?

> **Revised in [which duty belongs to whom](responsibilities.md):** that the account is *one shared mechanism* is not shown by what has been run since.

2026-12-28. Question of the owner: *which component of AROS should be responsible, apart from how it is spread today? Do we give the C runtime (CRT) duties that belong to exec or to shared infrastructure?* **A conceptual study: reading, and one model. No choice, no code in AROS, no proposal to upstream.** x86_64 is the reference, AArch64 and SMP are considered; m68k is a target of compatibility.

Marks: **R** read in the code or its texts; **I** inference; *model*; *open*.

> **Partly overtaken the same day by [Starting again from the invariants](from-the-invariants.md):** the relation of holders is a matter of the C runtime, not of shared infrastructure; the outside users are no evidence for a shared account.

## In short

1. "Execution context" is **four things** with four lives. No single component can answer for all of them, *exec included.*
2. Our proposition: **who gives birth answers for the end, one shared mechanism keeps the account, and the CRT only hangs its contents on it.**
3. **Yes, the CRT does the work of others upstream:** it guesses which program is running. Part 1 took most of that away from it. Two pieces are still in the wrong place.
4. **Exec does lack something that is its own:** nobody can learn from it that a task *has ended*. That can be said without naming the CRT, J or any structure of ours.
5. The relation "who opened which library" **is not a matter of the CRT** either.

## 1. Four lives

| | Begins, ends with | Who alone knows it for certain | So it belongs to |
| --- | --- | --- | --- |
| **task** | `NewAddTask()`; the moment when no CPU runs it any more | **exec** | exec |
| **run of a program**; several in one task, one inside the other | `RunCommand()`, a process with a program of its own | **dos.** Exec sees a call on another stack, no more | dos |
| **loaded module** | loading; unloading | **`lddemon`**, with exec's `InitResident()` | `lddemon` |
| **thread** of a program | a task like any other. *That it works for a program* is known only to who made it | exec for its life, **its maker for its membership** | both, apart |

And two that are not lives, but are needed by all four:

| | What it is | So |
| --- | --- | --- |
| **in whose name does this task work now?** | a property of the *task*, changed by dos, by `lddemon` and at the entry of libraries | the *place* belongs to the record of the task, the *value* to who changes it |
| **the account:** who holds, who is told of the end, in which order, exactly once | the same for a program, a module, a thread | **one shared mechanism.** Not four, and not in each library |

*Membership can not be derived.* A process that a program starts may be a part of it, or go on without it. Both are legitimate. Somebody has to say it.

## 2. What does the CRT do that is not its own?

| Duty | Upstream (R) | With part 1 | Where it belongs |
| --- | --- | --- | --- |
| tell one run from another | `genmodule` and `stdc` compare `pr_ReturnAddr`, a place on a stack | dos says it | dos. **Settled in our design** |
| keep the caller's state over an inner program | `posixc` saves and restores its own pointers around `RunCommand()` | context on top of context | dos and the shared mechanism |
| find what a thread inherits | the value in a slot of the *parent task* | `libpthread` joins the owner | maker of the thread. *Right, but only for `libpthread`:* whoever makes a task with exec or dos has no way to say it, short of the private functions |
| notice that a task has ended | a hook at the end of a thread, in `posixc` and `libpthread` | `task.resource`, in front of exec | **exec**, section 3 |
| know who opened a library | not known at all; memory is in the pool of whoever came first | `lddemon` notes it, `stdc` makes an owner `TOK_HELD` for it | **`lddemon` and the mechanism.** That `stdc` has to make an *owner* in order to keep blocks alive is a sign that something is missing there. *Open* |
| what is in a heap, a stream, `errno`, and how it is let go | CRT | CRT | **CRT. This is its own** |

So the direction of part 1 holds: 1145 changed lines are in `rom/task` and 1068 in `lddemon`, against some 585 in `stdc` and `posixc`. *Where* the shared mechanism lives, `task.resource`, was taken because it was there. **That was convenience, not a reason.**

*Taken up again, with mechanism and policy kept apart: [the right level](right-level.md).*

## 3. What is missing in exec

> **Exec is the only one who knows when a task has stopped for good, and it tells nobody.** *Corrected: it tells a parent that asked for it (`NP_NotifyOnDeath`), and for a task that ends itself too early.*

| Evidence (R) | |
| --- | --- |
| `task.resource` learns of ends by **replacing exec's own `RemTask()`** with `SetFunction()` | the need is met from outside |
| Its hooks are called *"BEFORE exec removes the task"*, by its own header | a task on another CPU can still be running. *Who then frees what that task uses, frees too early* (I, not shown) |
| **Five users without any tie to the CRT:** `security`, the `esys` audio driver, `dnssd`, and the graphics drivers `v3d` and `vc4gallium` | *no argument by number.* **Looked at closely since: [four cases, three of them alike](what-iet-rt-was.md#4-do-the-five-users-reveal-one-responsibility), and for programs started from a Shell the end of the task is not enough** |
| [#2438, then #2514](task-storage-history.md): slots freed too late, then too early, at last inside exec | the same lack, found twice in ten days |
| exec's record of a task has had a field "for resource tracking", `iet_RT`, since 1997 ([e759f8148a](https://github.com/aros-development-team/AROS/commit/e759f8148a)). The *non-working remains* of the code outside exec were taken out in 2021 ([36d512db33](https://github.com/aros-development-team/AROS/commit/36d512db33)) | the thought is old; [what it was, and why it stopped](what-iet-rt-was.md). *That is no proof that it was right* |

**What exec would owe, said without our structures:** two moments. *"It is about to end"*, in its own name if it ends itself, so that it can still act. *"It has ended"*, after no CPU runs it, in both cases, exactly once.

The first exists, outside. **The second can not be given from outside for a task that ends itself:** `RemTask()` never returns there. Only exec comes after it. *That is the strongest reason we found, and it does not depend on any alternative.*

*Elsewhere:* on AmigaOS 4 a parent can ask for a "death message", which by a developer's account on [Hyperion's forum](https://forum.hyperion-entertainment.com/viewtopic.php?p=46532) comes also when the child is killed. We know it from a search summary only; not studied. Classic dos has `NP_ExitCode`, for processes that return.

**What does not belong to exec:** programs, runs, openings, heaps. An exec that knew of runs would take from dos what is dos's.

*Open, and not decided by lives:* whether the shared account stands in exec, in `task.resource` or by itself. For exec: it is the only one present from the first task to the last. Against: it needs only the two moments and a record that can be held; more would be policy in the core.

## 4. The criterion for changes to exec, corrected

We had asked for a second need, independent of ours. **The owner refused that, rightly:** the number of users says nothing about whose duty it is. In its place:

| | Asked | A mere fitting to us fails here |
| --- | --- | --- |
| 1 | can the lack be stated **without** the CRT, J or a structure of ours? | "exec has to ask how many bits an owner needs" |
| 2 | would it still be a lack **if we chose another alternative?** | the same |
| 3 | is exec **the only one who can guarantee it?** | a place that `task.resource` could offer as well |
| 4 | is there a rule that exec would then keep, in one sentence? | "a record that suits us" |

| Change | 1 | 2 | 3 | 4 | |
| --- | --- | --- | --- | --- | --- |
| **"it has ended" as an event** | yes | yes | yes | *once, after the last CPU has let go* | **grounded** |
| **a record of a task that can be held** beyond its end | yes | mostly | yes, exec frees it | *it stays while held* | **plausible.** Who needs it if the event exists? *Open* |
| the fixed part of an owner inside `IntETask` | no | no | no | - | a matter of form. Only *after* the answer on the place of the account |
| exec asks for the size of J's bits | no | no | no | - | **fitting** |

*Grounded is not decided.* Alternatives to be weighed: `task.resource` in front of exec, plus exec's service task; a hook in `CleanupETask()`; a message as on AmigaOS 4. Each contact with upstream needs the owner's authorization.

## 5. J confronted with something simpler

J has one idea and much machinery. The idea: *the younger of the two brings the room, so an opening never needs memory.* The machinery: bits, numbered places, their use again, a search for free ones, walks through all libraries. **The idea does not need the machinery.** [`plain.h`](../tests/part-2/host/plain.h) keeps it with ordinary entries in two lists.

*Why there is always room:* a pair is entered once. An owner can open only those older libraries that were loaded at its birth; a library can be opened only by those older owners that lived when it was loaded. Each brings as many entries as there are of the other kind.

| *Model, x86_64* | J, third form | **Plain entries** |
| --- | --- | --- |
| statements, functions | 180, 16 | **104, 9** |
| exact against the referee | yes | **yes:** 158 608 openings; 17.7 million orders with two and 1.1 million with three interruptions; 8 threads, 2.7 million owners; address, undefined and thread sanitizers |
| faults planted | 10, all found | 6, all found |
| owner made and ended; 0, 3, 9 openings | 40, 79, 172 ns | 37, 70, 155 ns |
| library loaded and unloaded, 100 libraries | 278 ns | **50 ns**, the same for any number |
| owner's record, 9 or 28 libraries | 84, 84 bytes | **416, 1176** |
| library's record, 40 or 1000 owners | 88, 208 bytes | **1656, 40 056** |
| opening | one look | looks through what the owner holds already |

**Where it fails or is weaker, found by us and not hidden:**

- **H9.** A library that is kept for one forgotten block keeps its record. Above some 120 owners alive at its loading that alone is more than 5 KB. *So as it stands it does not satisfy the contract in every case.* ~~Room in pieces, the unused ones given back at unloading, would mend that.~~ *Corrected: it would lessen it; 127 living holders are still too many.* [Worst cases, guarantees and rules counted](plain-entries.md).
- An owner that lives long and holds hundreds of kept libraries is slow to open, all of it under the lock: up to 61 entries were seen in one hold, against at most 32 by the code of J.
- Room for each task, if every task is an owner from its birth: some 10 KB for 24 tasks with 9 libraries, 28 KB with 28. On x86_64 and AArch64 that is little; it is still 40 bytes where one bit would do.

*What it shows whichever is chosen:* the part of J that was hard to get right, [two owners at one place](step-5-investigation.md#7-refuted), was not inherent. **The complexity of J buys room, not correctness and not time.** Neither is chosen. ~~Between them lie mixtures.~~ *A mixture brings most of the rules back.*

**Whose is this relation?** *"Who opened which library"* is about owners and modules. `stdc` happens to be the first to ask. It would belong to `lddemon` and the shared account, for every library that hands something out.

## 6. H5, as the owner puts it now

> *Not relaxed. A new allocation is not forbidden, if it brings no new possibility of refusal and if that can be demonstrated within the intended contract.*

| Way for a run | Against this |
| --- | --- |
| own block, asked for before the stack | proved for the allocators, [with an exception](record-room-and-life.md#2-where-it-does-not-hold): a handler for low memory that judges by size. The size is public, so such a handler is legitimate. **The demonstration is therefore not complete, and this way does not satisfy H5 yet** |
| the same, with the end of the stack block as the way out | no allocation stands alone any more. *To be shown again, with that handler* |
| inside the stack block | satisfied by the point; weaker in integrity, and refuses more often for lack of the last bytes |
| for tasks: grown `IntETask` or entry before it | the first by the point; the second has the same exception as own blocks |

*In all of them:* what is kept takes bytes that something else may lack. H5 by the point allows that, with the cost shown.

## 7. What is refuted, what is open

**Refuted:** that a single component should answer for the whole context; that a change to exec needs a second user; that exactness needs numbered places.

**Open, in this order:**
1. The event "it has ended": what is promised, in whose context, what may be done there, for SMP and for a task that ends itself. *On paper first.*
2. Where the shared account stands, judged by lives and by who depends on whom, not by where it is today.
3. How a maker of a task can say that it works for its owner.
4. Whether `TOK_HELD` is needed once the relation is with `lddemon`.
5. Plain entries with room in pieces, against H9; mixtures with J.
6. The way out for H5, with a handler that judges by size.
