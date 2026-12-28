# Versions of the suite and of the bases

Since 2026-12-26. Every result names **suite, base, guest and number of runs**. `campaign.sh` writes them, with the checksums of all programs, to `campaign.txt` in its output.

## The suite

The number is in [`tests/qualification/VERSION`](../tests/qualification/VERSION). It goes up when a change to programs, cases, expectations, limits or judge **could change a verdict**; with the reason written here, and before the campaign that uses it. Other changes keep the number; the commit is recorded anyway.

**Lines are compared only within one suite version.** Old results are not changed or judged again. They stay valid for what they say, under their own version.

| Suite | Code | What | Results |
| --- | --- | --- | --- |
| 1.1 | `e07eb51` | T01 to T04, T11, T12, T14 to T16 | [first](qualification-1.md) |
| 1.2 | `a135c33`, for dw2 `30a7cec` | T01c, T07, T08, T17, T18 | [second](qualification-2.md), [third](qualification-3.md) |
| 1.3 | `d0a420c`, T09 *e* `0567600` | T09, T10 | [fourth](qualification-4.md) |
| 1.4 | `c034a4c` | T05, T06, T13, T17 rest, T19 | [fifth](qualification-5.md) |
| 1.5 | `86cc5e4`; T22 *c* `a998375` | T20 to T27, P1, B1 | [sixth](qualification-6.md) |
| 2 | `9f11927` | the same tests; the three changes below | judged again as 2.1 |
| 2.1 | `acd4c39` | only the judge: T06 *own file* | [stabilization](#stabilization-2026-12-26) |
| 2.2 | `3095543` | corrections after the review of T01 to T19; below | [comparison with 2.1](#comparison-with-21), [prototype R.1](prototype-r-results.md) |
| 2.3 | `d463d84` | two blind places, found by faults in the prototype R.1; below | none: replaced before its first campaign |
| 2.4 | `730adb3` | T07 no longer presupposes what only the present system does; T29; below | [comparison with 2.2](#comparison-with-22) |
| 2.5 | suite of 2026-12-26 | T30: a block that a library gives to a program; below | results of 2.4 stay valid |
| **2.7** | the commit that adds this line | T22 *c*: its wrong case stores under the number now in use, for the old one was made harmless by the [repair of the slots](slots-repair.md#the-three-points-that-were-missing). `slotprobe` compares places. *Only T22 c, pass c and wrong c run again.* 2.6 was the local name of the programs with the second change | results of 2.5 stay valid |

The numbers 1.1 to 1.5 were given afterwards. The sets were built one after the other and did not change earlier cases, except where the results say so.

### What has to run again, since 2026-12-26

*Reason:* the owner asked whether long runs of things that had run before are needed each time. They are not.

| Occasion | What runs |
| --- | --- |
| step of a prototype | its own tests, the tests that the step is meant to change and those at risk; two runs |
| finished prototype | the whole suite with five runs and B1, **for the new system only**. Base and earlier lines: stored results of the same suite version, and beside the new system a sample of them (S0, I1 and every test whose verdict differs) |
| new suite version | only the cases whose program, steps, library or rule changed, on all lines. Results of the others are carried over, and named as such |
| driver, guest, pair or base changed in substance; or the sample differs from the stored results | everything |

Which files changed is found by comparing the built programs, not by judgement. A change of the driver that touches only a limit counts as no change in substance; it is named with the version.

### What changed in suite 2

1. **T06 takes the mixed form**, until now the diagnostic D06. The file is also written to while the number is open, so that proper copies happen too. *Reason:* the form of suite 1 makes no copy on a system that refuses all of them during `close()`. It cannot say *pass* about a correct system, only *invalid*. The expectation (QA-081) is the same.
   - New property **own file**: a copy that was granted leads to its own file. *Ground:* `dup()` in POSIX, and the violation as [worded with T06](qualification-5.md#causes): a copy is either good or refused. It has a wrong case of its own (a mark that is lost).
   - Fewer than 20 copies: *invalid*. A limit for the instrument, below what was seen with the diagnostic (42 to 72).
   - The old form stays runnable: `diag-t06-alone_a`, `diag-t06-alone_b`. The judge recognises it and applies the old rule.
2. **Records have a lock** (`cases/log.h`). "Go to the end, then write" was two steps, and one process could overwrite the line of another (T23, once). Changed in every program that writes records. A writer that cannot get the lock says so, and the run counts as broken.
   - **The instrument has a test now** (`cases-instrument.tsv`, I1): four processes, 200 records each. Its wrong case is the code without the lock.
3. T22 *c* in its repaired form.

No test was added for AROS itself.

### What changed in suite 2.2

*Reason:* the [independent review of T01 to T19](review-t01-t19.md), with one line for each finding. *No expectation changed.* No test was added.

- **Judge:** missing, crashed or damaged runs can no longer give a *pass*; violations are not dropped when something else goes wrong too; T07, T12 and T14 give one verdict for each property; T13 has a verdict, as decided with QA-044; T06 says *not reproduced*; the limits of T03 allow for the noise of the measurement.
- **Programs:** T05 looks for the thread that stays; T06 has another second wrong case; T14's child reports what it did; T17 *w, x* wait until the thread has failed; the driver counts failed programs in a loop and tells whether the owner in T18 got the memory of the library.
- **Cases:** T07 has five more controls.
- **`campaign.sh`** keeps the table of cases with the records.
- **The judge has tests of its own** ([`judge-tests`](../tests/qualification/judge-tests)): records with a known right verdict.

**Names of verdicts that changed:** T07 *x* is now *x, isolation* and *x, continuation*; T12 and T14 are split; T13 *x* is *x, exchange*.

## The bases

Recognised by the checksums of dos, stdc, stdcio and posixc ([`bases.tsv`](../tests/qualification/bases.tsv)), never by a directory's name.

| Base | Consists of | Called until now | Role |
| --- | --- | --- | --- |
| `5e07-0` | upstream `5e0716c030`, unchanged; posixc 0.56 | *upstream* in the first two results | history |
| **`5e07`** | the same with posixc 0.57 of `a6367f8b2c` ([patch](../patches/bases/5e07-posixc-0.57.patch)) | *next* in the third, *upstream* since the fourth | **reference**, stays unchanged |
| **`5e07+close1`** | `5e07` with the [repair of `close()`](../patches/posixc-close-race.patch) | *close* | **common base of all lines in stage 3** |
| `5e07-0+r1`, `5e07+r1`, `5e07+close1+r1` | with the [R1 experiment](../patches/r1) | *r1*, *closer1* | comparison only |
| `dw2`, `dw2n` | [release ABIv11_2026.09](reference-models.md); the second is mixed | the same | reference for line O |

**"upstream" was the name of two different bases.** That is why names now come from checksums. No conclusion depended on it: the third comparison found the same verdicts on both.

- Guest for all but dw2: pair `2026-12-22-d02e9b6ff6-gcc10.5` of [aros-sdk](https://github.com/JJDSNT/aros-sdk), hosted x86_64, **one CPU**. Kernel and handlers are therefore older than the C libraries.
- A rebuilt library differs in one byte or more: AROS puts the date of the build into it. The checksum names our files; a rebuild is a new entry with the same composition.
- A line under test gets a name of its own after the base, for example `5e07+close1+R.1`.

### What `5e07+close1` does and does not promise

Adopted by the owner on 2026-12-26 as common base for experiments. *Shown* for hosted x86_64 with one CPU: [results](qualification-6.md#the-repair-of-close). *Not shown:* SMP, other targets, and it together with upstream's #2922. *Not covered:* F05 (use of a descriptor while it is closed) and F06 (`utimes()`), so **a crash there is not the fault of a line**. It is no accepted solution, and not for upstream.

## Stabilization, 2026-12-26

Suite 2 on `5e07` and `5e07+close1`, 2 runs for each case, 892 runs; programs built anew ([evidence](evidence/suite-2/README.md)).

| Question | Answer |
| --- | --- |
| Do the records hold? | with the lock 14 of 14 runs whole; without it 14 of 14 damaged. No writer ran out of time in 892 runs |
| Did the new instruments change old verdicts? | `5e07` gives the verdicts of suite 1, except T22 *c* and T06, which were changed on purpose |
| Does the judge treat old records as before? | five earlier campaigns judged again: identical output |
| Does T06 tell the two bases apart? | `5e07`: crash in 3 of 4, and in the fourth 44 of 87 granted copies were dead: **fail**. `5e07+close1`: 4 of 4 pass, every copy good |
| Does `5e07+close1` change anything else? | no. T01 *b* crashed once here; repeated: 0 of 24 and 1 of 24. [Known fault of R0](suite-maturity.md#faults-of-aros-that-reach-into-our-measurements) |

**A fault in suite 2 itself, found while reading these values.** *Own file* compared the marks written with the marks found, and so called the run with 44 dead copies a *pass*. Its expectation had been worded rightly; the rule did not carry it out. The judge now asks that granted, writable and found be the same number. The programs did not change, so the stored runs were judged again. Because a verdict changed, this is **2.1**. In the same step the self-check S0 was added to the table of the third set, where it had been missing (it ran in the four other tables).

**Conclusion:** the instruments are stable. `5e07+close1` is the common base from here. Limits: [maturity](suite-maturity.md).

### What changed in suite 2.3

*Reason:* [two faults that 2.2 did not notice](suite-maturity.md#found-while-it-was-used). One had been put in on purpose, the other was real. *No expectation changed.*

- **T28, new, QA-027** (memory passes between threads; the entry is in the catalogue, until now only an upstream test covered it, and that one did not notice the fault). Threads take blocks and end, joined or detached; then other memory is taken from the system and written over. The program's blocks, the thread's blocks, a new block and `realloc()` have to be right.
- **T23 *c*, `errno`:** the two programs fail in different ways, and the first looks at its `errno` only after the second has failed. If both errors are the same, the case is *invalid*.
- **Driver:** a step may have 238 characters, not 158. Longer ones were cut without a word.

**Each was tried on a system with the fault before it was used** ([T28](evidence/suite-23/new-t28-on-four-systems.txt), [T23](evidence/suite-23/new-t23-on-four-systems.txt), two runs): both notice it (`…c6b` for T28, `…f1` for T23), and both pass on the base and on the corrected R.1.

### What changed in suite 2.4

*Reason:* found while line M was designed, before any code of it. In T07 the client puts its own file on the number of the library's log, and the run counts only if that worked. That it always works is a property of the present system, not a guarantee: POSIX lets `dup2()` refuse a number with `EBADF`. A system that keeps a library's numbers out of reach would have been called *invalid* in all of T07.

- **T07:** a refusal with `EBADF` is accepted and reported; then the texts in the files alone decide, by the same expectation. Another number *without* a refusal is still *invalid*. Three new tests of the judge.
- **T29, new, QA-043 and QA-105:** the client puts its file on the number of the library's log and then passes that number to the library. The text has to reach the client's file. *Reason:* T07 alone would let a system pass that solves the clash by always taking the library's side.

Tried on the base and on R.1, two runs: T07 gives the verdicts of 2.2, T29 passes on both ([values](evidence/suite-23/t07-t29-first-values.txt)). *This change was made with line M in mind, so it is stated here before M exists: it takes no expectation back, and T29 is an additional demand on M.*

### What changed in suite 2.5

*Reason:* [M.1](prototype-m-results.md) lost a block that a library had given to a program, and the suite did not see it.

- **T30, new, QA-044 and QA-007.** *v:* a block from a library is intact, can grow and be freed after the library was unloaded. *u, e:* a forgotten block comes back when library and program are both gone, in either order. How much stays while the library stays is a record without verdict.
- It is a program of its own. **No other program or step changed** (compared byte by byte), so all results of 2.4 are carried over.
- [First values](evidence/suite-25/t30-first-values.txt), two runs: base and R.1 pass all; M.1 fails *v* in both forms.

## Comparison with 2.2

2400 runs, five for each case on `5e07+close1` and on R.1 (`…R.1-c6c`), side by side. No run is missing. [Verdicts of 2.4](../tests/qualification/expected/2.4), the reference for the lines that follow.

| Question | Answer |
| --- | --- |
| Does a verdict change its sense? | **no**, on either system |
| What differs at all? | on the base: T01b crashed once in five (known: 0 or 1 of 24); T07 *bs each* fails in 5 of 5, before in 4; T26 *d* did not crash, before once. T16 by 1 or 2 bytes |
| T28, T29 | pass on both, all properties, 5 of 5 |

So T23 *c* `errno` on R.1, whose *pass* did not count in 2.2, **counts now**.

## Comparison with 2.1

920 runs, 2 for each case, programs built anew ([evidence](evidence/suite-22/README.md)). The records of 2.1 were also judged with the rules of 2.2, so that a change of the rules and a change of the programs can be told apart.

| Question | Answer |
| --- | --- |
| Does a violation of 2.1 disappear? | T06 *b, own file* on `5e07`: crashed in 2 of 2 this time, in 2.1 in 1 of 2. That is chance, not a rule: the old record still gives *fail*. No other |
| Is a violation new? | T13 *b one*, both bases: a crash during the exchange counts as failure, as decided with QA-044. No other |
| What else changed? | T06 on `5e07+close1` says *not reproduced* instead of *pass*; T01b never says *pass*; T07, T12, T14 are split |
| Do the new questions find anything? | no: the thread in T05 *c* is gone, the child's calls in T14 work, the owner in T18 did get the memory of the library, no program in a loop failed |
| Do the 96 verdicts of T20 to T27 change? | none |
| Does the judge give the known answers? | 55 of 55. The judge of 2.1: 15 of 55; 11 of the 40 others are verdicts that it does not print under that name |

**Results of 2.1 remain valid** with these exceptions, and lines are compared from now on with 2.2. *Some of the known answers were ours to correct first:* two named *pass* where the design says *not reproduced*, one contradicted the decision on T13, and in two entries only one of two runs had been damaged, so that a *fail* of the other was right.

## Suite 2.7 on other targets, 2026-12-28: no new version

`build.sh` takes another compiler (`CROSS`, `CROSSLIBS`), `campaign.sh` another runner and time limit (`RUNNER`, `LIMIT`). Cases, programs and judge are the same, so the verdicts are those of 2.7. For AArch64 the compiler needs `-mcmodel=large`, or the libraries of the suite do not open; `run-raspi.sh` gives `Run` no output file, which that file system refuses. m68k needs a limit of 400 s for T18.

## Commits renamed on 2026-12-26

62 files written by the compiler, with local paths of our machine, had been published by accident. They were taken out of the history with the owner's consent. Thirteen commits got new names; dates, messages and the present content are the same. Older evidence still says the old name (`campaign.txt` of suite 2: `238286e`).

| old | new |
| --- | --- |
| `12f01e7` | `684741e` |
| `88bf72b` | `6a1b328` |
| `e659bbf` | `86cc5e4` |
| `1fe7f92` | `2e8a268` |
| `ecba482` | `ac68701` |
| `529abc3` | `43b5aed` |
| `cf9ee65` | `13de4a3` |
| `0b173fc` | `42a29cb` |
| `307ef31` | `a998375` |
| `e02761b` | `fb5f230` |
| `238286e` | `9f11927` |
| `d931138` | `acd4c39` |
| `6727cc8` | `6ffdd67` |
