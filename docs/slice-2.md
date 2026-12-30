# Slice 2: what libraries need, and two facts in one call

2026-12-29. Authorized by the owner ([decision](contract-decisions.md#2026-12-29-slice-1-is-viable-the-new-roadmap-is-in-force-slice-2-begins)). **Sections 1 to 6 were written before the code and before any run for it.** An experiment, on the branch `slice-2`, from the end of [slice 1](slice.md). *In no base.* Viability is asked, with the [classes](slice.md#81-what-is-asked-and-what-is-not) I, D, O, A, E.

**The question.** Slice 1 had no library that works for a client. Such a library acts in one call *for itself* and *for the client*. Do "for whom", "which module" and "what the object says" suffice there, or is a further fact needed, *and who knows it?*

## 1. The gap, seen in results that we had already

Suite 2.7 on slice 1. *Each form of library gets one half right, and the opposite one:*

| Library with | its own file ([T07](first-test-set.md)) | its client's file (T08) |
| --- | --- | --- |
| **one base for all** (as `freetype2`) | pass | **fail**, also T20 *l*, T23 *c*, T29 *c* |
| **a base for each client** (as `z1`, Mesa) | **fail** | pass |

**Why.** Slice 1 decided once for a whole opening: opened in the library's name, all is the library's; opened in a client's, all is the client's. *That is again one act with several meanings, only at another place.* It was a decision of ours, taken because the slice had no such library.

## 2. The real cases

| Case | What was seen | What it asks of the organization |
| --- | --- | --- |
| **`gl.library`**, [report on #2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8183423784) (tomaszstaniak, 2026-12-29, official nightly) | after a GL program in a Shell, the redirected output of *all later programs* goes to the console, though `Output()` is right each time; task and `PosixCBase` stay the same. With the GL program in a process of its own, nothing of that | one program told from the next, **although a library holds an opening made in the first one's call**. *Slice 1 claims this. It was not run with a real library of this kind* |
| **`freetype2.library`** | the same ([R0](r0-results.md)). It calls no function of `posixc` itself; it opens it because its `.conf` says so, and holds it through `png` and `z1` too | a library that needs no state must do no harm by an opening it does not use |
| **Mesa: `fprintf()` replaced** ([`aros_drm_shim.c`](https://github.com/aros-development-team/AROS/blob/master/workbench/libs/mesa/aros_drm_shim.c)) | "its per-task FILE state is unusable there" | **`stderr` in a library:** whose is it? |
| **Mesa: finding the C library replaced** | "after that process dies, Mesa's libc calls ... go through the dead base" | access that does not end with a client |
| **Mesa: `abort()` replaced** | in a library there is no exit point; it returned | an end that does not suppose a program |
| **Mesa: `malloc()` replaced**, the same file in many modules | "a ralloc object allocated in one module and freed in another" | a block goes back to where it came from: *shown by slice 1 for our tests, not for Mesa*. And how long, if *different programs* loaded the modules: [G3](memory-after-a-library.md), slice 3 |
| **Mesa: threads of its own** (same author, [2026-12-27](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8127567627)) | they inherit no slots; "the library needs its own C runtime context rather than borrowing its first opener's" | a thread of a library works for the library (W3): *held by slice 1 for test libraries* |

*A replacement in Mesa is no proof that it could go.* It says where somebody had to help himself.

## 3. What is known already

- **History.** 2006: a library with a base for each opener gets "a unique libbase", other than the program's, and its author has to "take this into account"; 2010, Mesa's drivers: the context "is bound with caller task and gets destroyed when the task exits"; 2013: "modules can have their own private libbase" ([sources](precautions-of-2013.md)). *What was solved in 2013 is the library for itself. The client's things in a library were left to the shared base of the task.*
- **NetWare** keeps [two names apart](parallels-by-question.md#2-why-netware-and-com), module and application, *at the same time*. **RISC OS:** the module names itself at each entry. **Classic AmigaOS:** `Output()` is asked for *at the call*, of the process that calls; a library has no output of its own. *That is a native answer to "whose is `stderr`?"*
- **Prototype M** passed T07 and T08 in both forms. It found the client's table through the task. [S3](s3-numbers.md) showed that numbers from one common source tell files apart. *The price: `dup2()` to a number that a library holds was refused.*
- **deadwood2's line** hands bases on explicitly, and still needed a way round for the streams ([workarounds, 3.2](workaround-patterns.md#32-attempts-to-refute-it)): *the owner has to be said for each content, not for the base.*

## 4. The hypothesis

**No fourth fact, but the three are asked for each thing and not once for each opening.**

| In a call of a library that works for a client | Answered by | So |
| --- | --- | --- |
| **use** a file that is there (`write`, `close`, `dup` ...) | *the object:* its number | the library's own table if it is there, else the client's |
| **0, 1, 2**, `stdin`, `stdout`, `stderr` | *for whom:* they are places, no objects of the library | the client's, *at the time of the call* |
| the same, where the client has no `posixc` | *for whom*, known to `dos` | the calling process's `Input()`, `Output()`, error output |
| the same, in a thread of the library | nobody is served | nothing: reads end, writes vanish, no error. *Never the loader's* |
| **make** a new file (`open`, `fopen`, `pipe`) | **the open point, section 5** | |
| `umask()`, signals | the library's own (W5) | as slice 1 |
| `errno`, current directory, variables | task, process: as today | not touched |

**A client without a C library** gets a place for 0, 1, 2 from `posixc` when a library first needs it, and `task.resource` says when that client is over.

**Numbers** then have to be unique between a library and its clients. `fd.library` gives each number above 2 once in the system. Only `dup2()` can break it. So a library takes its numbers *from the top of the set of 64 downwards*, and `dup2()` to such a number is refused. *Both together:* no new range, `select()` works, and a program that names a small number is not refused.

## 5. Whose is a file that a library makes in a client's call?

*A log, opened when the first client calls, must outlive that client. A file that `gzopen()` opens for a client, and that the client forgets, should not.* From silent source the two look the same.

**Changed on the same day, after reading the declarations and before any code.** The first text said that Mesa has a base for each client, and wanted to try two rules. *That was wrong.* All libraries of the tree that name a C library in their `.conf`:

| Declared form | Which | What they do with files |
| --- | --- | --- |
| **one base for all** | FreeType, **Mesa**, GLU, utf8proc, the drivers (softpipe, llvmpipe, lavapipe, zink), Envoy's, expat | have a life of their own, over many clients |
| **a base for each task or opener** | z1, png, jfif, tiff, zstd, bz2, xz; usergroup | work for the one who calls |

**So the author has already said it, by the form,** in the sense of the texts of 2006 and 2013. *This reading is ours; no source states it as a rule for files.* The rule tried: **a new file belongs to the one in whose name the library opened its C library:** the library itself with one base, the client with a base for each. *It is the rule that new blocks follow already in slice 1.*

**What it does not serve:** a library that declares a base for each client *and* keeps a number in a variable common to all. That is T07 *each*, a test library of ours. By name, no such library is known in the tree; *the seven were not searched for it.* M passed that case, for it found the module by its code; the price is that a file which a client forgets stays, with its lock, until the library goes. *Here the opening does not know which module's code made it: that would be the further fact.* **Not built. Whether QA-105 covers this case is a question for the owner.**

## 6. Predictions, and what refutes

| | Prediction |
| --- | --- |
| **L1** | *Slice 1 as it is:* after `freetype2`, `egl` or Mesa was opened and closed by a program in the same Shell, later programs' output arrives. On unchanged AROS it is lost |
| **L2** | *Slice 1 as it is:* `stderr` of a library with one base goes to the output of whoever *loaded* it, also after that one has ended. **A fault of slice 1**, and the thing Mesa avoids |
| **L3** | Slice 2: T08 *a* to *d*, T20 *l*, T23 *c*, T29 *c* pass for *one*; T07 *one* and T08 *each*, *z1* stay |
| **L4** | Slice 2: `stderr` of a library reaches the client that calls, each in turn, also one without a C library; in a thread of the library it goes nowhere and harms nobody |
| **L5** | T07 *each* goes on failing, for the reason in section 5. A file made by a library with one base stays when the client ends; one made through a library with a base for each goes with the client |
| **L6** | Nothing of slice 1 gets worse, and no compensation is needed for a single library |

**Refuted if** a library needs to know which client it serves beyond the name that the task has already; if "own table first, then the client's" gives a wrong file where nobody has used `dup2()`; if a real library works on unchanged AROS and not here, for a reason of the design; or if the same help is needed in several libraries.

**Weakest, by our own judgement:** callbacks and a library that calls another library for its client: `freetype2` calls `z1`. The task's name is still the client's there, so it should hold; *not shown.* (*2026-12-29: shown not to hold for a file of the library's own, [F135](shared-opening-client-state.md#composition).*) And a task that serves *many* clients (a server process) has one name only.

## 7. Results

### 7.1 L1: the new report, reproduced and explained

[Test](../tests/part-2/shellout.c), [output](evidence/part-2/slice-2-shell-output.txt). Hosted x86_64, one CPU, one run each. No GL and no driver is needed: opening and closing `freetype2.library` or `egl.library` in the Shell is enough. The library files are the same on both systems.

| What the report saw | Unchanged AROS, `freetype2` and `egl` | Slice 1 |
| --- | --- | --- |
| before the opener, output is right | yes | yes |
| after it, files of *later* programs are empty; the text goes to the output of the Shell | **yes, 3 of 3 programs each** | **no: right, 3 of 3 each** |
| `Output()` is right all the while | yes: *dos's handle and the C library's are two different ones* | the two are the same |
| the opener in a process of its own: all right | yes (`freetype2`) | not run |
| *control:* the same steps, no library opened | right | - |

**The chain.** The opener starts the C library, and its descriptor 1 is the Shell's output. The library that it opens asks for `posixc` too. *Unchanged AROS answers with the base of the program*, for it knows them by task and place only. The library stays in memory and holds that base. The next program, in the same task and at the same place, is given the same base, with the first one's descriptor 1.

- **With a process of its own** the task is another, so the base is not found again. It stays held all the same. *This answers a question that the report leaves open: nothing was released; and a later command in that same process would be in the same case. By reading, not run.*
- **Why it can hide:** if the opener's output is itself a file, its handle is freed, the next program's handle got the same address in our runs, and all looked right. *Two forms of our test failed to show it for that reason.* Then the C library writes through a handle that has been freed, and it is luck that it fits.
- **What slice 1 changes:** a loaded library has a name of its own, so it opens a base of its own, and each program has another. *No line of the libraries was touched.*

The conclusion is limited to this mechanism. The GL library itself, with its driver and its threads, was not run.

**With the real `gl.library`** ([output](evidence/part-2/slice-2-mesa.txt)), Mesa and the softpipe driver, stock files: on unchanged AROS 4 of 4 later programs lose their output, on slices 1 and 2 none. *So the report is reproduced with its own library too, on another build and driver than theirs.*

### 7.2 A library that works for itself and for its client

[Library](../tests/part-2/mlib.c) of the form of FreeType and Mesa, [clients](../tests/part-2/muse.c), [output](evidence/part-2/slice-2-one-base.txt). One run each; loaded by a program that has ended.

| In a client's call | Unchanged | Slice 1 | Slice 2 |
| --- | --- | --- | --- |
| library's `stdout`, `stderr` | lost, *and reported as written* | the same | **each client's own** |
| the same, client without a C library | lost | lost | **its `Output()` at that moment**, also after `SelectOutput()` |
| library's `stdin` | not the client's | not the client's | **the client's** |
| `stderr` in a thread of the library | nothing seen | nothing seen | nothing, no error |
| write to and close a file of the client | right | **fails** | right |
| the same, called by a thread of the client | **fails** | **fails** | right |
| the same through `z1.library` | right | **fails** | right |
| library's log over several clients | the last client's line is lost, after the `dup2()` below | whole | whole |
| `dup2()` of a client onto the library's number | done, *the log goes into the client's file* | done | refused, `EBADF` |
| library's `umask()` after the client changed its own | **changed too** | kept | kept |
| `system()` in the library | output lost | output lost | in the client's output |
| `abort()` in the library | stands still | stands still | stands still |

*Since known: it stands before a requester; once answered, the system stops ([slice 4](slice-4-libraries.md#5-abort-which-execution-who-says-so-who-ends-it)).*

**L2 holds: slice 1 was wrong here,** in two ways: `stderr` was the loader's, and a client's file was out of reach. *It had placed two duties with one opening.*

**Memory:** nothing is lost over rounds of 8 clients, with and without a C library. Held in all, slice 2 has 4 KB less free than slice 1, code included.

### 7.3 The suite

[Verdicts](evidence/part-2/slice-2-suite.txt), 2.7, one run. **No verdict got worse.** From fail, or without a valid control, to pass: T08 *a* to *d* with one base, T23 *c*, T29 *c*, **and T04, which was not foreseen.** T04 had stayed since the first campaign: unloading FreeType pushed another program's unwritten bytes to the disk. *The library held the loader's handles; now it holds none.*

- **T20 *l* with one base still fails**, by the program and not the library: suite programs have the `libpthread` of unchanged AROS in them, and their threads do not say for whom they work. Linked anew the same case is right (7.2). *This is the open question of old native programs, now with a plain example.*
- **T07 *each* fails as foreseen** (L5, section 5).

### 7.4 Mesa itself

- **It loads here in seconds**, not minutes: the time was lost in the file layers of our test system, when the library lay in the lower one. *A limit of [the earlier work](real-libraries-2.md) that was ours.*
- **A display is made and initialized, and a second client gets the same one**, on all three systems.
- **No context could be made**, on any system where the call returned (`EGL_BAD_MATCH`; "failed to create mesa state tracker context"). In other runs the call did not return within the time, on all three systems. *Cause not known; so nothing is shown about drawing, nor about Mesa's threads.*
- *None of Mesa's replacements was taken out.* That its reason for replacing `fprintf()` is gone is shown for our library, not for Mesa.

### 7.5 The predictions

| | |
| --- | --- |
| **L1, L2** | hold |
| **L3** | holds, but for T20 *l* with programs linked before |
| **L4** | holds |
| **L5** | T07 as foreseen; *the second half, whether a forgotten file goes or stays, was not run* |
| **L6** | holds for the suite, our library and the [own tests of slice 1](evidence/part-2/slice-2-own-tests.txt), repeated: no result differs, except that F109 did not show in 2 runs. *It comes and goes, so that says nothing.* The histories of `play` give the same counts three times on each |

### 7.6 What this says, and what it does not

**The three facts sufficed. What had to change was where they are asked:** for each thing in the call, not once for the opening. That is *class D* in slice 1, a duty at the wrong place. No library needed a special case.

**One addition, to be looked at critically:** a program without a C library gets a place in `posixc` for its three standard files, and the hook of `task.resource` takes it away. It is state kept for somebody who never asked for it. *Alternative, not tried: ask `dos` in each call and keep nothing.*

**Limits:** x86_64 hosted, one CPU, one run each. `stdcio.library`, for libraries without `posixc`, is unchanged and has the old answer. Two tasks of one program without a C library, with different outputs, share one place. A library's end-of-file mark on `stdin` is kept from client to client. A program's file on a number that a foreign socket had held ([S3](s3-numbers.md)) is still open. A server's task that serves many clients has one name.

**For the owner, none urgent for the investigation:**

1. **A library with a base for each client that keeps a number for all** (T07 *each*): is it owed its file (QA-105), or does its declared form say otherwise? *We leaned to the second, without a source. Withdrawn on the same day:* [the form does not say whose a file is](form-is-not-ownership.md).
2. **`dup2()` onto a library's number is refused.** POSIX allows it; today it mixes the files without a word.
3. **Programs linked before**, whose threads say nothing.
4. **`abort()` in a library** (QA-063): the name now says which program is meant. *Whether a library may end it is a question of contract.*

## 8. Other targets

2026-12-29, authorized by the owner. *8.1 was written before the builds and runs.* Same question and same classes as [slice 1, 8.1](slice.md#81-what-is-asked-and-what-is-not): is there an *obstacle*, not: is it fit to be integrated. What x86_64 has shown is not repeated.

### 8.1 What is new for a target, and the predictions

| New in slice 2 | Why a target could refuse it | Prediction |
| --- | --- | --- |
| a loaded library has no input and output of its own (`NIL:`) | m68k sets a library up in the process of `lddemon` | **Q1** as x86_64; *more robust than before, for the set-up asks nothing of the process it runs in* |
| 0 to 2 are the client's, also of one without a C library | on m68k a classic program is entered by a `CallEntry()` of its own, and may have no name | **Q2** as x86_64. *Least certain on m68k* |
| that place goes when the program ends, told by `task.resource` | the end was not told on m68k ([slice 1, 8.7](slice.md#87-the-end-of-a-program-on-m68k-never-told)) | **Q3** no memory lost, on m68k too |
| a second list of locks: states and tables | several CPUs | **Q4** two clients at once in one library, each gets its own; no standstill |
| `CallProgram()`, from slice 1, not run since on PC and AArch64 | - | **Q5** `tleft`, `loadby`, `tsees`, `exits` as before |

**Refuted if** a target needs a rule that x86_64 does not have. Files can not be created in our guest of the native PC (class E, [8.4](slice.md#84-results)), so there the client writes to its output only.

### 8.2 Results

[Runs](evidence/part-2/slice-2-targets.txt), one for each case unless said. PC and AArch64 in QEMU with four virtual CPUs, *exploratory*; m68k in emulation, one CPU.

| | m68k | native PC, SMP | AArch64, SMP | Slice 1 or unchanged AROS |
| --- | --- | --- | --- | --- |
| library's `stdout` and `stderr` reach the client of the moment, also one without a C library | right | right | right | unchanged m68k and PC, slice 1 on AArch64: **lost, and success reported** |
| client's file written by the library, also from a client's thread | right | *no statement* | right | -1 on both |
| library's own log over four clients; its number refused to `dup2()` | right, 63 | *no statement* | right, 63 | log right; `dup2()` replaces it silently |
| `umask()` of library and client apart | right | right | right | unchanged PC: the client's 077 becomes the library's |
| **three clients at once in one library** | *not run: one CPU* | **0 wrong of 60000 calls**, 27000 to 31000 overlaps, four CPUs | **0 wrong of 60000**, 163 to 217 overlaps | not run |
| `loadby`, `tleft`, `tsees`, `tforkx E` | right | right, slices 1 and 2 | right, slices 1 and 2 | as in [slice 1, 8.4](slice.md#84-results) |
| `exits leave`, `nest` | right | *no statement:* its image has no `iffparse.library` | right, slices 1 and 2 | - |

**Q1, Q2, Q5 hold where there is a statement. Q4 holds. Q3 was not measured:** that programs end was seen (`tleft`), memory over many rounds was not counted on these targets. *No target needed a rule of its own.*

**No statement either:** the report on #2100. The commands of these runs write to files, and a redirected opener hides the fault ([7.1](#71-l1-the-new-report-reproduced-and-explained)). On x86_64 it was shown.

*Our own mistakes on the way.* The first round said nothing on two targets: the PC's image has no `z1.library`, and to the AArch64 guest we had added one from an older experimental build, which does not open on the slices. With the one of the card it opens. The second round stopped at `getchar()`, on unchanged AROS too: nobody types. Both rounds were discarded.

### 8.3 F109, narrowed

`tforkx t` stopped on the PC in 10 of 10 guests with slice 1, 8 of 10 with slice 2 and 6 of 10 unchanged. *That looked like our doing, so "it was there before" was not enough.*

A program that looks at the port of the thread, [`tport`](../tests/part-2/tport.c), 20 tries in each guest:

| | unchanged | slice 1 | slice 2 |
| --- | --- | --- | --- |
| the thread ends **together with** its child: guests with the error | 3 of 3 (*a fourth gave no output*) | 3 of 4 | 4 of 4 |
| the thread ends half a second **later** | 0 of 4 | 0 of 4 | 0 of 4 |

- **Shown:** the port's list is whole through `vfork()` and after `_exit()`. The error needs the *end of the parent task beside the end of the child*. With the timing made equal, the systems do not differ visibly. *The numbers are small.*
- **So class A stays**, and the frequency in `tforkx t` is a matter of time. *Which instruction writes into the list is still not known;* to be looked for where exec passes the children of an ended task to its parent.
- **A second thing was mixed in:** the exit code. `main()` waits for a child *of its thread*. It gets the code if the thread ended first and exec had handed the child on, and -1 if the child ended first. *So "right, 4 of 4" in [slice 1, 8.4](slice.md#84-results) was timing, not correctness.* In POSIX any thread of a process may wait for the child. Recorded as F112.

### 8.4 Judgement

**No intrinsic obstacle was found, and no duty had to be moved for a target.** That is viability. *Not qualified:* one run for most cases, emulation only, memory not counted, the PC without files.

## 9. Consolidation

### 9.1 Coherence of the modules

Each now answers one question, and none has to know why another asks:

| Module | Answers | Does not know |
| --- | --- | --- |
| `task.resource` | for whom does this task work, and has that ended? | files, heaps, libraries |
| `dos` | when does a program begin and end? what are its three standard files? | descriptors, C |
| `lddemon` | who asked for this library? | what the library keeps |
| `stdc` | whose is the heap, and when may it go? | files |
| `posixc` | what does this number mean *in this call*? | who loaded what, or why |
| the library | by its declared form: do I have one state, or one for each client? | its clients' C library |

**Where it is not clean yet:** `posixc` keeps a place for programs *without* a C library, and needs the hook of `task.resource` for it. It keeps for `dos` what `dos` knows. *Asking `dos` in each call would remove both; to be tried before this becomes a proposal.* And `stdcio.library` has not taken part: a library that uses only it has the old answer.

### 9.2 Compensations that lost their reason

| Compensation | Where | State |
| --- | --- | --- |
| comparing `pr_ReturnAddr` to tell programs apart | `genmodule` | **gone**, slice 1 |
| `fd_pretend`, `__posixc_inherit()`, `__stdc_inherit()`: handing state on by hand | `posixc`, `stdc` | **gone**, slice 1 |
| one decision for the whole opening | our slice 1 | **gone**, slice 2. *It was ours* |
| the loader's handles kept by a library (T04, #2100) | `posixc` | **gone**, slice 2 |
| own `fprintf()` in Mesa; replaced streams in Nouveau | consumers | *reason gone by reasoning and by our test library.* **Not taken out, so not shown** |
| `EXEC_PARENT`, `PRETEND_CHILD` | `posixc`, `vfork()` | **still there**, 8 and 3 places. `EXEC_PARENT` says that a program was started by `exec()` and takes over. *Fact or compensation: open* |
| Mesa's common allocator | consumer | **has its reason still:** memory of several modules together. [Slice 3](slice-3.md) |

### 9.3 Borders made clear

1. **Opening gives access, and says nothing of whose a thing is.** Slice 1 had joined the two again without noticing.
2. **What exists says by itself whose it is; for what is new, the declared form of the library says it.**
3. **Standard files belong to the program of the moment,** not to who opened first, and not to the library.
4. **To act for a client is not to be the client:** the library writes to its output, but does not take its `umask()`.

### 9.4 What stays open

The [four questions](#76-what-this-says-and-what-it-does-not) stay as they are. *What the slice does in these cases is what its code happens to do, and no argument for an answer.* The question that goes on to [slice 3](slice-3.md) is another one: until when, and for whom.
