# Task: independent review of a test set, before it is used

You have not written any of this. Find what is wrong with it. Do not praise, do not summarise it.

`docs/complementary-test-set.md` is the design of T20 to T27: situations, expectations with their grounds, controls, predictions. `tests/` holds the programs (`cases/`), the test library L (`library/`), the driver, the steps (made by `scripts/make-complement.py`), the runner and `judge.py` (function `complement()` and the rules `t20c` to `t27c`, `p1c`). `controls.log` holds what the controls gave, twice. `source/` is the system under test: AROS's C libraries, start code, pthread library, parts of dos and genmodule. Rules of earlier sets: `docs/first-test-set.md`; decisions of the owner: `docs/contract-decisions.md`; entries QA-nnn: `docs/catalogue.md`. **No subject case has run yet.** Only controls have.

Answer, for each of T20 to T27 and for each property that is judged:

1. **Expectation.** Does its ground (C99, POSIX, AROS documentation) really say this, for this situation? Is something judged as mandatory that only an assumption supports? Can a correct system fail it, by legitimate behaviour?
2. **Validity.** Can the test pass although the guarantee is violated? Can it fail for another reason than the violation (test's own undefined behaviour, race, time limit, file system, buffers, the driver, memory noise)? Does the situation really arise, and does the judge check that?
3. **Controls.** Does "must pass" differ from the subject only in the thing under test? Would the wrong case be noticed for the reason that it is meant to show, or trivially? Property by property.
4. **Judge.** Errors in the rules, wrong labels, a crash or an unfinished run hidden or counted wrongly.
5. **Coverage.** Which plausible wrong solution (docs/coverage-review.md, section 3) passes all of T20 to T27 although it should not?
6. **Predictions.** Where does the source contradict a prediction?

Rules: read the code, not only the comments. Every finding needs file and line, and a concrete way in which it misleads. Separate *shown from the code* and *suspected*. Rank: **blocks** (result would be invalid or mislead), **should be fixed**, **note**. A short list of real findings is better than a long one. If you find nothing for a test, say what you checked.

Write the report as Markdown, at most 1500 words, findings first, ordered by rank, each with the test and property it concerns. Do not change any file of the package. Do not use the network.
