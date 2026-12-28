# Whose duty, and where does it stand?

2026-12-28, for the owner's question: *that the mechanism works outside of exec does not show that it belongs outside; that it once stood inside shows nothing either.* It goes on whatever becomes of H1. By **reading** and counting; *model* where said. **No place is chosen.** Continues [the right level](right-level.md).

## In short

1. **Only two things need exec itself:** to tell when a task will do nothing more, and a word in the task's record. *Everything else has reasons for and against each place.*
2. **Beginning and end of a run are dos's.** Exec can not see them, and does not have to.
3. **Taking the policy out of `TaskContext`: our claim was half right.** Of six fields two are notes already, two need a notion that the shared part lacks, and two stay an agreement.
4. **`dnssd` shows that notion from the other side:** *this task within this run.* We call it a **participation**. It is common to `dnssd`, errno and the locale of a thread.
5. **`dnssd` should keep its own ledger.** What it has in common with us is an identity and the news of an end, not the account.

## 1. By what was asked

| | In exec | In `task.resource`, as now | In dos | In each program, as in 1997 |
| --- | --- | --- | --- | --- |
| **Start** | there before the first module | set up at priority 100. On hosted x86_64, 7 of 33 modules, and 7 of 80 on AArch64, come before and have no owner. *Another priority, or taking them in afterwards, would mend much of it* | later still | with the program |
| **Always there** | yes | yes, a resource is never unloaded | yes | **no:** the code goes with the one it should clean up after |
| **In one piece with the task's birth and end** | yes | **from outside:** it replaces `NewAddTask()` and `RemTask()`. For a task that ends itself it hears *before*, never *after* | for processes and runs: at their beginning yes; `RemTask()` of a process passes it by | no |
| **Several CPUs** | *after the last CPU* is known here alone | must be told | must be told | no |
| **Life of a record** | could be part of the task's record; *a run outlives no task, but a run's threads do* | its own allocation: one more reason to fail (F93, F96) | could be part of what a run allocates anyway | its own |
| **Cost for who does not use it** | code in every system: the resource with our core has 7.5 KB on m68k, exec 49 KB. *How much of it exec would need was not measured* | the same code, outside of exec; one word in each task | the same | **none** |
| **A fault in it concerns** | everything | everything that ends | programs | one program |

**What follows and what does not.** *Program:* ruled out as the only place, by "always there". *Exec:* its two duties are intrinsic; for the account it has the advantage of the beginning, which is a **contingent** matter: a second set-up or a priority would do too. *None of the rows decides between exec and a resource that exec tells.* **What would decide it is not known:** whether exec's news can be given without a new way to fail and without waiting, with several CPUs.

**An advantage of the present place that we had not named:** it can be left out or changed without touching what every processor port carries.

## 2. The policy in `TaskContext`

| Field | Used by (**read**) | Without it |
| --- | --- | --- |
| owner, kind | all | *the mechanism* |
| `tcx_Openings`, `tcx_Opening` | `lddemon`; dos at the end | **a note already:** the list is a client of the owner, and `FindOwnerClient()` can find it. The field only saves the search |
| `tcx_CData[2]` | `stdc`: a thread's errno; the heap in use by *this* nested run | **notes, but of a task in a run,** not of the run. *The shared part has no such note* |
| `tcx_Program`, `tcx_Started` | dos, `lddemon`, `stdc`, `posixc`, *one line in the core* | **stay an agreement:** "the program is starting, runs, has left by `Exit()`" is one fact that four need. It is dos's to tell. As a note of dos on the run it leaves the shared part, *and the agreement stays* |
| `tcx_Member` | genmodule, `posixc` | **naming:** for whom something is opened. No state, an argument that `OpenLibrary()` has no place for |

**So [section 5 there](right-level.md#5-the-wrong-level-in-the-other-direction) is half wrong:** they do not all disappear, and they do not all turn into agreements. *Read, not built.* What stays in the shared part would be the owner, its kind, one entry for notes of the participation, and the name.

## 3. `dnssd`, without forcing it

It keeps sessions in a service for tasks that may end without a word.

| | `dnssd` (**read**, `dnssd_server.c`) | Account of part 1 | Common? |
| --- | --- | --- | --- |
| **Who** | number of the task, never used twice | record of a run | **the property:** an identity that nobody inherits by accident |
| **News of the end** | hook; must not wait; marks, wakes its own task | function of the client; must not wait | **yes** |
| **When** | *before* the port of the task can be freed | first end, second end | **partly:** it needs the early moment only |
| **News missed** | looks at times whether each task still lives | not foreseen | **no.** *A second way that costs little. We have none, and should ask why* |
| **Full** | 16 sessions, a refusal is part of the interface | no refusal allowed | **no** |
| **Lending** | the client lends a message; the service drops it at once when the client goes | the library lends; memory waits for the borrower | **the reverse direction, and no waiting** |
| **Clean-up** | later, in the service's own task | at once, by whoever ends | **no** |

**The fitting party is neither of the two we have.** *Task:* a program in a Shell that forgets a session keeps it until the Shell ends. *Run:* a thread that ended would keep it until the program ends. *Right is: this task, within this run.* The same holds for errno and the locale of a thread, for which we had put two words into the context. **So a third case speaks for a notion that is missing, and none for moving `dnssd`'s sessions into the account.**

**Common responsibilities, then:** to give an identity that is not used again; to say once that it has ended, in time and without waiting. *Specific to each:* what is kept, how much, when it is cleaned up, what a refusal means. **The account of part 1 is one client of that news, perhaps the most important, and not the mechanism itself.** *H, and a correction of what we had taken for the common core:* there may be two layers, **ends** below and **accounts** above, and only the lower one is asked for by all.

## 4. How to refute this

1. Write the lower layer alone in the model, with part 1's account, `dnssd`'s ledger and errno as its three clients. *If the account needs a way around it, the two layers are wrong.* **Done:** [it needs none if there is no single account](identity-and-ends.md).
2. `dnssd` in a Shell, on unchanged AROS: is the session of a program that forgot it there until the Shell ends? *Predicted, not run.*
3. Put `task.resource` first in a build for tests, and count what still comes before it.
