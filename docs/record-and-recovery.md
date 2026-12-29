# Put on record, and given back: the initiative of 1996 as a way of its own

2026-12-28. The owner: *weigh its evolution as a genuine architectural possibility; above all keep apart the voluntary record and the forced recovery, and the classic contracts.* On paper and in a *model*; nothing in AROS was changed. History: [what it was](what-iet-rt-was.md), [its code, run](tracking-of-1998-run.md).

## In short

1. **"Resource tracking" was one name for three things:** to put on record; to give back at one's own end; to be given back by others when one can not any more. *1998 had the first two. The third was its aim.*
2. **A record that is voluntary does not touch a classic contract. An account of everything does,** in every form: a classic call can not say "this is given to somebody else".
3. **Forced recovery of what is on record is sound under three conditions,** and each belongs to somebody else: *the task has stopped* (exec), *the last thread has gone* (`libpthread` and `dos`), *what was given away is off the record* (the program that gives it).
4. **So 1996 was not wrong in its aim; it lacked these three facts,** which AROS did not tell. Two of them are the results of our last two experiments.
5. **It is a candidate for the crash and `RemTask()`,** where AROS and the small build give back nothing. *It does not answer H1.*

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

**Next, if the owner agrees with the direction:** 1 by a test in the small build, `RemTask()` only, libraries of the startup code only.
