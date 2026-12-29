# What can only exec guarantee at the end of a task?

2026-12-28. Agreed with the owner: *keep apart the classic contracts and the contingent limits of the present code; show which guarantees only exec can give, and do not give it duties of those who use them.* **Unchanged AROS, tests only.** Marks: **run** (class E: AROS SMP with four CPUs in QEMU, native PC and AArch64); **read**; **H**.

## In short

1. **Exec keeps the most important guarantee already:** it frees nothing of a task before no CPU uses it any more (**read,** and seen from outside, **run**). *We had written as if that were missing.*
2. **What is missing is the news of it.** The only news comes from `task.resource`, *before* exec is called. In 60 of 60 rounds the removed task still ran in its own code after its end had been told.
3. **If somebody else removes the task, the return of `RemTask()` is that news,** without any change to exec. `task.resource` could tell it. *Too late only for what lies in the memory of the task itself.*
4. **So exec alone can give two things,** and no more was found: a moment *between "it has stopped" and "its memory goes"*, and *"it has stopped" for a task that ends by itself.*
5. **And in one way through the scheduler exec itself does not say it:** `RemTask()` then waits for ever (**F105,** cause shown). *The knowledge is exec's, and has to be said in one place.*
6. **None of it is an account.** Whose something is, and what is to be done with it, stays with those who are told.

## 1. Three moments, not one

| | What it means | Who needs it |
| --- | --- | --- |
| **a** *it is about to end* | its number, its port, its record are still there | who has to look at them: `dnssd` (the port), `security` (the identity) |
| **b** *it has stopped* | it does nothing any more, on any CPU; its memory is there | who has a record **in its memory** (F95; the walks through hooks; the record of a program in `dos`), and who must be sure that no new request comes |
| **c** *its memory is gone* | the address may be used again | who frees a stack of his own that he gave the task |

*A task that ends by itself is told **a** in its own context.* After that it runs only exec's code. So for it **a** is enough for whoever wants to take away records **or to unload its code:** it can not come back. *That is why the audio driver is right to rely on it.*

## 2. Run

[`stops`](../tests/part-2/stops.c), [output](evidence/part-2/step-5-stops.txt). A task counts without pause on one CPU; its end is told by the hook that exists; the clock of the CPU measures. Rounds count only if both tasks were seen on the CPUs meant for them.

| 30 rounds each | Still ran in its own code after **a** | After `RemTask()` came back, or `TS_INVALID` | From **a** to **b**, mean, longest |
| --- | --- | --- | --- |
| **removed from another CPU**, PC | **30 of 30** | 0 | 637 813, 3 847 450 ticks |
| the same, AArch64 | **30 of 30** | 0 | 17 975, 45 398 |
| *control: both on one CPU*, PC, AArch64 | 0, 0 | 0, 0 | *the hook's own waiting* |
| **ends by itself**, PC, AArch64 | 0, 0 | 0, 0 | 299 050 and 13 978 |

*The time in the first rows is the hook's as well, which looks for up to 1000 counts. It says nothing about hardware.* Eight more runs on the PC gave the same.

**Twice `RemTask()` did not come back.** [Its cause](#5-f105-remtask-can-wait-for-ever) is a fault of AROS.

## 3. Classic contract, or limit of the present code?

| | Kind | Why |
| --- | --- | --- |
| `RemTask()` of another task: after it, the task does not run | **contract** | on one CPU it is so by itself, and programs rely on it. *Kept by AROS on several CPUs* |
| nothing of the task's own code runs at its end | **contract** | so nobody can expect the *task* to clean up |
| only `tc_MemEntry` is freed; memory, openings, ports stay | **contract** | things may have been given to others, [see below for 1997](record-and-recovery.md) |
| under `Forbid()` nothing happens between looking at a task and removing it | **contract on one CPU.** *What it means on several is not settled in what we read* | F100 rests on the same question |
| news of an end only *before* it | **limit of the present code** | `task.resource` stands in front of exec, and tells only once |
| nobody can learn that a task which ended by itself has stopped | **limit of the present code** | exec's service task knows, and tells nobody |
| a stopped task's memory is freed before `RemTask()` comes back | **neither:** a sensible order, that nobody outside can get between | |

## 4. Who has which duty

| Duty | Of | Not of |
| --- | --- | --- |
| to know that no CPU uses a task any more | **exec** (kernel) | `task.resource`, services |
| to say so once, at **b**, with the number of the task; nothing may be asked for memory or waited for there | **exec**; *for a removal by others the return is enough, unless something lies in the task's memory* | |
| to pass news on to many | `task.resource`, as today | exec. *It needs one receiver, not a list* |
| to take away records on stacks | who put them there, when told **b** | exec |
| to find out what the task had, and to give it back or not | each service; the CRT; a voluntary record | exec, `task.resource` |

**Can it be done without exec? Three ways, looked at:**

- *Nothing in the memory of tasks:* then **c** is enough, and `task.resource` can tell it for removals by others. It costs an allocation where a stack frame does today, so a new reason to refuse (H5). **Possible; a price, no impossibility.**
- *Ask `tc_State` at intervals:* the record may be gone. No.
- *Tell at **a** and then wait in `task.resource`:* it would have to stop the task itself, which is what exec does.

**So "only exec" is shown for b in two cases, and for nothing more general.** *We had claimed more.*

## 5. F105: `RemTask()` can wait for ever

*Unchanged AROS, several CPUs.* In the first run on the PC, and again some hundred rounds later, `RemTask()` of a task running on another CPU did not come back. The task had stopped, its state was `TS_TOMBSTONED`.

**By reading,** `rom/kernel/kernel_intr.c`, `core_ExitInterrupt()`: the CPU looks first whether its task is to be removed, and says `TS_INVALID` if so. Then it may decide to change tasks. **If the removal is asked for between the two,** the ordinary change of tasks takes the task away and marks it `TS_TOMBSTONED`, *and nobody says `TS_INVALID`.* `RemTask()` waits for exactly that, under `Forbid()`.

| Kernel, 200 rounds, `RemTask()` at any moment | |
| --- | --- |
| time between the two made longer | **hangs,** 3 of 3, in rounds 2, 4 and 0, the same state |
| the same, and `TS_INVALID` said after that change of tasks | right, 3 of 3 |
| unchanged | right in these two runs; *seen twice in all, in some two thousand rounds* |

*Two attempts to show it had failed before:* more load, and the longer time alone, 900 and 200 rounds without a hang. The test asked for the removal always at the beginning of the task's turn, never near its end. **A prediction that failed because of the test, not of the cause.**

The kernel code is common to all ports with several CPUs. *Run on the PC only.* The [change](../patches/part-2/experiments/remtask-window.diff) is a tool to show the cause and not a proposed correction.

*By the owner, 2026-12-29: a contingent fault. It does not refute what exec can guarantee; it is a condition of the later qualification on several CPUs, and no part of the present question.*

## 6. No change is proposed

**Here only for later:** exec would call one function, if there is one, in `RemTask()` after the wait and before memory goes; and its service task the same when it reads `TS_INVALID`. *What a classic program could see: nothing.*
