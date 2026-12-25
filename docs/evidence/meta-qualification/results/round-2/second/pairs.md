# Pairs, second round

## Pair 1

- **Kept:** left is better for memory that crosses between bases of one program, for memory of workers, and for the bases that posixc left open. No experiment compares the two sides, so these rest on the source alone.
- **Changed (E-A1, E-A6, and the source):** I wrote that a later run could join an earlier one's context only if the slot were not restored, and that it is restored. It is not: the code for it is switched off by `#if (0)` in `rom/task/task_init.c` on both sides, and neither `runcommand.c` does it. So on the left, when a library keeps a base of the ended program, the next command with the same return address joins its pool and its count. Unfreed memory of several commands collects in one pool until the library goes. E-A6 shows memory staying like this, though not for which stdc version.
- **Clarified:** the right is therefore better, in an ordinary situation and not only by design, for the end of a program's memory: each new program opens a pool of its own, and that pool goes with it. This does not cure the right: the reuse of the ended program's *posixc* base (E-A1) lies in genmodule and exists on both sides.
- **Remaining insufficiency of the left, now first:** a run is recognised by task and return address, and that is not enough.
- **Certainty:** S for the joining, given the same address; E-A1 shows that the address does repeat, though for posixc's base.

## Pair 2

- **Kept:** left is better for `vfork()` with `_exit()`, borrowed output at an ordinary end, descriptor numbers, `wait()` and exec. E-A9 supports the first: the older libraries trapped (one run), the later ones worked 5 of 5.
- **Clarified (E-A3, E-A4):** two improvements of the left do more harm where a library keeps the ended program's base. I had not named this in the first round.
  - Flush: a base closed late flushes a handle that its owner has closed. Another file at the same address is then written early (2/2 and 15/15; older 0/3). The right never touches such a handle.
  - umask: on both sides the later program finds the earlier one's umask. Only the left applies it, so only there new files get wrong permissions (2/2; older 0/3).
- Both are right in themselves and uncover an older fault: the state stays findable after the program's end. They are no reason to prefer the right, which loses the output order and ignores umask always; but "left for every property" was too much.
- **Remaining insufficiency, now first:** a later command gets the ended program's base (E-A1, E-A2). Same on both sides.
- **Certainty:** the harm of the right with `vfork()` goes from P to S (E-A9, one run). The rest is unchanged.

## Pair 3

- **Kept:** right is better for the end of data and for one responsible; left for closed 0-2, files opened by constructors, and programs without the start code.
- **Clarified (E-B2):** the hanging reader was P and is now S for the left: the assembler waited for ever because a library of the compiler held copies. The report says that it was corrected this way, not that a test was repeated.
- The evidence says nothing about the points where the left is better. They rest on the source.
- E-B1 is not touched by this change: on both sides a library's base takes its standard streams from its first opener.
