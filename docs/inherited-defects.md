# The inherited defects, gone through again

2026-12-29, stage [A3b](roadmap.md#before-the-judgement-the-inherited-defects-again), **first pass: only from evidence that we have, no new runs.** Numbers F.. are those of the [inventory](../AI_context/findings.md), where source and test of each stand. *No judgement of the architecture. Nothing here authorizes a correction.*

**Order of priorities** ([owner](contract-decisions.md#2026-12-29-binary-compatibility-with-compiled-programs-comes-last)): the coherence of the organization is judged by *programs linked again*. What meets only programs linked before is recorded in [section 10](#10-programs-linked-before-recorded-for-later) and decides nothing here.

**Five questions for each:** does it come from the fragmented evolution of the CRT? Does the organization resolve it, shown by a run? Does it show a gap in the organization? Is it independent? Do we change how often it happens, or what follows from it?

## 1. The suite on both systems, case by case

Suite 2.7, the same programs, *linked with the SDK of unchanged AROS*; one run each, hosted x86_64, one CPU. Unchanged AROS (with our repair of the `close()` race) against the clean build of [`experiment-1`](evidence/part-2/suite-release-1.txt). [List](evidence/part-2/inherited-compare.txt). *It counts 148 named verdicts; the counts of the release count repeated lines too.*

| Unchanged | Experiment | Cases | Which |
| --- | --- | --- | --- |
| fails | passes | 23 | state of a program that ended (T01, T02), memory (T03), a library's data and files (T04, T07 and T08 with *one* base), `errno`, mask, locale, lock, directory (T23, T25). *T07 `bs_each` is among them and varies: not counted by us* |
| fails | fails | 15 | slots (T22), signal mask (P1 *a*), a library's own file with *a base for each task* (T07), old programs with relative bases (T20 *r0*, T21) |
| **passes** | **fails** | **1** | **T20 `l_one`:** a thread's line is lost, with a program linked before; linked again it is right |
| crashes or does not end | fails | 8 | T20 *r*, programs linked before with relative bases: *they end now, with the wrong state, in silence* |
| inconclusive | inconclusive | 2 | T01b, T24 *b* |

## 2. From the fragmented evolution, and resolved in a run

| | Duty that was split or doubled | Shown by | Do we make something worse? |
| --- | --- | --- | --- |
| **#2100** state of a program given to the next | who runs: told by task and stack address | T01, T02; the reporter's programs | not seen |
| **F14** `errno` shared by nested and following programs | state found by the task | T23 *n*, T25 *e*, *u* | not seen |
| **F30, F77, F81** memory after `Exit()`, bases of the startup code never closed | the end of a program not told to the C library | T16: 12 757 to **53** bytes for each program; T21 *r*: 33 KB to **0**, **both linked again only** | **yes, for programs linked before:** T16 *126 041 bytes, ten times unchanged AROS* |
| **F51** a library's `chdir()` moves the process that unloads it | a late close acts in a foreign process | T26 *d* | not seen |
| **F31** lock, directory, unwritten data outlive the program | the end of a program tied to the last close of a base | T25 *l* | not seen |
| **F09** a library's number and its client's, *library with one base* | one table for two holders | T07 and T08, *one* | `fd.library` is needed at that border (F115) |
| **F19** threads do not share the program's state | "a base for each task" taken for "for each program" | T20, **linked again only** | **yes, for programs linked before:** section 1; T21 *r* loses 113 KB instead of 33 KB in each of 300 rounds |
| **F118** `atexit()` and destructors in a library never run | nobody says that a module ends | [slice 4](slice-4-libraries.md) | our first form crashed Mesa; repaired |
| **F29, F117** a program waits for a thread that has gone | the end of a task known to exec, not told to `libpthread` | `ends` | not seen |
| **F119** a late line in a file opened with `>>` vanishes | a loan without an end | `ends late`, `child` | *only where DOS grants a second reference* (F114) |
| **F122, F123, F126** `exit()`, `abort()`: which program? | taken from the base | `abrt` | **a changed result** for programs whose thread calls them; [direction only](ending-a-program.md) |

*F118 to F126 did not go away by themselves:* a statement had to be added in slice 4. That speaks for the borders, not for a free gain.

## 3. It shows a gap, in our organization too

| | What is missing |
| --- | --- |
| **F20, F85, F125** a block that changes hands | who may keep it when nobody says so. **F125 is worse with us:** unchanged AROS keeps the block. F85 the same in one situation, accepted by the owner |
| **F113 a** a borrowed output | that the lender's right has ended. Answered for `posixc` in slice 4; `stdcio.library` not looked at |
| **F52, F125, F128** a process without a CLI | for whom a plain process works. **F128 is worse with us:** it no longer finds the open files of who made it (`pfiles keep`: 0 wrong on unchanged AROS, 5 on the experiment). *The same sharing can crash unchanged AROS (F52)* |
| **F112, F107** children of `vfork()` | whose a child is, the thread's or the program's. *Run on both systems: the same fault* |
| **F122, the last part** a library's own thread aborts | a rule, not a fact |
| **F115, F121** `fd.library` | whether it is required, and when that is asked |
| **F56** unloading waits under `Forbid()` | who may wait at the end. *Destructors at the unloading now wait there too: possibly more often with us, not measured* |
| **T07, base for each task** | a library declares a state for each client *and* keeps a number for all. Fails on both, also linked again (7). Foreseen by [slice 2](slice-2.md) (L5). **Thought over since: a gap of ours.** The slices drop the fact that a library made the opening; [the form does not say whose a file is](form-is-not-ownership.md) |

## 4. Independent of the organization

Shown on both systems by the suite: **F23 to F25** slots and keys (T22), **F34** signal mask (P1 *a*), **F10, F11** what `exec()` hands on (T09). By their own runs or by reading:

- **exec, `dos`, kernel:** F67, F68, F71, F78, F92, F100, F105; `lddemon` F64, F69, F70, F86, F90; `task.resource` F103.
- **other libraries:** F94, F101; **F102** (`bsdsocket.library`) is *the same kind of fault as #2100 without any tie to the CRT*: it finds a program by its task.
- **`posixc`, `stdc`, `libpthread`, single functions:** F01 to F06 (descriptors), F35, F45, F47 to F49, F57, F74, F75, F106, F108.
- **genmodule:** F26 (a number used up at each load), F62, F104.
- **several CPUs:** F60 (`Forbid()` taken for a lock). *F59 was in a prototype only.*

**Independent does not mean untouched.** Three can be met more often with us, *by reasoning, not measured:* F86 and F90, if we open more libraries; F104, if a word of the task needs memory at more places. F109 (`vfork()` in threads) happens on both; our runs are too few to compare how often.

## 5. Not placed yet

- **Resolved by intention, no run found in this pass:** F07, F15 to F18, F22, F27, F33, F54, F55, F58, F80. *Some have been run on earlier lines (part 1, part 2), which is not the same as on the slices.*
- **Origin unknown:** F42 to F44, F53, F61, F65, F110, F116, F124.
- **Questions rather than defects:** F13, F28 (a blocked thread; `Exit()` with one is a [limit](slice-4-libraries.md) of ours too), F36 to F39, F46. *F32, F40, F41, F89 were not gone through in this pass.*

## 6. What this pass says, and what not

- **For the organization:** every defect of section 2 comes from one question answered by a stand-in, *who is it, and when does it end*. F102 shows the same outside the CRT.
- **Against it, or to be watched:** F125 and F128, worse than unchanged AROS *also for programs linked again*; T07; the gaps of section 3 are mostly one, *a right that nobody states*.
- **Not shown:** anything on several CPUs, and how often a fault happens. One run each.

**Next, small and chosen for the question:** the first group of section 5 on the slices, where a test exists; the cost of F86 and F90 counted by openings.

## 7. The suite linked again: prediction

*Written before the run, 2026-12-29.* All programs and libraries of suite 2.7 linked with the SDK of `experiment-1`, on the clean build.

- **T20 *r*, *r0*, `l_one`, T21 *r* pass:** they fail for the old link only.
- **T07 with a base for each task passes,** isolation at least. *If it still fails, that is a gap of the organization, and not of the link.*
- **T22, P1 *a* and T21 *k* still fail:** independent.
- **Nothing that passes now fails.**

### What came

[Verdicts](evidence/part-2/suite-release-1-linked-again.txt), one run. The same 148 named verdicts:

| | pass | fail | inconclusive |
| --- | --- | --- | --- |
| unchanged AROS | 100 | 38 | 10 |
| experiment, programs linked before | 122 | 24 | 2 |
| **experiment, linked again** | **132** | **14** | **2** |

- **Held:** T20 all pass, T21 *r* loses nothing. T22, P1 *a*, T21 *k* still fail. Nothing that passed on unchanged AROS fails.
- **Refuted: T07 with a base for each task still fails, in 6 of 6 kinds.** *My prediction went against what we had on record:* slice 2 had foreseen it, with the reason. It should have been looked up first (principle 9).
- **Not predicted, and against us: T16.** The suite only reports the loss after `Exit()`, so it stands in no list of failures. We had seen the number change with slice 1 and written "only byte counts differ". *Why: section 8.*
- The 53 bytes left fit F82 (the copy of the command line): 48 to 60 in the count of section 8, no base open.

## 8. T16: two results of equal weight

`left`, programs that leave by `Exit()`, bases counted; hosted x86_64, one run ([output](evidence/part-2/after-exit-bases.txt)):

| | first program | 16 more programs | `posixc` bases open then |
| --- | --- | --- | --- |
| unchanged AROS | 124 944 bytes | 316 256 | **1, the same for all** |
| experiment, linked before | 125 920 | 2 014 784 | **16, one for each** |
| experiment, linked again | **48** | **912** | **0** |

- **Merit of the organization:** who runs is known, the end is said, and what the startup code opened is given back. 99.6 % less.
- **Why unchanged AROS loses less with old programs:** each later program goes on in the base of the first one that ended. *That is the fault of #2100 itself.* The first program costs the same on both. **The saving and the fault are one mechanism,** so it can not be kept while the fault goes.
- **What is ours:** `dos` sees that the old program has left without coming back. It does nothing, because the startup code did not say how to close (`tp_Left` is empty). *A known fact without anybody who reacts to it.* That comes from the experiment, but it also shows a border: **the organization has no rule yet for a party that says nothing.**
- **Not decided:** give the bases back all the same, refuse such programs, or say what is lost. The first has a danger known from part 2: somebody may still work in them.

## 9. Placed since, by tests that were there

| | Result |
| --- | --- |
| **F12** a library opened by the new program keeps the old one's pipe open | **resolved:** T09 *d* fails on unchanged AROS, passes here ([both](evidence/part-2/t09-both.txt)). *From the fragmented evolution: whose files does an opening hold?* T09 *e*: no verdict |
| **F08, F52** a process that outlives the program that made it | **not resolved:** T24 *b* crashes at the same place on both, linked again too: it calls through the base of a program that has ended. *With F125 and F128 it is one question: for whom does a plain process work?* |
| **F21** `getenv()` of a library keeps its copy for everybody | **not resolved,** by reading: the copy lies in the library's own opening, which we did not touch. *From the fragmented evolution, small* |
| **F82, F83** | stay with us as on unchanged AROS: 48 to 60 bytes for a command line; about 340 for a program from Workbench |
| **F73** | the stale cases are right on both here (`pfiles stale`); *the crash of the unchanged system did not come in this run, so it shows no gain* |
| **F50** | **says nothing:** `Avail FLUSH` went well in 10 of 10 guests of the experiment, *and in 6 of 6 of the control* |

## 10. Programs linked before: recorded, for later

*No compensation is built for these, and they do not count in the judgement of the organization.* Each is marked by whether it fails **silently**, which is not to stay so.

| | Silent? |
| --- | --- |
| T20 *r*: threads with relative bases work in the wrong state | **yes** |
| T20 `l_one`: a thread's line does not arrive | **yes** |
| T16: 126 KB left after `Exit()` (F127) | **yes** |
| T21 *r*: 113 KB instead of 33 KB in each round | **yes** |

## 11. Where the review stands

**One question explains most of what is resolved:** who runs, and when does it end (#2100, F12, F14, F19, F30, F31, F51, F77, F81).

**Two questions make up what is missing in the organization:**

1. **A party that says nothing.** Plain processes (F08, F52, F125, F128), blocks that change hands (F20, F85), a library's own thread (F122).
2. **A fact that we had and dropped:** which library made the opening (T07).

**Independent** is about half of the inventory, mostly exec, `lddemon` and single functions.

*Still not placed:* the list of section 5, those without a run on the slices, the rest of unknown origin. **They do not hold up the judgement:** each is named, and none is counted for the organization.

