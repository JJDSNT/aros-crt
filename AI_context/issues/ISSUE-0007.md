# ISSUE-0007 — task.resource slot numbers are reused with their old values

Status: open; proposed for suspension on 2026-12-25 (independent of R1 unless its solution saves slots). Demonstrated on hosted x86_64 with one CPU, and on the owner's SMP port of it (not upstream), 2026-12-24. No patch. Nothing submitted.

1. A slot number that is given back is the next one handed out, and tasks keep the old value in it. Documented expectation: NULL.
2. With unmodified system libraries this crashes a library that has nothing to do with the earlier user: libpthread's identifier in `bz2.library`'s generated `OpenLib`.
3. Libraries with per-task bases use up one number per load, programs linked with the relbase C libraries one per run.

*Origin, found 2026-12-28 by reading:* until [a8b38b3e3f](https://github.com/aros-development-team/AROS/commit/a8b38b3e3f) (2012-07-20) `AllocTaskStorageSlot()` cleared a number that it handed out again, in the ready and the waiting tasks. The rewrite dropped that without mention. So NULL was the intention; [details](../../docs/task-storage-history.md#2-what-was-not-on-record-yet).

Affects libpthread ([ISSUE-0006](ISSUE-0006.md)), genmodule, stdc and `relbases.c`. Analysis and options: [task storage slots](../../docs/task-storage-slots.md).

Next: with the owner's authorization, ask upstream whether a new slot number must read NULL in all tasks. Point 3 must not be corrected before that.
