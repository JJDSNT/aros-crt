# Review of T20 to T27

Found by reading only; nothing was run. `judge` = `tests/judge.py`, `design` = `docs/complementary-test-set.md`.

## Blocks

**B1. T22 *b* cannot fail; its prediction contradicts the source.**
- After the reload the survivor calls only `KeyGet()` (`cases/t22.c:61-63`). That creates the key and calls `pthread_getspecific()` (`module.c:12`), which uses `GetTLSValues(FALSE)`.
- The new library copy has `tlsslot == 0`. For a task that pthread did not create, the function then returns NULL before it reads any slot (`compiler/pthread/pthread.c:122-125`). The survivor is such a task.
- So the stale value is never looked at, and *b* passes on the defective system.
- `slotprobe` knows this: its `first_user` calls `KeySet()` from another task first (`slotprobe.c:91-92, 118`). T22 *b* has no such step.
- The wrong case does not reveal it, because it calls `KeySet()` itself.
- **Repair:** after the reload, let a third task store a value before the survivor reads.

**B2. T20 *l*: the violation is counted as "situation did not arise".**
- If L cannot write to the descriptor from the thread, `QFdWrite()` returns -1. `quse` then logs `step thread FAILED` (`cases/quse.c:96, 114, 175, 190`).
- `judge:297` returns `False` for any `FAILED`, so the result is INVALID, not FAIL.
- Only `lib`, `file` and the first `say` may invalidate the run, as T23 *c* does it.

**B3. T23 *p*: the guest can be shut down while runs 2 and 3 are still ending.**
- Only the first driver is in the foreground. When it ends, `done.log` is written and `Shutdown` follows (`run.sh:25`); the host stops waiting 0.5 s later (`run.sh:56, 60`).
- All three runs are released by the same last signal, so they end almost together.
- `main ends` is logged *before* the exit function, and `f` is flushed only by `exit()` (`cases/t23.c:62-64`). A run cut off there satisfies `judge:335` and is then *differs* for **stream** and **exit function**, that is, FAIL.
- `driver ends` of drivers 2 and 3 is not checked, although *c* checks driver 2.
- The controls use one process, so they cannot show this.
- **Repair:** the first driver waits for the others, and the judge requires all three `driver ends`.

**B4. T23 does not catch "a run is recognised by its code".**
- Design line 126 claims it does. All runs in *p* and *n* load the file separately (`t23.c:36`, or one driver each), so every run has a different code address.
- A solution keyed on segment or code address passes everything. The design records shared code as a gap, yet still counts this wrong idea as covered.
- Withdraw the claim. Criterion 2 of `coverage-review.md`, section 7, is then not met for this row unless the owner accepts the gap by name.

## Should be fixed

**S1. T26 *a*: the likeliest violation gives no FAIL.** The base of a running program may vanish. If B crashes, `t26c` returns `None`, and five crashes give INCONCLUSIVE (`judge:452`), although **ends** is a judged property. T22 *c* treats a crash as *differs*. The rule in `first-test-set.md:75` (a crash fails only where its way from the violation is shown) should be applied to both. At least log a marker directly before and after `RemLibrary()`, and report crashes between them separately.

**S2. T22 *c*: controls and situation.**
- *Must pass* is `victim … clean`, the subject is `cross`. They differ in the whole path: `keyprobe.library`, `pthread_self()`, and how the slot number is arranged. The design says "the task's slots are cleared first". `cross` needs its own clean variant.
- If no slot holds the identifier, `found` is 64. The allocation loop can reach 64, and the program goes on to "opens it" and "survived" (`slotprobe.c:149-157`). `judge:316` does not look for "no slot of the task holds the identifier". The result is a pass in which nothing was tested. An identifier of 0 has the same effect (`:132`).
- "Does not end" without a trap is also counted as *differs* (`judge:317`). That is a time limit of unknown origin.

**S3. T22 *a, b*: storing is not verified.** The results of `pthread_setspecific()` and `KeySet()` are ignored (`t22.c:33, 45, 58`). A system that refuses to store passes. Read the value back before the deletion or unloading, and make failure *invalid*. "Same number" is logged but never shown by the judge. If the number differs, *a* proves nothing about reuse.

**S4. T24 *a*: overlap is not established.** After detaching, the program and `t24 other` run at the same time. `begun` is signalled (`t24.c:42`) but nobody waits for it. If *other* acts first, **other** and most of **works on** pass without interference. The controls have `Wait 2`; the subject has not (`make-complement.py:47-51`). Let *other* wait for `begun`, and check the order in the log.

**S5. T21 destructor: a failed control is hidden.** In `pass_p` no key is set, so the log shows `destroyed 0`, which `judge:311` calls *differs*. `judge:411` suppresses the warning by naming `destructor`. The design promises working controls property by property. Either say openly that it has none, or add one: a *must pass* that stores a value without other C calls, and a wrong case with no destructor.

**S6. T23 *c* does not catch "switched on and not put back".** After L has been called, neither client uses its own state except in `fail`: no own write, umask, stream or locale check. L's own log is not used either. The calls never overlap; they only alternate. T27 *x, q* could see it, but are only *reported*. Add an own write and a mask check after each `lib-say`, and an own log of L.

**S7. T27 *m* can say "as expected" for freed memory.** If the block was freed but not overwritten, `QKept()` still returns 1. Nothing shows that the fill programs received that memory. *Intact* must read "loss not seen". The design gives no prediction for *m_each*. The source suggests loss: `keep` allocates through a base for each client, while `kept` is static (`qlib.c:47-51`).

**S8. T27 *x, q* mix in another contract.** The callback frees L's memory in the program (`t27.c:18`). In a system with separate pools it can fail because of QA-044, not QA-101. Use only `QFail()`, or make the exchange a case of its own.

**S9. Grounds.**
- *T25, mask:* C99 says nothing about umask, and "C99 startup for B" does not carry it. The ground is that the invoking Shell's mask was not changed. The value 022 is upstream's choice (`posixc/umask.c`), so compare with B alone.
- *T20, random:* AROS documents "one seed value per stdc.library … normally corresponds with per task" (`stdc/rand.c:74`). C99 7.20.2 knows no threads. The expectation can stand, but the contradiction must be named.
- *T22 b* cites QA-060, which is *proposed*. QA-038 leaves tasks that pthread did not create *open*. Only QA-087 supports a verdict, so report it under that entry alone.

**S10. T25 *s* lost its situation.** `_exit()` is not a break or an unhandled signal. That way of ending, named in the coverage review, is now untested and not listed as a gap. Design line 88 still describes `raise(SIGTERM)`.

**S11. T21 hides wrong C results in threads.** If `malloc()`, `errno` or `snprintf()` give a wrong value, `good` is below 220 and the run is *invalid* (`judge:309`). Report it as a separate property.

## Notes

- **T20 *stream at exit*, wrong case:** the thread closes the file and `main()` writes elsewhere (`t20.c:43`). This shows that wrong content is seen, not that a missing flush is seen. *r0* may show that.
- **T20, QA-041:** the design says "the two agree" follows, but the judge never compares *o* and *r*.
- **T23 *wrong*, T24 *wrong_a*, T26 *wrong_a*:** the program damages its own state. This proves the comparison works, not that interference from another run would be noticed. T24 *wrong_a* fails **returns** only because the signal is never given.
- **T21:** up to 31 bytes for each thread pass. The controls lost 0 bytes, so the limit could be lower, or the raw number always printed.
- **T25:** the design says A "allocates", but nothing about that memory is judged.
- **`judge:331-332`** raises `TypeError` if an `errno` line is missing, which stops the whole report.
- **P1** shows only that the function is missing. A mask common to all threads would pass, so a later pass must not count as QA-100.
- **`controls.log`** contains only `ctl10/upstream`. Nothing shows yet that the controls work on r1. It also contains no trap record, so the claim that T22 `wrong_c` *crashes* cannot be checked from it.
- **T24 *b*:** a crash of the surviving process becomes INCONCLUSIVE, although the design predicts it as a possible outcome.

## Predictions against the source

- **T22 *b*:** contradicted (B1).
- **T22 *a*:** consistent; the documentation of `pthread_getspecific()` and `pthread_key_create()` admits stale values.
- **T20 *r*, mask:** consistent; `__umask_init()` inherits only for `vfork()` and `exec()`.
- **P1:** consistent.
- I did not trace the remaining predictions to the end.
