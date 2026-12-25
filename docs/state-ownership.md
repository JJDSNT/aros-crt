# Whose is each kind of state, and how is it reached?

Date: 2026-12-25. Works out question 2 of the [architectural basis](architectural-basis.md#5-determining-questions), with evidence from AROS (`5e0716c030`) and from [external software](external-software-survey.md). By reading; marks as there. It says what is, and what the texts require. It proposes no mechanism.

> **See also** the [principles](ownership-principles.md): owner, creator, beneficiary, context and end can all differ; an open file is an owner too.

> **Revised later the same day** after [what the workarounds say](workaround-patterns.md): the exit point of a library is open too, a group of modules can own state, and a library's memory does *not* work across modules.

## Result

1. **For 15 of 22 kinds a text settles the owner. For seven it does not,** or the texts disagree: environment, current directory, unwritten output, exit functions and exit point of libraries, path mode, and the variables of the link library.
2. **There are six ways to reach state, and one call can use several.** So "the caller's context" is not one thing.
3. **The end is the weakest point.** Most kinds that belong to a program end with a base, not with the program.
4. **Environment and current directory are the hard cases.** POSIX gives them to the program, AROS to each DOS process, and there is software that uses the AROS behaviour.
5. **"For whom is the CRT?" need not wait for upstream.** It holds three questions, and two can be answered from evidence (section 4).

## 1. The kinds of state

"Program" means one run as defined in the [survey](external-software-survey.md#3-what-a-run-is). "Base" is the CRT library's base.

| | State | Owner, by which text | Kept in | Ends with | Agree? |
| --- | --- | --- | --- | --- | --- |
| 1 | `malloc` memory | program (C) | pool shared by the program's bases | last of these bases | owner yes, **end no** |
| 2 | errno | thread (C11, POSIX) | thread's slot | thread or its first base | yes |
| 3 | global locale | program (C) | with 1 | with 1 | owner yes, **end no** |
| 4 | locale of a thread | thread (POSIX) | thread's slot | thread's base | yes |
| 5 | descriptors | program (POSIX) | creator's base; workers point to it | last close of that base | owner yes, **end no** |
| 6 | file locks | the open file (`flock()` text) | record of the open file | last descriptor closed | owner yes, end as 5 |
| 7 | streams | program (C) | list and memory of **one base** | last close | **no** |
| 8 | output not yet written | **open** | buffer of the DOS handle, common to all who use it | a flush | open |
| 9 | stdin, stdout, stderr | program (C) | base, set when it is created | last close | **no**: a retained base keeps the old ones |
| 10 | umask, user ids | program (POSIX) | base; a worker's base has its own | last close | **no** |
| 11 | current directory | **conflict**: program (POSIX), DOS process (AROS) | DOS process; the base remembers the original | last close restores it | open |
| 12 | environment | **conflict**, as 11 | variables of the DOS process, copied to new processes | program's end only with `nix=yes` | open |
| 13 | results of `getenv()` | valid until the variable changes (C, POSIX) | list in a base | last close | **no** if clients share the base ([F4](openal-findings.md#f4-caller-relative-and-owner-relative-state-in-one-call)) |
| 14 | signal handlers | program (C) | stdc base; a library's own base has its own table | last close | **no** across a library's own base |
| 15 | signal mask | thread (POSIX) | posixc base | last close | partly |
| 16 | exit functions | program (C); for a library **open** | stdc base | program's end code; in a library's own base **never** | open for libraries |
| 17 | exit point and status | program; for a library **open** | stdc base | program's end code | yes for programs; undefined for libraries; a hosted run must restore them itself |
| 18 | `rand()`, `random()`, `strtok()`, start of `clock()` | program (C) | base | last close | yes; a library with a base of its own does not disturb its client |
| 19 | results in fixed storage (`asctime()`, `localeconv()`, `strerror()`, `getpwnam()`) | valid until the next such call (C) | base | last close | yes, if the base lives long enough |
| 20 | path mode (`/RAM/x` or `RAM:x`) | **open**, AROS only | posixc base | last close | open |
| 21 | `tzname`, `timezone`, `optarg` and others of the link library | program (POSIX); per module in AROS: **open** | variable in each module that links it | module unloaded | open |
| 22 | character tables, loaded locales and charsets | the CRT library | library | expunge | yes |

All D-src for the last three columns.

- Beside the subject: C says that a program without `srand()` gets the sequence of `srand(1)`; AROS starts from the time. Independent of ownership, noted only.
- The documentation of 18 functions, among them `open()`, `setenv()` and `exit()`, still says that they "must not be used in a shared library". Libraries in AROS and outside do use them.

> **Restricted later the same day** ([design of the suite](qualification-suite.md#4-what-the-design-showed-about-the-foundation)): the owner in row 1 is settled for a program's own calls, not for calls that a library makes. The text on `malloc()` names "the application" and makes no exception for libraries. And in programs linked with `relbases.o` each thread has a base of its own, so rows 3, 7, 10, 16 and 18 can also end or split with a *thread*. No such program is known to us.

## 2. How state is reached

| Way | Kinds | Finds the right owner when |
| --- | --- | --- |
| **the calling task** | errno, thread's locale | always, for state of a thread |
| **the base named in the caller's code** | most kinds | the base belongs to the run that is calling |
| **a pointer to the owner** | descriptors, memory | the owner still exists |
| **the calling DOS process** | directory, environment | the program has only one process |
| **a copy in the module** | link library variables | nobody else needs to see it |
| **an open handle** | unwritten output, file position | always; everyone who has it shares it |

Outside AROS four more are in use: a pointer given by the client, operations given by the client, a base handed to a worker, and permission given by the owner ([4.2](external-software-survey.md#42-patterns-that-our-basis-did-not-have)).

**One call, several owners.** A worker started by `CreateNewProc()` that calls through the program's base uses the program's streams, its own errno, and its own directory and environment. For errno and streams this is right. For the directory and the environment it differs from POSIX.

## 3. The open kinds

| Kind | What speaks for each side | Settled by |
| --- | --- | --- |
| **Environment** | *Program:* POSIX; `nix=yes` undoes changes at the end. *DOS process:* `setenv()` without it changes the Shell; abc-shell and the Rust tool Radicle use variables per process on purpose; launchers prepare the next program that way | a decision. **Inheritance downwards** is wanted by all evidence; whether a change may go **up** to the Shell is the open part |
| **Current directory** | *Program:* POSIX, and `chdir()` is said to be undone at the program's exit. *DOS process:* `CurrentDir()` and all file access work per process | partly by text: the end is promised. Between workers: a decision |
| **Unwritten output** | lies in the handle, so whoever flushes writes it, also for others | follows if one asks who may *act* on a borrowed handle, rather than who owns the bytes |
| **Exit functions of a library** | C knows only programs. In shared objects elsewhere they run when the object is unloaded. AROS: never, unless the library does it itself | a decision; C++ destructors depend on it |
| **Path mode** | a library follows its client only because they share a base | whether this was intended (Q) |
| **Link library variables** | POSIX knows one per program. Here a library that sets the time zone does not change the program's variables | little evidence of need; no case found |
| **Exit point in a library** | `abort()` is documented as unusable there. Mesa ends the calling task, today's source raises a fatal alert | a decision ([evidence](workaround-patterns.md#24-a-librarys-end-is-invented)) |

**None of the seven is needed to settle the others.** The 15 settled kinds can be worked on without them. That is the main practical result (I).

## 4. For whom is the CRT?

We had written that only upstream can answer. **That is withdrawn.** The question contains three:

| Question | Answered by | Answer so far |
| --- | --- | --- |
| **Who uses it?** | evidence | table below |
| **What does each need, and which guarantee follows from its own rules?** | C, POSIX, AmigaDOS and analysis | table below |
| **What does AROS promise to maintain?** | upstream | open. Not to be anticipated, and not needed for the first two |

| Consumer | Uses it today? | Needs from the CRT | Served today? |
| --- | --- | --- | --- |
| **A program** | yes | state clean at the start, ended at the end; sees what it inherits | only if nobody retains its base |
| **A program with workers** | yes, pthread and plain processes | common memory, descriptors, streams; errno per thread | mostly. Plain processes work through the program's base, unknown to the CRT |
| **A library acting for its caller** | yes (bz2, z1, png) | the caller's contents, at each call | through a common base; not in every form of `FILE` |
| **A library acting for itself** | yes, common | state that outlives its clients; an end for its exit functions | memory works inside one module, in the pool of the program that loaded it, but not across modules; exit functions do not run |
| **A library needing only functions** | yes | functions that work | yes, at the cost of holding state |
| **A host of a run inside a library** | one case | to begin and end a run | no; done by hand with private functions |
| **A handler or service** | yes | as a program, without a command | as a program |
| **A language runtime** (Rust, Python) | yes, **new here** | a stable interface to errno, `environ`, descriptors and threads | uses private names such as `__stdc_geterrnoptr` |
| **A driver without a client** | partly | functions without any program | no guarantee |

- **What upstream does is evidence too.** `norootrellibs`, the shared pool and errno per thread were made for libraries and workers. In practice these groups are served, whatever the introduction of posixc says. That is not a promise (I).
- **What depends on upstream:** which rows become part of the contract. An analysis can state, for each row, what it would cost to include or exclude it.
- **What does not:** the first two rows and the third exist in shipped software. Any contract has to say something about them.

## 5. Confrontation with the consolidated basis

| Statement there | Now |
| --- | --- |
| Legitimate sharing stays within one run | **refined**: true for state that belongs to a program |
| **V1** clean start and end | **refined**: clean of program state, and *with* the inherited state of the process |
| **V8** a library's own state does not depend on a client | **strengthened** by many external cases |
| **V9** common contents are common within a run | **refined**: not fulfilled for directory and environment, and there it is open whether it should be |
| **Condition 1** owner with an end | **holds**; it must also cover the **end of a thread** (Helix) |
| **Condition 2** reach the client's contents at the call | **extended**: and in a form that both understand (`FILE` of stdcio and posixc). Not only by search: the client can also translate or pass the place |
| **Condition 3** promises to a run do not depend on others letting go | **holds**; "run" now in the wider sense |
| **Conditions 4 and 5** | **hold**. The Helix case is an external example of 4 |
| Need gives no condition | **holds**, with a new cost: some projects leave the CRT |
| One act carries three meanings | **supported outside the CRT** by SDL2; still an interpretation |
| **P2** a run needs an identity | **more open**: runs that move or are hosted cannot be recognized from outside. Identity would have to be *declared*, or not be needed |
| **P9** a library gets an owner of its own | **supported** for state it keeps for itself |
| **P13** `RunCommand()` is the boundary | **weakened further** by FileX, handlers and OpenZFS |
| Restoration, slots per run, run identifier | **none refuted, none favoured.** All three attach to `RunCommand()` and leave the cases of [section 3](external-software-survey.md#3-what-a-run-is) to other means |
| Possibilities of 3.1 | **added**: translation at the boundary, place passed by the client, sharing by permission, a run begun and ended by its host |
