# ISSUE-0006 — pthread storage: reused keys and tasks that pthreads did not create

Status: open; causes confirmed and a candidate tested on hosted x86_64, 2026-12-24. Nothing submitted. Fits R5, but goes ahead of it by the owner's decision.

1. A key created after `pthread_key_delete()` returns the deleted key's value, **also in pthreads and the initial task**, and its destructor is called with that value. Contrary to POSIX.
2. Each foreign task that stores a value loses its table, 528 bytes.
3. After a library with libpthread is expunged and loaded again, a surviving task reads its old value or, if it had only called `pthread_self()`, **crashes** the guest.
4. Destructors do not run for foreign tasks. Documented; unchanged.

No upstream change or open PR corrects 1 to 3 (checked at `8ccf1f6826`). Analysis, results, patches and limitations: [pthread keys](../../docs/pthread-keys.md).

Next: removal by another task, SMP, m68k and upstream's pthread tests; then, with the owner's authorization, propose patch 0001 alone and ask about `FreeTaskStorageSlot()`.
