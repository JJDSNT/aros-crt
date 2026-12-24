# ISSUE-0006 — pthread storage of tasks that pthreads did not create

Status: open; recorded, no implementation. Belongs to R5.

1. Each such task that stores a value loses its table: 528 bytes measured, hosted x86_64.
2. A key created after `pthread_key_delete()` returns the deleted key's value in tasks that had one. Known in the function's BUGS section; contrary to POSIX.
3. Destructors do not run for these tasks. Documented.

Evidence and directions: [F8, F9](../../docs/openal-findings.md#f8-f9-pthread-and-tasks-it-did-not-create). Reproducer: `ctxprobe tls` in [tests/reproducers/openal](../../tests/reproducers/openal/README.md).

Next, when resumed: check upstream for work since `d02e9b6ff6`; confirm 2 for threads that pthreads did create, which was not tested; find which existing task-end hook can free the table safely.
