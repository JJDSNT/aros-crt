# Is the account the core, or a client of something smaller?

2026-12-28. The owner's hypothesis: *identity, participation and news of ends are an infrastructure of their own, and the account of resources is one client of it.* A front of its own since today, **study only.** Marks: *model*; **run**, in a test on the build machine; **read**; **H**. Nothing in AROS or in the contracts was changed.

> **Tried in AROS since, with a third form and a rival:** [identity in AROS](identity-in-aros.md). *F102 is confirmed. Form B below was no true client: it looks inside.*

## In short

1. **It holds: the account can be a client.** The lower part knows nothing of memory, libraries, keys or users. The account of part 1, rewritten on top of it in two forms, passes **the unchanged tests of part 1's core**, with threads, also under both sanitizers.
2. **The better form has no account at all.** Each thing that has users listens by itself. *"The account" is then only a key and a count of users.* As one single client, the account needed a special promise from below.
3. **It is not less code.** 249 or 296 statements instead of 200, and a context of 192 bytes instead of 112. *What is gained is not size, but that others can use it without the account, and that each part can be judged alone.*
4. **It does not serve everybody, and should not.** Of the components read, some need the run, some need a moment that only exec has, and one has its own two calls from dos already.
5. **Something of the kind exists in AROS:** hooks in `task.resource` for the beginning and end of *tasks*. Part 1 was built beside them. *We had not asked why.*

## 1. The lower part

[`life.h`, `life.c`](../tests/part-2/model/identity/life.h), 149 statements:

| | |
| --- | --- |
| **life** | begins, ends once, is held until nobody uses it. It has a number that is not used again. *A run of a program; a loaded library; a participation* |
| **participation** | this task within that life. It is a life too. A task has a stack of them |
| **ear** | who wants to hear of an end. Two moments: *it ends, all is still there*; *nobody uses it any more* |
| **promises** | once each; the last to come hears first; goes on if the task that tells it is removed; a service that is unloaded can wait until none of its code runs; **it asks for no memory, so it can not fail for want of it.** *The room comes from who begins, or listens* |

## 2. The account on top, in two forms

[`run.sh`](../tests/part-2/model/identity/run.sh), [output](evidence/part-2/step-5-identity.txt). The judge: [`owner_test.c`](../tests/part-1/host/owner_test.c) of part 1, eight cases, up to 8 threads, not changed.

| | **Part 1** | **A:** the account is *one* ear, with a list and a lock of its own | **B:** no account; each thing is an ear |
| --- | --- | --- | --- |
| tests, address and thread sanitizer | right | **right** | **right** |
| statements, with the lower part | 200 | 296 | **249** |
| bytes for context, owner, client (x86_64) | 112, 80, 80 | 192, 184, 80 | 192, 80, 96 |
| looks into the lower part | - | **not at all** | its lock and its list: *"does it still wait"* and *"has it users"* must be one question |
| asks for a special promise | - | **yes:** to be told *again* if its teller was removed. *Without it, clients are lost (run)* | no |

*Two faults put into the lower part were found by the same tests, so these can see it.*

**What it says.** A is the pure client, and its extra promise shows a cost: an account that hides many things behind one ear has to repeat inside itself what the lower part already does (go through a list, once each, survive a removal). B does not hide them. **H** *So the lower part is the core, and what we called the account is mostly the lower part's work, done for one client.* What is really the account's own: **find by key, count users, stay when the owner has gone.**

## 3. Clients without an account

*Model:* 300 000 random lives; Shells, programs in programs, threads, removals. **For whom should a service note a session?**

| Noted for | open too long | closed too early |
| --- | --- | --- |
| the task (`dnssd`, `v3d`, `vc4` today) | 12 275 | 0 |
| the run | 13 681 | 0 |
| this task in this run | 1 194 | 0 |
| **that, or the run, whichever ends first** | **0** | 0 |

`errno` kept for the task: 85 314 times another program's value; for this task in this run: 0. *The referee is ours: it says that a session ends with its program, also if a thread goes on.* **Whether a thread that outlives its program keeps what it opened is a question of contract, not answered here.**

## 4. The components, one by one

**Read**, at `03504414`. *What does each want to know, and would this serve it?*

| | Wants to know | Has today | Would the lower part help? |
| --- | --- | --- | --- |
| **CRT:** base, heap, streams | which run, which library; its end | guesses (upstream) | **yes.** *R, M, C, T of [facts and levels](facts-and-levels.md)* |
| **`errno`, locale of a thread** | this task in this run | upstream: a slot of the task, and `posixc` tries to find out whether it is *"another program's"* | **yes** |
| **`dnssd`** | this task in this run is gone | hook for each task; sessions of a forgetful program stay until the *Shell* ends (**read**, not run) | **the identity and the end, yes.** Its ledger, limits and recovery stay its own. *It learns of its clients by message, so it wants to hear of every end and compare, not to listen to one* |
| **`v3d`, `vc4gallium`** | the task that made a screen is gone | the same hook | the same, *less urgent* |
| **`bsdsocket`** | whose socket base | one base for each task. **A program that forgot to close leaves it to the next program in the Shell** (F102). A second, explicit way lets all tasks of a program share one | **yes,** by the same need as the CRT, *found without any tie to it* |
| **`security`** | a program with other rights begins and ends; every new task and its parent | **dos calls it at both** (`secSetUIDBegin()`, `secSetUIDEnd()`) | hardly. *It shows that dos can tell. If the task is removed in between, what was put aside is lost* (**read**) |
| **`netinfo`, `camd`, `esys`, `sshd`, `dhcpd`** | *my own worker has left my code for good* | four ways: asking for its number again and again; a hook; a hook at exit and `ChildWait()` | **no.** They need the moment after the last instruction, which is **exec's.** *No run, no participation* |
| **`lddemon`** | who opened a library | our parts 1 and 2 | **identity yes; the relation is its own** |

**So there are three needs, not one:**

1. **which run, which library, for whom** (CRT, `errno`, `bsdsocket`, `dnssd`): the lower part;
2. **gone for good** (five workers): exec;
3. **the ledger** (CRT, `lddemon`, `dnssd`): *each its own.* Only the first two are alike.

**This is less than a general resource tracking, and that is the point.** *The five workers are the largest group and get nothing from it; we do not count them for it.*

## 5. What becomes simpler, and what only moves?

| | |
| --- | --- |
| **disappears** | the guess of the run in genmodule, `stdc`, `posixc`, *and in `bsdsocket`*; new reasons to fail in the shared part itself |
| **moves** | the room: from the shared part to dos and `lddemon`. *It fits there, as they allocate for a run or a module anyway* ([F93](../AI_context/findings.md)) |
| **stays** | who is meant in a call (C); what outlives a library (H1); the ledgers |
| **is added** | one more notion to learn, 49 statements, 80 bytes for each participation |

**For #2100 the lower part is enough by our model:** R, M, C, T and E are names and ends. *It would be the smallest change that explains the observed failures, and the account would have to give reasons of its own.* Not shown in AROS.

## 6. What may refute it

1. **Its size in AROS.** Names and ends alone, without heap and holders, built for tests on part 1: which tests of the suite pass? *If most of part 1 is needed all the same, the separation is only on paper.*
2. **The hooks that exist.** Could a run be told through them, as a new kind of message? The five users of today compare the kind first (**read**), so nothing would break. *But a hook gives no order, and holds a semaphore while it calls: a task removed in between leaves it locked.* Good enough for `dnssd`, not for a heap. **If one mechanism can not be both, there are two.**
3. **Several CPUs.** The model has one short lock for all lives. *Contention was not measured.*
4. **Old programs** that make tasks with bare exec: they have no participation until somebody asks.
5. A component that needs the account and *can not* be served by B.

**Next:** 1, as it can end the matter soonest. *Test build only.*
