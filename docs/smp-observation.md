# A first look at several processors

2026-12-26. Protocol, **written before the runs**. The [roadmap](roadmap.md#rules-during-experiments-stage-3) asks for one run of the simultaneous cases with several processors before a direction is chosen, *as an observation*. It qualifies nothing.

**System.** The hosted SMP port of the project owner (not upstream), on `5e0716c030`; the C libraries, `dos`, `lddemon` and the test programs built *for* SMP, since semaphores have another layout there. The base `5e07+close1` beside M.2-b. The rest of the guest is the port's own.

**Cases, by a [rule](../tests/smp/pick.py):** every test in which two programs or threads of the suite are at work at once, with its controls. A Shell command first allows all processors, for otherwise everything stays on one; that several are really used is measured.

**Left out, and why.** T05, T06, T11: the tests themselves share variables between threads without synchronisation, so neither a pass nor a failure would mean anything. *T06 is the test of `close()`: nothing is said about that repair on SMP.* T15, T16, T30: they compare the free memory of the whole system.

**How it is read**

| Seen | Means |
| --- | --- |
| control wrong on both systems | the test does not work here: *no statement* |
| same verdict as with one processor | *no difference seen* in these runs. **No race is shown to be absent**: hosted x86_64 hides weak memory order, few runs hit a small window |
| both worse than with one processor | port, instrument, or a defect of the base; not of M |
| only M.2 worse | a finding against this prototype; looked at before the evaluation is written |

**Predicted:** no verdict in which M.2 is worse than the base. *Least sure:* T20, T24, T28 (threads and the end of a run). By reading, two places in the prototype are not safe with several processors: `lastuser` in `malloc()` of a module is read without the semaphore, and the count of a base's openings is changed without a lock, as in genmodule today.

Two runs for each case and system.
