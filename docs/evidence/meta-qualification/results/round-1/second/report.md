# Report of the evaluator

## Readings chosen where contract or rules were ambiguous

- **"In the situation described".** Many scenarios leave open how a library is built. I judged all ways that the model itself offers as ordinary. If one of them breaks the expectation I wrote *partly* when the ways are clearly separate parts (QA-028, 037, 044, 047, 053), and *violates* when the default way breaks it (QA-006 A). The line between the two is not sharp; another evaluator may well choose the other word.
- **"A library that stays loaded".** It matters in which task its C library was opened. Loading runs in the opener's context, except on m68k, where the loader process does it (`INIT_IN_LDDEMON_CONTEXT`). I judged the first.
- **Libraries named in a scenario** (QA-043: z1, usergroup): I judged these, not every possible library.
- **Unprotected first use** (QA-079): the path is in the source, the meeting of two tasks is timing. I wrote *violates* with P.
- **An open scenario with a fixed part** (QA-014): the verdict is for the fixed part (the next command's state); the open part is in the reason. QA-057 has a fixed part too ("not after its code is gone"), but whether an exit function of a library exists at all is open, so I wrote *open* and described it. QA-097 likewise ("never a wrong handle"): both models give one or an error.
- **Cause.** "single" against "end" for a void expunge function (HO-1): the mistake is ordinary, the half state follows from it, so "single" comes first. "owner" against "reach" where state hangs on a base of a task (QA-014, QA-028): owner if the state itself is wrongly attached, reach if a lookup goes to somebody else's.
- **Certainty of *meets*.** S only where I found no breaking path in the parts read. The sources are large; S means the functions concerned, not every caller.
- **QA-086.** "Nobody else gets its signal": I counted the parent's parent, which receives the children, as somebody else, since on AROS that is an ordinary process and not an init.
- **QA-084** has as basis only "the maintainers' practice", and QA-055, 057, 060, 085, 087 depend on weak or unsettled texts. I judged against the expectation as written.
- **Current directory** is in dispute in the contract, and the scenarios do not all mention it. In A a program's `chdir()` is taken back only when its posixc base closes, thus not while a library keeps that base. I named this in QA-010 but did not count it.

## Not judged

- **QA-089** (both models): *insufficient*. It needs an earlier interface and a list of approvals; neither is in the folder.
- **QA-099**: *open*, as no limits are given; nothing was measured.
- Not settled by reading, hence P: values left in the result register (HO-1), reuse of memory addresses (QA-014 B, QA-060 A, HO-3 own), order of processes (QA-023, 079, HO-4 own), libgcc and compiler start files (QA-059), handlers.

## Missing material

- `genmodule.h` of the CPUs with the macros for the library base in a register and the call stubs. Model B depends on them on x86_64.
- C++ runtime and libgcc, zlib source (only the AROS patch), file system, pipe and console handlers, bsdsocket.

## Isolation

- I read, listed and searched only in this folder. The network was not used, nothing was built or run except small scripts that print files, compare trees and check the format of my results. I removed them.
- The shell wrapper of this machine shortens long output and stores the full text outside the folder; I did not open those files.
- **Shown by the environment without my asking, and not used:** the machine owner's general instructions (working rules for AROS, names of repositories and folders; a tool description); the `AGENTS.md` of a project on this subject (working agreement, principles of investigation, a method of architectural tests, mentions of an upstream change #2587 and of a list of workarounds); a git status with subjects of recent commits, which say that a method is being evaluated, that another evaluator's result has been committed, and that architectural alternatives were compared without choosing one. I saw no judgement or result of the other evaluator.
- I recognise the two models as revisions of AROS from their version numbers and comments. Comments in the sources often state what their authors believed they had repaired; I treated them as hints and looked for the code.

## Other hindrances

- My working memory was condensed once in the middle of the work. Early readings (locale, flock, parts of exec and genmodule) were then used from my notes. One note was wrong and was corrected by reading again: in A, too, task storage is saved and restored around each command, not in `runcommand.c` but in the replacement of `NewStackSwap()` in `rom/task/task_execfuncs.c`. QA-001, 003 and 010 for A depend on it. Other errors in the notes are possible.
- `BACKGROUND.md` says "unless something changes this" about task storage; exactly this decides three scenarios and is easy to miss.
