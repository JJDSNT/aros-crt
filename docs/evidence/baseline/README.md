# Evidence: baseline B1

2026-12-26. Reference results, **recorded, not judged**: what upstream's own tests say before anything is changed. Results in short: [B1](../../qualification-6.md#b1-the-state-before-any-change).

- `interfaces.txt`: vectors and public structures. From `tests/qualification/scripts/interface-list.py`.
- `results.tsv`: one line for each of the 131 tests: end code and what the test says of itself, for upstream, R1, and upstream with the [`close()` candidate](../close-race/README.md). 3 runs each.
- `b1.log.gz`: all output. Local source paths were shortened.

Programs: from the reference image `2026-12-22-d02e9b6ff6-gcc10.5` (test sources the same in `5e0716c030`), and 29 CUnit tests built unchanged against CUnit 3.5.5. Which are left out, by name: head of `tests/qualification/scripts/make-baseline.py`.
