# ISSUE-0006 — pthread storage: reused keys and tasks that pthreads did not create

Status: open; causes confirmed, 2026-12-24; reworked candidate without a known regression on one-CPU x86_64 and AArch64 SMP (QEMU), **inconclusive on m68k**, 2026-12-25. Not qualified. Nothing submitted. Fits R5, but goes ahead of it by the owner's decision.

1. A key created after `pthread_key_delete()` returns the deleted key's value, **also in pthreads and the initial task**, and its destructor is called with that value. Contrary to POSIX.
2. Each foreign task that stores a value loses its table, 528 bytes.
3. After a library with libpthread is expunged and loaded again, a surviving task reads its old value or, if it had only called `pthread_self()`, **crashes** the guest.
4. Destructors do not run for foreign tasks. Documented; unchanged.

No upstream change or open PR corrects 1 to 3 (checked at `8ccf1f6826`). Analysis, results, patches and limitations: [pthread keys](../../docs/pthread-keys.md).

## Rework, 2026-12-25

The first patches are superseded: 0001 doubled every value table, 0002 used up a slot number per load of the library and could hold up `RemTask()` for as long as another thread's destructor ran (1980 ms measured on x86_64 with one CPU; 0 ms unchanged and reworked). The [rework](../../patches/pthread-keys/rework) keeps foreign tasks in a list of its own and clears a key's values when the key is created.

| | hosted x86_64, one CPU | raspi-aarch64 SMP (QEMU) | m68k (Amiberry) |
| --- | --- | --- | --- |
| keys, values, end of tasks, `RemTask()` during a destructor | pass, 2 rounds | pass, 1 to 2 rounds | pass, 1 round; the two reload cases: see below |
| `unload`: wrong values / bytes / slots lost | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0, 2 of 2, only with #2904's libraries |
| unchanged libpthread, `unload` | 11 / 1582 / 0 | 11 wrong values | 11 / 792 / 0 with #2904's libraries |
| upstream's pthread tests | pass, 2 rounds, also with the C libraries of `5e0716c030` | `fd_concurrent`: see below | not run |

- Upstream's `vfork` and `mempool` tests trap with the pair's C libraries, whatever the libpthread; with those of `5e0716c030` both pass, unchanged and reworked. `mempool` needs a quiet system: it compares `AvailMem()`.
- `fd_concurrent` failed and hung on raspi because of [ISSUE-0009](ISSUE-0009.md), a fault of dos.library that the unchanged libpthread meets too. With `PIPE:` started before, 12 of 12.
- On m68k `unload` never ended in any variant, nor did it unchanged; with the per-task libraries built with PR #2904 it ends (4 of 4). This confirms that [ISSUE-0008](ISSUE-0008.md) stopped it.
- `RemTask()` during a destructor on raspi: 23 of 24 at 0 ms and one at 20 ms (one clock tick) with the unchanged library, and the same with the first reworked patch, run side by side. An earlier single 60 ms with the reworked patch did not come back.
- **Inconclusive, m68k reloads** (`keyprobe reload value` and `self`): without #2904 the guest stopped in 3 of 8 runs with the rework and 1 of 10 with the unchanged library; with #2904 in 0 of 4 each. The traps are in the loader daemon, as in ISSUE-0008. The difference may be chance or a higher frequency caused by the rework. Set in advance: 20 reloads of each library without #2904. Similar rates close the question; a clearly worse rework suspends the m68k qualification until #2904 is merged.
  - **Two questions, kept apart (owner, 2026-12-25; written with 16 of 40 runs done, 1 of 8 stopped unchanged and 4 of 8 with the rework):** (a) *where the stops come from*: the place of each trap, compared with ISSUE-0008; (b) *whether the rework changes how often they happen*. An answer to (a) does not answer (b). A systematic difference is an interaction to be understood, even if #2904 removes the stops. Suspending the m68k qualification does not make it irrelevant.
  - Evaluation: 20 against 20, two-sided Fisher test, the two cases also shown separately, no further runs in this round. If the difference persists, (b) stays open in the register with its own entry.
  - **Result, 2026-12-25** ([log](../../docs/evidence/pthread-keys-rework/m68k-reload-sample.log)); all 40 guests started:

    | Stopped | Unchanged | Rework | Fisher, two-sided |
    | --- | --- | --- | --- |
    | `reload value` | 3 of 10 | 4 of 10 | 1.0 |
    | `reload self` | 0 of 10 | 1 of 10 | 1.0 |
    | both | 3 of 20 | 5 of 20 | 0.70 |
    | *kind:* trap in `__init_fd()`, loader daemon | 1 | 2 | |
    | *kind:* trap at ROM address `0x00F83B64`, loader daemon | 0 | 3 | |
    | *kind:* no trap, the test does not end | 2 | 0 | |

  - (a) Origin: **partly determined.** Three stops are ISSUE-0008's `__init_fd()`. The ROM address is not attributed to a function; address registers hold implausible values, which fits freed memory but does not prove the same fault. Two stops of the unchanged library left no trace.
  - (b) Frequency: **inconclusive.** No difference shown, and **no equivalence either**: 20 against 20 reliably finds only large differences (from 15 % to about 60 %). Over the three rounds (3 of 8 against 1 of 10; 1 of 8 each under load; 5 of 20 against 3 of 20) it is 9 of 36 against 5 of 38 (0.24); that sum was made afterwards and mixes conditions. The kinds of stop also differ; seen afterwards, an observation and not a finding.
  - The m68k qualification stays suspended and (b) stays open in the register. To resume: attribute the ROM address, then the same reloads with #2904.
- Cost on SMP: measured, [table](../../docs/pthread-keys.md#cost-on-smp-2026-12-25).
- Open: upstream's `pthreadtest` on m68k; hardware with a weak memory order; whether a foreign task counts as a thread for POSIX.

Log: [results](../../docs/evidence/pthread-keys-rework/results.log). Contracts: [crt-contracts](../../docs/crt-contracts.md). Not qualified; nothing is submitted without the owner's authorization.

2026-12-25, R1: if the storage slots are restored around `RunCommand()`, the unchanged libpthread in a resident library loses a value table (528 bytes) with **every command**; with the rework 0. This front is therefore a dependency of that approach ([results](../../docs/r1-results.md)).

2026-12-27: **the rework and the corrections of `libpthread` (F54, F55) tested together** on x86_64 with one processor: [results](../../docs/libpthread-in-libraries.md#results-1). All as predicted; K3 needs no repair of the slots. Candidates, to be proposed together; m68k stays suspended as above.
