# Running the qualification suite

For x86_64 Linux. State 2026-12-26: written for our own experiments and for others. *It has worked from a fresh clone on our machine, and nowhere else yet*; see [the trial](#what-has-been-tried).

**What it is.** 27 tests of what a C program may expect from AROS's C library over the *life* of programs: starting, nested programs, threads, libraries that stay in memory, the end. Each test has a case that must pass and a case with a known fault. **What it is not:** a test of the whole C library, or an authority. Some expectations rest on assumptions ([catalogue](qualification/catalogue.md)), and a *pass* only says that the expected was observed ([limits](suite-maturity.md)).

## What you need

- Linux on x86_64 with user namespaces and overlay mounts for ordinary users; Bash 4.4, Python 3.8, git, `Xvfb`, `ip`, `gawk` or another awk, and what AROS itself needs to be built. `check-host.sh` tells what is missing.
- About 10 GB for one build and the results. No root, no network in the guests, no KVM.
- **A matched pair**: a directory with `crosstools/` (the cross compiler) and `guest/` (a hosted x86_64 AROS), from one build. Ours is `2026-12-22-d02e9b6ff6-gcc10.5` of [aros-sdk](https://github.com/JJDSNT/aros-sdk). **It cannot be downloaded yet**, and a compiler keeps the path it was built for. Build your own from AROS `d02e9b6ff6` with GCC 10.5 as described there. Results with another pair are results of that pair.

## Steps

```sh
git clone https://github.com/JJDSNT/aros-crt.git
cd aros-crt/tests/qualification
export PAIR=/where/your/pair/is
./check-host.sh
./make-base.sh ~/work 5e07 5e07+close1      # fetches and builds AROS 5e0716c030; long
. ~/work/sdk.env
./build.sh ~/work/programs
./run-suite.sh ~/work/programs ~/work/systems ~/work/results
```

The last command prints, for each part and system, how the verdicts compare with the stored ones ([`expected`](../tests/qualification/expected)), and ends with 0 if nothing differs. Details are in `results/verdicts-*.txt`, all records of a run in `results/PART/SYSTEM/TEST-CASE-N/upper/out`.

| Script | Does |
| --- | --- |
| `make-base.sh` | the C libraries of a [named base](suite-versions.md#the-bases), by [`recipes.tsv`](../tests/qualification/recipes.tsv) |
| `which-base.py DIR` | names a base by its contents. The date of the build is ignored |
| `campaign.sh`, `judge.py`, `compare.py` | one table of cases; its verdicts; two sets of verdicts side by side |
| `judge-tests/test-judge.py` | tests the judge with records whose right verdict is known; needs no AROS |

**Your own system:** a directory `systems/NAME/Libs` with the libraries to lay over the guest. Without a stored result, compare it with the reference in the same campaign.

## Reading the result

- **FAIL**: a behaviour that is owed was violated, in a valid run. The reference has many: that is why this project exists.
- **pass**: observed as expected. **not reproduced**: a rare fault was looked for and did not appear.
- **INCONCLUSIVE**, **INVALID**: no verdict. A crash is inconclusive.
- **reported**: the behaviour is recorded; no contract settles it.
- T01b and T06 change by chance on `5e07`: a crash, or not ([why](suite-maturity.md#faults-of-aros-that-reach-into-our-measurements)).

## What has been tried

On 2026-12-26 all steps in an empty home directory, from a fresh clone: bases built, 920 runs, 451 of 452 verdicts as stored; the other is T01b, which changes by chance ([record](evidence/clean-trial/README.md)). It used *our* pair and *our* machine. That shows that no step is missing, not that it works elsewhere.
