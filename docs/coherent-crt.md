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

**One sentence:** *a base gives access; a context holds state; a context belongs to one identity that is said, not guessed; and it ends when that identity ends.*

| Component | Holds, and answers for | Does not know |
| --- | --- | --- |
| **exec** | tasks, memory; that a task has stopped | programs, libraries' clients, C |
| **dos** | a program begins and ends; its code is still in use | what a C library is |
| **`lddemon`** | a module is set up, is loaded, has gone | who holds blocks |
| **`task.resource`** | carries the name "for whom this task works now" and the news of ends. *It decides nothing* | what is done with it |
| **`libpthread`** | a thread works for *that* program; when it has left | `posixc`, bases, files |
| **genmodule** | gives access: tables and bases, as declared | programs, heaps, return addresses |
| **startup code** | says "this is a program with a C library", and gives back what it opened | how contexts are kept |
| **`stdc`, `stdcio`, `posixc`** | each its own context: heap; streams, environment; files, `umask`, signals. **Life and policy of what it holds are its own** | each other's contents; who loaded whom |

*Borders.* Names and news go one way, from below upwards. No component asks another for a guess. Of the C libraries, `posixc` rests on `stdcio` and `stdc`, never the other way round. **There is no common account of ownership:** what is common is only the name and the end.

### Which state belongs to which identity

| Identity | State | Ends |
| --- | --- | --- |
| **thread** | `errno`, buffers of results, conversion states, own path buffer | with the thread |
| **program, or a module for itself** | heap, streams, files, environment, `atexit()`, signals, `umask`, locale | with the program, or when the module goes |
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
| **H3, H7** | a context has one end, told once by who knows it |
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
