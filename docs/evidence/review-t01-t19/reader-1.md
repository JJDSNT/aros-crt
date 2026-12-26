# Independent review of T01 to T19

*Shown* means read in the code or produced by running `judge.py` on altered copies of `records/` (`scratch/lab.py`, `try.py`, `try2.py`). The unaltered records reproduce the published verdicts, except for two artefacts of my unpacking: a line feed added after "bytes", and the missing trap marker. *Suspected* means argued, not demonstrated. "judge" is `tests/judge.py`.

## Blocks: a verdict can be wrong

**B1. T03a, T03b: a correct system fails on measurement noise. Shown.**
- `margin()` (judge:67-69) is 0 in the records. `spread` in `t03b` also becomes 0, because it uses only the spread *within* the references.
- The subject's own free memory at `mem start` differs by 80 bytes between its two runs (`0f47af90`, `0f47af40`), while `mem 1` is equal.
- I repaired the subject's records by giving back exactly the 1,114,112 bytes (17 x 64 KiB) that each program loses. Verdict: **T03b FAIL (1 of 2)**, "48 bytes stay"; the other run gives -32.
- One step of 16 bytes in one run makes T03a FAIL as well.
- One run suffices for a fail, so a good design will probably be rejected in 5 runs.

**B2. T06, both properties: violations are reported as INVALID. Shown.** judge:234 returns "invalid" for a failed open, a left-out round or no written mark, before anything is judged.
- *own file:* 41,993 copies granted, none writable: INVALID, not FAIL. This is the strongest form of the fault that the record of `T06-b-1` shows (87 granted, 43 writable).
- *foreign file:* 839 marks in G plus a single failed `open()`: INVALID. A damaged descriptor table is just what makes an `open()` fail.
- `leftout`: the design says such rounds are "left out and counted". The program stops at the first one (t06.c:92), and the judge discards the run.

**B3. T06, foreign file: prints "pass", which the design forbids. Shown.** "None: *not reproduced*, never *pass*" (first and fourth set). judge:280 (`None if new else 'not reproduced'`): the wording disappears once the `lose` control was run, as in suite 2's table. The same holds for *own file*. Nothing records that any copy overlapped a `close()`; only 20 copies are required (reach).

**B4. T06, own file: can fail for another reason than the one tested. Mechanism read in the source, frequency suspected.**
- The rule (judge:231-242) demands granted = writable = found in F. The fourth set says marks missing from F are *not judged*, because "two handles that append to F at once can lose text for another reason". The package contains no new expectation or ground for judging it.
- The reason is real: `__open()` handles `O_APPEND` by one `Seek()` to the end when opening (`__fdesc.c:612`), and `write()` does not seek. A copy that is still open from round *i* and the "f" of round *i+1* can overwrite each other, with a perfect `close()` and `dup2()`. One lost mark in 41,993 gives FAIL (shown).
- The locked "must pass" cannot reveal it. Granted but not writable is well founded; "written but not found" has to be kept apart.

**B5. T04: destroyed data passes. Shown.** `t04` (judge:88) reads only the file's size before the owner closes. With `other0` empty or altered at the end: **pass (2 of 2)**. The guarantee (five bytes arrive when the owner closes; QA-012: "file and buffer are untouched") is violated. The final file is in the record and T01c reads it; T04 does not.

**B6. T07 b, c, isolation: L's text in B's standard output passes. Shown.** `t07` (judge:138-139) reads only `log.txt` and `mine.txt`. With "L" in `b.txt`, B's own output, all `b*` and `c*` cases pass, because continuity is not judged there. A design that sends a library's lost number to the current program's output gets a clean pass.

**B7. T01b: the recorded "pass (2 of 2)" is unfounded.**
- T01a and T01c show that B writes through A's handle. In T01b, B's output is opened right after A's was closed, so it very probably gets the same address (`t01-b.step`, `qdriver.c:181-187`), and the stale pointer happens to be right. T01c-a records exactly this reuse in both runs.
- T01b does not record reuse. The owner decided that it "counts as inconclusive"; the judge prints *pass*.

**B8. T17 w, x (`t17w`): a crash is hidden. Shown.** judge:245 accepts `second(r) or r.ended`. In case x, `second.log` ends before A does. With the trap marker set in all x runs: **pass (2 of 2)**, both properties.

**B9. T09, T10 a: if everything crashes, nothing is printed. Shown.** `third()` (judge:203-216) takes the names of properties only from completed runs. With all runs of subject and controls trapped, the output has no line for the test: neither *inconclusive* nor *not run*.

**B10. T09 d, e: a hang before the situation arises is a FAIL. Shown.** `t09cd` (judge:196-198) returns `differs, did not come` for an unfinished run without checking `old pipe` or `library stays`. FAIL also came with `old pipe 0`, and without any sign that the new program had started.

**B11. All tests: missing controls and runs do not count. Shown.**
- With no "must pass" runs, T01 to T04 print "must pass: in the test itself"; T07, T08, T17, T18 and T01c print a clean verdict (judge:501, 514).
- One run instead of five prints "pass (1 of 1)". A missing case prints nothing. A run that could not start three times is deleted (`campaign.sh`, `one()`); the judge does not read `not-started.txt`.
- After a failed S0 the verdicts still follow unchanged (judge:497).

## Should be fixed

**S1. T17 d (one, each), T08 d_each, d_z1: reach not checked. Shown.** `t17` (judge:148) never looks at `loaded after-A`, `t08` (judge:142) only for `d_one`. With the library gone they still pass, although `expectations.tsv` demands "L in use or in memory". The same holds for T07 b, c with *each*. In the records the library was there.

**S2. T01, T02, T04, T18: "B ends" is not judged. Shown for T01a.** Without `end B` and with return code 20, T01a passes. No rule for T01 to T04 or T18 looks at `ran ... rc`. `s.ended` (judge:29) is also true when `driver.log` is missing or empty.

**S3. T05, T06, T09, T10, T19: the lock timeout goes unnoticed. Shown for T10.** `log.h` promises that the judge treats `LOG LOCK TIMEOUT` as broken. judge:29 searches only `prog.log`, but these programs write to logs of their own.

**S4. T07, isolation: B's own failure is called a violation. Shown.** judge:139: `mine != 'B1\n'`. If `atown` or `say` fails, the file is empty and the text says "isolation VIOLATED". `quse.c:171-172` prints `place` = `own` even when `dup2()` failed, so the check of the situation passes too.

**S5. T07: controls do not cover the stream cases or "each" (`t07-pass_*.step`, `t07-wrong.step`).** "Must pass" uses only `ownwrite`; `QOwnPrint()` alone is never shown to work, nor `atown`. The only wrong case is of form *one*, and it breaks isolation and continuity at once, so neither part is shown to be noticed by itself.

**S6. T12, T14, T18: the wrong case does not cover each part.**
- T12 takes back directory *and* variable (t12.c:31-33); T14 changes files *and* code (t14.c:25, 30). A rule blind to one part would still "report".
- T18's only changes memory (`t18-wrong.step`); errno has none.
- T05 *file* is reported only because the program still runs (t05.c:72). No control ends and leaves the file locked.

**S7. T14: the child's acts are not verified.** `dup2()` and `close()` in the child report nothing (t14.c:28-29). A child with an empty or useless table changes nothing, and "the parent is unchanged" passes trivially. QA-021 also expects the pipe between them to work and end; T14 has none.

**S8. T18: reach unknown.** The rule (judge:153-156) checks that the owner has 8 MiB, not that it got any memory of the unloaded library. About 256 MiB are free. The design admits the limit, but the verdict is a plain *pass*, and no record says whether the provocation worked. Suspected: a different allocation order loses the hit without a trace.

**S9. T03b: state kept for the first program is booked as "library's own".** The reference `nothing` (judge:80-85) also runs a first program that uses the library. A retained C library state (tables, streams, base) is in both and is subtracted. Only `malloc()` memory is judged, while QA-007 wants the two "told apart". T03a likewise takes steps of `nothing` as its margin: a loss there widens the tolerance.

**S10. T13: rule and decision differ.** QA-044 is now *conditional*, and the decision says "T13 *b one* fails". The judge (judge:286-294) has no verdict and does not evaluate the controls. Only the second 1000 rounds are measured (quse.c:75), so a single loss before them stays unseen.

**S11. T05, ends: a thread left alive passes.** "Ended" means that `RunCommand()` returned (`t05-a-2.step`, t05.c:48). A design that returns from `main()` and leaves the thread waiting, in code that is then unloaded, passes; the guest is shut down soon after. A look for the task afterwards is missing.

**S12. T15, T16: numbers without validity.** The driver's `loop` ignores return codes (qdriver.c:196). `qkey` returns 20 if it cannot open the library; the result would be "0 bytes", the best value. The wrong case is printed, never evaluated (end of `judge.py`).

**S13. T17 w, x, main: order assumed.** Main reads errno after `Delay(5)` (quse.c:111-112); nothing records that the thread had failed by then. If it had not, 77 proves nothing. The records do not tell.

## Notes

- **T02:** QA-002 also names user ids; not tested.
- **T10 a:** QA-010 names streams. Only files opened by A are checked, not its standard output. Locale means `LC_CTYPE` only. Otherwise situation, order of exit functions and controls hold; the errno FAIL is founded.
- **T10 b:** the situation is checked and the controls differ in the right place. Only form *each* exists.
- **T11:** each thread fails and *then* yields, so no switch inside a failing C function is sought, though the design says "at once". QA-025 also names plain tasks, processes and stdio. Rule and wrong case are otherwise sound.
- **T17 a, b:** one error value from one function (`open()`, 2). Otherwise nothing found.
- **T19 random:** the published table still says "as in B alone"; the judge asks only that B's number is not the eighth of A's sequence. The change is recorded in the design, but *pass* hides that the system does not give the sequence of `srand(1)`.
- **T19 n:** whether B's end runs A's exit function is not judged. The other properties: situation checked, FAILs founded.
- **T09 a, b:** rules match the published table; every property has a wrong case that is reported. "Must pass" contains no `exec()`, so a failure of the reporting program after `exec()` would not show there.
- **T09 c:** situation and controls checked; nothing found.
- **T09 e:** `library stays` is trivially true, because the program itself still holds the library.
- **T08 a, b, c:** three texts in order are asked in full; wrong case for the right reason. Nothing found beyond the general points.
- **T01c:** nothing found beyond B11 and S2.
- **T01, T02 a:** situation checked by `used()`; FAILs founded.

## Verdicts in `records/`

| Verdict | Judgement |
| --- | --- |
| T01b *pass* | unfounded (B7) |
| T18 a *pass* | observed, but reach unknown (S8) |
| T06 b, own file *FAIL* | supported by 44 granted copies that could not be written, not by lost marks. The ground is missing in the published design (B4) |
| T13 b_one *reported* | contradicts the decision (S10) |
| T19 random *pass* | true only for the narrower question |

I found no other recorded verdict to be wrong. T03a, T03b and T04 are rightly FAIL here; their rules are unsafe for a *better* system (B1) or a differently broken one (B5).
