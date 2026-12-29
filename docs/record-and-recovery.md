# Put on record, and given back: the initiative of 1996 as a way of its own

2026-12-28. The owner: *weigh its evolution as a genuine architectural possibility; above all keep apart the voluntary record and the forced recovery, and the classic contracts.* On paper, in a *model*, and then with test programs; nothing in AROS was changed for it. History: [what it was](what-iet-rt-was.md), [its code, run](tracking-of-1998-run.md).

## In short

1. **"Resource tracking" was one name for three things:** to put on record; to give back at one's own end; to be given back by others when one can not any more. *1998 had the first two. The third was its aim.*
2. **A record that is voluntary does not touch a classic contract. An account of everything does,** in every form: a classic call can not say "this is given to somebody else".
3. **Forced recovery of what is on record is sound under three conditions,** and each belongs to somebody else: *the task has stopped* (exec), *the last thread has gone* (`libpthread` and `dos`), *what was given away is off the record* (the program that gives it).
4. **So 1996 was not wrong in its aim; it lacked these three facts,** which AROS did not tell. Two of them are the results of our last two experiments.
5. **It is a candidate for the crash and `RemTask()`,** where AROS and the small build give back nothing. *It does not answer H1.*
6. **Tried since, with test programs only:** [a removed program gives everything back that was on record](#6-tried-a-program-that-was-removed), also with a thread that works on. *Whether it may, for programs that did not ask for it, is open.*

## 1. Three things

| | Who decides | Who acts | Classic contract |
| --- | --- | --- | --- |
| **to put on record** | the program, or what is linked with it | the same | untouched: who puts nothing on record sees nothing |
| **to give back at one's own end** | the same | the same, also after `Exit()` if `dos` calls it ([run](exit-by-statement.md)) | untouched |
| **forced recovery** | *was decided when it was put on record* | **a component that stays** | untouched **only for what is on record and still the program's** |

## 2. Model

[`noted.py`](../tests/part-2/model/noted.py), [output](evidence/part-2/step-5-noted-model.txt): all 1121 histories of up to six events with an end; one program, one thread, one other party, a thing on record and one taken by a classic call.

| | On record, stays for good | Taken from whom it was given to | Taken while in use |
| --- | --- | --- | --- |
| AROS and classic: nobody | 497 | 0 | 0 |
| **1998 as it was** | 358 | **68** | 0 |
| and after `Exit()`, at once | 179 | 151 | **40** |
| and after `Exit()`, after the last thread | 179 | 151 | 0 |
| forced as well, after the last thread | 0 | 234 | 0 |
| **and "given" can be said** | **0** | **0** | **0** |
| *the same, before the task has stopped* | 0 | 0 | **403** |
| **everything of the task, without a record** | 0 | **234** | 0 |

*A model shows only what was put into it: that each condition is needed and that together they are enough for these events. It does not show that there are no others.* What a program takes by a classic call stays in 497 histories in every row but the last: **that is the classic contract, no fault.**

## 3. What it would be today

| | 1998 | Evolved | From |
| --- | --- | --- | --- |
| place | `iet_RT` of the task | the same word, which now names the *run* | small build |
| a run in a run | none | put aside and brought back by `dos` | small build |
| what is on record | what the macros caught, *without the author's knowing whether it would be given away* | what the startup code and the C library open for themselves; more only if a program asks | [exit by statement](exit-by-statement.md) |
| how it is given back | functions in the program | **for the program's own end** the same; **for recovery** only by *kind* (memory, library, file), by code that stays | ARP's rule: *nothing on the list may depend on the task still existing* |
| room for a note | refused if there is none | **H:** in the thing itself, or in the frame of `dos`, as for the libraries of the startup code. *Open for files and memory* | H5 |
| when | at the program's end | at the end; after the last thread; after the task has stopped | [who leaves last](who-leaves-last.md), [exec](what-only-exec-knows.md) |

**The list of libraries of the startup code is such a record already:** voluntary, no memory, in the program's data. It fails the rule of ARP in one point: it goes with the program's code. *`dos` keeps the code as long as it is told to.*

## 4. As an architecture, beside the others

| | Part 1 and 2 | Small build | **1996 evolved** |
| --- | --- | --- | --- |
| identity of a run | owner object | a number | the same number |
| after `Exit()` | owner, places of calls | statement, called by `dos` | the same |
| `RemTask()`, crash | **recovers, on one CPU** | *nothing* | **recovers what is on record** |
| what others still use | holders | not asked | **not answered** |
| a list for a human being who looks for a fault | none | none | **its first purpose, and still nobody else's** |

**Is it an alternative? For the end of programs, yes. For memory that outlives a library, no:** there the question is not who took it but who may still use it. *It joins with the small build rather than competing with it.*

## 5. What would refute it

1. A library can not be closed for a dead program from another task: C libraries find their base by the running task. *The last thread does close them from another task (**run**), with the program's code still there.*
2. A thing on record that the program had passed on without knowing that it was on record: `fopen()` in one program, used by another. **Then "given" has to be said by source that says nothing.** *That is F85 and c2 again, and the most serious objection.*
3. Semaphores and signals that the dead program held: nobody can give them back. After a crash the state of its heap may be broken; freeing the *pool* as a whole does not look inside, closing files does.
4. Recovery that hides faults. On classic systems a crash left things as they were, for the one who looks for the cause.

**1 was tried and did not refute it; 2 stands; 3 did not show for the heap:** [section 6](#6-tried-a-program-that-was-removed).

## 6. Tried: a program that was removed

Agreed by the owner, 2026-12-28. **Test programs only,** on the small build with the statement of the startup code; [`reap`](../tests/part-2/reap.c) removes [`removed`](../tests/part-2/removed.c), an ordinary C program. *Nothing in AROS was changed for it:* a hook that exists reads what is on record, and **a new process stands in for the dead one** and does what its startup code had said. x86_64, one CPU.

**Expected, written before the first run:**

| | Case | Expected |
| --- | --- | --- |
| **V1** | waits, with memory and an open file | all bases back; file closed, its unwritten output not written, as after `Exit()` |
| **V2** | a program in a program; removes itself | the same |
| **V3** | a thread of it works on | it comes to its end undisturbed; then all bases back. *The one that stands in gives back the share of the dead main thread* |
| **V4** | who removed it unloads the code at once | **crash,** if the recovery comes later: the record is in the program's data. Right if `UnLoadSeg()` has it done first |
| **V5** | removed at any moment in `malloc()` or `fopen()` | **some hang or break,** only in the one that stands in |
| **V6** | memory of `malloc()` given to the one that removes it | **taken from it.** *Without recovery it stays* |
| **V7** | it had changed its directory | **wrong:** `posixc.library` puts the directory back in whoever closes it. *The same after `Exit()` when a thread is the last* |

**Run** ([output](evidence/part-2/step-5-reap.txt)):

| | Result | |
| --- | --- | --- |
| **V1** | **right.** Without: 4 openings of `stdc`, 2 of `stdcio`, 1 of `posixc` and some 236 000 bytes stay for each program. With: 0 bases, some 4 300 bytes; the file is closed | as expected |
| **V2** | **right,** also two programs in one task | as expected |
| **V3** | **right:** 100 turns without a fault, then 0 bases, 3 of 3 | as expected |
| **V4** | recovery after the code has gone: **crash.** `UnLoadSeg()` has it done first: right, 6 of 6 | as expected. *Only after the test had been made to overwrite free memory; before that it "passed"* |
| **V5** | `malloc()`: 601 removals at any moment, **no fault, no hang.** Files: every recovery ended | **expectation refuted:** the pool is dropped as a whole, nobody looks inside or asks for its lock |
| | *files: a later process gets a packet that was meant for the dead one,* in 6 of 6 guests with recovery and **4 of 6 without** | a consequence of removing a process that waits for a file system. *Whether recovery makes it more frequent is not settled* |
| **V6** | the memory given away was **taken,** 6 of 6; without recovery it stays | as expected, **the open question** |
| **V7** | after `Exit()` with a last thread the Shell stays in the program's directory, *as in unchanged AROS;* no wrong lock was seen | **milder than expected** |

*What still stays, some 3 500 to 4 300 bytes for each removal and in V2 the stack and code of the inner program, was not taken apart. It is not on the program's record.*

### What this says about the architecture

1. **The way of 1996 can be evolved into recovery, with little:** the record that the startup code keeps anyway, one hook that exists, and somebody who stands in. *Neither an account of owners nor an entry in exec was needed here.*
2. **Two duties became visible, and both are of `dos`:** to provide the process that stands in, since the one that removes may be under `Forbid()` or no process at all; and to have it done before the code goes. `dos` loaded the code, and wrote the record.
3. **A stand-in, no call in passing.** `posixc.library` changes the current directory of whoever closes it, `dos` counts the one that ends. In a process of its own both do no harm.
4. **It is recovery as well as it can be, no guarantee.** If there is no memory for the process, things stay as they do today. *Nobody is refused anything (H5), nobody waits (H7): who removes a program finds its memory back a little later.*

### What was shown, and what was not

**Shown:** recovery of what is on record is *feasible*, one CPU, with test programs. **Not shown:** that it respects everybody's right. *The consent of the one who left is not enough for that: what a third party may still use is not his alone to give back.* [Three classes, and the same border in H1](memory-after-a-library.md#5-the-same-border-as-in-the-recovery).

### Open

- **Who has consented? (V6)** The startup code puts the program's libraries on record without the author's having said so. For the program's *own* end nothing changes by it: its C memory goes then in any case. For `RemTask()` it does: today that memory stays, and a partner may be using it. *(a)* for all C programs; *(b)* only for those that ask for it; *(c)* not at all. **For the owner to decide, later; principle 12 speaks against (a) as long as nobody has shown that no such program exists.**
- A **thread** that is removed, and not the main task: by reading, its share is never given back, so everything stays. Safe, no recovery.
- After a **crash** the task is halted and not removed: nothing of this begins. Not looked at.
- Removed with a thread working **and** the code unloaded at once: needs `dos` to keep the code, which this test can not ask for. Not run.
- **Several CPUs:** the record may be read only when the task has stopped ([exec](what-only-exec-knows.md)). F105 is a condition for a later qualification there, not for this question.
