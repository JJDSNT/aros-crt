# Are we solving it at the wrong level?

2026-12-28. The owner's hypothesis, to be refuted: **part of the complexity we met comes from solving some problems at the wrong architectural level.** Resource tracking was begun inside exec in 1996; we began in the C library (CRT). Neither exec as the first place, nor AROS's present borders, count as an oracle. H1 to H9 and the implementations are untouched. Builds on [who is responsible](who-is-responsible.md). Marks: *model*, **shown** in AROS, **read**, **H** hypothesis.

*Continued and corrected in [duty and place](duty-and-place.md) and [facts and levels](facts-and-levels.md): of the failures of #2100, only one needs a fact that is exec's.*

## In short

1. **Upheld, in two places.** *Lending* is spread over three components that have to agree. The *end of a task* is watched from outside exec.
2. **Refuted as a general explanation.** The hardest parts stay at any level: addresses that are passed on, who asks, room before the opening, output that must be written.
3. **"In exec" is the wrong question for most of it.** The account needs three things from its surroundings, and only two moments are exec's alone.
4. **There is a wrong level in the other direction, too:** the shared part has taken in matters of the CRT.

## 1. How it can be refuted

A piece of complexity comes from the level only if **both** hold:

- the *fact* it needs is known somewhere else than where it is used, and it exists to bridge that;
- put where the fact is known, it **goes**, and does not only move.

*If it only moves, the hypothesis fails for that piece.*

## 2. Our compensations, one by one

| What we have built | The fact is known to | At the right level it | |
| --- | --- | --- | --- |
| artificial owner, holder, note, reserve, sign (F91, F98) | the account: who is still there | **goes** | *model,* [common core](common-core.md). *F91 also needs the room* |
| `RemTask()` and `NewAddTask()` replaced from outside | **exec** | **goes** | **read** |
| a task that ends itself: nobody outside hears that no CPU runs it any more | **exec alone** | **goes,** and can not be had elsewhere | **read** |
| modules set up before `task.resource` have no owner: 7 of 33, hosted | whoever is there first | **goes** if the account is there from the beginning | **shown** (count) |
| a program's start can fail for two new reasons (F93) | who allocates the task or the run anyway | **goes,** if the record is part of that allocation | **H.** *For a run that is dos, not exec* |
| `LDSetup`, `LDEnder` on the stacks of tasks (F95) | the account, that is told when a task is removed | *perhaps;* also mendable where it is | *open* |
| openings of a starting program, counted apart (F72, F97) | the account: an own note | **moves in part.** The place of the call and the nesting stay | **read** |
| whose code asks (F99) | **only the code that asks** | **stays.** Exec sees a task and an address | **shown:** naming removes the loss |
| openers instead of possessors (H1) | nobody | **stays** | intrinsic |
| room for the relation | nobody has less than the bound | **stays** | [bound](four-questions.md#3-what-the-bound-says-and-what-h9-says) |
| streams written at the end; `vfork()` | the CRT | **stays,** and belongs there | - |

**About half goes, half stays.** *Our own list, and by our own judgment.*

## 3. Would exec have solved it, as in 1996?

The first version noted in `AllocMem()` itself. Taken literally:

- *whose:* exec knows the running task. Noted for who runs, **blocks are lost** for others in our [model](resource-tracking-evolved.md#3-refutation-by-trying-all), even with accounts for each run;
- *file and line* were exec's own: its call stood in `allocmem.c`. **The next year the note was made in the program's code, while its record stayed with exec** (`iet_RT`).

**H** *They had found two levels, not one:* **the account belongs low, the name belongs high.** The manual gives messages as the reason for the second step, not this. *But the split is there in the code, and it is the one we arrived at by F99.* Exec was the right level for one half.

## 4. Who has what

**Mechanism** answers *how something ends*. It knows no program, file, heap or user. **Policy** answers *what is a party, what is lent, what has to be done*.

| Level | Mechanism | Policy |
| --- | --- | --- |
| **exec** | a task begins; *it is about to end*; *no CPU runs it any more*. A word in its record | what a task gets by default |
| **shared** | account, note, loan, moments, order, exactly once, nothing allocated at an end | **none** |
| **dos** | - | what a *run* is; that it has ended, by `Exit()` too; its files |
| **`lddemon`** | - | what a *loaded module* is; who opened it; when segments go |
| **CRT** | - | whose heap it is, and that it is *lent*; writing streams; `atexit()`; `vfork()` |
| **the code that asks** | - | in whose name |

**A test of the middle row.** Part 1's rules already run without exec: on the build machine, with a mutex, `malloc()` and a word for each task. **So the account does not have to be in exec for its own sake.** It *needs* a short lock, memory and that word, plus exec's two moments.

**Where the shared part stands is a second question,** and three facts bear on it: it should be there before the first module; it should not refuse a task for want of a record; its code must never go. *Exec meets all three. `task.resource` meets the last, and could meet the others only with exec's help.* **Against exec:** each processor port and the ROM of the Amiga carry it, and a mistake there concerns everything. *Open.*

## 5. The wrong level in the other direction

*Half wrong, see [duty and place](duty-and-place.md#2-the-policy-in-taskcontext): two of the six are notes already, two need a note for a task within a run, two stay an agreement.*

**Read:** `struct TaskContext`, which every client of the shared part sees, has eight fields. **One is the account's** (its owner), one its kind. *Six serve the CRT, `lddemon` and genmodule:* two words for the C library, the name of a member, the state of a program, its `stdc`, two for openings. The core sets `TCP_ENDED`, a state of C programs, in one line.

By section 4 these are policy in the mechanism. They got there because it was the only place that all three could reach. *A client's data belongs in the client's note.* **A fault of ours,** of structure and not of behaviour.

## 6. What the hypothesis explains, and what not

| | |
| --- | --- |
| **explains** | why F91 and F98 arose: *an agreement between components instead of a notion.* Why the slots were freed too late, then too early, within ten days ([history](task-storage-history.md)). Why four services watch the ends of tasks, each with its own bookkeeping |
| **does not explain** | F99, F96, F97 as such; the bound; streams; `vfork()` |
| **was wrong in ourselves** | we began in the CRT and called each step below it an *extension*. Part 1 went down to the right place for accounts. **Part 2 went up again for lending, and paid for it** |

**On the pioneers.** They named a need, and put the record where the end of a task is known. *That was the right level for the account, by our findings and not by their authority.* It was not enough by itself: runs, names and lending were missing.

## 7. How to go on refuting it

1. **Take the policy out of the shared part, in the model:** can `TaskContext` do with owner and kind? *If the six fields only turn into six agreements, section 5 is wrong.*
2. **A second policy on the same mechanism:** the sessions of `dnssd` or the buffers of `v3d`, as notes in a model. *If they need more than notes and moments, it is no shared mechanism but one of the CRT in disguise.* A proof of need it is not: responsibility decides, not the number of users.
3. **The two moments of exec** on AROS SMP: is the first really too early? *Read only, so far.*
4. **Count refusals** of a start with the record inside of what is allocated anyway.

**No change to exec, dos or `lddemon` is proposed.**
