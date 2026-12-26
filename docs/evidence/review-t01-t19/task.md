# Task: independent review of tests T01 to T19, their controls and the judge

You have not written any of this. Find what is wrong with it. Do not praise, do not summarise it.

- `docs/`: the designs of the four sets (`first-` to `fourth-test-set.md`: situations, expectations with grounds, controls), decisions of the owner, entries QA-nnn (`catalogue.md`), `coverage-review.md`.
- `tests/`: programs (`cases/`), test library L (`library/`), driver, steps (`scripts/`, made by `make-*.py`), tables `cases*.tsv`, runner, `judge.py`. T20 and later were reviewed before: leave them out. `reproducers/pthread-keys/run.sh` runs one guest.
- `records/`: what one system gave (two runs of each case), with the verdicts of the judge. This system is known to have faults; its verdicts are data, not truth.
- `source/`: the system under test, AROS's C libraries, start code, pthread library, parts of dos and genmodule.

These tests are used already. The question is whether they can be trusted for comparing **new, unknown designs** of the C library. For each of T01 to T19 and each judged property:

1. **Reach.** Does the situation that is tested really arise? Does the judge check that, or could the case be missed without a trace? Use the records.
2. **False pass.** Can the guarantee be violated and the test still say *pass*? Name the violation.
3. **False fail.** Can a correct system fail, by legitimate behaviour or by the test's own fault (undefined behaviour, race, time limit, buffers, driver, noise)?
4. **Question.** Does the rule in the judge ask the whole of the published expectation, or less, or something else?
5. **Controls.** Does "must pass" differ only in the thing under test? Is the wrong case noticed for the reason it is meant to show?
6. **Judge.** Errors in rules and labels; a crash, unfinished or missing run hidden or miscounted; two judged properties mixed up. You may run it on `records/`-like directories that you make up yourself.
7. **Expectation.** Is something mandatory that its ground does not say?

Rules: read the code, not only comments. Every finding needs file and line and a concrete way in which it misleads. Separate *shown* (from code or by running the judge) and *suspected*. Rank: **blocks** (a verdict can be wrong), **should be fixed**, **note**. State which verdicts in `records/` you believe to be wrong or unfounded, if any. If you find nothing for a test, say in one line what you checked. No test may be left unmentioned.

Report in Markdown, at most 2000 words, ordered by rank, each finding with test and property. Do not change any file of the package. Do not use the network.
