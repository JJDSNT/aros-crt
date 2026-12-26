# Qualification suite, first part

Executable tests for the guarantees of the [catalogue](../../docs/qualification/catalogue.md). Expectations, controls, verdicts and limits: [first test set](../../docs/first-test-set.md). Results: [first comparison](../../docs/qualification-1.md). Second part: [design](../../docs/second-test-set.md), [results](../../docs/qualification-2.md).

| | |
| --- | --- |
| `cases.tsv` | every case: test, role, catalogue entry, commands of the guest |
| `expectations.tsv` | what each test expects and by which rule; changed only in a commit of its own, with the reason |
| `scripts/` | steps for the driver. `diag-*` are diagnostics: they explain a result and give no verdict |
| `driver/qdriver.c` | starts programs in one process, as the Shell does. No C library |
| `cases/` | the programs; the wrong cases are in them |
| `library/` | L, the test library: one source, two forms (`qone`, `qeach`) |
| `scripts/make-second.py` | writes the steps and cases of the second part |
| `build.sh` | programs, with the SDK of the revision under test |
| `campaign.sh` | every case on every system, each run in a fresh guest |
| `judge.py` | verdicts from the files |

Version: `VERSION`; what changed between versions, and the names of the bases: [suite and bases](../../docs/suite-versions.md). `campaign.sh` writes both to `campaign.txt`, `compare.py` compares two sets of verdicts, `cases-instrument.tsv` checks the records themselves.

```
SDK=<build>/AROS/Developer GENMODULE=<of that revision> ./build.sh PROGRAMS
./campaign.sh PROGRAMS SYSTEMS OUT 5 4          # about 5 s for each run with 4 guests
./judge.py OUT
```

`SYSTEMS` holds one directory for each system: `Libs/` is laid over the guest of the pair, `C/` needs one file. The two systems of the first comparison differ in `Libs/dos.library` only. For T15 the campaign needs `keyprobe.library`, which `build.sh` makes.

**Reading a result**

- *fail* needs both controls to have worked. *Inconclusive* and *invalid* are no *pass*.
- `record` lines tell about internal circumstances (task, stack, a handle used again). They explain a result and **never decide it**. Nothing here reads slots, addresses of bases or open counts; that belongs to `tests/reproducers`.
- T15 and T16 are comparisons without verdict.
- A guest that the host could not start is tried again and listed in `not-started.txt`. Nothing else is repeated.
- Not here yet: T05, T06, T09, T10, T13. A pass of everything here is **no Green**.

## The line dw2

`build-dw2.sh` builds the same programs for the ABIv11 line, whose C library is another one, and two adapted forms of L (`library/qshare.*`). Run them with `GUEST=` its system and `CASES=` `cases.tsv` followed by the rows of `cases-dw2.tsv`. `judge.py` is the same for all systems. See [reference models](../../docs/reference-models.md).

## The third set

T09 and T10: `scripts/make-third.py` writes `cases-third.tsv`; run it with `CASES=`. One run answers for several properties, and the judge gives each a verdict of its own. Design: [third test set](../../docs/third-test-set.md).

## The fourth set

T05, T06, T13, T17 (from a pthread) and T19: `scripts/make-fourth.py ROUNDS` writes `cases-fourth.tsv`. T06 crashes the guest on present systems; run it apart from the rest. Design: [fourth test set](../../docs/fourth-test-set.md).
