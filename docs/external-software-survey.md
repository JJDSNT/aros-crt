# External software and the C runtime: a survey meant to contradict us

Date: 2026-12-25, at the project owner's request. By reading only; nothing was built or run. Marks as in the [architectural basis](architectural-basis.md): **D-src** read in source, **I** interpretation, **Q** open.

The hypothesis under test, from our [survey of AROS itself](crt-uses-and-guarantees.md#3-legitimate-behaviour-that-depends-on-sharing): *legitimate sharing of C runtime state stays within one run of a program.*

> **Later:** the workarounds seen here, with those in AROS's own tree, are examined in [what the workarounds say](workaround-patterns.md).

## Result

1. **No program was found that relies on C runtime state left by an earlier run.** This is an absence in a chosen sample, not a proof (section 5).
2. **The hypothesis as worded is too broad and is reworded.** Three things legitimately cross runs: state that a *library* owns, state of the *DOS process* that is inherited, and memory from *Exec*. What is not seen crossing is state that belongs to a *program*.
3. **A "run" is not what we had drawn.** We found one program spread over several processes, a program that moves to another process without telling anybody, and a library that runs a whole program inside one call.
4. **Developers met several of our faults independently** and worked around them, some by avoiding the CRT.
5. **New patterns** that our basis did not have: the client translates before it crosses the boundary, sharing by explicit permission, and a library as host of a run.

## 1. What was examined

**Selection.** 37 public repositories: 17 read in part, one examined by configuration and counts, 19 only searched ([list with commits](evidence/external-survey/sources.tsv)). They were chosen, not drawn at random, to cover kinds of consumer:

| Kind | Examples |
| --- | --- |
| Collections built with AROS, outside its main tree | contrib, ports |
| Shared libraries and MUI classes for several Amiga systems | AmiSSL, codesets, NList, TextEditor, filesysbox |
| Applications with processes of their own | YAM, SimpleMail, Directory Opus 5, MPlayer |
| Shells and programs that start programs | abc-shell, arospkg, BebboSSH, a launcher for Helix |
| Language runtimes | Rust (two ports), Python, MicroPython, Go |
| Handlers and services | ntfs-3g, exFAT, OpenZFS |
| Datatypes | 64 formats in one repository |

**What would count against the hypothesis** was fixed before the code was read: C runtime state used (a) by a later run, (b) by another program, or (c) by a library on behalf of several clients.

## 2. The hypothesis against the cases

| Sought | Found | Verdict |
| --- | --- | --- |
| (a) a later run uses state left behind | none. One program *avoids* it: arospkg no longer opens libraries to read their version, since a base left in the Shell reaches "programs the same Shell runs later" | no counterexample; one independent observation of the fault |
| (b) two programs share | yes, **outside the C runtime**: Unvanquished hands the address of a table to its child as an argument, and allocates it with `AllocVec()` | supports the hypothesis for C runtime state |
| (b) one program prepares the next | yes: abc-shell and a Helix launcher set local variables for the program they start; abc-shell leaves one on purpose for "any subsequent sh" | **crosses runs, legitimately**, through the DOS process |
| (b) two programs write to one output | yes: arospkg flushes before and after a child that shares its handle | crosses runs through the handle and its buffer |
| (c) a library serves many clients from one base | yes, common: BGUI gadgets, Scalos plugins, the 64 datatypes (60 contain calls to `malloc`), AmiSSL with one pool | **crosses runs, legitimately**: the owner is the library |

**Reworded (I):**

> State that belongs to a program is shared only within one run of it. A library's own state is shared by all its clients. State of the DOS process is inherited by what runs in it or is started from it.

- The first sentence is what remains of the hypothesis. It has survived one search.
- The second was already our invariant V8; the external cases show that it is common, not exceptional.
- The third needs care. `setenv()`, `chdir()` and output are C runtime functions **whose state lies in the DOS process**. For these the CRT is only an interface, and "clean at the start" would be wrong: a program must *see* what it inherits.

## 3. What a run is

| Case | What it shows |
| --- | --- |
| YAM, SimpleMail and most Amiga applications start workers with `CreateNewProc()`, not `pthread_create()` | the CRT is never told. The worker reaches the program's state only because the program's code holds the base in a variable |
| abc-shell runs a subshell in a new process and waits | one program, two processes, one C runtime |
| FileX (contrib) starts a process with its own code, sets `cli_Module` to nothing and returns to the Shell; the child closes what the parent opened | `RunCommand()` ends, the program goes on, and **nothing tells the system**. Different from `detach.c`, which the CRT knows. FileX links the C functions statically, so it does not itself show a CRT fault |
| ntfs-3g is started by DOS as a handler | a run without a command |
| `openzfs.library` calls `__posixc_nixmain()` inside a library function, on its opener's task | **a run inside a run**, on the same base |

The last case deserves detail (D-src, and its authors' test notes). The library had to supply by hand what normally only a program's startup does: the path mode, a place for the exit status, and the exit point, which it saves and restores around the call. To get fresh state it asks to be expunged after use. It accepts only the task that loaded it; its authors give as reason the "ownership of its C runtime and pthread state".

**Consequence (I).** A better definition than "what `RunCommand()` executes" is: *one execution of a program's main code between its startup and its end, in whatever processes it uses and whoever hosts it.* Processes, tasks and commands coincide with it often, not always.

> **Corrected later:** the documentation of `__posixc_nixmain()` says that it "must not be nested". The need shown by `openzfs.library` is real, its use is outside the contract ([principles](ownership-principles.md#3-four-kinds-of-behaviour)).

## 4. What else was found

### 4.1 Faults met by others

| Observation | Relation to our work | State in current source |
| --- | --- | --- |
| arospkg: opening `freetype2.library` leaves the Shell a posixc base with the output of the command that opened it | our R0 and R1, seen from outside | unchanged |
| Helix: a library held a **worker's** posixc base after the worker had ended; closing it wrote into freed memory | new: the same fault **within one run**. No boundary between runs would prevent it | the write was corrected (`aeecca86f6`, #2028); whether the hold remains was not examined |
| Unvanquished: `_exit()` went through a base that "is not always the one the program was started with" | matches our caller-loses-its-base | cause not established |
| Regina, 2014: functions registered at exit from a library never run | confirms our reading of 2026 | unchanged |
| BebboSSH: every program that opens posixc loses about 160 KB; the port avoids posixc | the bases that posixc opened for itself | closed since `5e23fd2970`, by source; not measured |
| jonx's Rust port, curl: errno of a thread is found in two places, or shared | ownership of errno | corrected by `956444232f` |
| OpenLoco: a second start in one boot froze the machine four times | resembles ours, but **cause unknown and never reproduced**. Not counted | Q |

These comments refer to different AROS versions. They show what developers met, not what is true today.

### 4.2 Patterns that our basis did not have

| Pattern | Where | What it shows |
| --- | --- | --- |
| **The client translates at the boundary** | AmiSSL turns a `FILE *` into a DOS handle in code linked to the client, for the three standard streams only. SDL2's entry for streams takes the operations from the client; no caller was found in its AROS port | two projects avoid touching the client's `FILE` inside the library. Neither is a general solution |
| **The client passes the place** | AmiSSL and `bsdsocket.library` are given a pointer to the client's errno | reaching the right state without any search |
| **Sharing by permission** | `bsdsocket.library` allows one base for several threads if the opener says so; Unvanquished and enet use it, and otherwise open one per thread | an Amiga interface in which the *owner declares* who may use its state |
| **The base is handed to a worker** | SDL and Regina set the current base in a task that they create | identity passed on by hand, through a private function |
| **A library with a process of its own** | clipboard server in several MUI classes, lock handler of filesysbox | code that belongs to no client and to no run |
| **A C runtime of one's own** | AmiSSL, FryingPan and one build of BebboSSH; `stdc.static` in filesysbox | the reasons differ: portability, or avoiding a fault |

### 4.3 Two kinds of `FILE`

lcms2 in contrib uses stdcio and offers functions that take the client's `FILE *` and close it. An ordinary program uses posixc, whose `FILE` holds a descriptor number where stdcio's holds a DOS handle (D-src). The two cannot work together, whatever the lifetimes are. We found no program in the sample that calls these functions.

### 4.4 Not only the CRT

SDL2 had one base per opener, but its state in common variables: a second client overwrote the first. Closing by the first client took libraries away from the others. Its correction of 2026-11 says that the library's glue code was "per-opener in the places it should have been per-library and the other way round". So the confusion of door, container and unit of holding also occurs in libraries that have nothing to do with C state. This supports our reading that it lies in how such bases are used, not in the CRT alone (I).

## 5. How far this carries

- **Not a random sample.** Repositories were found through GitHub searches and known names. Actively maintained, public, recent software is over-represented.
- **Not independent in every case.** Several authors take part in upstream's discussion or know its results.
- **Absent:** closed software; binaries without source; the AROS Archives and Aminet beyond what contrib holds; m68k programs; other hosts than GitHub; the Odyssey browser and AROS distributions; the project owner's own AROS software, left out on purpose.
- **Searched is not read.** Reliance on left-over state could be unintended and leave no trace in names or comments. Only a run could show that.
- **Therefore:** we may say that a deliberate reliance was looked for and not found. We may not say that none exists.
