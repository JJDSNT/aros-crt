# AROS CRT

Research and qualification for the C runtime (CRT) of [AROS](https://github.com/aros-development-team/AROS): who owns the state of a C program or library, how long it lives, and what happens when one of them ends.

**Purpose: to turn the fragmented evolution of the CRT of AROS into a coherent architectural evolution** ([in full](docs/purpose.md)).

> **State, 2026-12-27.** The faults are reproduced, an architecture is chosen, and its prototypes work on one target. **There is no definitive implementation, and nothing here is ready for production.** The definitive code is not begun; the next step is its design. No code has been submitted upstream.

## The problem

A library of AROS can stay in memory after the program that loaded it has ended, and with it that program's C library base: its files, memory, `errno`, umask and streams. A later command in the same Shell can be given this old base. It then hangs, crashes, or writes to another program's files. This was seen independently in Inference, Mesa/OpenGL and FreeType ([root cause](docs/root-cause-analysis.md), [reproduced on current upstream](docs/r0-results.md)).

Behind it lies a missing rule: nothing in AROS states whose such state is, and when it ends.

**Goals**

- Correct this at its root, in AROS itself, and not in each program or library ([scope](docs/scope.md)).
- Improve the present C library, not replace it: AROS's conventions and public interfaces are preserved. Some libraries will have to be linked again.
- A C library that is more correct, more robust and, wherever possible, more efficient than today's ([decision](docs/contract-decisions.md#2026-12-27-efficiency-of-the-structure)).

## How we work

Neither upstream's code nor our own counts as proof of what is right ([principles](AGENTS.md#principle-of-investigation-and-development)).

1. **Expectations first.** What must happen is derived from standards, documented interfaces and needs of the system, and recorded in a [catalogue](docs/qualification/catalogue.md).
2. **Red.** An executed, valid test shows that a guarantee is broken. A wrong case shows that the test can fail.
3. **Predictions** are published before a run and are not changed afterwards, also when they were wrong.
4. **Green** means all guarantees that apply, not only the one that started the work.
5. **A cause counts as shown** only when an experiment that removes it removes the fault.
6. **Prototypes are evidence, not code to be promoted.**

The [method](docs/architectural-tdd.md) in full. The [test suite](docs/run-the-suite.md) covers the life of programs, threads and libraries; you can run it yourself. Its [limits](docs/suite-maturity.md) are documented.

## What the experiments showed

All on hosted x86_64 with one processor, unless stated. Many cases ran only a few times, so *rare failures may have been missed*.

| Subject | Result |
| --- | --- |
| **Today's system** | a later command gets an ended program's base; memory stays; a late close changes another program's base ([R0](docs/r0-results.md)) |
| **Restoring the task's storage slots** around each command | ends contamination between programs, but brings regressions and does not settle what a library owns. *No solution by itself* ([R1](docs/r1-results.md)) |
| **State by running program** (prototype R.1) | separates programs, but a library that serves several clients loses its own files and memory ([results](docs/prototype-r-results.md)) |
| **State by program and library** (prototype M.2) | against the base, 39 of 205 judged verdicts better, none worse ([results](docs/prototype-m2-results.md)). *The suite did not see two weaknesses that direct checks found; both were worked on afterwards* |
| **Unloading a library with open files** | possible without waiting while other tasks are held up, with all data kept ([experiment](docs/unloading-without-waiting.md)) |
| **Two real libraries**, no source changed | `egl.library`: a client's memory comes back, the shared display stays. `zstd.library` with threads: another client's object is destroyed on the base (3 of 3) and right on M (4 of 4). *zstd needed two corrections in `libpthread`; EGL ran without a driver* ([results](docs/real-libraries-2.md)) |

## The architecture: line M

**In one sentence:** a program's state belongs to its run, a library has files and memory of its own, and a block that a library allocates for a client stays valid while either still holds it.

Three lines were [worked out on paper](docs/proposals.md):

| Line | What is created belongs to | Outcome |
| --- | --- | --- |
| **R** | the program that is running | tried; by its definition a library cannot keep anything of its own |
| **M** | the run *and* the library | tried; **chosen** |
| **O** | the opening through which the call came | not built by us, a reference: [deadwood2's line](docs/qualification-3.md), which goes this way, keeps what upstream loses and loses what upstream keeps |

**Why M.** It is the only line tried here that keeps programs apart *and* lets a library keep state of its own, without changes to the source of programs and libraries. Conditions under which it would fall were written down beforehand; no experiment so far has refuted it. [What could still reshape it](docs/evaluation-m-uncertainties.md#2-what-can-still-compromise-m), above all several processors, is on record. The owner [confirmed it as the direction](docs/contract-decisions.md#2026-12-27-m-confirmed-as-the-direction) on 2026-12-27; the comparison is reopened only by new evidence.

**What that does not mean.** The direction is confirmed, not an implementation. The prototype's code will not be taken over: reading it found [faults that no test had shown](docs/smp-design.md#the-places).

## Roadmap

| Stage | | State |
| --- | --- | --- |
| **0, 1** | test suite and complementary round | done |
| **2** | three proposals on paper | done |
| **3** | prototypes R.1, M.1, M.2 | done |
| **4A, 4B** | ground, and open questions of the structure | 4B worked through and evaluated. Of 4A, the independent corrections and a new base are open |
| **4C** | **definitive implementation** on x86_64 | **not begun.** Its conditions are [evaluated and accepted](docs/evaluation-before-4c.md) |
| **5** | other targets, several processors, real programs | open; first observations only |
| **6** | upstream, in small separate changes | open; each step needs the owner's authorization |

**Next**

1. [Design of part 1](docs/design-part-1.md), *approved and being implemented* ([patches](patches/part-1)): who runs and whose is it, start and end of a program, and the interface between `dos`, `lddemon`, genmodule and the C libraries.
2. Design of part 2: memory.
3. Beside it, qualification of the independent corrections below.

Each design goes to the owner before its code. Later parts are files, threads, and loading with C++. Exact place to resume: [current state](AI_context/current_state.md#resume-here). Details: [roadmap](docs/roadmap.md).

## Independent corrections

Faults of the present system that do not depend on M. Each is qualified by itself. **None is accepted, adopted upstream or proposed there by us.**

| Correction | Cause | State of the correction | Missing |
| --- | --- | --- | --- |
| [`close()` and its neighbours](docs/qualification-6.md#the-repair-of-close): crash when a descriptor is closed while a thread copies it | shown | **qualified for x86_64 with one processor only**; part of our test base | other targets, several processors |
| [Storage slots](docs/slots-repair.md) that show the value of an earlier user | shown | **qualified for x86_64 with one processor only**; not part of our test base. *With it, another known crash (late flush) was seen more often* | other targets, several processors; the late flush settled before it goes upstream |
| [Thread keys](AI_context/issues/ISSUE-0006.md) that show old values; records never freed | shown | candidate, no known regression on x86_64 and emulated AArch64; [tested together with the next](docs/libpthread-in-libraries.md#results-1) | m68k inconclusive |
| [`libpthread` inside libraries](docs/libpthread-in-libraries.md): crash or hang of threads | shown | candidate; alone and with the keys as predicted, upstream's own tests pass | other targets, several processors, more libraries, one case without a repair (F58) |
| [Late flush](docs/slots-repair.md#f50-a-flush-that-is-right-must-stay) on the output of an ended program | shown | none of ours; upstream's open #2940 was tested | it stops the crash, not the reason for it |

Others are known and wait: end of a program with blocked threads, `exec()`, `rand()`, `pthread_sigmask()`, C++ in libraries ([list](docs/roadmap.md#independent-repairs)). Patches: [overview](patches/README.md).

## Limits, and requirements not met

**Being listed here does not mean being accepted.**

| Requirement | State |
| --- | --- |
| **M6:** a library in use costs at most 8 KB | **not met.** Prototype 35.5 and 29.1 KB, by form of library; the unchanged base 13.1 and 20.5 KB. The limit stays until ways to share the function tables are examined ([memory](docs/memory-within-limits.md)) |
| **M5:** no growth in a program that never opened the library | met in one form; 13 bytes a round in the other, as on the base. Cause unknown |
| **M4:** at most 5 KB held for each unloaded library that left something behind | met by the prototype, 2.0 KB. *Its way of allocating is not chosen:* effects on [speed and fragmentation](docs/pending-matters.md#p6-what-may-get-worse-without-pools) are to be measured |
| **QA-107:** a program ends although one of its threads computes and never waits | **not met on any system tested**, no solution known; mandatory ([contract](docs/task-life-contract.md)) |
| **Several processors** | [design on paper](docs/smp-design.md) only. Hosted SMP does not count as qualification |
| **m68k** | the prototype's core ran; [damaged memory of unknown origin](docs/a5-m68k.md), also on the unchanged system |
| **Processes that are not threads** | the new rule was tried; that it removes the known crash is [not shown](docs/processes-without-a-cli.md) |
| **C++ in libraries; real programs; long use** | not run on the prototype |

When each is taken up again, and what has to be shown: [pending matters](docs/pending-matters.md). All known defects: [findings](AI_context/findings.md).

## Documents by subject

| Subject | Begin with |
| --- | --- |
| Where things stand | [current state](AI_context/current_state.md), [register by maturity](AI_context/register.md), [decisions](docs/contract-decisions.md) |
| The problem | [root cause](docs/root-cause-analysis.md), [upstream audit](docs/upstream-audit.md), [contracts by layer](docs/crt-contracts.md) |
| Foundation | [architectural basis](docs/architectural-basis.md), [whose is each kind of state](docs/state-ownership.md), [what workarounds say](docs/workaround-patterns.md) |
| Method and tests | [method](docs/architectural-tdd.md), [running the suite](docs/run-the-suite.md), [versions of suite and bases](docs/suite-versions.md) |
| Line M | [proposals](docs/proposals.md), [M.2 results](docs/prototype-m2-results.md), [evaluation of 4B](docs/evaluation-4b.md), [what was uncertain](docs/evaluation-m-uncertainties.md) |
| Definitive implementation | [evaluation](docs/evaluation-before-4c.md), [several processors](docs/smp-design.md), [efficiency](docs/structural-efficiency.md), [life of tasks](docs/task-life-contract.md) |
| Everything else | **[index of all documents](docs/README.md)** |

## Upstream and licence

This repository holds evidence, decisions, tests and candidate patches; it is not a fork of AROS. Our findings were published in [a comment on #2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976). Any further step towards upstream needs the project owner's explicit authorization.

Original material is under the [MIT licence](LICENSE). Imported AROS material and patches derived from it keep their own licences and notices.
