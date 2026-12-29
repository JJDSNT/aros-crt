# The slice: design, predictions and results

> **Result, 2026-12-29 ([section 6](#6-results)):** the identities hold. **By itself the organization does not suffice:** it says *whose* a state is, not *how long* it must last. A block of an unloaded library is lost to the program that had loaded the library; unchanged AROS keeps it. One of the refuting cases of section 5 has thus occurred.

2026-12-29, written before the code. An experiment authorized by the owner ([decision](contract-decisions.md#2026-12-29-the-rules-of-state-and-the-slice)), on the branch `slice`, from unchanged AROS `5e0716c030`. *In no base.* Its question: does the [organization by three facts](rules-of-state.md) hold together as a whole? It is not there to prove itself right.

## 1. What is taken over, and what is new

| Part | Where from |
| --- | --- |
| who works: a number for each run of a program; a loaded library under its own; words of a task put back after a program | synthesis, unchanged (`task.resource`, `dos`, `lddemon`) |
| when it ends: news of an end; what to do after `Exit()`; code kept for threads that go on | synthesis, unchanged (`dos`, startup code, `libpthread`) |
| **`libpthread` says for whom its thread works** | new: the name of the program, or of the library that it is linked into (W1 to W4) |
| **`vfork()` says for whom the task works** | new: the name of the child, and back |
| **the C library's state** | new |

## 2. Two finders, no more

| | Finds | Used for |
| --- | --- | --- |
| **by name** | the state of the one for whom the task works. *A library's own opening stays with the library's, as today: the open question of rules-of-state 6.2 is not decided here.* Without a name: the state of the opening (S3) | numbers of files, `umask()`, directory, signal mask, who the process is |
| **by module** | the state of the opening through which the call comes; **while the task works for a `vfork()` child of that very program: the child's** | new blocks, exit functions, signal functions, end of the program |

**First result, before any run: the hypothesis "one fact for each state" does not hold.** The child's heap needs two facts: *which module* calls (a library that is called meanwhile must not put its own data into the child's heap) *and for whom* (the child, not its parent). `fclose()` in the child needs two as well: the stream says that it is the parent's, the name says whose number is to be closed.

## 3. What goes, in the same step

`__threadhook.c` and its list `crt.thread-hooks.v1`; the base for each task in `relbases.o`; `fd_owner`; `fd_pretend_owner` and `fd_pretend_task`; `PRETEND_CHILD`; `VFORK_PARENT`; the exchange of `StdCBase`; the task slot of `memctx`; `__stdc_inherit_mempool()`. *Expected to stay:* `EXEC_PARENT` (nobody says yet that a program is started by `exec()`), and the separate path buffer. **Each that stays counts against the proposal, until a duty of its own is shown.**

## 4. The heap of the `vfork()` child: two forms, not decided

By the owner on 2026-12-29: both forms are tried, and judged by coherence and guarantees; *what exists is no oracle; no final decision before the evidence is together.* Three things have to be told apart:

| | What it is | Seen where |
| --- | --- | --- |
| **legitimate need** | the child has a state of its own, and its acts do not stay in the parent | git's patch leaves out three calls for want of it |
| **adaptation** | `vfork()` put where `fork()` was meant; the program does not know that the memory is shared | find, tar, Python |
| **transfer** | the child asks for a block, and the parent *knowingly* takes over the duty to free it | Perl on Unix: ["free any memory malloced by child on vfork"](https://github.com/Perl/perl5/blob/perl-5.8.0/util.c#L2168). *No program of AROS was found that does it: the port of Perl refuses `fork()`* |

The third is our old subject: a right that is handed on, and that the system can not see (S5, H1).

| | **A:** heap of the child, gone with it | **B:** heap of the program |
| --- | --- | --- |
| need | met | not met: what the child forgets stays in the parent |
| adaptation | the parent is left with a pointer to nothing | works, by accident |
| transfer | **impossible** | possible |
| our text ("the heap will be removed") | kept | broken |

*Neither meets all three.* A third form shows itself: the child's heap is its own while it lives, and at `_exit()` what is still out **passes to the parent** instead of being freed. It would keep identity apart from the life of the resource, but break the text of 2013. *Noted, not built: it is for the owner.*

## 5. Predictions

| | | Unchanged | Slice |
| --- | --- | --- | --- |
| **V1** | `tsees`, program and `_rel` form | right in the first; stream traps, `atexit()` lost in the second | right in both, also with `H` |
| **V2** | `tfork`: umask, signal, `atexit()` of the child | stay in the parent | do not |
| **V3** | `tfork w`: another thread meanwhile | sees the child's umask and `getpid()` | sees the parent's |
| **V4** | `tfork v`, `setenv()` | stays in the parent | **the same**: variables are kept by `dos`, not touched |
| **V5** | `tfork m`, the parent uses the child's block | works | A: not to be trusted; B: works |
| **V6** | `tforkm g l d` | right | right: a block goes back to its origin |
| **V7** | `tlast X` | works on; bases stay | works on; files closed after the last thread, nothing stays |
| **V8** | `tlast r e x` | as recorded | the same (T1) |
| **V9** | ten waiting threads | about 333 KB in the `_rel` form | no base for each thread |
| **V10** | `errno` in a child that a thread made | touches the main task's | does not |

**What would refute the organization, not only the code:** a compensation of section 3 that has to come back; a call for which no finder is right; a state that a legitimate user needs and that goes at the logical end.

## 6. Results

x86_64 hosted, one CPU. Sections 1 to 5 stand as they were before the runs. [Runs](evidence/part-2/slice-runs.txt), [patch](../patches/part-2/experiments/slice.diff). *Nothing is shown for m68k, AArch64 or several CPUs.*

### 6.1 The predictions

| | Outcome |
| --- | --- |
| **V1** threads, both forms | holds, also `H` |
| **V2** umask, signal, `atexit()` of the child | holds. More than predicted: the program started by `exec()` gets the child's `umask()` (077; unchanged 022), the child's exit function runs at *its* `exit()`, a child of the child works |
| **V3** another thread meanwhile | holds |
| **V4** `setenv()` | holds: stays in the parent |
| **V5** the parent uses the child's block | holds |
| **V6** mixed calls | holds, with both heaps |
| **V7** `Exit()` with a thread left | holds in both forms: works on, no base stays |
| **V8** `return`, `exit()` | holds for `r`, `e`, `x`; cancelled threads (`c`) not run |
| **V9** ten threads, `_rel` form | holds: 8 KB missing afterwards (unchanged 340 KB). A thread itself still takes 266 KB |
| **V10** `errno` in a thread's child | **our prediction about unchanged AROS was wrong:** `errno` of `main()` stays there too |

### 6.2 What speaks against it: whose, but not how long

| A block of a library that is unloaded; the program that had loaded it lives (G2) | Unchanged | Synthesis | Slice |
| --- | --- | --- | --- |
| suite, `T30 v_one`, two verdicts | pass | pass | **fail** |
| `play`, seed 3: lost | 0 of 4 | 0 of 4 | **4 of 4** |
| `play`, seed 1, threads and `Exit()`: lost | *does not run* | 0 of 3 | **3 of 3** |

**Mechanism.** Unchanged AROS finds the heap by the *task*. A library loaded in the program's task thereby uses the program's heap, and its blocks outlive it. We took that way of finding out, as a compensation, and gave the library a heap of its own; it goes with the library. The design had not said so: our omission.

**What follows.** The task slot did two things. As a means of *finding* it was a guess, and is not needed. As a means of *keeping* it met a legitimate duty that nobody else took over. That is the case the owner asked us to look for: a compensation whose removal shows an insufficiency. It need not come back in its old form; the synthesis keeps the block by saying who holds it. **Identity finds a state; custody decides its end.** *That both fit together in one organization is a hypothesis until it is built.*

### 6.3 The heap of the `vfork()` child

| | Unchanged, the three lines | A: its own | B: the program's |
| --- | --- | --- | --- |
| **need:** 200 children forget 30000 bytes each | 6800 KB stay | **0** | 6800 KB stay |
| **adaptation:** the child enlarges a block of the parent | whole | **lost** | whole |
| **transfer:** the parent uses and frees the child's block | works | **impossible** | works |

*Synthesis, need: 6799 KB.* Neither form gives all. A cuts off a transfer that nobody can announce; B can not tell a forgotten block from one handed on. The question looks like that of 6.2: *who holds the block when its maker has ended?* The third form (what is still out at `_exit()` passes to the parent) answers it by a rule, but then forgotten blocks stay in the parent as in B. So **no form meets need and transfer both, as long as the transfer is not said**. *Not decided.*

### 6.4 Suite 2.7, one run

Main part: the same verdicts as the synthesis; against unchanged AROS seven better, two worse (`T08 a_one`, `d_one`: a library with its own identity does not reach the client's file, [known](qualification-2.md#why-t08-d-passes-upstream), question 6.2 of the rules of state). Complement: against the synthesis worse in `T30 v_one`, above. The `T20 r` cases no longer crash, but **fail**: not looked into. `T20 l_one`, `T23 c_one` and `T29 c_one` are without verdict because their control does not pass; so in the synthesis too.

### 6.5 Cost

Nanoseconds for a call, main task, two runs: unchanged / slice / synthesis.

| `malloc()`+`free()` | `umask()` | `fcntl()` | `getpid()` | `errno` |
| --- | --- | --- | --- | --- |
| 180, 187 / 189, 186 / 190, 182 | 7 / **20** / 8 | 142 / **163** / 146 | 10 / **16** / 10 | 12 / **20** / 19 |

About 10 to 20 ns for each question by name. *Hosted, one machine; m68k is not measured, and there it matters more.*

### 6.6 Seen on the way, in unchanged AROS

- A failed `exec()` in the child: `errno` is 0, the exit code of a following `_exit(9)` arrives as 0, and a second `exec()` never ends (F108). The slice has it too.
- `vfork()` in a thread after an `exec()`: now and then an unexpected DOS packet stops the thread (F109). Also seen in slice and synthesis; cause not known.

### 6.7 Limits, and what is next

Not run: several CPUs, m68k, AArch64, a cancelled thread, the suite more than once. Proposed next, still as an experiment: put the synthesis's custody of blocks into the slice, and see whether 6.2 closes without a new special case.
