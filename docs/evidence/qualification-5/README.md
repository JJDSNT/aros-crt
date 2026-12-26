# Evidence: T05, T06, T13, rest of T17, T19 (2026-12-26)

| | |
| --- | --- |
| `composition.txt` | systems, programs, libraries of the diagnostics, checksums |
| `verdicts.txt` | output of `judge.py`, S0 included, 366 runs |
| `campaign.log.gz`, `t06.log.gz` | the logs of these runs |
| `controls.log.gz` | controls alone, before any subject: first form (`ctl4`), final form (`ctl5`) |
| `traps.txt` | every crash, campaign and diagnostics |
| `t06-diagnostic.log.gz`, `.diff` | not judged: T06 with a write to F before the close, on the unchanged library and two changed ones. **The changes are a means of proof, no proposed solution** |
| `t06-diagnostic-few-copies`, `-useless` | two earlier attempts, kept because they show nothing: in the first, the changed libraries hardly copied; in the second, not even the unchanged library failed |
| `t13-diagnostic.log.gz` | not judged: case *b one* with one direction at a time, and without any exchange |

Order: design and predictions `24aff1a`; code and controls `c034a4c`; campaign; diagnostics. After the campaign the judge was corrected once: where every run of a subject crashed, it did not find the properties of the controls and called them failed. No verdict on a subject changed.

One guest was not started by the host and was started again.

The second script of the T13 diagnostic was: `log second`, `await go`, `shut SYS:out/b.txt quset tag=B lib=qone.library swapfrom=1000` (or `swapgive`, `swapown`), `signal over`.

Evaluation: [results](../../qualification-5.md).
