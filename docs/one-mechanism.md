# Do the existing notifications and our layer of identity become one?

2026-12-28. **Test builds. Nothing here is in a base, proposed or accepted.** The owner's task: *favour the evolution of what exists if it satisfies our invariants, not because it exists; and our own infrastructure only for what it adds.* With special care for the validity of records and of code during calls, removals and unloading. Continues [identity in AROS](identity-in-aros.md). Marks: **run** in AROS (hosted x86_64, *one CPU*); *model* on the build machine; **read**; **H** hypothesis.

## In short

1. **For names and ends, yes: they become one, and it is the existing one.** The hooks of `task.resource` can be called without a lock held, with no change to `struct Hook`, no memory asked for, and every promise that their users rely on kept. [Sections 1 and 2](#1-calling-outside-the-lock-what-has-to-stay-valid)
2. **It also mends two hangs of today's hooks** (F103), run on unchanged AROS and gone here.
3. **One small operation gives several names:** *put a number into the task's field, and give back the one before.* Dos does it for a program, `lddemon` for the set-up of a library. [Section 3](#3-one-operation-for-several-names)
4. **With it genmodule and `malloc()` stop guessing,** and faults of the kind of #2100 go **without any account.** Not for nothing: right names alone break a use that works today, unless a block knows where it came from. **In the suite, only H1 is left between this and part 2; outside it, a library can lose memory that it keeps today.** [Section 4](#4-which-failures-go-with-names-alone)
5. **What is left for our own layer is less than we thought:** the order at an end, a run that is still held by its threads, and all that concerns memory that outlives something. [Section 5](#5-what-our-own-layer-still-adds)
6. **On several CPUs nothing is shown,** and one step has to be exec's.

## 1. Calling outside the lock: what has to stay valid

**Today** the hooks are called while a shared semaphore is held. That makes everything valid during a call, and is the reason for both hangs. Whoever lets go of it has to answer five questions:

| May this go while a call is under way? | Answer, [`notify_core.c`](../patches/part-2/experiments/one-mechanism.diff), 80 statements |
| --- | --- |
| **the hook's record** | taking out waits until no other task is in *this* hook. After the call the record is not touched again, only its address is compared |
| **the hook's code** (a library is unloaded) | the same wait. The caller's own code is resident, so when the call has come back, nobody is in the library |
| **the hook's code, and it is the hook itself that unloads** | can not wait for itself. `RemTaskNotifyHook()` comes back at once and says **FALSE**. The library refuses to go, and goes later |
| **the next hook in the list** | each call under way has a record *on the stack of who tells*, with now, next and last. Who takes a hook out moves "next" and "last" on in all of them |
| **the one who tells** (his task is removed, his stack with that record goes) | his records are taken away *after he has stopped and before his stack is freed.* Whoever waited for him is woken |

**What it promises:** (1) after TRUE, nobody is in the hook nor will be. (2) from inside itself: at once, and FALSE. (3) who was there at the beginning and stays is called exactly once; who comes later is not called for this event. (4) a stopped teller leaves nothing. **It can not promise:** two hooks that take each other out from two tasks wait for each other. *That follows from (1).* A hook that never returns can not be taken out. *Nor today.*

**The users of today depend on (1), and one says so in writing** (**read**): `audio_esys.c` takes its hook out before it is unloaded, because then *"even the hook has left our code now"*.

**What can be seen to differ:**

- `RemTaskNotifyHook()` returns something. *Old callers ignore it.*
- `AddTaskNotifyHook()` used to wait until a telling under way was over, and does not now. `security` adds its hook and then goes through the tasks that exist. A task whose birth was being told in that moment is missed by both ways, *as today; the moment is longer now.* `security` makes such an entry later when it is asked. *By reading, not run.*
- The end of a run, a new message, is told to the newest hook first, for it may use what older ones give. *All existing messages keep their order.*

## 2. Tried against it

*Model,* [`notify`](../tests/part-2/model/notify/run.sh), [output](evidence/part-2/step-5-notify.txt): 6 threads tell, 3 put hooks in and take them out and free the record at once, hooks take out themselves, tellers are stopped inside a hook. Address and thread sanitizers, 13 rules of order.

| | |
| --- | --- |
| as it is | right: 619 741 tellings, 377 298 hooks taken out and freed, 10 627 of them while they were being called, 375 tellers stopped |
| seven faults put in | **all found.** One is today's behaviour, *waits for itself* |

**Two faults of our test came first, and one taught something:** it used the stack of a stopped teller again *before* his record was taken away, and all broke. That is no detail of the test but the condition of (4). It is now one of the seven.

**Run in AROS,** [`hookload`](../tests/part-2/hookload.c) with [`hears.library`](../tests/part-2/hears.c), and `hookdead`; [output](evidence/part-2/step-5-one-mechanism.txt):

| | Unchanged | E: hooks under the semaphore | **Outside the lock** |
| --- | --- | --- | --- |
| a library with a hook is loaded and unloaded 40 times, while two processes make and end tasks and calls wait inside it; free memory is written over | right | right | **right,** 25 times somebody was in it just before |
| a hook takes another one out | **hangs** (F103) | hangs | **right** |
| 60 times a task is removed inside a hook, then the hook goes | **hangs** the first time | hangs | **right** |
| the end of a program closes a library *from its own hook*, and it is to be unloaded | *has no such end* | **hangs** | **right:** refuses, stays, goes when asked again |
| `bsdsocket`, all cases of F102 | wrong | right | **right** |

## 3. One operation for several names

**`iet_RT` again.** In 1997 this field of each task held the account of what the task had taken. [Run as it was](tracking-of-1998-run.md), that code had two rules that failed: *one account for each task, without an outer one*, and *noted for the task that runs*. Both fell when somebody outside **put another account into the field for a time, and put the old one back.** That is the operation here, with a number in place of an account:

| Name | Who puts it in | Tried |
| --- | --- | --- |
| **R** which program runs | dos, in `RunCommand()` | **run** |
| **M** the set-up of a library is the library's | `lddemon`, around `InitResident()` | **run.** 14 lines, and `SaveTaskStorage()`, which exists |
| **C** a call works for the library | the library itself | not tried; the operation is the same |
| **T** a thread works for its maker | who makes it | not tried; the same |

| | 1997/98 | Here |
| --- | --- | --- |
| in the field | the account itself, with all notes | **a number.** Each service keeps its own notes under it |
| who frees | code in the program, which is gone when it is needed | the service, which outlives the program |
| a run within a run | none; can be added in 15 lines | from the beginning |
| nobody told of the end | exec never looked at the field | `RunCommand()`, `RemTask()` |
| room for a note can be missing | the library is not opened | a number needs none |
| **what it had and this has not** | **one place where everything of a program can be seen,** with file and line | *nothing of the kind* |

**What the connection shows, and what not.** *The question of 1997 is the one of today: in whose name is this taken?* The place they chose for the answer, a word in the task that others can set aside, is enough for it. **It does not show that a central account was right,** nor that it was wrong: for these failures it is not needed. *And their design saw one thing that ours does not give: a list for a human being who looks for a leak.*

## 4. Which failures go with names alone?

Builds on **unchanged** AROS, no account, no owner. *Predictions were written down first* ([with the output](evidence/part-2/step-5-one-mechanism.txt)).

| Build | What asks for the number |
| --- | --- |
| **R** | genmodule and `stdc`'s `malloc()`, instead of comparing the return address |
| **RM** | also `lddemon`, for the set-up of a library |
| **RM+** | also what the first two builds had taught us, below |

**R, whole suite, 177 lines, one run each, against unchanged AROS:** 10 lines go from wrong to right, 7 the other way.

| | |
| --- | --- |
| **right now** | T01a, T01c *a* (a program writes into its predecessor's file), T02 (its rights), T03a (memory for each program), T07 *cn, cs* (a library's file), T25 *e, u* mask and locale |
| **predicted loss** | T08 *d* and T29 *c*: a library that wrote to its later clients' files, *which only worked because all had one base* (F76). *T29 is the same case; we had not named it* |
| **not predicted** | T26 `errno`, T30 (four lines, one cause): below |

**RM, whole suite, 177 lines, one run each.** *Predicted: the verdicts of part 1, except where an end is needed.* **Main set: confirmed,** all 62 lines as part 2, and T03a, T03b right where part 1 alone is wrong. **Complementary set: not confirmed,** 10 of 115 lines are worse than part 2:

| Worse than part 2 | Cause |
| --- | --- |
| T30, "comes back", 4 lines | the control crashes: the block without a pool, as in R (traced there) |
| T30 *v*, 2 lines, "grown and freed" | the control does not end here either. *Taken to be the same cause, not traced for itself* |
| **T30 *v_one*, "valid"** | a block that a library gave away is gone after its unloading. Unchanged AROS keeps it *in this test*. **This is H1, and names alone make it worse** |
| T25 *e, u* and T23 *n*, `errno` | the third place that guesses. *Shown for T25; for T23 a hypothesis, refuted below* |

Against **unchanged** AROS, RM also loses T08 *a, d*, T20 *l*, T29 *c*: F76, *the same verdicts as part 1 and part 2*. T26 `errno`, broken by R, is right again; *why is not traced*.

**RM+, whole suite, one run each.** *Predicted: T30 right, T25 `errno` right, the rest as RM.* **Eight lines better than RM, none worse. Main set: again all 62 as part 2. Complementary set: 3 of 115 lines worse than part 2:**

| | |
| --- | --- |
| T30 *v_one*, 2 lines | H1, as predicted for the first line. The second, "grown and freed", had been taken for the crash of its control. *That was wrong: the control is right now, and the line is not* |
| T23 *n*, `errno` | wrong in unchanged AROS too. **Our hypothesis, "the third place that guesses", was not the cause** |

**T23 traced** with [`errwho`](../tests/part-2/errwho.c): after an inner program the outer one's `errno` still holds its 71, *in the old place*, but the task's word that points there is the inner program's. **A program writes into the words of its caller, and nobody puts them back:** the code for it in `NewStackSwap()` is switched off in `task_init.c`. *Our own [design of part 1](design-part-1.md) said so already, and we had not used it here* (principle 9). So a name for each run is not enough either: **what a task keeps for a run has to be put aside with the name.**

**A flaw in these three builds:** they have `posixc` 0.56 of `5e0716c030`, the reference system has 0.57 (one repair in how a descriptor's number is reserved). The fourth build has 0.57, and no other verdict changed with it.

**RM++, the words put aside as well** (`RunCommand()` saves and restores them, as until 2023). *Predicted: T23 right, T30 v_one wrong, all else as RM+.* **Confirmed in all 177 lines.** T23 and `errwho` right, T30 *v_one* wrong in 4 of 4 runs. `hookload` *c* and *k* right again on this build.

| 177 verdicts of RM++ against | Better | Worse |
| --- | --- | --- |
| unchanged AROS | 18 | T30 *v_one* (2 lines, H1); T08 *a, d*, T20 *l*, T29 *c* (F76, as in parts 1 and 2) |
| part 1 | 4 | T30 *v_one*, 2 lines |
| **part 2** | 0 | **T30 *v_one*, 2 lines** |

*(T26 d, only reported and not judged, is left out. T23 c, wrong before, is inconclusive now, as in parts 1 and 2; it counts for neither.)* **The suite sees one difference between some 260 lines and the 3172 of parts 1 and 2: H1.**

### What the suite does not see

*A suite that passes is not enough* (principle 7). [`again`](../tests/part-2/again.c), a library that closes its C library and stays, one run each:

| | Unchanged | **RM++** | Part 2, without rule Q |
| --- | --- | --- | --- |
| *h, i, j*: is the first block still there? | **whole** | **GONE** | whole |
| *l*: the same, loaded by a program without `stdc` | GONE | GONE | whole |
| *u*: given away in a call, then unloaded | LOST | LOST | LOST |
| *x*: the same, the library names itself | LOST | LOST | whole |
| *s, g*: bytes missing for each round | 0 | 0 | **78 480** (F98) |

**RM++ takes memory away from a library where unchanged AROS leaves it** (*h, i, j*). It stays there today only because the library shares the memory of the program that loads it; so says our reading, *and it is a behaviour that worked* (principle 12). **As it is, names alone are therefore no candidate.** *Threads, order at an end, and several CPUs are not covered by any of this.*

### Three surprises, and they are the best part

**R did what was predicted, and broke three things that work today.** Each was traced:

| Broke | Cause | What it teaches |
| --- | --- | --- |
| **a program frees a block that a library had allocated: crash,** 7 of 7 runs (T30) | `free()` gives it to the *program's* pool. That goes well today only because the second program gets the first one's pool **by mistake** | **right names alone break a legitimate use.** The block has to say where it came from. *That is step 1 of our part 2, now with a reason of its own.* Two lines, where the head of a block has room (16 bytes on 64 bits; *m68k would need more*) |
| `errno` of a running program is set to 0 while a library is unloaded (T26) | the library's C library closes now, *and its last calls write to the `errno` of whoever runs* | M holds for the **end** of a library as for its beginning. `lddemon` can do both |
| `errno` of the last program is still seen by the next (T25), *predicted right, stayed wrong* | **a third place that guesses:** `stdc` finds `errno` by a word of the task, which a program inherits from its caller | the same question again. *Emptying all words is no way: `posixc` finds by them what a program inherits rightly, its caller's descriptors* |

**So the "small change" is as small as the number of places that guess.** *We found four: the base, the pool, `errno`, and the block; and a fifth thing of another kind, the words that nobody puts back.* We had known two when we began. **More can not be excluded.**

*Later the same day: [rule Q kept by `stdc` alone](rule-q-in-the-crt.md) gives the first of the two back, without a layer of ours.*

**So what names alone do not give is about memory that outlives something:** the closing of a C library (rules M and Q) and the unloading of a library (H1).

## 5. What our own layer still adds

| Need | Evolved hooks | Lower part of ours (`life.c`) | So |
| --- | --- | --- | --- |
| which run, which library | **yes** | yes | existing one |
| told once at the end, outside a lock | **yes** | yes | existing one |
| **the right order:** who uses something hears before whoever gives it | **no.** The newest hook first is an order, but not this one (below) | yes: who listens to a run has opened what he needs before | ours, *or a rule for the hooks* |
| survives the removal of who tells | **yes**, one CPU | yes; and goes on with the others where he stopped. *Here they hear of the task's end instead* | existing one |
| code may go | **yes** | yes | existing one |
| no memory asked for | **yes** | yes | existing one |
| **a run that has ended, but whose thread still works** | **no** | **yes:** holds, and a second moment, *nobody needs it any more* | ours, *if it is needed* |
| each thing listens to the one life it cares for | no: each hook hears of all, and compares | yes | *cost only; with many listeners* |
| who holds memory that outlives its library | no | no: the account above it | H1, open |

**Against our own choice, by reading.** We tell the end of a run to the newest hook first, and thought that this is the order of dependence. It is not: `posixc` is set up *before* it opens `stdcio` and `stdc` (it does that when it is opened itself), so its hook would be older, and it would hear *last*, after the memory it needs has gone. *`bsdsocket` alone could not show that.* For the C library the order has to follow the **openings**, as part 2's list of them does, and not the hooks.

**Architectural conclusion, open to refutation:** *for names, and for the news of an end, our lower part has no reason of its own left. Two are open: order, and holds.* Both come from the C library so far. The next questions are small and can be tested: can the order come from the list of openings alone? **Does anything outside the C library need to know that a run still has a thread at work,** and can the C library not count its threads itself?

## 6. What is not shown

- **Several CPUs. By reading:** `RemTask()` of a task that runs on another CPU waits inside exec until that CPU has let go, and frees the stack in the same call. The records of (4) have to be taken away *between the two*, and only exec stands there. *One call in exec, or records that do not lie on that stack.* Not built, not run.
- m68k, AArch64; a real network; `security` active; graphics drivers with hooks.
- `SaveTaskStorage()` can fail for want of memory, and its answer is then the same as "there was nothing". Around the set-up of a library that would empty the loader's slots. *Has to be told apart before this is more than an experiment.*
- The end of a run is told, but the C library does not listen yet: what a program leaves by `Exit()` stays.
