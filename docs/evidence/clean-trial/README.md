# Trial of the scripts in a clean environment, 2026-12-26

**Question:** do the published scripts build the bases and give the stored verdicts, without anything from our working directories?

**How:** empty home directory, emptied environment (`env -i`), fresh clone from GitHub, only the steps of [run-the-suite.md](../../run-the-suite.md). AROS and its submodules came from GitHub, sources of third parties were downloaded anew.

| Step | Result |
| --- | --- |
| `make-base.sh` | first call: complete, 50 minutes with 6 jobs beside other work |
| `which-base.py` | **failed first:** the bases were not recognised. `posixc.library` holds the path of a source file, `dos.library` the version text of the start screen; all else is equal except for dates. Corrected: `make-base.sh` leaves the sums of what it built. Libraries built again after that |
| `build.sh` | complete, 331 programs and scripts |
| `run-suite.sh` | complete, 920 runs in 42 minutes with 6 guests at once. One guest found no display and was started again |
| `5e07` against the stored verdicts | **all 226 the same** |
| `5e07+close1` | 225 of 226 the same. T01b: *fail* in 1 of 2 runs instead of *inconclusive* |

**T01b** is the original defect: B writes through the output of A. In most runs B gets A's handle again and is right by accident. That B got another one this time is inferred; the record does not hold the handle. T01a and T01c show the defect in every run, on both bases.

**What it does not show:** the matched pair (compiler and guest) was ours, and so was the machine. The scripts were corrected once during the trial, by us. Nobody else has done it.

Verdicts are beside this file; [`campaigns.txt`](campaigns.txt) names suite, commit and bases.
