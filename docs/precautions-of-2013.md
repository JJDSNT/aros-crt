# "When certain precautions are made": what 2013 wanted, gave, and could not do

Asked by the project owner on 2026-12-29. In September 2013 the C library was split, and [the commit](https://github.com/aros-development-team/AROS/commit/8c3271ac59) says of modules: *"Default is to not link modules with it but because these libraries are now peropenerbase they can be added to libraries when certain precautions are made."* **Were these precautions legitimate conditions of the architecture, or limits of the implementation? Is our work an evolution of the same aim?** The second is a hypothesis here, not a premise.

*Read* means history and documentation of AROS. *Run* means hosted x86_64, one CPU ([output](evidence/part-2/precautions-2013.txt)). The commit does not list the precautions. **That the texts below are what it meant is our inference.**

## 1. In short

- **Both.** The condition behind the precautions is legitimate: *a library that uses the C library needs an identity of its own there.* Most of what a programmer had to **do** for it was circumstance: genmodule took over much of it between 2011 and 2013.
- **The aim** was a C library that is a library like any other, usable by modules in their own name. **Our G1 is that aim.**
- **The hypothesis holds for G1 and not for G2 or G3.** Those were no aims of 2013 that remained out of reach. *Corrected the same day:* a common `free()` was an aim, [built in 2001 and taken back](possible-then-possible-now.md#3-2001-we-had-read-it-and-not-understood-it). By that design a library's blocks go with the library, always.
- **G2 is two months old.** From 2013 to October 2026 no block outlived its library. That speaks about its *ground*, not about its worth.

## 2. The intention

| | Read | What it says |
| --- | --- | --- |
| 2006 | [application manual](https://github.com/aros-development-team/documentation/commit/8f0fd39) | a library with a per-opener base "will return a unique libbase to another library", other than the program's; "programmers of libraries with a per-opener libbase have to take this into account" |
| 2009 | [`sharecontextwithchild()`](https://github.com/aros-development-team/AROS/commit/a7009a93ee) | the opposite wish: a parent *shares* its C context with a child. Else freeing the other's block ends "with GURU during free". The child may not live longer than the parent |
| 2010 | [ABI V1, draft](https://github.com/aros-development-team/documentation/commit/753c815) | `arosc.library` "will behave as any other shared library" and keep "all its state in it's own per-opener/per-task libbase"; a part of it fit for ROM; the POSIX part optional, "real amiga programs should not need this library" |
| 2010 | [`arosc_emul.c`](https://github.com/aros-development-team/AROS/commit/f3c59e0f31), for Gallium | **the need, met by a workaround:** the context of `arosc.library` "is bound with caller task and gets destroyed when the task exits", after which "the module becomes instable". So the module brought its own `malloc()` |
| undated | [discussion on ABI V1, copy at Wikibooks](https://en.wikibooks.org/wiki/Aros/Developer/ABIv1) | two bases in one task could serve "a shared library so that it's malloc allocates from another heap then the malloc inside the main program itself. **Another library could choose to share the libbase**", so that its output is the program's. *And:* "I think we can live without it" |
| 2013 | [the workaround goes](https://github.com/aros-development-team/AROS/commit/0e26c16cb9) | "modules can have their own private libbase for these libraries" |

**So the aim, in our words:** the state of the C library belongs to *who opened it*, not to the task that happens to call. A module can then have its own. Sharing the client's state was seen as the other choice. *Corrected the same day:* it was not left aside. `posixc` has a base for each task, so a library that opens it in a program's task shares the program's; `stdc` is private. [What was thought dispensable belonged to another alternative](parallels-by-question.md#1-abi-v1-how-far-the-continuity-goes).

## 3. The precautions, one by one

| Precaution | Where | Legitimate condition or circumstance? |
| --- | --- | --- |
| The library has a base of its own of the C library, not the caller's | [discussions of 2008](https://github.com/aros-development-team/documentation/commit/05c85252) | **legitimate:** without it nobody can say whose state it is |
| It must itself be per opener, if it uses a library that is | same: "you have to make your library also generate a libbase per-opener" | **partly.** Needed where the state is the *client's* (`errno`, a stream). For state of the library's own, one base is enough. *The split itself does so:* it links classes of `muimaster` with `stdc` |
| It opens and closes the other by hand, and reaches it through its own base | same: "this is not easy", and hope for something "more automatic" | **circumstance.** [Offsets in the base](https://github.com/aros-development-team/AROS/commit/1f60470207) from 2011, [`rellib` in genmodule](https://github.com/aros-development-team/AROS/commit/d3815c2f64) from 2012 |
| The present base lies in a slot of the *task*, put back after `RunCommand()` | text in genmodule's `writestart.c`: "with proper support from the compiler this could be changed" | **circumstance**, called so by its authors |
| No `exit()` or `abort()` without the set-up of a program | [the workaround goes](https://github.com/aros-development-team/AROS/commit/0e26c16cb9): they "will Guru" | **legitimate:** a module has no program to end. *That it is a Guru* is circumstance |
| `atexit()` in a module | same: "maybe this should be looked at further" | **left open by its authors.** Ours to answer: end of library, or of client? |
| `posixc` not for real modules | draft of 2010, autodoc | **a decision.** Its base is for a task. Ported libraries were linked with it the same day |
| Not in ROM before `stdc` is there | [`hid.class`](https://github.com/aros-development-team/AROS/commit/1b246e8d27) | order of starting; *legitimate* |

*Nowhere found:* a word on a block that a library **hands to its client**: how long it lives, who may free it. We looked in the commits of the split, the draft and its changes from 2010 to 2013, the manuals and the autodocs of the memory functions. **The mailing list was not found, so a discussion there can not be excluded.** The note "must not be used in a shared library" left seven memory functions without a word in the message.

## 4. What was delivered: run

`stdc.library` with one pool for each base, as from 2013 until #1809. The rest of the system is today's. Predicted before running: nothing lost while loaded, all lost afterwards, no influence of who loaded. **All as predicted.**

`play`, four histories of 900 steps, 194 blocks. Lost, of those that came into the class:

| Who still lives | | **2013** | Unchanged today | M | synthesis, *loader* | synthesis, *asked for* |
| --- | --- | --- | --- | --- | --- | --- |
| somebody has it open | G1 | **0 of 194** | 0 | 0 | 0 | 0 |
| loaded, nobody has it open | | **0 of 194** | 0 | 0 | 0 | 0 |
| unloaded; who was given it had loaded it | G2 | **5 of 5** | 0 of 5 | 0 | 0 | 0 |
| unloaded; another had loaded it | G3 | **18 of 18** | *12 of 18* | 0 | 18 | 0 |
| only who had loaded it | | **3 of 3** | 0 of 3 | 0 | 0 | 0 |
| only a third who had opened it | H1 by its words | **76 of 76** | *66 of 81* | 0 of 86 | 78 of 78 | 86 of 86 |

`chain`, [seven cases in six histories](loading-is-no-ownership.md): 2013 loses all 42, **the same whoever had loaded first.**

- **2013 was simple and even:** the block is the library's and lasts as long as it. *It met "a correct program must not depend on who loaded first"*, by promising nothing after the library.
- **#1809 changed this for libraries without naming them.** Since then the outcome depends on history (*slanted*). A regression of evenness, a gain for who had loaded.
- **`free()` was never common.** It gives a block to the pool of who *calls* it, [in 2013](https://github.com/aros-development-team/AROS/commit/64c5a8be60) and today. A program that frees a library's block traps, unless both share a pool by chance. This is [F20](../AI_context/findings.md).

*Correction:* [the convergence page](convergence.md) said that the unchanged system crashes in `play` for causes not determined. **It was that `free()`, an act of our test:** the last step in 3 of 3 traces, and without it none of 11 histories crashes. The test also took unused holes for whole blocks in some classes; repaired, all published counts of the four histories of 900 steps came out the same.

## 5. The hypothesis, for and against

| | For "an evolution of the same aim" | Against |
| --- | --- | --- |
| **G1** | the same aim, in words (2010, 2013) and in the reason (the workaround). What tied the state to the caller's task came back in part with #1809 | - |
| **In whose name** | the choice was seen: own heap, or the client's; `stdc` and `posixc` stand for the two | the C library chooses by kind, not the library that uses it. It chose a *base*, not the life of a block after the library |
| **G2, G3** | - | **no trace of such an aim,** and the design excludes both |
| **A common `free()`** | **built in 2001 between processes**, taken back in 2002; wished for between parent and child (2009) | dropped in 2013: calls from several tasks with one base were thought to be enough |
| **Forgotten blocks, growth, several CPUs** | - | not a subject then |

**So:** *a continuation in G1, and an extension beyond it in the rest.* The extension has to stand on its own grounds. "They wanted it and could not" is not one of them.

## 6. What follows, for deliberation

Nothing is changed by this page.

1. **The ground of G2 needs a second look.** That it is a side effect of #1809, since 2026-10-25, [was on record](memory-after-a-library.md). *New is that the design before it excluded G2,* for thirteen years and evenly. *Principle 12 protects legitimate behaviour; whether this is one is the owner's question.* It may still be right for other reasons.
2. **A third even answer exists** beside "every opener" and "asked for": *nothing outlives the library* (2013). It costs least, needs no holder, and **it takes away what works today for who had loaded.** It belongs into the comparison as a control.
3. **Who may free is a question of its own,** not contained in H1 to H9. M, O and the synthesis allow it in `play`; no contract says so.
4. **`atexit()` in a module** is still open since 2013.

## 7. Limits

One CPU, x86_64. "2013" is today's system with the pools of then, not a system of 2013. The test libraries have one base; **a library with a base per opener was only read:** there the block should go already with the *client's* closing. The Wikibooks page is a copy without date or name. The ABI draft was [removed from the documentation](https://github.com/aros-development-team/documentation/commit/1f603c8) in November 2026 and is quoted from its history.
