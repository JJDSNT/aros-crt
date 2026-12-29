# A coherent C library: which component holds what, and for whom

2026-12-29. The central question of the synthesis, as put by the owner: *how can the architectural intention of AROS be given form by a more coherent organization of its components, with our invariants kept and without taking the system's character away?* **A proposal for deliberation. By reading, on what was run before; no contract changed, nothing built for it.** Builds on [which duty belongs to whom](responsibilities.md).

## 1. The knot

`OpenLibrary()` on a C library gives a *base*. In AROS that base is three things at once ([seen before](architectural-basis.md), as a description):

| Role | Question | By its nature |
| --- | --- | --- |
| **access** | how do I call the functions? | the classic contract: whoever opens gets a base, and closes it |
| **identity** | for whom does this call work? | a fact about a program, a module or a thread |
| **state** | files, heap, `atexit()`, `umask` | belongs to that identity, and ends with it |

**Access is in order. The other two hang on it, though they do not follow from it.** One program may have several bases (`stdcio` and `posixc` open `stdc` for themselves). Many threads need access and are no new program. A module works in many tasks and stays the same.

## 2. AROS is untying it already, one field at a time

Read in `5e0716c030`. Each of these gives back to a *program* or a *thread* something that the base had bound to an opening:

| In the code | Unties |
| --- | --- |
| `memctx` in `stdc` (#1809) | the heap, from the base to the program; `lc_global` in it: the locale as well |
| `fd_owner` in `posixc` | the table of files, from the thread's base to the program's |
| `fd_pretend_owner`, `fd_pretend_task` | the same for the child of `vfork()` |
| `own_stdcbase`, `__posixc_publish_stdbases()`, `__posixc_inherit_mempool()`, `exec_oldstdcbase` | which `stdc` is *the program's* |
| hooks that open a `posixc` base in each thread | access for a thread, which then has to be led back to the program's files and heap |
| `upath_task`, `opener_task`, `startup_task`, `errno` of threads | what is the thread's own |

**These are not separate problems. They are one separation, made in many places, each with its own way to find out who is who.** That is the lack of coherence. *And it is a direction that AROS itself has taken:* we would name it, not bring it in.

The same line runs through its history: 2011 took the state out of the task; 2013 gave a module a base of its own; 2026 made one heap for the bases of a program. Each step moved state to a better place, and kept the base as the place where identity is guessed.

## 3. The organization proposed

> **Revised after the owner's [reservation](contract-decisions.md#2026-12-29-access-identity-and-state-an-end-is-not-the-end-of-everything).** The first form said that a context ends when its identity ends. *That joined two things that our work on life and ownership had kept apart.*

**One sentence:** *a base gives access; a context holds state for one identity, which is said and not guessed; when the identity ends, its context is closed; what still has a legitimate holder lives on, until that holder is done.*

| Three moments | Means | Who knows |
| --- | --- | --- |
| **the identity ends** | nobody works in this name any more; no new state for it | `dos`, `lddemon`, `libpthread` |
| **the context is closed** | what belongs to the identity alone is ended in order: `atexit()`, streams written out, files closed | the C library concerned |
| **a resource goes** | its last legitimate holder is done, or it is given back | the service that keeps this kind |

*This table is a poorer form of rule [E1](task-life-contract.md#the-end-of-a-run), which is in force:* **logical end, withdrawal, release.** It lacks the withdrawal (nobody without a right finds the state any more, before another program begins in the task), and its first line is wrong where a thread goes on after `main()`. *E1 counts.*

They may come together, as for a program without threads; they need not. Blocks of a module that has gone (H1, G2, G3), files that a child has inherited, and the code of a program whose thread goes on are the known cases where they part. *Who counts as a holder is a question of the contract for each kind of resource, and is not answered by the end of an identity.*

| Component | Holds, and answers for | Does not know |
| --- | --- | --- |
| **exec** | tasks, memory; that a task has stopped | programs, libraries' clients, C |
| **dos** | a program begins and ends; its code is still in use | what a C library is |
| **`lddemon`** | a module is set up, is loaded, has gone | who holds blocks |
| **`task.resource`** | carries the name "for whom this task works now" and the news of ends. *It decides nothing* | what is done with it |
| **`libpthread`** | a thread works for *that* program; when it has left | `posixc`, bases, files |
| **genmodule** | gives access: tables and bases, as declared | programs, heaps, return addresses |
| **startup code** | says "this is a program with a C library", and gives back what it opened | how contexts are kept |
| **`stdc`, `stdcio`, `posixc`** | each its own context: heap; streams; files, `umask`, signals. **Life and policy of what it holds are its own** | each other's contents; who loaded whom |

*Borders.* Names and news go one way, from below upwards. No component asks another for a guess. Of the C libraries, `posixc` rests on `stdcio` and `stdc`, never the other way round. **There is no common account of ownership:** what is common is only the name and the end.

### Which state belongs to which identity

| Identity | State | Ends |
| --- | --- | --- |
| **thread** | `errno`, buffers of results, conversion states, own path buffer | with the thread |
| **program, or a module for itself** | heap, streams, files, `atexit()`, signals, `umask`, locale | with the program, or when the module goes |
| **process**, *kept by `dos`* | variables of `setenv()` (`pr_LocalVars`), current directory | with the process. *Found by [running](#8-the-thread-of-a-program-run): not the C library's to hold, and so apart for each thread today* |
| **opening** | what a library declares per client; *for `stdc` also today's rule that who opens it by a call of his own gets a state of his own* | with the closing |

The third line is a limit of the proposal: a separate opening is a legitimate behaviour today and stays (principle 12). So a base has a context of its own **or joins one**, and *joining is said* by who knows it: startup code, `libpthread`, `vfork()`, the C libraries among themselves.

## 4. What this would make superfluous

Each of them exists only because identity is found through the base:

- return addresses and stored tasks as signs of a program;
- a base opened in each thread, with registry, and `fd_owner` to lead back from it;
- exchanging and publishing `stdc` bases inside `posixc`;
- looking for a heap by a slot *and* by a module's number, as **our own synthesis still does**;
- outside the C library: ways out of the first client's state in modules ([families 2.1 and 2.2](workaround-patterns.md)).

**The present synthesis is not yet this organization.** It has the names, the news and the rules of life for the *heap*. The context is there for one kind of state only, beside the old ways.

## 5. The invariants in this form

| | |
| --- | --- |
| **G1** | the module's context is its own from its set-up on, whoever loaded it |
| **H3, H7** | an identity has one end, told once by who knows it. What its context leaves to holders comes back with the last of them |
| **H2, F20** | a block knows its context, so `free()` does not ask who calls |
| **H5, H6** | the first context of a program or module comes with an allocation that is made today as well. *Not shown for `posixc`* |
| **G2, G3, H8** | **stay open, and have one place:** the rule in `stdc` for a heap whose module has gone. No other component sees the answer. *The organization does not decide it and does not need it decided* |
| **classic contract** | opening, closing and vectors unchanged; exec and dos keep no account for programs; what a program opens itself stays its own business |

## 6. What may refute it

1. **State that fits no single identity.** Candidates: `vfork()`, where one task is two programs for a while; the current directory, which belongs to a process and so to a thread.
2. **Behaviour that changes for threads.** A thread's base has streams of its own today. If it joins the program's, that can be seen. *To be compared with the unchanged system before anything else.*
3. **A call that says nothing:** a module that opens its C library by hand in a client's call (F99). *Hypothesis:* where genmodule writes the opening (`rellib`, automatic opening), the generated code knows the module and can say it. Then only openings by hand are left. For these no organization finds the answer.
4. **The way to the context.** In calls with C arguments something has to lead there, on every call, also on m68k. The base is at hand and can point to it; that has to be shown for threads that use the program's base at the same time on several CPUs.
5. **Public fields of the bases** that programs read by themselves.

**Alternatives.** *Case by case, as today:* each repair is right and adds one more way to guess. *One owner object for all kinds* (parts 1 and 2): makes the relations exact, but puts the policy of each service into a common account, against [what we found about duties](responsibilities.md). *This one* takes the exact rules of the second and leaves the policy where the resource is.

## 7. How to go on

One vertical piece through all components, not a new layer: **the thread of a program with `posixc`.** It touches identity (`libpthread` says for whom), access (the program's base) and state (files, `errno`), and has a clear expectation: the hooks and `fd_owner` lose their reason. Points 1 and 2 of section 6 are judged there first. If it holds, `vfork()` and `exec` follow; if not, we learn which role can not be separated.

## 8. The thread of a program, run

Hosted x86_64, one CPU, **unchanged AROS**; [output](evidence/part-2/thread-sees.txt), tests [`tsees`](../tests/part-2/tsees.c), [`tlibuse`](../tests/part-2/tlibuse.c). *An instrument to judge the organization, no repair.* Nothing in AROS was built for it: the hook was taken out of its public list while the program ran, and a program was linked with [another table of bases](../tests/part-2/progbases.c). Predictions were written before the runs; what was not predicted is marked.

AROS has two ways for a thread to reach its bases, by how the program was linked:

| A thread does it, the program looks after its end | **usual**: calls go through the program's base | **relative** (`relbases.o`): each task opens a base | **relative, with the program's bases** (trial) |
| --- | --- | --- | --- |
| `stdout`, `umask()` | shared | **apart** | shared |
| number of a file; block of `malloc()` | shared | shared, *by `fd_owner` and by joining the pool* | shared |
| stream opened by the thread, closed by the program | works | **trap** (*not predicted*) | works |
| `atexit()` | runs | **accepted, and never runs** (*not predicted*) | runs |
| `errno` | apart, as it must | apart | apart |
| `setenv()` | *apart* (*not predicted*) | apart | apart |
| `chdir()` | apart | apart | apart |
| memory missing after ten threads | 8 KB | **333 KB** | 8 KB |
| **the same without the hook** | **the same**, some 33 KB less for each living thread | **the heap is not shared any more: trap** | **the same**, 33 KB less |

**A thread made by a library**, linked as usual: streams, `umask`, files and blocks are the library's, `errno` apart; the same with and without the hook, *also after the program that had loaded the library has ended.*

### What it says about the organization

1. **Where threads use the base of their program, AROS already is as section 3 wants it,** and `errno` shows that what belongs to the thread needs no base of its own.
2. **Where each thread gets a base, compensations are needed and do not suffice.** `fd_owner` and the joining of the pool mend two kinds of state; streams, `atexit()` and `umask` are left. *One cause, not four faults.* The trap: `fclose()` gives the stream back to the pool of the base that calls (read); the same pattern as F20 and F22.
3. **With access through the program's base the same calls are right, and the hook has no task left** in these cases. The simpler form follows from the place of the identity; it was not looked for.
4. **It corrected the proposal once:** variables and directory are kept by `dos` for each process. That is a classic contract, not a slip of the C library. POSIX wants them shared; *a question of its own, not decided here.*
5. **It says nothing for or against G2, G3 and H8,** as expected.

### The three lines

The usual program behaves alike in M, in parts 1 and 2 and in the synthesis: none has touched this. *All three carry the bases for each thread along.* From O comes the lesson about the end, now in section 3: a program's end is not the end of what a thread still uses. From M the block that knows its place, which is what `fclose()` lacks. From P that the fact is said by who knows it.

### What it does not show

- **Modules with relative bases** whose own threads call the C library: run since, [section 9](#9-first-attempt-to-refute-threads-of-a-module-with-relative-bases).
- A thread that outlives its program and `vfork()`: run since, sections 10 and 11. Threads that open `posixc` by their own call, which get another base in every form.
- Several CPUs; many threads in one base at the same time. *The usual program does that today already, but it was not strained here.*
- Programs whose data is shared by several runs: the trial's single table is not for them. There the way has to go by the name of the run.
- Why relative linking was brought in: its text says that a thread finds the program's pointer empty. *We did not see that with the usual linking.* There may be a case that we do not know.

## 9. First attempt to refute: threads of a module with relative bases

Hosted x86_64, one CPU, unchanged AROS; [predictions, output, and what was void](evidence/part-2/module-threads.txt). One library, [`tlib`](../tests/part-2/tlib.sh), linked in four forms. Only the test libraries got a [changed `pthread_create()`](../tests/part-2/pthread-says-base.patch).

**The start was known already.** With one base for the library all is right. With a base for each opener or each task, the thread crashes before its first own instruction: that is [F54](libpthread-in-libraries.md). A call *into* such a library brings the base along each time; a thread made *by* the library came in through no call, and nobody told it. For F54 the owner decided that a thread gets **the library's own base**, since the client may end first. We ran that rule and the other one, the base in whose call the thread was made:

| Library with a base for each opener; its loader has ended | the maker's base | the library's own base |
| --- | --- | --- |
| streams, `umask()`, numbers of files | shared with the call | **apart**; the number is not valid in the call |
| stream or block of the thread, given back in the call | works | **refused; trap** |
| the client closes while the thread still works | **trap** | goes on |
| without the hook of `posixc` | the same | the same |

If the client has loaded the library itself, the own base gives the left column too, except that the thread goes on: `posixc` has one base for each *task*, and loader and client are then the same. **So with the own base it depends on who happened to load the library.**

### What it says

1. **The proposal is not refuted here, but was incomplete.** Two questions are answered by one pointer today: *for whom does the thread work*, and *how long does what it uses live*. Each rule answers one and fails at the other. *This is the owner's reservation, met in a run.*
2. **Saying the identity is needed and not enough.** The thread has to count as a holder as well. That this gives both columns their right half is *a prediction, not shown*: it is for the slice.
3. ~~Which of the two is meant when nothing is said is a question for the rules.~~ *Wrong, corrected the same day after a remark of the owner:* **it was decided and shown already.** A library's thread works for the library until something else is said, and for whom is asked for each *piece of work*, not once for a thread ([contract](task-life-contract.md#whose-is-a-task), W1 to W4; [three roles](design-part-1.md#creator-responsible-beneficiary)). *So "the maker's base for the whole life of the thread", our trial, is no candidate:* wrong for a pool of workers. See [section 12](#12-the-three-together-and-what-we-knew-before).
4. **A library with a base for each task or opener works in the identity of its client,** as far as the C library goes. For `bz2`, whose calls take a `FILE *` of the client, that is a legitimate use to be kept. One C library context for each module would break it.
5. **Compensations:** the hook could go in every case, with no difference. `fd_owner` was *not* taken out, so nothing is said about it here.

### Not shown

Several CPUs; real libraries (`z1`, `lzma`, `bz2` and `usergroup` have `norootrellibs`, so their own base has no C library at all, F58); a library that is unloaded while its thread runs.

## 10. Second attempt: a thread that goes on after its program

Hosted x86_64, one CPU; [predictions and output](evidence/part-2/ends-and-vfork.txt), [`tlast`](../tests/part-2/tlast.c). For the code and the libraries this was answered in [who leaves last](who-leaves-last.md). Here the *state* is asked for.

| `main()` leaves by | Unchanged AROS |
| --- | --- |
| `return`, `exit()` | the exit functions run at once; the thread works on for 2 s, with stream, number of a file, `malloc()` and the program's block all right; the program waits for it |
| `return`, thread can be cancelled | the same order; its cleanup function can still write |
| `Exit()`, code kept | right, but 4, 2 and 1 bases stay for good. M: the same. Parts 1 and 2: **crash.** Synthesis: **right, and nothing stays** |
| `pthread_exit()` | **does not end** (F106). POSIX: the program lives until its last thread. AROS's own text promises the function to created threads only |
| the *thread* calls `exit()` | only the thread ends; the program is asked to break. *Known, by design of the source* |

**Not refuted.** End and release fall apart by themselves in the most ordinary case: the exit functions are over while a thread still writes. What has to be told is the *logical end*; the last user then releases.

**A tension with our own contract, for the owner.** [T3](task-life-contract.md#tasks-at-the-end-of-a-run) says that a surviving task keeps its *memory*, but that files not handed to it are closed. After `Exit()` unchanged AROS keeps them open and usable, and so does the synthesis. T3 is of 26 December, the rule that legitimate behaviour is kept (principle 12) of the 27th. *We do not decide which gives way.*

## 11. Third attempt: `vfork()`

[`tfork`](../tests/part-2/tfork.c). The child works on its parent's task until `_exit()`.

| State that the child changes | In the parent, unchanged AROS and all three lines |
| --- | --- |
| numbers of files, directory | apart |
| `umask()`, `signal()`, `setenv()`, `atexit()` | **stay in the parent** (POSIX leaves it open; `umask()` [known](crt-contracts.md)) |
| a block of `malloc()` | whole in the parent. *`vfork()`'s own text says that the child has a heap of its own, removed at `_exit()`* |
| a stream | object there, its number gone: writing and closing fail |
| **another thread of the program, meanwhile** | right table of files; but **the child's `umask()` and the child's `getpid()`** (F107) |

**This refutes one sentence of ours:** that a base points to its context. *One base serves two identities at the same moment.* Files are right only because `fd_pretend_task` names the task; what is found through the base alone is wrong for the other thread.

> *Made precise the same day:* the base also says **which module calls**, and that is a fact of its own. [Rules of state](rules-of-state.md).

**So: the base says which C library, the name for whom the task works now says whose state.** With that the child is no special case: its task works for the child, then for the parent again. No state was found that can neither be copied, nor stay, nor be the thread's. *Whether the child's heap follows the text or today's behaviour is a question of contract.*

## 12. The three together, and what we knew before

Asked by the owner: do we use what we had? *Partly not.* Roles and ends were [decided](task-life-contract.md) and [run](design-part-1.md#creator-responsible-beneficiary) on 26 and 27 December, on x86_64, m68k and AArch64 with four CPUs.

| | |
| --- | --- |
| **Stays valid** | creator, responsible, beneficiary and context are four questions; the creator decides none. Said by the library for each job (`BeginTaskContext()`), ended with it; nothing said: the library. Three steps of an end. A client that is worked for is held |
| **New** | **1.** What it costs that state hangs on the base. "The library's own base" is *not* its own state: `posixc` has one for each task, so it is that of whoever loaded the library (rule W5 broken, seen in a run). **2.** The surviving thread seen for each kind of state. **3.** `vfork()` is a beneficiary for a time, by the same operation |
| **To be revised** | *ours of today:* the three moments, the base that points to the context, the open question of section 9. *Ours of part 1:* its limit "**changing the context does not change the base in use**". It was taken for a matter of rules; it is one of *where state lies*. *Perhaps T3,* see section 10 |

**`errno` shows the way already.** Since step 5 of part 1 it is found through the name and not through the base: a context on top has its own, and afterwards the old one is back, on the same three targets ([results](design-part-1.md#step-5-results)). *The slice would do for heap, streams, files and `umask` what was done for `errno`.* That this works for them is not shown.

### Who is responsible for what

| Question | Answered by | Seen where it is missing |
| --- | --- | --- |
| **which C library?** (access) | genmodule, startup code: the base | F54: a thread without a base |
| **for whom now?** (identity) | whoever knows: `dos` for a program, `libpthread` for its threads, the library for a job, `vfork()` for the child. Carried by `task.resource` | sections 9 and 11: guessed from the base |
| **what is it?** (state) | the C library concerned, for each name | `umask()` and streams, wherever a base stands for a name |
| **until when?** (life) | logical end: who knows it; release: who keeps the resource, after its last legitimate user | parts 1 and 2 after `Exit()` |

**The same fault in all three:** *one pointer to a base answers all four questions.* No mechanism for threads is needed beside this, nor one for `vfork()`.

### The compensating mechanisms, by the owner's [criterion](contract-decisions.md#2026-12-29-refute-first-then-build-once-what-a-compensation-that-stays-has-to-show)

| | Behind it | Expected in the slice |
| --- | --- | --- |
| hook of `posixc` for threads | none of its own seen: taken out in every case but one, no difference. *The exception:* programs linked with `relbases.o`, where the heap depends on it | goes, together with `relbases.o`'s base for each task |
| `fd_owner` | leads from a wrong base to the right table | goes. *Not taken out yet* |
| `fd_pretend_owner`, `fd_pretend_task` | **a legitimate duty:** the name of the task, for one kind of state | the duty stays, for all kinds; the special form goes |

*If one of them has to stay, that counts against the proposal until its own duty is shown.*

### Still able to refute it

The way to state by name on every call: its price, above all on m68k, and what happens without memory. Many threads and several CPUs. Calls with no name at all: a plain task with a borrowed base. Separate openings, which keep a state of their own today. *All of this section is one CPU, x86_64, but for what is quoted from part 1.*
