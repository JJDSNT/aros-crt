# tomaszstaniak on #2100, 2026-12-27: our own evaluation

[The comment](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8127567627). Read at the source. **Nothing was answered,** and nothing in it becomes a task or a premise by being said there.

| Statement | Judged | For our design |
| --- | --- | --- |
| **Task, run of a program and ownership of resources are three things** | **agree.** Reached independently: `task.resource` keeps task, context and owner apart since part 1 | nothing new; support from outside |
| An identifier for a run (idea of jonx) looks promising | **agree in part.** A *number* only tells two runs apart. We also needed an *object*: with an end, a count of who holds it, and those to be told. And a run is not enough, for a loaded library is an owner too | nothing new |
| `gl.library`: Mesa's worker threads would not have the caller's slots, *also with `norootrellibs`* | **agree with the conclusion:** the library needs a context of its own. In part 1 its thread works in the library's name. *Their case itself was not run by us* | a good test case, **not** evidence that we solve it |
| `RunCommand()` should keep runs apart, one after another and nested, also with `Exit()` | **agree**; done in part 1 | F77 is a gap in it that part 1 left: memory. Step 1 of part 2 |
| Closing an old base must not touch a newer binding; restoring must not bring back what is gone | **agree**; done in part 1 (F73) | none |
| A resident library should own what it keeps | **agree** (D-decisions, #1699) | memory now, files in part 3 (F76) |
| Not cleaning up is the program's bug; *some loss until the process ends may be acceptable* | **agree in one half only**, see below | bears on question C |
| Per-opener bases exchange lifetime for sharing | known, [checked earlier](issue-2100-discussion.md) | none |
| A comparison of AmigaOS 3.1, MorphOS, RISC OS and Plan 9 | **not now**, see below | none |

## Where it helps: "the program's bug"

- For what a program *opened by its own call*, yes. AmigaOS leaves it open.
- **Not for what the startup code opened.** The author never sees those bases and cannot close them before `Exit()`.
- "Until the process ends" is no bound: a Shell can live as long as the system.
- *"State should never spill over into an unrelated program"* is the stronger demand, and we share it: **F77 breaks it today.** A program that ends correctly loses 200 000 bytes because of the one before it.

This is the same line that [question C](../openings-and-responsibility.md) comes to, by another way. *It is an opinion, and not what the rule rests on.*

## What we do not take over

- **The comparison of systems.** Where a question needed one, we did it for that question: `Exit()` and `RemLibrary()` on AmigaOS, the tables of RISC OS. A general survey would decide nothing that is open now. *One part may be of use later:* what programs of 3.1 with a statically linked C library could assume. That belongs to the [compatibility sheets](../behavioural-compatibility.md), case by case.
- `rfork()` of Plan 9 lets a *program* choose what it shares. Ours must work for programs that say nothing.

## The offer to test

Worth having: two real libraries that we did not write, and another person's eyes. Two remarks:

- **Their earlier tests on the "Raspberry Pi" were made in QEMU (`raspi3b`), as ours.** So they would not close our gap, which is real hardware with several processors, *unless they have a board.*
- It needs something to give away: a branch, a build, a statement of what is not finished. **Not before part 2 is qualified**, and only with the owner's authorization.
