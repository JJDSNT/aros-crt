# The slice: design and predictions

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
