# Evidence: first comparison, upstream and R1 (2026-12-25)

| | |
| --- | --- |
| `composition.txt` | revisions and checksums of systems, programs and guest; differences from the R1 campaign |
| `verdicts.txt` | output of `judge.py` for the campaign |
| `campaign.log.gz` | outputs of all 270 runs; end of the serial log where a trap occurred |
| `diagnostics.log.gz` | beside the set, 5 runs for each system: `errno-*` and `errnocrt-*` (probes of R1), `t01b-*` (`diag-t01b.step`) |
| `trial.log.gz` | the trial with one run for each case that preceded the campaign, and the search for the fault in T15. **Its T15 a is invalid**: the server had not started |

Order: catalogue `ce9d95e`, expectations and predictions `b9d55d7`, trial, correction of T15, code `e07eb51`, campaign (`campaign.sh PROGRAMS SYSTEMS OUT 5 4`), diagnostics. Neither rules nor limits were changed after the campaign.

Evaluation: [first comparison](../../qualification-1.md).
