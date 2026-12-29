# A first look at several processors

> **Exploratory only** (owner, 2026-12-26, before any run). AROS's hosted SMP is not mature enough to be a platform for the qualification of the C library's architecture. *Nothing seen here qualifies or refutes R, M or a repair*, and it fulfils no condition of the [roadmap](roadmap-2026-12-26.md). SMP is qualified on a **native implementation that is mature enough, with programs shown to run on several processors at once, preferably on real hardware**. Whether one is mature enough is argued and recorded before it is used.

2026-12-26. Protocol, **written before the runs**. The [roadmap](roadmap-2026-12-26.md#rules-during-experiments-stage-3) asks for one run of the simultaneous cases with several processors before a direction is chosen. **This look does not fulfil that**; the requirement stays open until there is a suitable platform, or the owner accepts by name that a direction is chosen without it.

**System.** The hosted SMP port of the project owner (not upstream), on `5e0716c030`; the C libraries, `dos`, `lddemon` and the test programs built *for* SMP, since semaphores have another layout there. The base `5e07+close1` beside M.2-b. The rest of the guest is the port's own.

**Cases, by a [rule](../tests/smp/pick.py):** every test in which two programs or threads of the suite are at work at once, with its controls. A Shell command first allows all processors, for otherwise everything stays on one; that several are really used is measured.

**Left out, and why.** T05, T06, T11: the tests themselves share variables between threads without synchronisation, so neither a pass nor a failure would mean anything. *T06 is the test of `close()`: nothing is said about that repair on SMP.* T15, T16, T30: they compare the free memory of the whole system.

**How it is read**

| Seen | Means |
| --- | --- |
| control wrong on both systems | the test does not work here: *no statement* |
| same verdict as with one processor | *no difference seen* in these runs. **No race is shown to be absent**: hosted x86_64 hides weak memory order, few runs hit a small window |
| both worse than with one processor | cannot be attributed: port, instrument or base |
| only M.2 worse | **a question, not a defect of M**: other timing alone can bring out a fault of the port. It becomes a finding only if the cause is shown in the source of the C library, independent of the port, or if it appears on a suitable platform |

*The last two rows were stricter against M in the first version ("a finding against this prototype"); changed before any run, for the reason above.*

**Predicted:** no verdict in which M.2 is worse than the base. *Least sure:* T20, T24, T28 (threads and the end of a run). By reading, two places in the prototype are not safe with several processors: `lastuser` in `malloc()` of a module is read without the semaphore, and the count of a base's openings is changed without a lock, as in genmodule today.

Two runs for each case and system.

## State

2026-12-26: the C libraries of base and M.2 are built for it. **Not run**: it could decide nothing in the evaluation of M.2, and the owner did not want a further round.
