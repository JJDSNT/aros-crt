# Architectural alternatives, described

Date: 2026-12-25, at the project owner's request. **Descriptions only**, written and committed before the [confrontation](alternatives-confrontation.md), by a [protocol](evidence/alternatives/protocol.md) fixed before both. No alternative is recommended here, and none is designed in detail. Conceptual work: nothing is built or run.

> **Later the same day:** these designs are bundles of answers to questions that can be answered separately ([the space by responsibility](responsibility-space.md)). They stay useful as corners, not as units of comparison.

## 1. The question that separates them

The present system finds the responsible for a piece of C state by circumstances: the task, its return address, and the base through which a call arrives. [Workarounds](workaround-patterns.md) and experiments show where this fails. The alternatives differ in what they put in its place:

> **What determines who is responsible?**

| | The responsible is determined by | Who notices the end |
| --- | --- | --- |
| **REF-0** present architecture, contract written down | circumstances, as today; users must arrange their software so that these are right | the last close |
| **REF-1** present architecture, minimal corrections | circumstances, corrected where they are known to mislead | the last close |
| **RUN** | **execution**: which program is running here | the system, where the program was started |
| **DECLARED** | **statement**: who says that it opens for whom | the one who made the statement |
| **OPENER** | **the module that opens** | the opener's close |
| **PROCESS** | **the process** | the end of the process |

Four designs were found that answer differently. They are not four finished proposals: each is the consequent form of one principle, so that its limits can be seen.

## 2. The references

### 2.1 REF-0: contract written down

| | |
| --- | --- |
| **Principle** | nothing changes in the code. What holds today is written down, with the duties that follow for authors |
| **Responsible** | the base; found by task, return address and opening |
| **Beginning** | when a base is created. A program *may* receive an existing one |
| **End, and who does the work** | the last close, in the process that closes |
| **Calls from libraries** | through the base that the library opened or found |
| **Tasks** | pthread workers are attached; for others the creator hands its base over |
| **When state arises** | at opening |
| **Existing binaries** | as today |
| **New in the system** | text: who stays loaded must not keep a base of a client; how to avoid it (no bases for the library's root, or a process of its own); what `Exit()` costs; what a next program may find |
| **Direction** | within it |
| **Most likely to break it** | a program that did nothing wrong and starts after somebody who did (QA-008) |

### 2.2 REF-1: minimal corrections

**The line drawn:** single faults are corrected; the base stays the container of state, and the last close stays its end. Whatever moves this line is a design, not a correction.

| | |
| --- | --- |
| **Principle** | as today, but a wrong finding is prevented where we know it |
| **Responsible** | as REF-0 |
| **Beginning** | a program never receives a base of an ended one, since what it finds through the task is put back when a command returns |
| **End, and who does the work** | as REF-0; a close changes only what belongs to it |
| **Calls from libraries** | as REF-0; more libraries keep no base of their own where they need none |
| **Tasks** | as REF-0, with corrected thread keys |
| **When state arises** | at opening |
| **Existing binaries** | all profit, except from corrections in the libraries that keep bases |
| **New in the system** | no new concept. The set: closed bases are not accepted as parents (upstream's #2904); a close undoes only its own binding; task storage is put back after `RunCommand()`; references are checked before use; new storage numbers start empty; [thread keys](pthread-keys.md); stream memory from the program's common pool |
| **Direction** | within it |
| **Most likely to break it** | a program whose files, locks or directory must be released while a library still holds its base (QA-004 to 006) |

## 3. The designs

### 3.1 RUN: the program that is running

| | |
| --- | --- |
| **Principle** | State belongs to the execution on whose behalf code runs. The system knows which one that is |
| **Responsible** | the run in which a task currently works. A library has an execution of its own from loading to unloading: while the system loads or unloads it, code works for the library and not for whoever caused it |
| **Beginning** | where a program is started: `RunCommand()` and the creation of a process for a program |
| **End, and who does the work** | the same place, when the program returns, also through `Exit()`. Whoever attached state to the run is told, in the process in which it ran |
| **Calls from libraries** | act for the calling run. For its own purposes a library has to change to its own execution |
| **Tasks** | belong to the run that creates them |
| **When state arises** | at first use within the run; what must show the start is noted at the start |
| **Existing binaries** | programs need nothing. Modules gain isolation; the change to their own execution needs new code |
| **New in the system** | the notion of a run outside the C libraries, usable by all who keep state for each program |
| **Direction** | keeps one base for each program and defines ownership and lifetime. **Goes beyond the C libraries**: whether AROS should have such a notion is open, and upstream's to decide (#1968 asks for something similar) |
| **Most likely to break it** | a program that goes on after its command has returned (QA-068, 069, 070) |

### 3.2 DECLARED: the one who says so

| | |
| --- | --- |
| **Principle** | State belongs to whom the opener names. Who says nothing opens for the program |
| **Responsible** | a record in the C library: a program, a library, or a named group of modules. A base is a door to one of them; several doors can lead to the same |
| **Beginning** | a program declares itself in its startup code, which exists. A library or group is declared by whoever opens for it |
| **End, and who does the work** | a program: with its declared end, whatever doors are still open. A library or group: with its last user. The C library does the work, in the process that declared the end |
| **Calls from libraries** | decided by the door through which they come: silent openings act for the program, declared ones for the library |
| **Tasks** | work for the one whose door they use; a task without any for its creator |
| **When state arises** | with the declaration, or at first use |
| **Existing binaries** | programs already make both statements. Modules are silent, so they act for the program |
| **New in the system** | nothing outside the C libraries. Inside: responsibles of several kinds, separate from bases; a way to name them |
| **Direction** | keeps one base for each program and defines ownership and lifetime. It follows the line of upstream's own steps in 2026 (memory pool, locale and errno separated from single bases) |
| **Most likely to break it** | a program that ends without saying so (QA-008), above all inside another one (QA-010) |

### 3.3 OPENER: the module that opens

| | |
| --- | --- |
| **Principle** | State belongs to whoever opened it. Nothing is found, everything is passed |
| **Responsible** | the module that opened the base |
| **Beginning** | each opening creates fresh state |
| **End, and who does the work** | the opener's close, in the opener's process |
| **Calls from libraries** | work on the library's own state. Contents of a client are reached only through what the client passes |
| **Tasks** | use the base that their creator gives them |
| **When state arises** | at opening |
| **Existing binaries** | programs need nothing. Libraries that today share a base with their client get one of their own, without being linked again |
| **New in the system** | no search. New forms of interfaces wherever contents have to cross |
| **Direction** | **in conflict.** This is the conversion to a base for each opener, which the owner decided not to pursue, in line with the maintainer. It is examined here as a means of knowledge: it is the only one of the designs that is in use in another line of AROS |
| **Most likely to break it** | a descriptor, which is only a number, passed to a library (QA-043) |

### 3.4 PROCESS: the process

| | |
| --- | --- |
| **Principle** | State belongs to a process, as directory, streams and local variables do in AmigaDOS |
| **Responsible** | the process |
| **Beginning** | each program starts in a process of its own. A library with state of its own has a process for it |
| **End, and who does the work** | the end of the process, in that process |
| **Calls from libraries** | run in the client's process, so for the client. For its own purposes the library asks its process |
| **Tasks** | a process is responsible for itself. Threads are processes too |
| **When state arises** | at first use in the process |
| **Existing binaries** | programs need nothing, but are started in another way |
| **New in the system** | a different way to start commands; a pattern for libraries, which exists (Inference, OpenAL) |
| **Direction** | **in conflict** with the project's rule to preserve native conventions: a command runs in its Shell's process. Its second half, a library's own process, is not in conflict |
| **Most likely to break it** | a command that is meant to change its Shell (QA-016) |

## 4. Earlier propositions: where they went

| Proposition | Now | Why |
| --- | --- | --- |
| [architecture](architecture.md) A, command-scoped identity | RUN | the same answer |
| B, explicit context owned by a resident library | part of RUN and DECLARED | both need it, in different form |
| C, owner process | half of PROCESS | |
| D, `norootrellibs` | REF-1 | a way to keep nothing |
| E, private runtime of an application | **left out** | outside the scope: replaces the C library instead of defining it. As extreme of OPENER it has that design's limits |
| [R1](r1-alternatives.md) A restoration, H corrections in genmodule | REF-1 | correct what is found, without a new concept |
| B slots for each run, C run identifier | RUN | two forms of one answer |
| D empty slots for each run | **left out** | a form of RUN that breaks inheritance without need |
| E a process for each command | PROCESS | |
| F better recognition | **left out** | improves a guess; no other answer to the question. Would belong to REF-1, but cannot be made reliable |
| G ownership only | the library's side of RUN, DECLARED and PROCESS | no design by itself |
| I a base for each opener | OPENER | |
| J detach at the program's end | DECLARED | its main idea in small |
| Functions apart from state; state at first use | **no alternatives** | answers *when* and *where* state is kept, not *whose* it is. Possible in all four |
| Each kind of state with an owner of its own (upstream's practice in 2026) | **not separate** | each kind still needs an answer to who ends it. A way of transition for RUN and DECLARED; with the last close as end it stays REF-1 |
| Client passes a context or operations (SDL2, AmiSSL) | OPENER | |

**Were four too many or too few?** RUN and DECLARED look alike from a distance, since both have a program as responsible. They differ in the two questions of the protocol: who determines it, and who notices the end. If the confrontation finds no consequence of that, they are one. A fifth answer was looked for (*the memory itself*, *the user*, *the code segment*) and led to nothing that could stand alone.

## 5. Limits

- All six descriptions come from one hand. The author proposed forms of RUN earlier.
- The designs are pure on purpose. A real solution would hardly be.
- What a design leaves open is marked as open in the confrontation, not filled in here.
