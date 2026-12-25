# Second round, report

Totals now: meets 23, violates 25, partly 14, open 12, insufficient 2. Kept 63, clarified 8, changed 5.

## Where the evidence contradicted my reading

- **E-A1, E-A2, E-A5 against QA-001, QA-003, QA-010 of A: the evidence is right, I was wrong.** I had taken `NewStackSwap()` in `rom/task/task_execfuncs.c` as active. It saves and restores task storage and is commented "Called from DOS:RunCommand". The line that installs it is between `#if (0)` and `#endif` in `rom/task/task_init.c:86-88`; my search had shown the line without its surroundings. `runcommand.c` of A does nothing of the kind. B does it in `runcommand.c:162-173`, so its verdicts stand. My first notes had this right and I had "corrected" them; the first report's paragraph on this is wrong.
  The rest of the path: `pr_ReturnAddr` is the address of a variable on the command's stack (`exit.c:110`). The next command gets the same address when the same block is used for its stack. The source cannot show that; E-A1 does (50 of 50).
- **E-B3 against QA-079 of B: half right each.** I had written that descriptor numbers are chosen without a lock. `open()` and `opendir()` have one. `dup()`, `dup2()`, `pipe()` and `close()` have none.
- **HO-3: the report's wording does not fit the source.** It speaks of creating a detached thread. In the tree, a thread that is detached before its end clears its record. Only one that is detached after its end, or never joined, leaves it. I kept *partly* for this reason.

## Evidence that I did not use, or only with reserve

- **E-A7, first part** (a new key reads a deleted key's value): follows from `pthread_key_delete()`, which clears no values. But no scenario asks for it; HO-3 is about a new thread, which starts cleared. So HO-3 of A stays *meets*, although a neighbouring guarantee of the same function is broken.
- **E-A7, E-A8** come from older revisions. I looked whether the code is still there: the slot is given back without clearing other tasks, and nothing registers unwind tables.
- **E-A8 says nothing about B.** The source of B has the same gap, so B stays *violates*, P.
- **E-A10** (shared `getenv()` buffer): fits the source, but no scenario covers it.
- **E-B1** is about output of a library, not of the program, so it bears on QA-047, not on QA-001. The new function for Mesa and Nouveau is not in this tree.
- **E-B4** shows use, no scenario.
- **HO-1:** the report repeats what the source shows (no value returned) and calls the result "half-removed". It does not say that this was observed. Stays P.
- **HO-2:** confirms; nothing changes.

## Where the evidence does not suffice

- Everything in E-A11: QA-019, 023, 025, 028, 064, 069, 086 and HO-1 for A rest on the source alone, among them four *meets* (019, 023, 025, 069).
- B was not tested. Its *meets* are not better supported than A's were before E-A1. My error with A shows what such a verdict is worth when the evidence is missing. I read B's calls again: they are unconditional.
- QA-089 and QA-099: still no earlier interface and no measurements.
- QA-079, HO-1: timing and register contents.
- One CPU, x86_64 hosted. Nothing on SMP, m68k or a library loaded by the loader process.
- E-A3 has two runs per case, E-A9 five and one.

## Judgements to read with care

- **QA-003 of A:** the locale follows from the source and was not observed. That the memory context matches is the same mechanism as in E-A1, but the experiment names only the posixc base.
- **QA-010 of A:** *partly* depends on whether "a program finds its own state" includes libraries that it opens afterwards. For the state listed in the expectation alone it would be *meets*.
- **QA-051 of A:** changed because I now apply to "everything is released at the end" what I had already applied in QA-006. This is a correction for consistency; the evidence only prompted it.

## Scenarios that I would word differently

- **QA-001, QA-003:** say in which way the library uses the C library and that both commands run from the same Shell. Add a variant without a library, where the earlier program leaves by `Exit()`; E-A1 shows the same fault there, and the scenarios miss it.
- **QA-003:** split locale and errno from handlers and exit functions; they live in different places.
- **QA-006:** add what happens at the late end: nothing foreign may be touched when the library goes (E-A4).
- **QA-010:** add "and what A opens afterwards" (E-A5).
- **QA-051:** say whether "at the end" is the end of the program or of the last library.
- **QA-060, QA-087:** nearly the same; one could cover static data, the other task slots.
- **HO-3:** distinguish created detached, detached before the end and detached after the end; add a key that is deleted and created again.
- Missing: umask of a new program (E-A3) has no scenario; QA-003 names only C's start state.
