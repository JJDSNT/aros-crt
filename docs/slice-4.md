# Slice 4: how things end

2026-12-29. Asked by the owner: *tell apart the return of `main()`, the logical end, the leaving of the code, the end of the threads and the release of resources; who knows each of them, and who has to react.* First, F113 was to be **verified before anything is given up**. Experiment only: branch `slice-4`, from `slice-3`; the common base is untouched. H1 and H8 stand. *Sections 1 to 3 were written before the changed system was built; the runs in section 2 are of systems that existed.*

## 1. Five events

| | Event | Who knows it | Who learns of it today, and how |
| --- | --- | --- | --- |
| **1** | `main()` has returned, or `exit()` | the program's own startup code | exit functions, streams: at once, in the program |
| **2** | **logical end:** the program is over for whoever ran it | `dos`: the call has come back | who asks to be told by `task.resource` (`TNA_RUNENDS`) |
| **3** | **the code is left**, by one task | whoever called it, `dos`. *Never the code itself* | `libpthread`'s count, lowered by `dos` ([who leaves last](who-leaves-last.md)) |
| **4** | **a thread is over** | `libpthread`, if it ends by its own way; **`exec` in every case** | `libpthread` only from itself |
| **5** | **a resource can go** | who keeps the account of its users | file numbers, memory: the state, with the last user |

In an ordinary end the order is 1, 4, 3, 5, 2: the program waits for its threads. After `Exit()` it is 2 first, then 4, 3, 5 in their own time.

**Correction of yesterday's page:** it says that the CRT is not told when `main()` is back. *It is:* event 2 has been told since part 2. `posixc` listened to it for programs without a C library only, and ended the loan at event 5.

## 2. What runs today

Hosted x86_64, one CPU. [`ends`](../tests/part-2/ends.c), [`living`](../tests/part-2/living.c).

| | Unchanged | Slice 3, first form | Slice 3 with the loan ended |
| --- | --- | --- | --- |
| **living script with `>`:** a library writes through a copy it got from an earlier command | **arrives** | arrives | **`EBADF`: lost** |
| the same after the script has ended | into a closed handle, success said | the same; *once a crash of the file system* | `EBADF` |
| **a child in the background** writes to `>>` after its program | **vanishes, success said** | the same | arrives |
| **a thread** writes to `>>` after `Exit()` | **vanishes, success said** | - | the same |
| a program *without* a C library, as a process, has a library write to its output | 0 bytes stay | - | **13.7 KB stay, each time. Ours, since slice 2** |
| thread ended, detached, working, on a condition, making a thread | ends | | ends |
| thread on a mutex of `main()` (*b*), of another thread that waits (*B*), in `read()` on an own pipe (*a*), in `Wait(0)` (*d*) | **does not end** | | does not end |
| thread has left by `Exit()` (*e*, *E*) or `RemTask(NULL)` (*r*, F29) | **does not end** | | does not end |

**So the loss that we had only read is real.** The experiment had taken the end of the *borrower* for the end of the *loan*.

## 3. What is tried, and predictions

1. **A loan ends with who lent.** When a program is over, its loan goes back to whoever ran it. If that one has the same handle, as the output of its CLI or in its own table, the loan goes on, now as *that one's*. If not, it was made for this run (`>`), and is over. `dos` says who ran whom; it knows nothing of loans.
2. **Event 2 is told for every program,** a process and a Shell too, and `posixc` ends loans there and nowhere else.
3. **A thread is counted from its first instruction,** and `dos`, or `task.resource` when the task is removed, lowers the count. The end of the program waits for the count alone. *One witness in place of two.*
4. **A mutex that `main()` still holds when the program is over** is opened by `libpthread`, and who waited for it does not go on in the program's code but ends.

| | Prediction |
| --- | --- |
| **F1** | living script: the line arrives, as unchanged |
| **F2** | after the script's end: `EBADF`, the file stays as it is |
| **F3** | command with `>`, copy kept, next command: `EBADF`, nothing in the wrong file; `>>`: right place (as before) |
| **F4** | thread after `Exit()`, `>>`: arrives at the end of the right file |
| **F5** | child in the background: arrives |
| **F6** | program without a C library, as a process: 0 bytes stay |
| **E1** | *e*, *E*, *r* end |
| **E2** | *b* ends |
| **E3** | *B* ends. *Less sure:* the holder has to be cancelled first |
| **E4** | *a* and *d* do **not** end: nobody who knows can act |
| **E5** | the others as before; *x* ends, and its code stays loaded, for nobody is left to say that it can go |

*Added after the first run, before the second:* **E3 failed at first.** The rule had been written for `main()` alone; it holds for every thread that ends with the program.

## 4. Results

[Output](evidence/part-2/slice-4.txt). Hosted x86_64, one CPU; one run each, the last form of the code.

| | |
| --- | --- |
| **F1** living script | **held:** the line arrives, as in unchanged AROS |
| **F2** after the script's end | **held:** `EBADF`, file as it was. *Not at first, see below* |
| **F3** `>`, `>>`, console | **held** |
| **F4, F5** thread after `Exit()`, child in the background, with `>>` | **held:** the line arrives. *Unchanged AROS loses both and says success* |
| **F6** process without a C library | **held:** 0 bytes |
| **E1** left by `Exit()`, `RemTask(NULL)` | **held:** ends after 12 ticks. *Unchanged: never* |
| **E2, E3** mutex of `main()`, of another thread | **held**, E3 in the second form |
| **E4** `read()` on an own pipe; `Wait(0)` | **held: do not end** |
| **E5** the others | **held** |
| Slices 1 to 3: children, blocks of libraries, missing memory, numbers, `Exit()` with threads, nested programs | as before |
| Suite 2.7 | 134 pass, 25 fail: **every verdict as with slice 3.** *That shows no regression against slice 3; the 25 are not explained by it* |
| m68k; AArch64 with four virtual CPUs | all of the above that was run there **held:** the living script, `>>` after `Exit()`, every case of `ends` but *a*, *d*, *x* |
| native PC, four virtual CPUs | the cases of `ends` that were run, the living script (`T:` and disk) and `>>` in `T:` after `Exit()` **held.** `>>` on its FAT disk: the late line does not arrive, *and the thread is told so* (`EBADF`): that file system grants no second reference ([F114](transfer-and-loans.md)). Unchanged AROS: the late thread crashes (illegal address), one run. *First the scripts could not be measured, see below* |

**Two faults of ours on the way, both of the same kind: a fact was used after it had stopped being true.**

1. Moved to event 2, the end of the loan ran when the program had closed its C library, and a helper asked for that base: crash. *At event 2 the CRT is served by nobody's base.*
2. **A Shell gives its streams back before it is over for `dos`:** at the end of its own code it closes them or answers its caller, who may close them. We asked the closed handle for a lock. *Whether it was still good depended on who was faster.* Now a reference is asked for only while the one who is over has the handle himself. For a Shell that means: the loan is over, without a reference. **The Shell knows its end earlier than `dos` does.** That it could say so is possible, and not needed for this.

*On the way, PC:* everything that used `T:` stopped there, unchanged AROS too. **The cause was the disk that we had put together, not AROS and not the slice.** `ram-handler` needs `locale.library`, and that needs `iffparse.library`; neither was on it. So `RAM:` never started, `T:` was never assigned, and who wrote to it stood still: *by inference,* before a requester that nobody could see. It was the same with one CPU and four. With the two libraries, and nothing else changed, it works. The test now says so when `T:` is missing.

*On the way, m68k:* a crash when the C library was loaded came from our own partial build: a record had grown, and `lddemon`, which keeps one, had not been built again. **A record in somebody else's frame ties its owner to its size.** For the experiment no matter; for a proposal it is one.

## 5. Who knows, and who reacts

| Event | Knows | Says it | Reacts, and only with what is his |
| --- | --- | --- | --- |
| **1** `main()` is back | startup code | calls | `stdc`: exit functions, streams. `libpthread`: tells its threads |
| **4** a thread is over | `libpthread` by its own way; `task.resource` when the task is removed; `dos` when it left by `Exit()` | the count, and "out" | `libpthread`: who waits is let go |
| **3** code left | `dos`, after the call | lowers the count | the last one: libraries closed, code unloaded |
| **5** last user | the state's count | - | `posixc`, `stdc`: files, memory |
| **2** program over | `dos` | `TNA_RUNENDS`, with who ran it | `posixc`: loans. `stdc`: nothing, for memory goes with the last user |

**What this says about the architecture:**

- **No component has to know all five.** Each knows one, and says it once.
- **2 is no signal to destroy.** Threads may go on. It ends only what depended on the *caller*: what he had lent.
- **3 is no release.** It says only that the code is not needed.
- **The end of a loan needed two names, the one who is over and the one who goes on.** `dos` had both all the time.
- **The same mistake a further time:** the borrower's end was taken for the loan's.

## 6. Compensation or duty?

| | Judgement |
| --- | --- |
| waiting for "finished" *and* for the count, in `libpthread` | one of them was superfluous: **taken away** |
| the count of who is in the code | **a duty:** nobody in the code can say it. Its reach was too small, now it begins with the thread |
| opening mutexes at the end | **a duty of `libpthread`,** which has the mutexes and the threads. *But it stands in for something AROS does not have: an end of a program that ends its threads.* POSIX needs no such rule. **To be watched as a possible compensation** |
| `cli_StandardOutput` asked by `posixc` | a public fact of `dos`. *But a sign:* two loans of the same handle can not be told apart |

**What stays without an answer: *a* and *d*.** The thread waits inside `dos` or `exec`. `libpthread` knows that it has to end, but not where it waits; `posixc` knows the pipe, but not that the program is ending; `exec` could end the task, but not what it holds. *Here nobody lacks a message. There is no way in AROS to end a wait from outside that leaves everything whole.* It is L1 of the [contract](task-life-contract.md#part-2-what-aros-cannot-give-today), and it is not declared accepted. For *a* alone there is a way worth looking at: at event 1 the numbers of the program end, so the writing end could be closed and the reader would see the end of the file. *That changes what a thread that goes on after `main()` can do today; not tried.*

## 7. Archaeology and parallels

- **`libpthread` has asked this from the first day.** 2014: "wait for the threads?", and it did not. Later it waited for all. [September 2026](https://github.com/aros-development-team/AROS/commit/c31d3294fb): it cancels them, since "a worker that never returns kept the program from exiting"; [October](https://github.com/aros-development-team/AROS/commit/b3951a2e03): wait without joining. *Each step mended what the thread says of itself. Who else can say that it has gone was not asked.*
- **Windows** tells a library [whether it is unloaded or the process ends](other-systems.md), because at a process's end other threads were stopped in the middle of something. *Our case is the other one:* they are not stopped, so what they use must stay. It confirms that event 2 and event 5 are not one.
- **POSIX** has one end for all: threads, numbers, memory at once, for the memory belongs to the process. AROS has one memory for all, so the five events do not fall together. *That is the nature of the system, no defect.*
- **Classic `dos`** keeps to one rule for handles: who opened, closes. Our loan adds nothing to it and says only what follows for somebody who was lent it.

## 8. The end of a library

A first look, before its own series: *a library ends too, and the same five questions apply.*

| | Unchanged | Slice 4 |
| --- | --- | --- |
| a thread of the library waits on a condition; the library is unloaded | cancelled, unloaded | the same |
| **`atexit()` called in a library** | accepted, **never runs** | **the same** |

For a program the startup code says event 1. For a library the generated code knows it, when it is unloaded, and *does not tell the C library*. By [reading and an earlier run](cxx-resident-libraries.md#f6-static-destructors) destructors of C++ objects go the same way. **One cause, not two.** That unloading then waits under `Forbid()` is known, with [a way that was shown](unloading-without-waiting.md) on M.

## 9. Is `fd.library` to be required?

> **Withdrawn the same day:** "at the border only" rests on a fact that nobody can see. [What replaces it](slice-4-libraries.md#7-fdlibrary-when-and-by-whom). Kept as a record.

Asked by the owner: by the contracts of `posixc` and the coherence of the modules, *not by what is convenient now.* **Yesterday's leaning, required for every number above 2, was too wide.** Three duties had been taken for one:

| Duty | What contract asks for it | Whose |
| --- | --- | --- |
| **a number means one file within a program** | POSIX: `open()` gives the lowest number free *in the process* | **`posixc` alone.** It has the table of the program |
| **a number means the same on both sides of a border,** library and client, socket and file | the interface of whoever hands a number on; `read()` on a socket | **an authority that belongs to neither: `fd.library`** |
| **who serves a number that is not mine** | the same | `fd.library`, by its hooks |

- **The first needs no `fd.library`.** More than that: numbers that are unique in the whole system *depart* from POSIX. A program's first file gets 4 or more if another program has 3. *As upstream is today; not to be decided here.*
- **The second can not do without it.** Neither side can answer by itself.
- **So it is required at the border, not for `posixc`:** a program alone works without it. A loaded library gets no number, and the call fails and says so, for it could not keep its promise.
- **It is no layer above `posixc`:** it knows no files and uses `exec` only (*read*). The dependency goes one way.

*What it costs:* on a system without `fd.library` a library can not open a file by number, where today it can, with the danger of F115. **A difference in cases that worked (principle 12), so not built.** `Open()` of `dos` and `stdcio.library` are not touched. *Why upstream made its numbers unique in the system, and not only at the border, is not written down;* sockets may be handed from one program to another. To be found out before a proposal.

## 10. Limits

- `pthread_join()` on a thread that left by `Exit()` or `RemTask()` still waits for ever. Semaphores and other objects of `libpthread` than mutexes were not looked at.
- *x*: when the last thread of a program that left by `Exit()` removes itself, its code stays loaded.
- Several CPUs: when a task is removed from another one, "out" may be said while it still runs ([what only exec knows](what-only-exec-knows.md)).
- A program without a C library that runs another one: the loan is not seen to go back to it, unless it is the CLI's.
- The boot Shell that runs in the process of its caller is not told of separately.
- m68k: the exit function of a process (`NP_ExitCode`) does not get its arguments as C does; unchanged AROS too, seen in our test only, not looked into.
- `stdcio.library` alone, and F113 for it, not looked at.
- Void: `ends B` in its first form gave back a mutex that it did not have (crash, ours); the script in `living` used a keyword of `Echo`.

## 11. Next

1. Second series, **[the end of a library](slice-4-libraries.md)**: exit functions, C++, `abort()`, tasks that nobody has named. *Done.*
2. The two that do not end (*a*, *d*): what AROS would need, by [principle 16](limits-of-aros.md).

