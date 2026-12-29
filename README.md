# AROS CRT

An investigation into the C runtime (CRT) of [AROS](https://github.com/aros-development-team/AROS), the open-source operating system in the tradition of AmigaOS: whose is the state of a C program or library, how long does it live, and which part of the system should know?

**Purpose: to turn the fragmented evolution of the CRT of AROS into a coherent architectural evolution**, without taking away the system's character ([in full](docs/purpose.md)).

> **State, 2026-12-29.** Four vertical slices of a new organization run in test builds, and we found no obstacle in the design itself. They can be built and judged by others: [`experiment-1`](https://github.com/JJDSNT/aros-crt/releases/tag/experiment-1), source only, an experimental pre-release. **That speaks for the viability of the design. It does not qualify an implementation:** there is no code here for production, and none has been submitted upstream.

## Why reorganize, and not only repair

It began with a fault. A library of AROS can stay in memory after the program that loaded it, and with it that program's C library: its files, memory and streams. A later program can be given this old state. It then hangs, crashes, or writes to somebody else's files. The fault was seen independently in Inference, Mesa/OpenGL and FreeType ([root cause](docs/root-cause-analysis.md), [reproduced](docs/r0-results.md)).

It can be repaired case by case, and AROS has often done so. But the repairs have something in common. When a program opens a C library it gets a *base*, and that base is three things at once: the **access** to the functions, the sign of **who** is calling, and the place of that one's **state**. For one program with one task these coincide. With threads, `vfork()`, or libraries that use the C library themselves, they do not. Each place where they part then has a mechanism of its own to *guess* who is who ([the knot](docs/coherent-crt.md#1-the-knot), [what the workarounds say](docs/workaround-patterns.md)).

So we do not ask only how to mend the next case. We ask **which component knows each fact, and whether it says it.** Where it does, the guessing, and what was built around it, should lose its reason. *Less code may follow; it is not the aim.*

## A question as old as AROS

The need is not our discovery. AROS has come upon it at least three times:

| | What was wanted | What stayed open |
| --- | --- | --- |
| **1996 to 1998**, resource tracking | the system gives back what a program leaves behind ([read](docs/convergence-1997.md), [and run](docs/tracking-of-1998-run.md)) | whose it is, when one task runs many programs; the freeing after a crash was planned and not written |
| **2001 to 2002**, memory between processes | whoever holds a block may free it: each block notes where it came from ([history](docs/possible-then-possible-now.md#3-2001-we-had-read-it-and-not-understood-it)) | the owner may end first. Taken back in 2002 |
| **2008 to 2013**, the split of the C library | a library can use the C library in its own name ([history](docs/precautions-of-2013.md)) | what a library *hands* to its client, and how long that lives |

**Intentions, and the means of an age.** Some limits were circumstance, and their authors said so: in 2001 the limit was one memory pool for each process, in 2013 the lack of support in the compiler. Others stay whatever the means, for instance that in one address space a pointer handed on leaves no trace. Little of what we do was impossible then. What has changed most is that it can be *shown*: the whole history can be searched, and the same sequence of events run on many systems. [What was possible then, what is now, what stays necessary](docs/possible-then-possible-now.md).

**How we relate to it.** The three initiatives did not follow one plan, and we do not claim to complete theirs; we met their questions coming from another side. But there is a direction. In 2011 state moved out of the task, in 2013 libraries got a base of their own, in 2026 the bases of one program came to share a heap. **AROS has been separating these roles already, one field at a time** ([where](docs/coherent-crt.md#2-aros-is-untying-it-already-one-field-at-a-time)). We propose to name that separation and make it whole, not to bring in a foreign model.

## The way here

Three lines of experiments, each with a question of its own:

| Line | What it contributed | What it left to the next |
| --- | --- | --- |
| **Prototype M.2**: state belongs to a program's run *and* to a library | programs can be kept apart while libraries keep state of their own, with no change to their source; a light form of memory ([results](docs/prototype-m2-results.md)) | everything known in one place, inside the C library, which had to find out about programs and loading by itself |
| **Ownership layer**: one account of owners and holders for all kinds of resources | exactness, and rules in a core that can be checked outside AROS ([part 1](docs/evaluation-part-1.md), [part 2](docs/part-2-results.md)) | policy of the C library drawn into a common account |
| **Responsibilities and borders** | what went wrong most often was one pattern: *a component guesses a fact that another one knows* ([study](docs/responsibilities.md)) | its rules could at first be checked only by running the system |

[Four independent evaluations](docs/evaluation-1.md) questioned our premises on the way, and changed some. Then all three lines were given [the same histories of events](docs/convergence.md) to run. Much of what had seemed to divide them turned out to be a decision of the implementation, not of the idea. A synthesis took the light memory from the first, the checkable core from the second and the division of duties from the third.

*What this supersedes.* The first line, called M, was [confirmed as the direction](docs/contract-decisions.md#2026-12-27-m-confirmed-as-the-direction) on 2026-12-27, and that is still the last formal decision about an architecture. Since then the owner has [set the lines side by side and asked for convergence](docs/contract-decisions.md#2026-12-29-the-third-line-is-viable-now-convergence). The three are kept as evidence and for comparison; none is being built as it stands.

## The organization under evaluation

> *A base gives access. A context holds the state of one identity, which is said and not guessed. When the identity ends, its context is closed. What still has a legitimate holder lives on until that holder is done.*

| Question | Name | Answered by |
| --- | --- | --- |
| How do I call the functions? | **access** | the base, by the classic contract of `OpenLibrary()`, unchanged |
| For whom does this work? | **identity** | whoever knows it, and says so: a program, a library, a thread's program |
| What belongs to that one? | **state** | the C library: heap, streams, files, `umask`, exit functions |
| Until when must it last? | **custody** | the service that keeps the resource, by who still holds it |

Each component states what it knows, and does not reach for the rest:

| Component | Answers for | Does not need to know |
| --- | --- | --- |
| **exec** | tasks and memory; that a task has stopped | programs, C |
| **dos** | that a program begins and ends; that its code is still in use | what a C library is |
| **lddemon** | that a library is loaded or gone, and *who asked for it* | who holds its blocks |
| **task.resource** | carries the name "for whom this task works" and the news of ends; decides nothing | what is done with it |
| **libpthread** | for which program a thread works, and when it has left | files, heaps |
| **genmodule, startup code** | access; "this is a program with a C library" | how state is kept |
| **stdc, stdcio, posixc** | the life and policy of the state each holds | each other's contents |

There is deliberately no central account of ownership, and exec and dos take on nothing that belongs to a C library. The [proposal](docs/coherent-crt.md) names what could refute it; the [rules of state](docs/rules-of-state.md) are the basis of the experiment, not a contract for AROS.

## Where we stand: the first slice

A *slice* is one narrow piece through all components at once, instead of a new layer below them. The [first](docs/slice.md) takes programs, threads, `vfork()` and libraries that are unloaded.

**What it showed**

- **The separation works as a whole.** State is found by a stated name, and several older ways of guessing [went in the same step](docs/slice.md#3-what-goes-in-the-same-step).
- **Identity alone is not enough.** It says whose a thing is, not how long it must last: a block that unchanged AROS keeps was lost. That was one of the failures we had named beforehand. [Joined with custody](docs/slice.md#7-identity-and-custody-together), the loss was gone, without a rule for a special case.
- **Two duties were in the wrong place, in our slice,** and m68k showed both. We took who *loads* a library from the task that sets it up; on m68k that is deliberately another one, as in AmigaOS. And we told the end of a program in a part of `dos` that m68k has in a form of its own. In both cases the classic behaviour stays: [the request now says in whose name it is made](docs/slice.md#85-class-d-who-loads), and [beginning and end are told in one place for every CPU](docs/slice.md#87-the-end-of-a-program-on-m68k-never-told).

**Where it ran**

| Environment | What it can say |
| --- | --- |
| x86_64, hosted, one CPU | the reference: directed tests and the test suite |
| m68k, emulated | the same answers in a short set of tests chosen for the design, but for one case |
| AArch64 and native PC, four virtual CPUs in QEMU | the same, *exploratory*. Nothing about memory order, speed or real hardware; on the PC several cases gave no result |

The one case is `vfork()` in a thread: on m68k and on the PC the thread may stop, on unchanged AROS as well. Its cause is not known.

**Viable is not qualified.** We asked whether the design demands something impossible, or gives a duty to somebody who can not fulfil it; so far, no such demand was found, and the duties we had placed wrongly could be placed anew. Whether some code is fit to be integrated is another question, and has not been asked yet. Open above all: which holders keep a library's memory after it has gone, blocks that pass from a `vfork()` child to its parent, and old native programs that would run with the wrong state unnoticed. [Results and limits](docs/slice.md#84-results).

## Roadmap

The [roadmap](docs/roadmap.md) separates viability from qualification. The [former one](docs/roadmap-2026-12-26.md) is kept as a record.

| | Stage | Goal |
| --- | --- | --- |
| **Viability** | **Slice 1**: identity, state, custody | *done: viable within its limits* |
| | **Slice 2**: two facts in one call | *[done](docs/slice-2.md)*: a library works for itself and for its client in one call. The separation held once each thing was asked for by itself; no obstacle on the other targets |
| | **Slice 3**: from one holder to another | [run](docs/slice-3.md), with [how a transfer is said](docs/transfer-and-loans.md): until when, and for whom, a resource is kept. [What the three say together](docs/three-slices.md); [rights before mechanisms](docs/rights-before-mechanisms.md) |
| | **Slice 4**: how things end | run: [the end of a program](docs/slice-4.md), of its threads and of what was lent to it; [the end of a library](docs/slice-4-libraries.md), with C++ and `abort()` |
| | **The problem that started it** | [#2100 on the four slices](docs/issue-2100-revisited.md): the reported loss of output is gone in our runs. *Drawing with GL and real hardware not shown* |
| | **Inherited defects** | done: [what was set aside as upstream's](docs/inherited-defects.md), seen with what is known now |
| | **Judgement** | *[decided](docs/contract-decisions.md#2026-12-29-a4-the-new-organization-is-the-direction):* the organization goes on as the direction; the implementation is not thereby approved. [Basis](docs/judgement.md) |
| **Evolution** | **Closing it** | *next, [planned](docs/closing-the-evolution.md):* keep every fact that the guarantees need, those of the earlier lines among them |
| **Consolidation** | contract and design, then implementation | in small steps, each taking out the compensation it replaces. *Nothing experimental is taken over unexamined; what is kept, revised or written anew follows from the judgement* |
| **Qualification** | x86_64, then m68k and AArch64; several CPUs; real software | whole suite, missing memory, long use, limits of cost, no regression of its own |
| **Upstream** | small, explained changes | each with the owner's explicit authorization |

Faults found on the way that do not depend on the architecture are [qualified as repairs of their own](docs/roadmap-2026-12-26.md#independent-repairs) ([patches](patches/README.md)).

## How we work

Neither upstream's code nor our own counts as proof of what is right. Expectations are derived from standards, documented interfaces and the needs of the system; predictions and refuting cases are written down before a run and stay there when they were wrong. Legitimate behaviour of AmigaOS and AROS is an invariant. [Principles](AGENTS.md#principle-of-investigation-and-development), [method](docs/architectural-tdd.md), [compatibility of behaviour](docs/behavioural-compatibility.md), [what each environment can show](docs/validation-environments.md).

## Where to read on

| You want | Begin with |
| --- | --- |
| the idea | [a coherent C library](docs/coherent-crt.md) |
| the evidence | [the slice](docs/slice.md), [the three lines compared](docs/convergence.md) |
| the history | [then and now](docs/possible-then-possible-now.md), [parallels in other systems](docs/parallels-by-question.md) |
| the decisions | [decisions on the contract](docs/contract-decisions.md) |
| what is qualified, open or refuted | [register](AI_context/register.md), [findings](AI_context/findings.md), [pending matters](docs/pending-matters.md) |
| to run the tests | [running the suite](docs/run-the-suite.md) |
| to resume the work | [current state](AI_context/current_state.md) |
| everything | [index of all documents](docs/README.md) |

## Upstream and licence

This repository holds evidence, decisions, tests and experimental patches; it is not a fork of AROS. Our first findings were published in [a comment on #2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976).

Original material is under the [MIT licence](LICENSE). Imported AROS material and patches derived from it keep their own licences and notices.
