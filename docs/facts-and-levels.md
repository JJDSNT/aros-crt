# Which failure needs which fact, and who knows it?

2026-12-28. In [#2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8165765667) Kalamatee asks that whoever proposes to move a responsibility first *demonstrates an understanding of the existing responsibility boundaries*, and *explains precisely how the change addresses the observed failure.* The owner takes this up as a demand on our work. **No answer upstream is planned, and nothing is proposed here.** Marks: **shown** in AROS, *model*, **read**, **H**.

## In short

1. **We asked for facts instead of levels.** *What must be known so that this failure can not happen?* Then: who knows it already?
2. **Each failure of #2100 needs a fact of its own, and only one of them is exec's:** the end of a task. *Two are dos's, one `lddemon`'s, one the library's own code, one belongs to who makes a thread.*
3. **So the first hypothesis, "one level too high", explains little of #2100.** An account in exec alone, as in 1996, leaves five of six failures as they are (*model*).
4. **Order matters. A right step can make things worse:** telling the end of a run *before* libraries are named turns an old base into a **freed** one.
5. **One way needs no such facts for the bases: per opener.** It pays with everything that a program and its libraries share, and does not mend what `Exit()` leaves.

## 1. The borders as they are

| | Is responsible today for (**read**) | Is not told |
| --- | --- | --- |
| **exec** | tasks, memory, the count of openings; the words of a task (slots) | that several programs run in one task |
| **dos** | starting and ending a program, `RunCommand()`, `Exit()` | *tells only `security`* that a run has begun or ended, and only for programs with other rights (corrected later the same day) |
| **`lddemon`** | loading a module, its set-up, its unloading | in whose name the set-up opens things |
| **genmodule** (code in each library) | which base a task gets: same task and same return address, so the same base | that both can be the same for the *next* program |
| **`stdc`, `posixc`** | heap, streams, errno, `atexit()` | whose heap it is; that a library and no program asked |
| **resident library** | what it keeps between calls | *that the C library it holds is its first user's* |

**Nobody breaks a duty of his in the main failure.** Dos starts programs correctly, exec keeps slots correctly, genmodule finds the base it was asked for. *One of them has to guess what another knows.*

## 2. Failure and fact

*Model* ([`facts.py`](../tests/part-2/model/facts.py), [output](evidence/part-2/step-5-facts.txt)): 48 sets of facts against 17 621 histories. The smallest set without the failure:

| Failure | In AROS | Needs | Who knows it |
| --- | --- | --- | --- |
| a program gets the base of an earlier one | **shown,** [R0](r0-results.md); FreeType and gl in #2100 | **R** one run told from the next | **dos** |
| a resident library uses its first user's C library, from its set-up | **shown,** #1699, #2100 | **M** set-up is noted for the library | **`lddemon`**, which calls the set-up |
| the same, opened in a call | **shown,** F99 | **C** the call is noted for the library | **only its own code,** or what is generated at its entry |
| a thread of a library does not find its base | reported for gl.library in #2100; *not run by us* | **T** for whom the thread works | **who makes it** |
| after `Exit()` something stays while the Shell lives | **shown,** F72 | **R** and **E** end of the run | **dos** |
| something stays for good | **shown** | **X** end of the task; *or R and E* | **exec** |

*Where two sets are given, that is a real choice. There is only one.*

## 3. Does a step remove the complexity, or move it?

| Step | Stops | **Disappears** | *Only moves* | Comes new |
| --- | --- | --- | --- | --- |
| **exec tells the end of a task** (X) | what stays for good | replacing `RemTask()` from outside; four services with a watch of their own each | - | when exactly? After the last CPU has let go |
| **account in exec, as in 1996** (X, T) | the same, and it is known what belongs to a task | file and line apart, nothing of #2100 | *whose it is* is guessed one level lower, from the running task | cost for every task |
| **dos names the run** (R) | the base of an earlier program | comparing return addresses; the restoring of slots around `RunCommand()` with its [history of mistakes](task-storage-restoration.md) | - | a name that both dos and libraries know |
| **dos tells its end** (E) | what `Exit()` leaves | searching for what start-up code had opened | the list of openings: from nobody to an account | **use of freed memory, if M and C are missing** |
| **set-up is noted for the library** (M) | resident libraries with old streams | per-library ways out: private heaps, `norootrellibs`, keeping a process alive ([list](workaround-patterns.md)) | *whose stream does the library write to?* now has to be said (F76) | a base for each such library, in memory |
| **the call is noted for the library** (C) | F99 | - | from guess to **duty of each library**, or into genmodule | *old binaries do not do it* |
| **who makes a thread says for whom** (T) | errno and base in threads | the hook in `posixc` | from the C library to whoever makes it | tasks made with bare exec |
| **per opener** (deadwood2's line) | the first four, without any fact | the search for a base by task as a whole | *sharing:* files, heap and errno go through arguments or work-arounds | two C libraries in one program; `Exit()` stays open |

**The two ways do not differ in correctness here, but in who pays:** facts are paid for by the system, once; per opener is paid for by programs that relied on sharing. deadwood2 [writes](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8059461291) that such cases are few. *That is their experience; [our surveys](crt-uses-and-guarantees.md) did not count them.*

## 4. What follows for our own hypotheses

- **"Wrong level" is too coarse.** Better: *a fact is guessed where it is not known, although somebody knows it.* That holds for R, M, C and T. **Only X has to do with exec.**
- **The account is not what repairs #2100.** R, M, C and T are *names*. The account is needed for E and X, for ends. *In our own design we have presented both as one.* **H** They could be proposed, tested and judged apart, the names first; the order E before M and C is ruled out.
- **The need for loans, holders and H1 does not come from #2100 at all.** It comes from blocks that outlive their library.
- **K1 to K6 stay:** a name of the run needs a place that dos and libraries can both see, and [no new public function of dos](../AI_context/findings.md) is a limit set upstream. *Part 1 uses private ones.*

## 5. Limits, and what may refute this

- The model has one Shell, programs one after another, one library, one thread. **No program inside a program, no second task, no callbacks, no several CPUs.** With a second task, X alone would show freed bases too.
- That a set is *enough* holds in the model only. That a fact is *needed* rests on one history each, which can be read and repeated.
- The first column of section 3 is counted; *"disappears" and "moves" are judged by reading*. Our parts 1 and 2 add 3 128 lines and take away 316, in exec, dos, `lddemon`, `task.resource`, the CRT, `libpthread` and genmodule together. **So for the system as a whole nothing has become simpler so far,** and this must be said wherever we claim that complexity goes away.
- **To refute:** find a failure of #2100 that remains with R, M, C and T; or a way to stop one of the four without its fact, other than per opener.

**Continued:** [is the account the core, or a client?](identity-and-ends.md)

**Not known, and needed before anything is said upstream:** how much of our 3 128 lines the names alone would take; the failure in threads of gl.library, run by ourselves; how many libraries open their C library in a call.
