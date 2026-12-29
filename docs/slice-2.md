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
| **Mesa: `malloc()` replaced**, the same file in many modules | "a ralloc object allocated in one module and freed in another" | a block goes back to where it came from: *held by slice 1*. And how long, if *different programs* loaded the modules: [G3](memory-after-a-library.md), slice 3 |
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

**Numbers** then have to be unique between a library and its clients. `fd.library` gives each number above 2 once in the system. Only `dup2()` can break it. So a library takes its numbers *from the top of the set of 64 downwards*, and `dup2()` to such a number is refused. *Both together:* no new range, `select()` works, and a program that names a small number is not refused.

## 5. The open point: whose is a file that a library makes in a client's call?

*Mesa's log, opened when the first client calls, must outlive that client. A file that `gzopen()` opens for a client, and that the client forgets, should not.* From silent source the two look the same. Two rules are tried, by a switch; **neither is chosen:**

| | Rule | For it | Against it |
| --- | --- | --- | --- |
| **form** | the declared form of the library says it: one base, the library's; a base for each client, the client's | the author has *said* something; as unchanged AROS and slice 1; what a client forgets goes with it | Mesa has a base for each client and a log for all: T07 *each* fails |
| **code** | the module whose code calls, as for new blocks | one rule for blocks and files; T07 passes | a forgotten file, *and its lock*, stays until the library goes |

*Is there a right answer?* **Expected: not from silent source.** Then it is a limit of the same kind as for memory, and the library has to be able to *say* it. That would be for the owner.

## 6. Predictions, and what refutes

| | Prediction |
| --- | --- |
| **L1** | *Slice 1 as it is:* after `freetype2`, `egl` or Mesa was opened and closed by a program in the same Shell, later programs' output arrives. On unchanged AROS it is lost |
| **L2** | *Slice 1 as it is:* `stderr` of a library with one base goes to the output of whoever *loaded* it, also after that one has ended. **A fault of slice 1**, and the thing Mesa avoids |
| **L3** | Slice 2: T08 *a* to *d*, T20 *l*, T23 *c*, T29 *c* pass for *one*; T07 *one* and T08 *each*, *z1* stay |
| **L4** | Slice 2: `stderr` of a library reaches the client that calls, each in turn, also one without a C library; in a thread of the library it goes nowhere and harms nobody |
| **L5** | T07 *each* passes with *code* and fails with *form*; a file forgotten by the client is closed at its end with *form* and stays with *code*. *So neither rule passes both* |
| **L6** | Nothing of slice 1 gets worse, and no compensation is needed for a single library |

**Refuted if** a library needs to know which client it serves beyond the name that the task has already; if "own table first, then the client's" gives a wrong file where nobody has used `dup2()`; if a real library works on unchanged AROS and not here, for a reason of the design; or if the same help is needed in several libraries.

**Weakest, by our own judgement:** callbacks and a library that calls another library for its client: `freetype2` calls `z1`. The task's name is still the client's there, so it should hold; *not shown.* And a task that serves *many* clients (a server process) has one name only.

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
