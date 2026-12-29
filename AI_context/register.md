# Register of work and its maturity

Updated 2026-12-27. One line per item, in exactly one class. An item changes class only with evidence or a decision of the project owner; the reason stays recorded. Details are in the linked documents.

**No solution for the original defect exists yet**; its direction is decided: [line M](../docs/contract-decisions.md#2026-12-27-m-confirmed-as-the-direction). No pull request has been made upstream, and one comment, [on #2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976).

**Defects and possible corrections not dealt with now:** [list of findings](findings.md), reviewed before acceptance.

## 1. Qualified and accepted

Results and decisions that later work may build on. **No implementation is in this class.**

| Item | What is established | Where |
| --- | --- | --- |
| **Line M as the direction** | Confirmed by the owner, 2026-12-27, on x86_64 evidence with one processor; the comparison of architectures is closed unless there is new evidence. *A direction, no implementation* | [decision](../docs/contract-decisions.md#2026-12-27-m-confirmed-as-the-direction), [conditions of the implementation](../docs/evaluation-before-4c.md) |
| **Contract of the life of tasks** | In force, 2026-12-26; QA-107 mandatory and not met | [contract](../docs/task-life-contract.md) |
| Retention of the CRT base (R0) | A later command receives an ended program's base; a parent loses its base; a late close changes another program's base; memory stays until the expunge. Closed by the owner, 2026-12-22 | [R0 results](../docs/r0-results.md) |
| What restoring the slots around `RunCommand()` does (R1) | Ends contamination, loss of the caller's state and memory growth; does not touch late close or library ownership; costs four side effects. Experimental result, **not** an accepted solution | [R1 results](../docs/r1-results.md) |
| First comparison by qualification tests, upstream `5e0716c030` and R1 | Output, rights and growth repaired by R1; first program's memory and foreign file fail in both; three regressions; Shell, `vfork()` and errno of threads kept. Accepted by the owner as a step, no approval of R1 | [first comparison](../docs/qualification-1.md) |
| A library's own file and its clients' files (T07, T08) | Upstream and R1: one base serves the own file and not every client; a base for each client the reverse. R1 gains T07 c, loses T08 d. Accepted by the owner as a step | [second comparison](../docs/qualification-2.md) |
| Reference models: posixc 0.57 on the older image, and the release ABIv11_2026.09 | The first behaves as upstream `5e0716c030`. The second separates programs and libraries, but an ordinary library does not reach its client's file or errno; its experimental sharing exchanges the two; threads share errno. Accepted by the owner as a step; this front is closed | [third comparison](../docs/qualification-3.md) |
| T10 and T09: nested program, `exec()` | Upstream and R1: errno is shared with a nested program; a library opened by the new program keeps its pipe. All systems: an ignored signal is not handed on; without `vfork()` a marked descriptor stays open. R1 repairs only the library opened after a nested program. Accepted by the owner as a step | [results](../docs/qualification-4.md) |
| T05, T06, T13, rest of T17, T19 | A program does not end while its thread reads from a pipe or waits for a mutex. Closing a number while it is copied crashes (order in `close()`, cause shown). A library with one base cannot exchange memory with a client in another process: crash. Upstream the next program finds errno and locale of the last; R1 repairs that, not errno of a nested one. Accepted by the owner as a step | [results](../docs/qualification-5.md) |
| T20 to T27, baseline B1 | Threads of a normally linked program share its state, with `relbases.o` not. What a program leaves reaches outside while a library holds its base. Old values in keys and slots. With one base for all, the first client's descriptor is lost. 870 runs; B1: 130 of 131 upstream tests constant on three systems. Accepted, with four gaps accepted provisionally | [results](../docs/qualification-6.md) |
| Suite 2.2 as instrument for experiments | Reviewed by two independent readers (T01 to T19) after T20 to T27; the judge has tests. Reference and common base measured with it. For experiments, not for accepting a solution | [review](../docs/review-t01-t19.md), [versions](../docs/suite-versions.md), [limits](../docs/suite-maturity.md) |
| The original hang was not reproduced | R0 shows the mechanism, not that hang | [ISSUE-0001](issues/ISSUE-0001.md) |

## 2. Demonstrated causes, no solution of ours

| Item | Demonstrated | Where |
| --- | --- | --- |
| Retention does more harm with upstream `5e0716c030` | A retained base flushes a foreign file's buffer and decides another program's file permissions; one-CPU x86_64 | [contracts, section 5](../docs/crt-contracts.md#5-retained-base-and-upstreams-recent-changes) |
| Reused pthread keys, records of foreign tasks | Three faults, one a crash after a reload | [ISSUE-0006](issues/ISSUE-0006.md) |
| Reused storage slot numbers keep old values | Crash in an unrelated library, value left by libpthread | [ISSUE-0007](issues/ISSUE-0007.md) |
| A closed per-task base is used as parent | Crash on three targets; PR #2904 (not ours) ends it on m68k: `unload` ended 0 of 10 without it, 4 of 4 with it | [ISSUE-0008](issues/ISSUE-0008.md) |
| A late close writes to the output of an ended program | `Avail FLUSH` alone stops or crashes the unchanged system: 13 of 24 ended, without that `Flush()` 24 of 24; hosted x86_64, one CPU | [ISSUE-0003](issues/ISSUE-0003.md), [evidence](../docs/evidence/late-flush/README.md) |
| No contract for values in storage slots | Nobody defines owner or validity; isolation is a by-product of complete cleanup, and fails after `Exit()` without any library | [slot ownership](../docs/slot-ownership.md); analysis of the conditions for a contract, **not a design and not agreed upstream**: [foundation](../docs/ownership-lifetime-foundation.md), [review](../docs/foundation-review.md) |
| `AllocAbs()` can create a free block of size 0 | 12 guests, source; independent of the CRT, suspended | [ISSUE-0010](issues/ISSUE-0010.md) |
| Two handlers started for one DOS device | Failed opens on one CPU and SMP, endless wait on SMP | [ISSUE-0009](issues/ISSUE-0009.md) |
| `vfork()` without exec trapped | Corrected upstream between `d02e9b6ff6` and `5e0716c030`; upstream's `vfork` and `mempool` tests pass with the new C libraries | [ISSUE-0006](issues/ISSUE-0006.md), log |

## 3. Experimental or candidate implementations

Kept as patch files. They are records, not part of a product, and none is qualified.

| Item | State | What is missing |
| --- | --- | --- |
| **[Repair of slots](../docs/slots-repair.md)** (F25), prerequisite of M | Candidate: 246 lines of verdicts compared, only the expected ones changed; a crash in its tests has an origin of its own (F50). [The three missing points](../docs/slots-repair.md#results-of-the-three-points) met: **qualified on x86_64 with one processor** | m68k, AArch64, several processors, cost. Whether it goes into a new base: owner |
| **`libpthread` in libraries** (F54, F55), independent of M | 224 runs as predicted, zstd right with it; [together with the keys](../docs/libpthread-in-libraries.md#results-1) (ISSUE-0006) all verdicts as predicted, upstream's tests pass. Missing: F58, more real libraries, other targets | [document](../docs/libpthread-in-libraries.md), [patches](../patches/libpthread/) |
| [pthread rework 0001 and 0002](../patches/pthread-keys/rework) | No regression found on one-CPU x86_64 (primary reference) and AArch64 SMP in QEMU | See class 4 for m68k; cost on SMP; hardware with a weak memory order |
| [Restoration in `RunCommand()`](../patches/r1) and the late-close check | Experiment only. The first **has regressions of its own** | errno, `Exit()`; a decision between the [alternatives](../docs/r1-alternatives.md); SMP, m68k |
| [Repair of `close()`](../patches/posixc-close-race.patch) and its three neighbours | **Qualified for hosted x86_64 with one CPU**, no regression; **common base for experiments** since 2026-12-26 (`5e07+close1`), not accepted as solution | SMP and other targets; F05 and F06; together with #2922; the owner's decision |
| [Prototype R.1](../docs/prototype-r.md) | Design and predictions published; **its core works** (a block knows its pool; start and end of a run told to the C libraries; files, directory and memory go at the end), [whole suite with five runs and B1](../docs/prototype-r-results.md). Known cost of R: a library that serves two programs at once loses its own file (T07 *a one*), and its memory when the program that opened it ends (T27 *m one*); `Exit()` leaves 46 KB, today 12.7. An experiment, not a choice of architecture | the other steps, tests of its core, the suite |
| [Prototype M.1](../docs/prototype-m.md) | On the core of R.1: a library is loaded as nobody's program and has files and memory of its own. [Whole suite and B1](../docs/prototype-m-results.md): against the base 39 failures gone, none worse. Known loss: a block that a library gave goes with the library (simplification of M.1, not of the line); `Exit()` leaves 46 KB (core); `select()` refuses a library's numbers. An experiment, not a choice of architecture | memory held by library and run; cost; stock libraries linked again; m68k, SMP |
| [Prototype M.2](../docs/prototype-m2-results.md) | M.1 with memory held by library and run, and bases closed after `Exit()`. 39 failures of the base gone, none worse; loses memory between clients (*h2*), `select()` open. [Maturity](../docs/prototype-m2-maturity.md). *The direction is confirmed since; the prototype stays a source of cases and numbers, its code is not promoted* | nothing: concluded as an experiment |
| **[Test builds of step 5](../patches/part-2/experiments):** identity apart from the account (form C); runs in the existing hooks (E); rule Q | Throw-away, hosted x86_64, one CPU. Suite: no verdict changed by C or Q. F102 cured by C and E, F98 by Q (rule Q since on the branch of part 2). [Existing hooks outside the lock, names for programs and libraries](../docs/one-mechanism.md): F103 gone. [Rule Q by `stdc` alone](../docs/rule-q-in-the-crt.md): works; H1 and `Exit()` open | [identity](../docs/identity-in-aros.md), [rule Q](../docs/closing-the-crt.md#rule-q-run); the owner's decisions; SMP and other targets |
| **[The end by statement, threads counted by `libpthread`](../docs/exit-by-statement.md)** (`exit-statement.diff`) | Test build, hosted x86_64, one CPU. After `Exit()` no base stays, no return addresses, no memory asked for; [a thread that goes on](../docs/who-leaves-last.md) works, where unchanged AROS and part 2 crash. Suite as the small build. *Not on several CPUs, m68k, AArch64; H1 open* | - |
| **[Recovery after `RemTask()`, 1996 evolved](../docs/record-and-recovery.md#6-tried-a-program-that-was-removed)** | Test programs only, on the build above, one CPU. What the startup code had on record comes back, by a process that stands in; also with a thread that works on. *Open: whether it may for programs that did not ask; several CPUs; crash* |
| **[A coherent C library](../docs/coherent-crt.md)** | Proposal, by reading: a base gives access, a context holds state for one identity that is said and not guessed. AROS unties these already, field by field. The owner agrees with the separation, with a reservation about ends, now in it. *First trial, one CPU, unchanged AROS: threads that use the program's base are right without hook and `fd_owner`; bases for each thread trap and lose `atexit()`. Modules with relative bases: not refuted, but one pointer answers two questions, for whom a thread works and how long its state lives; each rule for F54 fails at one. Surviving thread and `vfork()`: not refuted, but **a base can not point to its context**; the base says which C library, the name for whom the task works says whose state ([the three together](../docs/coherent-crt.md#12-the-three-together-and-what-we-knew-before)). One CPU. **[Rules of state](../docs/rules-of-state.md): proposed, for deliberation; no slice before.*** With it: [compromises and their reasons](../docs/compromises-to-overcome.md) | the owner's deliberation |
| **[The slice](../docs/slice.md)** (branch `slice`, `slice.diff`) | Test build from unchanged AROS, hosted x86_64, one CPU. State found by who works and which module calls; threads and `vfork()` right without the old compensations. Alone it lost a block that G2 keeps; **[joined with custody](../docs/slice.md#7-identity-and-custody-together) it does not**, without a special case. The heap of the `vfork()` child: new blocks that pass to the parent, [open](../docs/slice.md#73-first-realloc-a-fault-of-ours-measured-alone) | - |
| **[Possible then, possible now](../docs/possible-then-possible-now.md)** | Read. Four of six guarantees unfold aims shown by the history; a common `free()` was built in 2001 and taken back in 2002. For G2 and G3 the history is silent, *which counts neither way* | - |
| **[Parallels, by the question each answers](../docs/parallels-by-question.md)** | Read. ABI V1: continuity for identity and choice, not for life after the library. RISC OS modules: blocks belong to nobody, anybody may free. COM and NetWare: by statement. *No model decides G2, G3 or H8* | - |
| **[What the C library of 2013 gave a library](../docs/precautions-of-2013.md)** | Read, and run with the pools of before #1809, one CPU: whole while loaded, always lost afterwards, whoever had loaded. G1 is the aim of then; G2 and G3 are not. *The precautions are not listed in the commit; mailing list not found* | - |
| **[Loading gives no right to what the loaded library uses](../docs/loading-is-no-ownership.md)** | Run, one CPU: by that rule the same program keeps or loses its block with who had loaded before. A block noted for whom it was asked separates handed on from private. *No change of H8 or G3; situation II is constructed, no real library found* |
| **[A synthesis of the three lines](../docs/convergence.md)** (`synthesis.diff`) | Test build, one CPU. The rules of life in a core checked by a judge, 13 of 13 faults found; who is a holder is a parameter. *G3 open; several CPUs, m68k, room for the notes not done* |
| **[H1 in three, two kept by `stdc` alone](../docs/memory-after-a-library.md)** (`loader-keeps.diff`) | Test build, one CPU. Same blocks whole as in unchanged AROS in all that was run. *H5 at loading and H9 not met by this build, [met by the next](../docs/form-of-the-memory.md) (`small-memory.diff`), see [viability](../docs/viability.md); whether everybody who ever opened a library is owed its blocks: for the owner* |
| [Changes of 4B on M.2](../patches/prototype-m/faults): owner expires (s5b), holder noted at opening (s2, s2p), one space of numbers (s3), thread of a module (w), unloading by a process (u), base of a thread in a library (t), blocks without a pool (p), thread stated at creation (n) | Throw-away. Together the suite gives the verdicts of M.2-b, one run each; t was run with `zstd` only. [Evaluation](../docs/evaluation-4b.md), [what was uncertain](../docs/evaluation-m-uncertainties.md) | concluded as experiments. What they leave open: [pending matters](../docs/pending-matters.md) |
| AArch64 pair with GCC 16.2 | Toolchain built; system build stopped in the ports on 2026-12-25, can be continued; not in this repository | image, qualification, the owner's approval |

## 4. Investigated, result inconclusive

| Question | What we know | What would decide it |
| --- | --- | --- |
| **T: resource tracking of 1996/97, completed and evolved**, as an alternative to part 2 repaired | Stood a first refutation, by a model and one test in AROS. [Study](../docs/resource-tracking-evolved.md) | [joined with part 1 in a common core](../docs/common-core.md); see the next row |
| **Common core:** part 1's account, with loans in it | Meets the referee in a model, 8 threads, sanitizers, 7 of 7 faults found. Part 2 repaired as well, but for a small lateness of records | cost of noting every opening; who acts for whom; the room; `Forbid()` in AROS |
| Does the pthread rework make the m68k reload stop more often? | 5 of 20 with the rework, 3 of 20 unchanged: no difference shown, no equivalence either. The kinds of stop differ. A question of its own, whatever the origin | attribute the ROM address `0x00F83B64`; then reloads with #2904 ([ISSUE-0006](issues/ISSUE-0006.md)) |
| Where do these stops come from? | Three of eight are ISSUE-0008's `__init_fd()`; three at a ROM address not attributed; two without a trace, both unchanged | as above |
| Is the pthread rework slower or contended on SMP? | Measured in QEMU: creating a key costs 60 to 90 % more, reading and writing the same, no contention fault ([table](../docs/pthread-keys.md#cost-on-smp-2026-12-25)) | hardware with a weak memory order |
| `RemTask()` once took 60 ms on AArch64 | Did not come back; 23 of 24 at 0 ms and one at 20 ms in both libraries | nothing planned |
| Upstream's `pthreadtest` on m68k | Did not end in 3000 s, unchanged or patched | a faster target or a shorter test |
| 128 bytes missing once after an unloading with R1, 0 upstream | 5 of 5 runs of T03; does not grow. Origin unknown | nothing planned, unless new evidence shows that it matters |
| AArch64 guest trapped once in the system's boot | "Stack extends out of range" on CPU 1, before any test | nothing planned |
| Does a retained base leave the Shell in the program's directory, and change the directory of the process that closes it? | Predicted from the source (`__exit_chdir()`), not run. It would contradict the autodoc of `chdir()` ([guarantees](../docs/crt-uses-and-guarantees.md#21-promised-and-where-it-is-carried-out)). Restoring slots would not affect it ([review](../docs/foundation-review.md#31-a-cleanup-acts-on-the-process-that-runs-it)) | a run; none is planned |
| Does a file lock outlive a program whose posixc base is retained? | Predicted: `flock()` promises release at the program's exit, the code releases at the last close ([guarantees](../docs/crt-uses-and-guarantees.md#21-promised-and-where-it-is-carried-out)). Not run | a run; none is planned |
| Do programs or libraries outside the AROS tree rely on a base left by an ended program? | None found, neither in the tree nor in 37 external repositories ([survey](../docs/external-software-survey.md)). A chosen sample, mostly searched, not read: no proof. **Could overturn** the premise that a program's state is private to its run | binaries without source and trial on real software |
| Can a posixc program pass its `FILE` to a library built on stdcio (lcms2 in contrib)? | By source no: the two forms differ in what they hold. No caller found ([survey](../docs/external-software-survey.md#43-two-kinds-of-file)) | a run; none is planned |
| Is the first-client family of workarounds, and memory shared by modules, a matter of a missing rule for the owner? | Confirmed for tasks and threads on new cases; for these two families only the original cases exist ([review](../docs/adversarial-review.md#11-predictions-and-outcome)) | cases from other sources |
| Can a later command join the memory pool of a program that left a driver behind? | By source yes (`malloc.c`, slot and return address). Not run ([principles](../docs/ownership-principles.md#3-four-kinds-of-behaviour)) | a run; none is planned |
| Does "ready, findable, gone" explain cases that it was not formed on? | Not tested | the same protocol on another year |
| Do threads of a program linked with `relbases.o` lose the program's umask, streams and exit functions? | Predicted from the source (`relbases.c`, `umask.c`, `__stdio.c`, `__exitfunc.c`); no such program found; not run ([design of the suite](../docs/qualification-suite.md#42-a-group-of-faults-that-we-had-not-seen-d-src-nothing-run)) | a run; none is planned |
| Is memory that a library allocates the library's or its client's? | The call does not show it ([AQ-07](../docs/qualification/questions.md)) | reading of the binary interface, then a decision |
| Must everything of a run end with it? | No: IntelGMA keeps its bases on purpose for the driver that stays ([workarounds](../docs/workaround-patterns.md#5-our-foundation-in-this-light)). How a hand-over is recognized is open | a decision |
| Can stdc or posixc stay half unloaded? | By source yes: three expunge functions return no value, but it is tested ([observations](../docs/meta-qualification.md#6-new-observations)). Not run | the compiled code, then a run; none is planned |
| Thread locale lost, memory context empty after a nested program; errno pointer stale after a reload; null parent signalled (model B) | By source yes, four paths ([observations](../docs/rules-check.md#7-new-observations-about-the-sources)); not run | a test of each, when experiments are allowed again |
| Can a process that outlives its program use the next program's descriptors? | By source yes, if it has no CLI and opens posixc only then (same place). Not run | a run; none is planned |
| Does a program end if one of its pthreads was removed with `RemTask()`? | By source no, it waits without limit (same place). Not run | a run; none is planned |
| `exec()`, end with blocked threads, `rand()`, `pthread_sigmask()`: repair now or later? | Causes known or read, independent of the architecture ([list](../docs/roadmap.md#independent-repairs)) | the owner's decision, each by itself |
| Does a library's own kept descriptor stay valid after its first client ends, and do later clients' descriptors work in it, *today*? | Inferred from the source: yes and no. Decides whether five compositions would bring a regression ([second phase](../docs/confrontation-second-phase.md#2-cs12-property-permission-validity-context)). Not run | a run; one of the suggested first tests (X3), not authorized |
| ~~Is there a second gap in `dup()` itself?~~ | Answered 2026-12-26: yes, shown with a wait at that place; a third in `vfork()` ([results](../docs/qualification-6.md#the-repair-of-close)) | - |
| Does a stream opened through one posixc base and closed through another damage a pool? | By source: `fclose()` frees into the pool of the calling base; #1809 leaves it open ([basis](../docs/architectural-basis.md#12-sharing-contents-or-object)). Not run | a run; none is planned |
| Does a foreign task count as a thread for POSIX? | The text does not say; destructors do not run for them | a decision, not a test |

## 5. Pending and suspended

Suspension is a decision about priority. The knowledge stays valid and each entry says how to resume.

| Front | State | Resume with |
| --- | --- | --- |
| **R1, isolation between commands** ([ISSUE-0002](issues/ISSUE-0002.md)) | Experiment done; **answered by the choice of M**, not taken up by itself | - |
| **Architectural alternatives** | **Concluded.** Explored on paper ([assessment](../docs/confrontation-assessment.md)), three lines proposed, R and M tried, M chosen | new evidence only |
| **Method of qualification** | Tested on two real models by two evaluators; discriminates; [rules revised](../docs/judgement-rules.md) by the owner's decision and [checked once](../docs/rules-check.md): five of six criteria hold; D1 and D2 added by the owner; concluded for conceptual exploration only, **not** for a choice; R7, R8 tried once, not qualified; M1, M2 accepted, not yet used | the owner's assessment; a reader outside this model family |
| R2 late close, R4 resident ownership ([ISSUE-0003](issues/ISSUE-0003.md)) | Late close: check tested, waits for #2904. Ownership: nothing built | [assessment of the gates](../docs/roadmap-assessment.md) |
| pthread rework, on m68k | The rest is taken up again since 2026-12-27, with `libpthread` in libraries; *m68k qualification stays suspended* | the two m68k questions in class 4 |
| DOS handlers ([ISSUE-0009](issues/ISSUE-0009.md)) | Suspended by the owner, 2026-12-25; independent of the CRT | the design points listed there |
| C++ in resident libraries ([ISSUE-0005](issues/ISSUE-0005.md)) | Independent, suspended by the owner 2026-12-25; has a moment and a criterion now | [P1](../docs/pending-matters.md): in 4C, before the start and end of libraries are called ready |
| Overlay stall ([ISSUE-0004](issues/ISSUE-0004.md)) | Followed outside this project | - |
| ARM hardware, weak memory order | Needs a Raspberry Pi; QEMU does not show such faults | `run-raspi.sh` and the mix and race tests on a card |
| Comment on upstream #2100 | [Published](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976) 2026-12-25 ([text](../docs/community/issue-2100-comment-draft.md)); two answers so far, [evaluated](../docs/community/issue-2100-discussion.md); the owner decided not to reply until we have something new | replies; every further comment needs the owner's authorization |

## 6. Refuted hypotheses and discarded approaches

| Hypothesis or approach | Why it was dropped |
| --- | --- |
| *M6 as first measured* (35, 30, 2.5 KB for each library) | The record mixed a block left on purpose with a tenth of the library's cost. [Measured again](../docs/memory-within-limits.md#m6-the-limit-was-set-with-a-wrong-measurement) |
| Native binaries of AROS have to work without being linked again | Never asked for; [excluded by the owner](../docs/contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only). [Alternatives that are open again](../docs/what-binaries-cost-us.md) |
| #2587 already corrects the retention | R0 is the same before and after it, also with relinked programs |
| The faults come from the hosted overlay file layer | The same with output to `RAM:` and with controls ([R0](../docs/r0-results.md)) |
| pthread patch 0001, a generation number per key | Correct, but doubles every value table (528 to 1056 bytes lost per foreign task while records leaked). Replaced by clearing values when a key is created |
| pthread patch 0002, records in a storage slot | Used up one slot number per load, and a slow destructor held up `RemTask()` of other tasks (1980 ms measured). Replaced by a list of libpthread's own |
| Proposing patch 0001 upstream first, alone | Recommended before its memory cost was weighed; withdrawn |
| "Clearing other threads' values on key creation is a race on SMP" | Reason for rejecting that approach on 2026-12-24. With the exclusive key semaphore, tables that live until exit, and writes only to values that are set, no fault was seen on AArch64 SMP in QEMU; the design is the rework's. Weak memory order is still to be tested |
| `fd_concurrent` fails on AArch64 because of the pthread patches | The unchanged library fails and hangs too; cause in dos.library. With `PIPE:` started before, 24 of 24 pass |
| `mempool` shows a leak of 120 KiB per thread | The desktop was still loading; 32 to 64 bytes in all when the system is quiet |
| The `vfork()` trap comes from the retention | It happens without retention as well |
| Contamination needs a resident library | A program that ends by `Exit()` or leaves a base open does the same, 30 of 30 |
| Correct library ownership alone would be enough | The same cases |
| Per-opener CRT bases give a resident library streams of its own | deadwood2's line, which has them, needed a workaround for exactly this (`cc7496c858`) |
| Converting the CRT to per-opener bases | Not pursued, owner 2026-12-25: aligned with the maintainer, who prefers to define ownership and lifetime in the current model |
| Slots per run can release whatever a run leaves behind | Not derivable: an open count does not tell the program's opens from a library's ([foundation](../docs/ownership-lifetime-foundation.md), P5). The other parts of the idea stay open |
| One missing contract, or one root cause, explains all faults | Each of the three distinctions fails alone in at least one case; they share a place, not a cause ([basis](../docs/architectural-basis.md#2-one-problem-or-three)) |
| Only upstream can answer for whom the CRT is | Only the official promise is upstream's; use and needs follow from evidence ([answer so far](../docs/state-ownership.md#4-for-whom-is-the-crt)) |
| Counts of linked functions show what modules need | They show what is used. Mesa and radeonsi need streams and environment and avoid the CRT ([workarounds](../docs/workaround-patterns.md#5-our-foundation-in-this-light)) |
| Condition 3 has to be widened for state that ends too early | The gap lies in condition 1; the wording would need two exceptions ([review](../docs/contract-review.md#1-condition-3)) |
| The binary interface can tell for whom a library acts (AQ-07, AQ-08) | It shows the module for some calls, the purpose for none ([reading](../docs/binary-interface.md#2-what-a-call-brings-with-it)) |
| A process for each command, or for each owner of state | Breaks commands that change their Shell and the text of `RunCommand()`; separates a program from its own threads ([confrontation](../docs/alternatives-confrontation.md#16-process)). A process owned by a *library* stays a usable means |
| The present announcements of a program enclose its use of the C library | Libraries are opened and constructors run before, destructors after ([confrontation](../docs/alternatives-confrontation.md#14-declared-the-one-who-says-so)) |
| Minimal corrections alone can be the final state | Promises at a program's end still wait for the last close ([confrontation](../docs/alternatives-confrontation.md#12-ref-1-minimal-corrections)); by analysis, not run |
| The base is an object of the library that can be common to all programs if functions have no state | Existing programs write into it ([reading](../docs/binary-interface.md#1-what-is-inside-an-existing-program)) |
| POSIX and C11 support a `vfork()` child that closes files, `signal()` with threads, `strtok(NULL)` first | They leave it undefined ([review](../docs/evidence/expectation-review/README.md#what-was-wrong)) |
| The owner of CRT state must be declared, or: inferring it from context is the common cause | Right for threads and processes; none of 9 new corrections needed a declaration ([review](../docs/adversarial-review.md)) |
| A round without changes shows maturity | It may only mean weak questions ([criteria](../docs/foundation-maturity.md#41-what-was-wrong-with-the-first-set)) |
| A run is what `RunCommand()` executes | Programs that move to another process, handlers, and a program hosted in a library call ([survey](../docs/external-software-survey.md#3-what-a-run-is)) |
| Restoration in `RunCommand()` alone as the solution | Side effects, see R1 results. Still a possible part of one |
| Restoring the slots returns to a tested state | Seven of eight slot users were written after it was removed in 2023 |
| ISSUE-0006 is independent of R1 | Lost value tables become a cost of restoration |
| First errno test of R1 | It also failed on the unchanged system; replaced |
| Upstream's `Flush()` and umask changes are wrong | They are right for a live program; the retained base is what makes them harmful |
