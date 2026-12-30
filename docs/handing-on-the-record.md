# The record of a name is handed on: a trial in the model of J

2026-12-30, authorized by the owner after [room and last use](room-and-last-use.md). **On the build machine only. No code of AROS, no contract, no choice of J.** [`handover.h`](../tests/part-2/host/handover.h) on [`younger3.h`](../tests/part-2/host/younger3.h), which stays as it is; [tests](../tests/part-2/host/handover.c).

## 1. Before the runs

**What is to be shown** ([owner](contract-decisions.md#2026-12-30-the-handing-on-of-a-record-and-what-stays-marked)): the record keeps its identity and all its relations, whichever task has it.

**Our argument on paper is wrong in one point, found by reading the model before any run.** We had said: *a thread always has room, for a library older than the program was there at the thread's birth and was counted.* In the third form of J an **unloaded** library that is still held gives its place back, and is counted no more. A thread born after that can have too little room.

**The rule tried in its place:** a thread is made with as much room *as the record of its program has*. That is known, and does not change.

| Prediction | |
| --- | --- |
| **G1** | with room as on paper (fault 11): the handing on loses relations |
| **G2** | with the new rule: exact in random lives, in every order of short scenes, and with 8 threads of the build machine |
| **G3** | the last use of a name needs no count: *who has the record and is alone in his name is the last* |
| **G4** | each planted fault is found: 12 a new number of birth, 13 bits not taken along, 14 the count lost, 15 another place, 16 handed to one who is leaving, 17 an opening goes to whoever had the record a moment ago |
| **G5** | handing on costs a copy of the bits under the lock, and nothing that grows with the number of owners |

**What would refute it:** a relation lost or kept too long in any order; a case that needs an allocation at the handing on.

## 2. Results

[Output of all runs](evidence/part-2/handing-on-the-record.txt).

| | |
| --- | --- |
| **G1** | **confirmed: the argument on paper was wrong.** 57, 25 and 142 relations lost at the handing on in three sets of random lives; 8 of 60 short scenes wrong |
| **G2** | **held.** Random lives: 32,185 openings, 12,102 handings on, numbers given at birth or late. Every order: 1.85 million, with two and three interruptions. 8 threads and the threads they make, 25 s: 1.4 million openings, 170,404 handings on. *Nothing too early, too late, twice or without room* |
| **G3** | **held.** Who has the record and is alone in the name was the last each time. Nothing is counted |
| **G4** | **each fault is found, but not by each test.** 16 and 17 need an interruption, so random lives do not see them. 12 is found by the orders; in random lives it did not come to an end |
| **G5** | **held for the handing on:** 7 to 11 ns here, up to 16 words copied for 500 libraries, the same with 1 or 1000 owners. *Not for finding the record,* below |

*The threaded test also ran under the address and the thread sanitizer: nothing reported.* Two faults in the first version of the **test** (a task made by two at once; a referee that counted outside the lock) gave wrong alarms and a crash. They are corrected; `handover.h` was not changed for them, but for two places where the referee may look.

### What the model does now

- Each task has **a place in the name it works for,** made with the task, with as much room *as the record of the name has*.
- The places of one name form **a ring.** One of them has the record.
- Who leaves gives the record to the next. **The record is moved and not made again:** number of birth, place, bits, count, position in the list. For all others it is the same owner as before.
- Who is alone ends the name.

**This replaces the rule on paper,** "does any task still have this name?". No look at all tasks is needed, and it can not miss one that is just being made.

## 3. What came out besides

1. **Whoever opens in the name has to find the record first.** It is not in his own place, and it can move at any moment. *So it may only be looked up under the lock* (fault 17). In the model he goes round the ring: up to 11 places here. **That grows with the number of threads and has no bound.** Open.
2. **A worker that takes a client's job for a time has no room for the client's record.** If the client's last task ends meanwhile, he would be the heir. To get room then is an allocation at the wrong moment (H6). *So a job can be a place in the ring only as long as the client is sure to stay, as in a call. Otherwise it is a gap.* We had not seen this.
3. **A record that is handed on in the middle of its end** does not occur: the end begins when nobody else is there. But a last task that is *removed during the end* leaves it half done. J has an answer (somebody else goes on with it), and the record must then outlive that task. *Not tried here.*

## 4. The last use, for each kind of life

*Read and derived. Only the marked rows are in the model.*

| Life | When is the name over? | State |
| --- | --- | --- |
| program without threads: returns, `exit()`, `Exit()` | when it has returned | clear |
| **program whose threads go on** | with the last | **in the model** |
| **a task that is removed** | the remover does what the task would have done | **in the model as a leaving.** In AROS: `RemTask()` may come under `Forbid()`; moving takes a lock |
| a task that stands still after a crash | *not over,* by contract | clear, and it keeps everything |
| program run inside another | two names; the outer one keeps its place | by reading; not in the model |
| a program that detaches by the classic way (the code taken from its caller, a second process made) | the first run is over when it returns. **The second process has a name of its own,** and nobody says that they belong together | *contract E4 says more than the relation knows.* Open |
| child of `vfork()` | with `exec()` or `_exit()` | by reading: its process has the place |
| plain process, plain task | with the task | needs `exec`'s record |
| **loaded library** | **with its unloading, whatever tasks it has.** Its record stays with `lddemon` and is not handed on | another rule, by its nature |
| a worker in a client's job | see 3.2 | **gap** |
| **68k program in the emulation** | - | **gap,** section 6 |

**On several CPUs nothing is shown.** The runs with 8 threads are the build machine's, with one lock and its memory order. *Open for AROS:* which lock can be taken in `RemTask()` and under `Forbid()`; a task that still runs on another CPU while it is removed ([known](what-only-exec-knows.md)); naming a new thread before a second CPU starts it.

## 5. Growth on record, for H5

*An upper bound from the model's structures. To be set against H5 when it is built.*

| Request that exists today | Grows by, m68k | x86_64 |
| --- | --- | --- |
| `exec`'s record of a task, **for every task** | 66 bytes, and one bit for each library | 96 bytes, and the same |
| stack of `RunCommand()`, for each program | the same | the same |
| `lddemon`'s entry for a library, *and it stays while the library is there* | 50 bytes, and one bit for each owner | 72 bytes, and the same |

- *40 libraries are 5 bytes of bits, taken in fours: 8.*
- **H5 by the point holds for this on paper:** no request is new. **By the amount it does not:** a request that is larger can fail where the smaller one would not. The owner has accepted that in principle ([H5](step-5-contract.md#2-the-contract-complete)); *what it costs has to be measured and accepted for itself,* m68k above all.
- A thread needs room for the bits only for the case that it becomes the heir. *Most never use it.*

## 6. 68k programs in the emulation: a gap

On a machine that is not m68k, `RunCommand()` hands a 68k program to the emulation and asks for no stack (read). So the place in which other programs bring their room is missing.

**What is particular, and must not be made to fit:**

- A classic program knows of no names and will never say anything. Whatever is needed has to come from who runs it.
- It may make processes with its own code, leave its caller, and end without giving anything back. *On AmigaOS nobody takes back for it,* and that is not a fault of the program.
- Whether libraries that it opens are 68k code themselves, and what then is "opened", was not looked at.

**On m68k itself this gap does not exist:** there it is a program like any other. *No solution is proposed. Until then such a program counts as an owner without a record, and what it holds is kept by caution or not at all.*

## 7. What it means

- **The duty can be carried:** the relations of a name survive the change of the task that keeps them, without an allocation at that moment. *In a model.*
- **It is less simple than the page before said.** There is a ring, and a lookup under a lock. In return a count goes away, and a look at all tasks.
- **The order for a joined build stays.** Its first step gets clearer: the ring is what tells the last use, *and it is useful without J.* So it can be built and judged first, with room for the relation left out.
- **Limits that a joined build has to name until its last step:** openings noted with memory asked for at that moment (**H6**); holders missing, or things kept by caution (**H8**).

| Open | |
| --- | --- |
| 1 | finding the record in bounded time |
| 2 | a worker in a job that outlives its client |
| 3 | removal during the end of a name |
| 4 | locks in `RemTask()` and under `Forbid()`; several CPUs |
| 5 | detaching by the classic way |
| 6 | 68k programs in the emulation |
| 7 | the amount of growth, measured |
