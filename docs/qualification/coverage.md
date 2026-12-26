# Coverage by architectural responsibility

**Generated** by `coverage.py` from `coverage.tsv` and `responsibilities.tsv`; edit those. Reading and conclusions: [coverage review](../coverage-review.md).

| Coverage | Meaning |
| --- | --- |
| **test** | an executable test with both controls judges what the scenario asks, on the present base. *Not:* that it passes |
| **part** | such a test judges a part; the rest is named |
| **evidence** | reproducible evidence exists (our experiments, upstream tests that we ran), but it looks inside, is from an older base, or has no wrong case |
| **none** | nothing that was run; at most a prediction from the source |
| **open** | no judgement is possible or owed: open, trial, quality, withdrawn |

| Gap | When it has to be closed |
| --- | --- |
| **before** | without it a comparison of alternatives would be blind at a point where they differ, or where a correction is known to move a defect |
| **during** | each candidate needs it, but it does not help to choose between lines |
| **before acceptance** | belongs to the qualification of a finished solution |
| **independent** | the fault or gap can be treated under any architecture |
| **decision** | waits for a decision on the contract, not for a test |

## Overview

| Responsibility | Scenarios | mandatory | test | part | evidence | none | open | gaps to close *before* |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| [**A** Start of a run](#a-start-of-a-run) | 8 | 7 | 3 | 1 | 2 | 2 |  | 008, 009 |
| [**B** End of a run](#b-end-of-a-run) | 9 | 5 | 2 | 1 |  | 4 | 2 | 004, 005, 006 |
| [**C** Runs inside runs, and handing on](#c-runs-inside-runs-and-handing-on) | 13 | 11 | 5 | 3 |  | 3 | 2 |  |
| [**D** Identity of runs, tasks and threads](#d-identity-of-runs-tasks-and-threads) | 9 | 4 |  | 1 | 1 | 3 | 4 | 069, 074, 102 |
| [**E** What the threads of a program share](#e-what-the-threads-of-a-program-share) | 9 | 7 |  |  | 2 | 5 | 2 | 026, 028, 029, 030, 031, 041 |
| [**F** What belongs to one thread](#f-what-belongs-to-one-thread) | 6 | 4 | 1 |  | 2 | 1 | 2 | 037, 038 |
| [**G** A library and its client](#g-a-library-and-its-client) | 12 | 2 | 3 |  | 1 | 3 | 5 | 046 |
| [**H** A library's own state, and resident services](#h-a-librarys-own-state-and-resident-services) | 13 | 3 | 2 |  | 4 | 3 | 4 | 053 |
| [**I** Loading, unloading, reused references](#i-loading-unloading-reused-references) | 9 | 7 | 2 |  | 4 | 3 |  | 011, 013, 060, 087 |
| [**J** Simultaneous use](#j-simultaneous-use) | 5 | 4 | 1 |  | 3 | 1 |  |  |
| [**K** Callbacks and borrowed context](#k-callbacks-and-borrowed-context) | 2 | 0 |  | 1 |  | 1 |  | 101 |
| [**L** Interface and existing software](#l-interface-and-existing-software) | 5 | 2 |  |  | 1 | 3 | 1 | 090 |
| [**M** Cost and workarounds](#m-cost-and-workarounds) | 6 | 0 |  |  | 1 | 1 | 4 |  |
| **All** | 106 | 56 | 19 | 7 | 21 | 33 | 26 | 24 |
| *mandatory or conditional only* | | 56 | 17 | 5 | 15 | 19 | 0 | 19 |

## A. Start of a run

Does every run begin with the state that C, POSIX and AROS prescribe, whatever ran before and however it is started?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-001](catalogue.md#qa-001) A program after one whose library stayed loaded writes to its own output | mandatory | test | T01, T01c |  | T01b sporadic crash: inconclusive |
| [QA-002](catalogue.md#qa-002) A program after one whose library stayed loaded has the default umask and its own user ids | mandatory | test | T02 |  | user ids not judged |
| [QA-003](catalogue.md#qa-003) A program after one whose library stayed loaded has the start state that C prescribes | mandatory | test | T19, T10 |  | strtok() has nothing to expect. Found beside it: rand() has a wrong start in every program, independent |
| [QA-008](catalogue.md#qa-008) A program after one that left through Exit() | mandatory | evidence | R1 `exitonly`, `exit`; T16 measures the loss | before | the next program's state after `Exit()` was seen only by looking inside. Way of ending on which lines that act at the program's own end differ from lines that act in dos.library: T25 |
| [QA-009](catalogue.md#qa-009) A program after one that opened a CRT library and never closed it | mandatory | evidence | R1 `unclosed` | before | as QA-008: T25 |
| [QA-075](catalogue.md#qa-075) Start from Workbench, from startup scripts and with Run | mandatory | part | S0, all tests start from a script or with Run; upstream `runcommandredir` | during | Workbench start not tested |
| [QA-078](catalogue.md#qa-078) C functions in the earliest code of a program | mandatory | none |  | during | code before the program's start code: decisive for a line that announces a run there. A condition for each prototype, not for the comparison of the present systems |
| [QA-072](catalogue.md#qa-072) A handler or service without a command | proposed | none |  | decision | assumption; service without a command |

## B. End of a run

Is everything settled that the run held: output, files, locks, directory, memory? In time, and in every way of ending?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-004](catalogue.md#qa-004) The Shell is back in its directory after a program, also if a library stayed | mandatory | none | predicted | before | effects outside, when a library holds the base: T25 |
| [QA-005](catalogue.md#qa-005) File locks end with the program, also if a library stayed | mandatory | none | predicted | before | as QA-004: T25 |
| [QA-006](catalogue.md#qa-006) Files are closed and data written when the program ends, also if a library stayed | mandatory | part | T01, T04 see output, not completeness of a file left open | before | as QA-004: T25 |
| [QA-007](catalogue.md#qa-007) Memory not freed by a program comes back | mandatory | test | T03, T15, T16 |  | memory allocated by a library: E3, open |
| [QA-036](catalogue.md#qa-036) A program ends while its threads wait | mandatory | test | T05 | independent | libpthread and wait conditions |
| [QA-077](catalogue.md#qa-077) Output that was not yet written at a program's end | unresolved | open |  | decision | AQ-03 |
| [QA-084](catalogue.md#qa-084) Settings of a borrowed console go back | proposed | none | upstream `termios_tty`, by reading | during | console settings |
| [QA-103](catalogue.md#qa-103) Destructors of a program can still use the C library | preserve | none |  | during | destructors after main(); order of ends in a prototype |
| [QA-035](catalogue.md#qa-035) exit() in a pthread and in a plain process | unresolved | open |  | decision | exit() in a worker |

## C. Runs inside runs, and handing on

Does the outer run find its state again? Does exactly that pass to the inner one which should?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-010](catalogue.md#qa-010) A program finds its own state after a program that it ran | mandatory | test | T10 |  | one level, RunCommand() only; deeper nesting goes to QA-074 |
| [QA-015](catalogue.md#qa-015) A program gets its Shell's directory, variables and redirections | mandatory | part | T12, T09 directory and variable | during | redirection by upstream's tests |
| [QA-016](catalogue.md#qa-016) Programs that change the Shell on purpose still do | mandatory | test | T12 |  |  |
| [QA-017](catalogue.md#qa-017) Changes to variables by a Unix-style program do not reach the Shell | mandatory | none |  | during | variables of `nix=yes` programs |
| [QA-018](catalogue.md#qa-018) Changes to variables by other programs | unresolved | open |  | decision | AQ-01 |
| [QA-019](catalogue.md#qa-019) exec() hands on what POSIX names | mandatory | test | T09 | independent | the two failures lie in exec() itself; ids not judged |
| [QA-020](catalogue.md#qa-020) exec() does not hand on the rest | mandatory | part | T09 |  | memory of the old image open (E3) |
| [QA-021](catalogue.md#qa-021) Parent and child after vfork() share files as copies | mandatory | test | T14, T09 |  |  |
| [QA-022](catalogue.md#qa-022) A vfork() child that only calls _exit() | mandatory | test | T14 |  |  |
| [QA-023](catalogue.md#qa-023) Pipe closed by the parent after vfork() and exec() | mandatory | part | T09 c, d: the end of data arrives |  | result of close() not judged |
| [QA-024](catalogue.md#qa-024) What a vfork() child may change before exec() | unresolved | open | R0 `heir vfork` | decision | AQ-21 |
| [QA-076](catalogue.md#qa-076) system(), Execute() and popen() from a C program | mandatory | none | upstream `system`, `systemtags`, by reading | during | goes with the upstream baseline (B1) |
| [QA-086](catalogue.md#qa-086) A child outlives its parent | mandatory | none | upstream `waitpid`, by reading | during | as QA-076 |

## D. Identity of runs, tasks and threads

Are two runs in one task, and two tasks of one run, told apart correctly?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-014](catalogue.md#qa-014) A task that outlives its command does not reach the next command's state | unresolved | open | slots `closed` | decision | a task that outlives its command. Reported in T24 |
| [QA-034](catalogue.md#qa-034) A process created with CreateNewProc() works for the program | preserve | part | upstream `errno_task` ran | during | plain processes as threads: assumption, AQ-12 |
| [QA-040](catalogue.md#qa-040) pthread_self() differs between any two living tasks | mandatory | evidence | upstream `pthreadselftest` ran on three targets |  | adequate and repeatable; belongs to the baseline B1. Between two pthread libraries: not promised |
| [QA-069](catalogue.md#qa-069) A program detaches from the Shell | mandatory | none |  | before | a program that detaches leaves its process, its Shell and its caller's view of "the end". Every line has to say what the run is then; nothing was ever run: T24 |
| [QA-070](catalogue.md#qa-070) A program goes on in its own process without telling anybody | unresolved | open |  | decision | AQ-10 |
| [QA-071](catalogue.md#qa-071) A library runs the main code of a program | unresolved | open |  | decision | AQ-11 |
| [QA-073](catalogue.md#qa-073) Several sessions of one program at once | unresolved | open |  | decision | sessions |
| [QA-074](catalogue.md#qa-074) The same program runs several times at once | mandatory | none | T10 has one nested level | before | same code several times: parallel, two levels, shared code. Tells identity by task, process, code and return address apart: T23 |
| [QA-102](catalogue.md#qa-102) Existing programs that write into their base run side by side | mandatory | none |  | before | two programs with their own bases side by side and nested; same situation as QA-074, so T23 covers it. *Existing binaries* stay before acceptance |

## E. What the threads of a program share

Is state that a standard gives to the program reached by all its threads, however it was linked?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-026](catalogue.md#qa-026) Workers share the program's descriptors | mandatory | evidence | upstream `fd_concurrent` ran | before | the file outlives the thread that opened it: T20 |
| [QA-027](catalogue.md#qa-027) Memory passes between threads in both directions | mandatory | evidence | upstream `mempool` ran; T13 w |  | adequate; baseline B1 |
| [QA-028](catalogue.md#qa-028) A stream opened by a worker survives the worker | mandatory | none | predicted: fails with `relbases.o` | before | the opposite error to T11: too much separation. Without it a line that gives everything to the thread or the opening looks right: T20 |
| [QA-029](catalogue.md#qa-029) umask() of the program holds for its workers | mandatory | none | predicted: fails with `relbases.o` | before | T20 |
| [QA-030](catalogue.md#qa-030) An exit function registered by a worker runs at the program's end | mandatory | none | predicted: fails with `relbases.o` | before | T20 |
| [QA-031](catalogue.md#qa-031) Locale, random sequence and signal handlers are common to the program's threads | mandatory | none | predicted: fails with `relbases.o` | before | T20 |
| [QA-032](catalogue.md#qa-032) chdir() in one thread or process of a program | unresolved | open |  | decision | AQ-02 |
| [QA-033](catalogue.md#qa-033) setenv() in one thread or process of a program | unresolved | open |  | decision | AQ-02 |
| [QA-041](catalogue.md#qa-041) How a program was linked does not decide what its threads share | conditional | none |  | before | both forms of linking in T20 |

## F. What belongs to one thread

errno, thread-specific values, signal mask; how they begin, stay apart, and go

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-025](catalogue.md#qa-025) Every thread and task has its own errno | mandatory | test | T11, T17 |  | plain tasks by upstream's `errno_task` |
| [QA-037](catalogue.md#qa-037) A worker leaves nothing behind | mandatory | evidence | keys `leak`, `end`, `remove`, `process`; T15 | before | loss for each ended thread or task. R1 turned contamination into such a loss, so it is the known way in which a defect moves: T21 |
| [QA-038](catalogue.md#qa-038) A new thread key reads NULL everywhere | mandatory | evidence | keys `basic`, `threads`, `reload` | before | a new key shows old values. The fault is libpthread's own, a repair is independent; the test guards every line that stores something for each task: T22 |
| [QA-039](catalogue.md#qa-039) Key destructors for tasks that pthread did not create | unresolved | open | keys `foreign` | decision | destructors for foreign tasks |
| [QA-062](catalogue.md#qa-062) C functions from a task without a client | unresolved | open | upstream `errno_task` | decision | AQ-19 |
| [QA-100](catalogue.md#qa-100) Each thread has its own signal mask | mandatory | none | source: `pthread_sigmask()` returns ENOSYS | independent | not implemented; signal masks have no effect to separate yet. A test would only repeat that |

## G. A library and its client

Does what the client presents, and what it gets back, belong to the right client?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-042](catalogue.md#qa-042) A library uses the FILE of its caller | preserve | none |  | decision | a FILE of the caller: assumption, no such library found |
| [QA-043](catalogue.md#qa-043) A library uses the descriptor of its caller | mandatory | test | T08, T10 b |  | call from a pthread not tested: goes into T20 |
| [QA-044](catalogue.md#qa-044) Memory passes between a program and a library | preserve | test | T13 reports | decision | reported; crash with one base from another process. Raising it to mandatory is proposed; AQ-07 |
| [QA-045](catalogue.md#qa-045) The caller reads errno after a library call | mandatory | test | T17 |  |  |
| [QA-046](catalogue.md#qa-046) Two programs use one library at the same time | proposed | none | T08 b, T17 b overlap in time, not in one call | before | two clients of one library, with different state, taking turns: shows whether "for whom" is found by task, by opening or by module. Reported, as it is an assumption: T23 |
| [QA-047](catalogue.md#qa-047) A library loaded by one program serves a later one | proposed | evidence | R0 `hold`, T07, T08 d |  | T08 d and T07 c judge its essence |
| [QA-048](catalogue.md#qa-048) A message that a library writes to stderr | unresolved | open |  | decision | AQ-08 |
| [QA-049](catalogue.md#qa-049) A library opens a name given by its caller | unresolved | open |  | decision | AQ-18 |
| [QA-050](catalogue.md#qa-050) A task that a library starts on behalf of a client | proposed | none |  | decision | assumption; a task of a library for a client |
| [QA-052](catalogue.md#qa-052) Pointers returned by the C library, such as from getenv(), getpwnam(), asctime() | unresolved | open | openal `ctxprobe` | decision |  |
| [QA-097](catalogue.md#qa-097) The two forms of FILE | unresolved | open |  | decision | AQ-17 |
| [QA-098](catalogue.md#qa-098) Variables of the link library | unresolved | open |  | decision | AQ-20 |

## H. A library's own state, and resident services

Does it survive its clients, and stay apart from them?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-105](catalogue.md#qa-105) A library's own file stays usable while it is valid | mandatory | test | T07 a |  |  |
| [QA-053](catalogue.md#qa-053) A library's own memory outlives its clients | proposed | none |  | before | memory of a library after its client. The three lines (by run, by run and module, by opening) promise different things exactly here. Reported, as E4 is open: T27 |
| [QA-054](catalogue.md#qa-054) A library's own files and streams outlive its clients | unresolved | test | T07 b, c | decision | judged for isolation only |
| [QA-055](catalogue.md#qa-055) What a library creates for itself does not depend on who loaded it | proposed | evidence | openal F2 | decision | assumption; E5 |
| [QA-056](catalogue.md#qa-056) A library's own threads go on after its clients | proposed | none | keys `mix` | during | own threads of a library |
| [QA-057](catalogue.md#qa-057) Exit functions that a library registers for itself | unresolved | open | openal | decision | AQ-04; C++ front |
| [QA-058](catalogue.md#qa-058) Static C++ objects of a library | proposed | evidence | openal | independent | C++ front (ISSUE-0005) |
| [QA-059](catalogue.md#qa-059) C++ exceptions inside a library | conditional | evidence | openal | independent | C++ front |
| [QA-061](catalogue.md#qa-061) A library that needs no state prolongs nobody's | mandatory | evidence | R0 `growth`; T03b with freetype2 |  | T03b shows the consequence: the first program's memory stays |
| [QA-063](catalogue.md#qa-063) exit() or abort() is reached inside a library | unresolved | open |  | decision | AQ-05 |
| [QA-066](catalogue.md#qa-066) Memory passes between modules that different programs loaded | unresolved | open |  | decision | AQ-09 |
| [QA-067](catalogue.md#qa-067) The end of a group of modules | unresolved | open |  | decision | AQ-09 |
| [QA-068](catalogue.md#qa-068) A driver stays after the program that started it | preserve | none |  | decision | a driver that stays: assumption, against QA-009 (AQ-06) |

## I. Loading, unloading, reused references

Can nothing be reached through a reference whose object is gone or whose number was given out again?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-011](catalogue.md#qa-011) Unloading a library during another program does not disturb that program | mandatory | evidence | R0 `late-close`, R1 `latenested`, `orphan` | before | an unloading while *another* program runs. Seen only through addresses; the known place where a late close changes a foreign binding: T26 |
| [QA-012](catalogue.md#qa-012) Unloading does not touch files opened by others | mandatory | test | T04 |  |  |
| [QA-013](catalogue.md#qa-013) Unloading does not change the directory or handles of the process that causes it | proposed | none | predicted | before | directory of the process that causes an unloading: reported in T26, the same situation |
| [QA-051](catalogue.md#qa-051) Libraries that use each other in one program | mandatory | none | upstream `usereltest`, by reading | during | libraries that use each other |
| [QA-060](catalogue.md#qa-060) A library loaded again starts afresh | proposed | evidence | keys `unload`, `reload` | before | with QA-038: T22 |
| [QA-064](catalogue.md#qa-064) Opening a library fails half way | mandatory | none |  | before acceptance | failures at each step of opening |
| [QA-065](catalogue.md#qa-065) Libraries that hold each other are released | mandatory | evidence | upstream `usergroup_release`, counts opens | during | both can be unloaded |
| [QA-087](catalogue.md#qa-087) A library never sees values that another module left | mandatory | evidence | slots `cross`, `victim`, `pthread` | before | a slot number is given out again and shows a foreign value; crash demonstrated. Any line that uses slots inherits it: T22 |
| [QA-106](catalogue.md#qa-106) Supported operations of the C library do not change memory of others | mandatory | test | T18 |  | errno only; other kinds of state in T26 |

## J. Simultaneous use

Do the guarantees hold when several act at once?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-079](catalogue.md#qa-079) First uses at the same moment | mandatory | evidence | keys `first`; dos-handler-start | during | several tasks open at once. On one CPU rarely decisive; needed for every prototype with common tables, first test on SMP |
| [QA-080](catalogue.md#qa-080) Unloading while others open | mandatory | none |  | during | unloading while others open: as QA-079 |
| [QA-081](catalogue.md#qa-081) Descriptors under simultaneous use | mandatory | test | T06 | independent | the fault lies in the order of steps in close(). Sockets and vfork() at once: not covered |
| [QA-082](catalogue.md#qa-082) Memory functions under simultaneous use | mandatory | evidence | upstream `mempool`; keys `mix` | during |  |
| [QA-085](catalogue.md#qa-085) A task is removed from outside | proposed | evidence | keys `remove` | during | assumption |

## K. Callbacks and borrowed context

Is the context of the caller put back, and nothing of it taken?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-083](catalogue.md#qa-083) C functions do not take the caller's signals, messages or IoErr() | proposed | part | upstream `runcommandioerr`, by reading | during | assumption |
| [QA-101](catalogue.md#qa-101) A callback that uses another library does not disturb the function that called it | proposed | none | predicted | before | a callback that enters another library while the C library is at work. A line that switches context at each call must put it back here: reported in T27 |

## L. Interface and existing software

Does everything that exists go on working?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-088](catalogue.md#qa-088) Programs built before the change | preserve | none |  | before acceptance | a list of real programs has to be chosen first |
| [QA-089](catalogue.md#qa-089) Public structures, vectors and calling conventions | mandatory | none |  | before acceptance | the snapshot of the present interface is taken now (B1), compared later |
| [QA-090](catalogue.md#qa-090) Existing upstream suites | mandatory | evidence | parts of upstream's tests ran | before | baseline B1: without results *before*, no later failure can be attributed |
| [QA-091](catalogue.md#qa-091) Results do not depend on byte order, word size or number of CPUs | withdrawn | open |  |  | withdrawn: a variant, see roadmap |
| [QA-093](catalogue.md#qa-093) Libraries without norootrellibs | trial | none |  | before acceptance | trial |

## M. Cost and workarounds

What does it cost, and which workarounds become superfluous?

| Scenario | Class | Coverage | By | Gap | What is missing, and why it is placed there |
| --- | --- | --- | --- | --- | --- |
| [QA-099](catalogue.md#qa-099) Time and memory in ordinary use | quality | open | keys `cost` | during | measure from the first prototype on |
| [QA-104](catalogue.md#qa-104) Interruption of others, growth and scaling | quality | open |  | before acceptance |  |
| [QA-092](catalogue.md#qa-092) Mesa and its drivers without their substitutes | trial | open |  | before acceptance | trial, Mesa |
| [QA-094](catalogue.md#qa-094) Inference and OpenAL without their own process | trial | evidence | inference-0029, openal | before acceptance | trial |
| [QA-095](catalogue.md#qa-095) Threads of SDL and Regina without handing bases over | trial | none |  | before acceptance | trial |
| [QA-096](catalogue.md#qa-096) Servers and tools that isolate themselves | trial | open |  | before acceptance | trial |
