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
