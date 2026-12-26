# Suite 2.2 on `5e07` and `5e07+close1`, 2026-12-26

920 runs, 2 for each case, hosted x86_64, one CPU, guest `2026-12-22-d02e9b6ff6-gcc10.5`, up to five guests at once, beside a full build of AROS on the same host. Suite commit `3095543`. No run had to be started again, none is missing.

- Verdicts: [`expected/2.2`](../../../tests/qualification/expected/2.2). Records of all runs: [`judge-tests/records-*.json.gz`](../../../tests/qualification/judge-tests).
- After the runs the text for T01b was changed from *pass* with a remark to *INCONCLUSIVE*; the records were judged again. Nothing else changed.
- `run-suite.sh` stopped with an error of syntax after the last run, because it was edited while it ran. All runs were complete; judging was repeated by hand. The script is now read as a whole.
