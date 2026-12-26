# Evidence: the local repair of `close()`

2026-12-26, hosted x86_64, one CPU. Patch: [posixc-close-race.patch](../../../patches/posixc-close-race.patch). Text and limits: [results](../../qualification-6.md#the-repair-of-close).

| Log | What |
| --- | --- |
| `c6a` | six libraries, one run for each case: `unchanged`; `early` (only the order in `close()`); `gapearly` (the same, with a wait between look-up and counting in `dup()`); `cand`; `gapcand` (candidate with waits) |
| `c6v` | `gapcopy`: unchanged copying in `vfork()`, with a wait |
| `c6w` | `cand`, and `gapcand3`: candidate with a wait also in the copying |
| `gg`, `gd` | `gapcand3` again: 20 and 10 runs |
| `g-c6` | the candidate, six cases, 10 runs each |
| `regression-*.log.gz`, `verdicts-*.txt` | all tests T01 to T27 with upstream and with R1, each plus the candidate, 2 runs. The verdict files hold the candidate's systems only; compare with `qualification-1` to `-5` and `complement` |
| `f5cc` | T22 *c* repaired, with the candidate |
| `t23c` | T23 *c_each*, four systems, 20 runs each, after one lost line in the log |

Cases: `tests/qualification/cases/c6.c` and T06.
