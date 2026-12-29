# Slice 4, second series: how a library ends

2026-12-29. Asked by the owner after the [first series](slice-4.md): the end of libraries, `atexit()`, C++, `abort()`, tasks without a program; the server that never ends; `fd.library` once more; the blocked threads. Experiment only: branch `slice-4`. H1 and H8 stand. *Sections 1 to 3 were written before the changed code was run.*

## 1. What was known, and by whom it was left open

| | Read | What it says to this question |
| --- | --- | --- |
| 1996-97 | [resource tracking](tracking-of-1998-run.md), ARP before it | each thing is noted for the one *for whom* the code works, and given back at **that one's** end. *A library as an owner with an end of its own is not in it* |
| 2013 | [the split](precautions-of-2013.md#3-the-precautions-one-by-one) | a module gets a base of its own. `atexit()` in it: "maybe this should be looked at further". `exit()`, `abort()`: "will Guru" |
| 2016-26 | comment in `initexitsets.c`; [our own study](cxx-resident-libraries.md) | exception tables only for programs: "can be easily fixed in libraries' startup code". Destructors never run |
| ELF systems | the common C++ ABI, GNU libc *(by knowledge, not read again)* | the module's own end code calls `__cxa_finalize()` with its `__dso_handle`; `atexit()` in a shared object is linked into it and names it too |
| Windows | [`DllMain`](other-systems.md) | a library is told whether *it* goes or the process does |

**So the word for "this module ends" exists,** `__cxa_finalize(handle)`, and `stdc` has had it all along. Nobody says it. **2013 gave the library a state of its own, and with it an end of its own; the second half was not drawn.**

*Correction of our study of C++:* it says that `__dso_handle` is 0 in every module, so that one can not be selected. The compiler passes its **address**, not its content (read in the output of GCC 10.5). It is different for each module already.

## 2. Who knows

| Event | Knows | Is it said? |
| --- | --- | --- |
| the library goes, *and all it uses is still open* | its own end code, `_set_libexpunge()` | to its sets, not to the C library |
| its code goes | `lddemon` | yes, since slice 1. *Too late for functions:* its libraries are closed |
| for whom a call into the library is made | `task.resource` | yes |
| that a call to `atexit()` comes from a module | **the linker**; at run time only by whose base it is | no |
| what a plain task or process is there for | **who made it, and nobody else** | no |

## 3. What is tried, and predictions

1. **The end code of a module that registered anything calls `__cxa_finalize(&__dso_handle)`,** before anything else of it ends. It is linked only where the compiler or `atexit()` has asked for `__dso_handle`: a C library without either does not grow.
2. **`atexit()` in a module** is linked into it and registers under its handle. In a program it stays as it is.
3. **Exception tables** of a module are registered as those of a program are.
4. **`abort()` in a library that works for a program** ends *that program*, by `Exit()` of `dos`, which slice 1 has taught to clean up. A library that works for itself has no program to end: unchanged.

| | Prediction |
| --- | --- |
| **G1** | C++ library: static object, object in a function, `atexit()`: each ended once, at the unloading, in reverse order; the destructor's file is complete |
| **G2** | not at the end of the client that made the object in the function; another client goes on using it |
| **G3** | an exception thrown and caught inside the library is caught. *Unchanged: ends in `abort()`* |
| **G4** | memory: 0 bytes for each loading and unloading with C++; unchanged: 72 KB (the reserve for exceptions), *in the slice until the program that asked for it ends.* **Less sure** |
| **G5** | `abort()` called for a program, with and without a C library: that one ends with 20, the Shell and the library go on. *Unchanged: the system stands* |
| **G6** | the library is not harmed by it. *Not promised: a lock that it held in that moment stays held* |
| **P1** | plain process and plain task that call functions of their program: memory, `errno`, files right, unchanged and slice |
| **P2** | a block that a plain process has a library make, given to the program, library unloaded, process over: **lost** in the slice, whole unchanged if the program had loaded the library |
| **V1** | server that loads and unloads, tidy library: 0 a round |
| **V2** | library forgets 1000 bytes of its own a round: **grows without end** in the slice, unchanged too, 0 by the rule of 2013 |
| **V3** | block given, freed by the server after the unloading: 0, *by the rule of 2013 a dead block* |
| **V4** | server opened it once and closed; others load and unload it: **0 for the server** |
| **N1** | file open while `fd.library` can not be found, then it can: **the program's own number answers `EBADF`**, unchanged too |
| **W1** | blocked threads *a*, *d*, but `main()` leaves by `Exit()`: the program **is over** for who ran it; code and state stay |

## 4. Results

[Output](evidence/part-2/slice-4-libraries.txt). Hosted x86_64, one CPU, one run each unless said; the targets in [section 9](#9-other-targets).

| | Unchanged AROS | Slice |
| --- | --- | --- |
| **G1** static object, object in a function, `atexit()` | begun, never ended; the destructor's file stays incomplete | **held:** each ended once, at the unloading, in reverse order |
| **G2** other client goes on | - | **held** |
| **G3** exception inside the library | requester, then the system stops | **held:** caught, also when a plain process calls |
| **G4, V1** load, use, unload, by a program that lives on | about 81 KB a round | **held: 0.** *Already 0 with the old end of modules: by custody, not by this series* |
| **G5** `abort()` in a library | requester; once answered, **the system stops** | **held:** only the program ends, with 20 |
| **P1** plain process, plain task | right | right |
| **P2** block that a plain process has a library make | whole | **lost, as predicted** |
| **V2** library forgets 1000 bytes a round | 81 KB a round | 1.5 KB a round, *without end*; 0 by the rule of 2013 |
| **V3** given, freed by the server | 81 KB | 0 |
| given, never freed | 81 KB | 1.5 KB a round |
| **V4** server opened it once | 0 | 0 |
| **N1** `fd.library` found only later | `EBADF` on the program's own open file | the same |
| **W1** blocked threads, `main()` leaves by `Exit()` | ends | **held:** ends, code stays for the thread |

## 5. `abort()`: which execution, who says so, who ends it

*Asked by the owner: by responsibilities, not by whether the program is gone after the requester.*

### 5.1 The contract

C says *abnormal **program** termination.* It knows no libraries with a life of their own; on systems where a library lives in the process of its caller the question does not arise. In AROS a loaded library is a module of its own, serves several programs, and has no program. **So the word "program" needs an answer that C does not give.** Upstream's own text withholds the call: "must not be used in a shared library or in a threaded application".

### 5.2 Three questions that upstream answers with one fact

Upstream takes everything from **the base through which the call was made**: whose handler, whose exit point, whose result. For a library that base has no exit point.

| | Unchanged AROS | Slice |
| --- | --- | --- |
| `abort()` in a program | handler, 20, no exit functions | the same |
| in a library, for a program | the program's handler is not asked; the requester *names the right program;* then `Alert()`: **nobody ends, or everything** | the program's handler is asked (if the library has none), the program ends with 20 |
| the same, program without a C library | the same | ends by `Exit()` of `dos` |
| in a thread of the program | `main()` is asked to break; when it ends by itself: **result 0, exit functions run** | `main()` still can not be stopped where it stands; but the result is 20 and exit functions do not run |
| in a library, in a thread of the program | the system stops | as in the line before |
| in a library that works for itself | the system stops | unchanged, [5.4](#54-nobody-to-end) |

**So it corrects an incoherence, and does not only keep what was:** the identity was taken from access, where it belongs to the one worked for. *It is the same fault as in slices 1 and 2, at another place.*

| Duty | Whose |
| --- | --- |
| for whom does this call work? | `task.resource` tells |
| does "abort" mean the end of that one? handler, requester, code | `stdc` |
| the end itself: leave the code, close what the startup code opened | the program's own exit point; without one, `dos` |
| what the library held in that moment | **nobody.** A lock stays held. The library stays open if the program had opened it by hand, as after any `Exit()` |

### 5.3 To work for somebody is no authority to end them

**No, the one does not imply the other** (question of the owner). *For whom* a call works answers **which** execution is meant. **Whether** it may be ended, only the contract of the call that is made can say. `malloc()`, `errno`, `open()` use the same name and end nobody.

- **`abort()`** carries that authority in its own words, and gives the reason: the caller states that going on is not safe. *The name only turns "program" into a certain program.*
- **`exit()`** is weaker ground. It is a *decision* that the work is done, and a library that takes it for its client goes beyond its task. *Our build ends the program there too, because both share one function. That is wider than what was asked:* unchanged AROS stops there. **Since decided by the owner:** it stays in the first experimental release as a direction, not as an approved contract. [The policy, with `_exit()`, its results and open questions](ending-a-program.md).
- **Other signals** have the same question. Not touched.

**For the owner:** may a library end its client by `abort()`? The other reading, "must not be used", stays possible; then it is to be refused in a way that does not stop the system.

### 5.4 Nobody to end

A library's own thread calls `abort()`; no client is concerned. Run on both lines:

| | |
| --- | --- |
| **Before the requester is answered** | it is **only a wait, of that one thread.** Programs run, other libraries come and go |
| **After it is answered** | **a real stop of the whole system:** `Alert()` with the dead-end bit. *Both lines alike* |
| **Can that context end alone?** | **yes, with today's means:** the library has a handler for `SIGABRT` that calls `pthread_exit()`. The thread ends, everything else goes on; both lines |

- **That both lines stop does not make it legitimate.** A dead-end alert says that the *system* can not go on. Here one library is broken. `exec` does what it is told; the claim is `stdc`'s, and it claims more than it knows.
- **Not an intrinsic limit of AROS,** then: a policy of `stdc`, inherited.
- **Who answers? The library.** It made the thread, and it alone knows what depends on it. No client asked for that work, so no client may be ended for it; and a library can not be ended while others use it.
- **In our organization no fact is missing:** `task.resource` says that a module works for itself. *What is missing is a rule for the default,* when the library has not said what to do. That is a gap in the contract, not in the distribution of duties.
- **Candidate, not built:** the thread never comes back, the message names the library instead of "Program 'pthread thread #1'", and no dead end. *Against it:* who waits for that thread waits for ever, and a lock it held stays held. A library that is being set up is harder: it runs in its caller's task and has no way out.

### 5.5 Does `task.resource` get a new duty?

**No.** The second series changes nothing in `task.resource`, `dos` or `exec` (`git diff`: only `compiler/autoinit` and `compiler/crt/stdc`). It asks `CurrentTaskRun()`, `CurrentTaskProgram()` and whether the name is a module's, all there since slices 1 and 2. *New state is in `stdc`:* which opening has the exit point of a program, noted by its startup code, beside the memory of the same name. **Facts there, policy here.**

*Not claimed:* that this costs nothing. The names themselves were added to `task.resource` by this work, and `dos` cleans up after `Exit()` since slice 1.

## 6. The server that never ends

- **Tidy library: nothing grows,** whatever is loaded and unloaded. What the server opened once and closed costs nothing.
- **What grows is what somebody forgot,** once for each loading, until the server ends. *That is retention without end for a program without end.* The rule of 2013 has no growth there, and pays with the blocks that were given away: they die with the library.
- **Neither rule knows what was not said.** "Forgotten" and "given, not yet freed" look the same from outside. *No observation of the system can tell them apart.*
- **The tidy end helps the sign:** what a library's own destructors and exit functions free no longer has to be guessed at. The rest is smaller, not zero.
- **H1 is not reworded here.** The choice is on which side to err: grow by what was forgotten, or lose what was given.

## 7. `fd.library`: when, and by whom

[The first series](slice-4.md#9-is-fdlibrary-to-be-required) wanted it "at the border only". **Withdrawn:** that a number crosses a border is seen by nobody. The number is an `int`.

- **What can be known** is that a number is *made*. Whoever makes it, `posixc` or `bsdsocket.library`, knows that and nothing about its later way. **So it has to be unique from that moment, by one authority, for every number above 2.**
- **Asked once, not at each call.** Today each call asks anew whether `fd.library` is there. If it can be found only later, a program loses its own open file (N1).
- **The reason is written down after all:** upstream introduced it so that sockets and files share their numbers. A later change records that it had not been built into full images, and that the silent way round it made `read()` on a socket read the console.
- **Proposed, not built:** `posixc` asks once, before its first number above 2, and without it `open()` fails openly. *Cost: a system without `fd.library` can not open files by number, where it can today.* The lowest free number of POSIX stays a departure, open.

## 8. Tasks without a program; blocked threads

- **A thread says for whom it works** (its maker tells); a plain process does not, and *who made it is the only one who knows.* P2 is the price: its blocks belong to its own name and go with it, where unchanged AROS keeps them. **A legitimate case that gets worse (principle 12): open, no candidate until it is answered.**
- **Blocked threads:** a program that leaves by `Exit()` is over for whoever ran it, with a thread in `read()` or `Wait()` left behind; its code and state stay. *So the wait at a normal end is a choice of `libpthread`, not forced by the organization.* The limit of AROS is another one: a foreign wait can not be ended safely. Nothing was forced.

### `ends A`: what it asks, and a false alarm

A thread sits in `read()` on a pipe of its own program, and `main()` leaves by `Exit(7)`. **Guarantee:** the program is over for whoever ran it, with its result, although one of its threads can not be reached. Concerned: `posixc` (the pipe), `dos` (the read, `Exit()`, keeping the code), `libpthread` (who is still in the code).

On PC and AArch64 it seemed not to end in the slice, and to end in unchanged AROS. **Both were faults of our instruments:**

1. The disks had no `PIPE:`. The program stood in `pipe()`, before a requester of `dos`, and never came to `Exit()`. Seen with `where`, which shows what a waiting task waits for.
2. The program for "unchanged" was older than the letter `A`: it did nothing. *And it had been linked with a developer directory that already had our end code.*

With `PIPE:` and right programs it ends after 10 to 14 ticks: PC and m68k in both lines, AArch64 in the slice. **No consequence for the architecture.** *For the method there is one: the second time that a missing part of our own disk looked like a fault. A control has to be shown to be one.*

## 9. Other targets

| | m68k | native PC, 4 CPUs | AArch64, 4 virtual CPUs |
| --- | --- | --- | --- |
| G1 | held | held | held |
| V1 | 0 bytes | 0 bytes | 0 bytes |
| P1 | right | right | right |
| P2 | lost, as predicted | lost; unchanged whole | lost |
| `ends A`, `0` | end | end | end |
| `exit(3)` in a library | the program ends with 3 | 3 | 3 |

Which CPUs were used was not recorded: these runs say nothing about several CPUs. `abort()` with its requester was run hosted only. **AArch64 has no control:** the unchanged system did not come up, three attempts.

**m68k, not explained:** an address error in the process that `ends` starts, *in unchanged AROS and in the slice,* one guest each, not in others. Not of this series' making; its cause is not known (F124).

**Suite 2.7 on the final form:** 134 pass, 25 fail, every verdict as with the first series. *The 25 are not explained by that.*

**The problem of #2100** on this form: [a page of its own](issue-2100-revisited.md).

**A clean build found a fault of ours (2026-12-29).** The source of a module's `atexit()` was in the patch, but no rule of the build compiled it; our own scripts put it into the link library by hand. *So the results above were of a system that nobody else could have built.* In a build from the patches alone, exit functions of a library did not run; everything else of the [short check](../tests/part-2/release-check.sh) that ran did as expected. The rule is in `slice-4.diff` now.

**And a second one: `gl.library` crashed when it was opened.** Our start code registers a C++ module's unwind frames, which asks for memory. Mesa brings its own `malloc()`, which works only after the module's INIT functions have run, and we called it before them. Now the frames are registered after INIT, and taken back before EXIT. With that, and Mesa linked again, the check does as expected throughout. *We had not seen it because every earlier run with GL used the Mesa binary of unchanged AROS.* [Output](evidence/part-2/release-check.txt).

**AROS building its own compiler** gives the same: default configuration, clean environment, 14 of 14 points, 12 of 12 lines of the reporter's programs; the suite was not repeated there.

**The second complete build, from the repaired patches,** does as expected in the short check. Suite 2.7: every verdict as before but one, T07 *bs each*, *isolation*, which passed. *We do not count it as an improvement:* over all runs it failed in 3 of 5 on the clean build and in 5 of 5 on our earlier build of slice 4; on unchanged AROS it varied too (1 of 2, 4 of 5). *When it passes, the library's line is in neither file.* Where it goes, and why it varies, is not explained. [Verdicts](evidence/part-2/suite-release-1.txt).

## 10. Limits

- Destructors at the unloading wait under `Forbid()` (F56).
- An object made in a function while a client calls: its memory is the client's by name, its end is the library's.
- `quick_exit()`, C11 threads, exceptions that cross a border between modules: not looked at.
- What a thread's `abort()` prints names the thread, not the program.
- `stdc` finds the program's opening and uses it after giving the lock back. A thread that aborts while `main()` closes was not tried.
- Void: the first target runs (one label for five guests; then a test that keeps the library open put first), `serve t 4` (needs more than 5 rounds), two runs of `muse Y`.

## 11. Slice 4 as a whole

**The end has several moments, and each belongs to whoever can see it.** The first series showed that for programs, threads and loans; this one for modules. Three things were mended by *saying* what a component already knew: the module that ends, the program that is meant, the last thread that leaves. None needed a new interface or a compensation for a single case.

**What it does not carry:** P2, and what was never said (section 6). *No intrinsic obstacle was found; that is viability, not qualification.* Before the organization is judged as a whole, the [inherited defects are gone through again](roadmap.md#before-the-judgement-the-inherited-defects-again).
