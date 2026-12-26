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
| 1.5 | `e659bbf`; T22 *c* `307ef31` | T20 to T27, P1, B1 | [sixth](qualification-6.md) |
| 2 | `238286e` | the same tests; the three changes below | judged again as 2.1 |
| **2.1** | the commit after this campaign | only the judge: T06 *own file* | [stabilization](#stabilization-2026-12-26) |

The numbers 1.1 to 1.5 were given afterwards. The sets were built one after the other and did not change earlier cases, except where the results say so.

### What changed in suite 2

1. **T06 takes the mixed form**, until now the diagnostic D06. The file is also written to while the number is open, so that proper copies happen too. *Reason:* the form of suite 1 makes no copy on a system that refuses all of them during `close()`. It cannot say *pass* about a correct system, only *invalid*. The expectation (QA-081) is the same.
   - New property **own file**: a copy that was granted leads to its own file. *Ground:* `dup()` in POSIX, and the violation as [worded with T06](qualification-5.md#causes): a copy is either good or refused. It has a wrong case of its own (a mark that is lost).
   - Fewer than 20 copies: *invalid*. A limit for the instrument, below what was seen with the diagnostic (42 to 72).
   - The old form stays runnable: `diag-t06-alone_a`, `diag-t06-alone_b`. The judge recognises it and applies the old rule.
2. **Records have a lock** (`cases/log.h`). "Go to the end, then write" was two steps, and one process could overwrite the line of another (T23, once). Changed in every program that writes records. A writer that cannot get the lock says so, and the run counts as broken.
   - **The instrument has a test now** (`cases-instrument.tsv`, I1): four processes, 200 records each. Its wrong case is the code without the lock.
3. T22 *c* in its repaired form.

No test was added for AROS itself.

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
| Do the records hold? | with the lock 24 of 24 runs whole; without it 24 of 24 damaged. No writer ran out of time in 892 runs |
| Did the new instruments change old verdicts? | `5e07` gives the verdicts of suite 1, except T22 *c* and T06, which were changed on purpose |
| Does the judge treat old records as before? | five earlier campaigns judged again: identical output |
| Does T06 tell the two bases apart? | `5e07`: crash in 3 of 4, and in the fourth 44 of 87 granted copies were dead: **fail**. `5e07+close1`: 4 of 4 pass, every copy good |
| Does `5e07+close1` change anything else? | no. T01 *b* crashed once here; repeated: 0 of 24 and 1 of 24. [Known fault of R0](suite-maturity.md#faults-of-aros-that-reach-into-our-measurements) |

**A fault in suite 2 itself, found while reading these values.** *Own file* compared the marks written with the marks found, and so called the run with 44 dead copies a *pass*. Its expectation had been worded rightly; the rule did not carry it out. The judge now asks that granted, writable and found be the same number. The programs did not change, so the stored runs were judged again. Because a verdict changed, this is **2.1**. In the same step the self-check S0 was added to the table of the third set, where it had been missing (it ran in the four other tables).

**Conclusion:** the instruments are stable. `5e07+close1` is the common base from here. Limits: [maturity](suite-maturity.md).
