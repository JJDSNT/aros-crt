# Findings to come back to

Asked for by the owner on 2026-12-26: nothing that we found may get lost while the architecture is being worked on. One line for each defect, insufficiency, suspicion and possible correction **that is not settled now**. The [register](register.md) says how mature our *work* is; this list says what happens to each *finding*. Details stay in the linked places.

**It widens no scope and authorizes no work.** It is read again as a whole [before acceptance](../docs/roadmap.md#review-of-findings).

- **Evidence.** *shown*: seen in a run, cause known. *seen*: seen, cause not known. *read*: from the source, not run.
- **Expected**: our guess what the architecture does to it. *A guess is no result.* **A** resolved by the architecture in every line; **L** depends on the line or on how it is built; **I** independent, needs its own correction; **?** unknown.
- **Revisit**: the stage of the [roadmap](../docs/roadmap.md) at which the entry is taken up *at the latest*. **3**: with the experiments, for it may differ between the lines or be inherited by one. **5**: targets and real software. **own**: when its independent front is opened; if that has not happened, at the end of 4. *Whatever is written here, every entry is gone through at the end of 4.*
- **Afterwards**: filled in at the review, each with a run or a reason: *resolved by the architecture*, *still relevant, own correction*, *no longer applies*, *correction taken over or examined again*, *needs investigation*. Until then: **open**.
- An entry is never deleted or renumbered. **F** finding, **C** correction of others, **K** limit or choice.

## Life of descriptors: `close()`, `closedir()`, `dup()`, `vfork()`

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F01** | `close()` leaves the number in the table until the handle is closed; a copy made meanwhile crashes | shown, [T06](../docs/qualification-5.md#causes) | [candidate](../patches/posixc-close-race.patch), [qualified for x86_64 UP](../docs/qualification-6.md#the-repair-of-close); other targets missing | I | **1**, in progress | open |
| **F02** | the same order in `closedir()` | shown: crash with the unchanged library, `c6 d` | [candidate](../patches/posixc-close-race.patch), [qualified for x86_64 UP](../docs/qualification-6.md#the-repair-of-close); other targets missing | I | **1**, in progress | open |
| **F03** | `dup()`, `dup2()`, `fcntl()` look up and count in two steps | shown with a wait put into that place | [candidate](../patches/posixc-close-race.patch), [qualified for x86_64 UP](../docs/qualification-6.md#the-repair-of-close); other targets missing | I | **1**, in progress | open |
| **F04** | `vfork()` copies the parent's table without its lock, while another thread of the parent closes | shown with a wait put into that place, 2 of 3 | [candidate](../patches/posixc-close-race.patch), [qualified for x86_64 UP](../docs/qualification-6.md#the-repair-of-close); other targets missing | I; the code may go with the table's design: L | **1**, in progress | open |
| **F05** | `read()`, `write()` and others use a descriptor after the look-up without holding it: use after `close()` | read | none | I | **own**, else **4** | open |
| **F06** | `utimes()` walks the table without its lock; with #2922 also `futimens()` and `utimensat()` | read, [audit](../docs/upstream-audit.md#commits-db5ca25612-to-5e0716c030-2026-12-25), [triage](../docs/upstream-prs-2026-12-26.md) | none; our candidate has the tools | I | **own**, else **4** | open |
| **F07** | `vfork()` called by a pthread: the child copies the thread's own, empty table, not the program's | read | none | L | **3** | open |
| **F08** | a process that outlives its program uses the table of whatever program its parent runs next | read, [observation](../docs/meta-qualification.md#6-new-observations) | none | A | **3** | open |
| **F09** | a library's own number leads to another program's file, or its client's is not found | shown, [T07, T08](../docs/qualification-2.md) | none; [idea](../docs/proposals.md#the-bare-number) | L: the hardest open point | **3** | open |

## `exec()`

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F10** | without `vfork()` a descriptor marked close-on-exec stays open | shown, [T09](../docs/qualification-4.md) | none | I | **own**, else **4** | open |
| **F11** | an ignored signal is not handed on | shown, T09, all systems | none | I | **own**, else **4** | open |
| **F12** | a library opened by the new program keeps the old one's pipe open: the reader never sees the end | shown, T09 *d* | `90b917a214` (deadwood2's line): right in *dw2n* | L | **3** | open |
| **F13** | nothing is defined if `exec()` cannot start the new program | [open question](../docs/confrontation-assessment.md#7-what-stays-open) | - | ? | **own**, else **4** | open |

## State of a thread and of a run

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F14** | errno belongs to the task: a nested or following program shares it | shown, [T10](../docs/qualification-4.md), T19 | none (R1 repairs part) | A | **3** | open |
| **F15** | R1 writes errno into memory of others after an unloading | shown, T18 | none | A: must not come back | **3** | open |
| **F16** | stale errno pointer after stdc was unloaded and loaded again | read, [rules check](../docs/rules-check.md#7-new-observations-about-the-sources) | none | L | **3** | open |
| **F17** | a program's thread locale is lost after a nested program | read, same place | none | A | **3** | open |
| **F18** | after a nested program a library gets another memory pool than the program | read, same place; related to F20 | none | L | **3** | open |
| **F19** | `relbases.o`: threads do not share umask, streams, handlers, `srand()`, exit functions; a stream left open is lost even *without* threads | shown, [T20](../docs/qualification-6.md); a thread's stream closed by `main()` after its end: **crash** | none | A | **3** | open |
| **F20** | a client in another process cannot exchange memory with a library with one base: crash | shown, [T13](../docs/qualification-5.md) | none | L | **3** | open |
| **F21** | a library's `getenv()` reads the caller's variables and keeps the copy for everybody | shown, [F4 there](../docs/openal-findings.md) | none | L | **3** | open |
| **F22** | a stream opened through one base and closed through another is freed into the wrong pool | read, [basis](../docs/architectural-basis.md#12-sharing-contents-or-object) | none; #1809 leaves it open | L | **3** | open |

## Thread keys and storage slots (TLS)

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F23** | a new key shows the value of a deleted one | shown, [ISSUE-0006](issues/ISSUE-0006.md) | [rework 0002](../patches/pthread-keys/rework/0002-clear-on-create.patch), [works together with `libpthread`](../docs/libpthread-in-libraries.md#results-1), candidate | I | **own**, else **4** | open |
| **F24** | records of tasks that pthreads did not create are never given back | shown, same | [rework 0001](../patches/pthread-keys/rework/0001-foreign-task-list.patch), the same, candidate; m68k inconclusive | I | **own**, else **4** | open |
| **F25** | a slot number that is used again shows the old value; can crash an unrelated library | shown, [ISSUE-0007](issues/ISSUE-0007.md); [T22 *c*](../docs/qualification-6.md) | [repair](../docs/slots-repair.md#results-of-the-three-points): all points met on x86_64 with one processor; other targets open | I, and L if the design uses slots | **3** | open |
| **F26** | libraries with a base for each task use up one slot number for each load | shown, same | none; *not before F25* | L | **3** | open |
| **F27** | a base for a task, closed by another task, is used as parent | shown, [ISSUE-0008](issues/ISSUE-0008.md) | upstream [#2904](https://github.com/aros-development-team/AROS/pull/2904), not ours | L | **3** | open |

## End of threads and programs

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F28** | a program does not end while its thread is blocked in `read()` or on a mutex | shown, [T05](../docs/qualification-5.md) | none | I; a design that waits for threads *inherits* it | **own**, else **4** | open |
| **F29** | it does not end if one of its pthreads was removed with `RemTask()` | read, [observation](../docs/meta-qualification.md#6-new-observations) | none | I | **own**, else **4** | open |
| **F30** | `Exit()` loses memory and files | shown, T16 | none | A in R and M, not in O | **3** | open |
| **F31** | file lock, directory, unwritten data and a date set on an open file outlive the program when a library holds its base | shown, [T25 *l*](../docs/qualification-6.md) | none | A | **3** | open |
| **F50** | a late close calls `Flush()` on the output of a process that has ended: `Avail FLUSH` alone stops or crashes an **unchanged** system | shown, cause isolated, [B1](../docs/qualification-6.md#b1-the-state-before-any-change) | none; the [diagnostic](../docs/evidence/late-flush/README.md) is no repair. **It is also the origin of the crash of T26 *d*** ([shown](../docs/slots-repair.md#t26-d-the-crash)). **Since 2026-12-26 upstream [#2940](https://github.com/aros-development-team/AROS/pull/2940), open:** at the end of a base it flushes only what is still output of the calling process; says itself that it does not solve #2100 | L: whose output is it? | **3** | open |
| **F51** | `chdir()` of a library: the late close changes the directory of the process that unloads | shown, [T26 *d*](../docs/qualification-6.md) | none | L | **3** | open |
| **F52** | `__init_fd()` takes every process without a CLI for a thread and lends it its creator's table of files, which nothing keeps: a process that opens the C library itself crashes | shown, [T24 *b*](../docs/s5-results.md#t24-b-a-process-that-opens-the-c-library-itself): 7 of 21 without a CLI, 0 of 16 with one | none. *Thread* has to be stated at creation; for `pthread_create()` it is known | A in the definitive M, if a decision about plain processes is taken | **4C**, contract | open |
| **F53** | m68k: memory lists are damaged after rounds of *fetchgone* (library unloaded by its client, which leaves with `Exit()`); **with the pair's own system too** | seen, [A5](../docs/a5-m68k.md#not-explained-memory-is-damaged-after-fetchgone); origin undetermined | none | ? | **5**, before m68k counts | open |
| **F54** | `libpthread` in a library with a base for each client: every new thread crashes in `setjmp()`, for it has no base | shown, [real libraries](../docs/real-libraries-2.md#after-the-first-run-a-worker-of-zstd-cannot-start-at-all) | **prepared apart from M**, [patches](../patches/libpthread/), [document](../docs/libpthread-in-libraries.md) | I | **4C**, or own | open |
| **F55** | `libpthread` in a library takes the program that loaded it for thread 0; a worker at the same task address is taken for it, misses its cancellation, and unloading waits for ever. **Also: a new client at that address reads the ended program's thread-specific value, and a thread's destructors never run** | shown, 4 of 4 stuck runs, 0 of 20 when corrected, [the same](../docs/real-libraries-2.md#a-second-defect-in-libpthread-thread-0-of-a-library-is-its-loader) | **prepared apart from M**, [document](../docs/libpthread-in-libraries.md) | I | **4C**, or own | open |
| **F56** | unloading a library with a file open waits under `Forbid()`; a file system that does it for a file of its own hangs, **base too** | shown, [unloading](../docs/unloading-without-waiting.md#results) | [experiment u](../patches/prototype-m/faults/u-unload-by-a-process.patch) | A in M with u | **4C** | open |
| **F57** | `pthread.h` brings the types of exec (`BYTE` and others) into a program's names; zstd does not compile with threads | seen, the same document | none | I | **own** | open |
| **F58** | `libpthread` in a library with `norootrellibs` crashes when the library is loaded: its start calls `stdc`, which such a library's own base does not have | seen, one run each with and without our patches, [document](../docs/libpthread-in-libraries.md#dependencies); no library in the tree is known to do it | none | I | **4C**, with the start of libraries | open |
| **F62** | *(called F59 for some hours on 2026-12-27; that number was taken)* genmodule fills in neither version, revision nor size of the table of functions for a *resource*, unless it asks for automatic setting up. Whoever opens one cannot see what it has; a call of a missing function jumps to address 0 | shown: control kernel, `task.resource` reads 0.0; read in `writestart.c` | our new `task.resource` fills them in itself, [step 1](../docs/design-part-1.md#step-1-results) | I | the general repair in genmodule: *independent correction*, not part of 4C-1 | open |
| **F63** | *(called F60 on 2026-12-27; that number was taken)* *our own code:* a module that is unloaded without `lddemon` leaves its owner an orphan, with what it holds; a C library it had entered can never be unloaded again | shown by S4, repaired the same day in patch 0003; no such unloading found in the tree, by a search that is not complete | [proposal and test S4](../docs/design-part-1.md#a-module-unloaded-past-lddemon) | I | **4C-1, before step 4**; done; memory freed without `UnLoadSeg()` stays a limit | repaired |
| **F64** | *upstream, m68k only:* `lddemon` waits for a task that waits for `lddemon`. There a library is set up *in the daemon*. A task asks for library A, holds A's lock and waits for the daemon; the daemon is setting up B, which opens A. Afterwards no library can be loaded any more. Two programs starting at the same time are enough | shown on a ROM *without* our patches by [`loadrace`](../tests/part-1/loadrace.c), [runs](../docs/evidence/part-1/loadrace.txt); not on x86_64, where the caller sets the library up; *but two libraries that need each other, opened by two tasks, hang there too* | none; `loadtest` uses two unrelated libraries on m68k | I | **own**, authorized 2026-12-27: [design and results](../docs/lddemon-deadlock.md); candidate runs right on m68k and x86_64, AArch64 missing | open |
| **F65** | *AArch64 with several processors, cause a hypothesis:* a start can fail with "Stack extends out of range" on `CPU #0n Bootstrap`. *Hypothesis:* `cpu_Register()` sets the task's stack to its upper end in the middle of a C function; leaving it gives back 64 bytes, so the stack lies 64 bytes too high until the next function has begun, and an interrupt just then raises the alert | seen **once**, with our patches; the numbers fit (upper `46ae0`, stack `46b20`), [log](../docs/evidence/part-1/aarch64-bootstrap-stack.txt). Then 172 starts, 92 of them of a control without our patches: *not seen in either*. So neither upstream nor we are shown to be the cause | none | ? | **own**, separate; upstream only when it is seen on the control or the cause is proved | open |
| **F66** | *our own code, part 1:* `RemLibrary()` and `RemDevice()` do nothing, without a word, while another task holds the list of `lddemon`: an occupied lock is taken for "is being loaded". Classes of USB have a device in their own code, remove it and are then unloaded; the device would stay in the list and point to freed code | counted: 17 times on x86_64, 38 on m68k, 0 without part 1 ([run](../docs/evidence/part-1/loadcross.txt)); the consequence for a class read, not reproduced | none | I | **own, part 1, before step 4**: [what has to hold](../docs/design-part-1.md#remlibrary-what-a-caller-may-rely-on-f66) | **corrected in part 1**, x86_64, m68k, AArch64 ([results](../docs/design-part-1.md#f66-results)) |
| **F67** | *upstream, m68k only:* 6 bytes of the supervisor stack are lost with each task that ends; after about 1340 it runs into other memory | measured on our base, [run](../docs/evidence/m68k-supervisor-stack.txt); reported and corrected in the open [#2632](https://github.com/aros-development-team/AROS/pull/2632) | #2632, [kept here and tested](../patches/m68k-supervisor-stack/README.md), not in the common base; it changes the entry of `Dispatch()`, which AmigaOS has differently | I | **independent**; before m68k counts, and before F53 is looked at again | open |
| **F68** | *upstream, several processors:* `NewAddTask()` returns a task that could not be started and has been cleaned up | read, [note](../docs/upstream-prs-2026-12-27.md#2683); not reproduced | none | I | **5** | open |
| **F69** | *inherited from AmigaOS (2.0 and 3.1 do the same), m68k only:* a library that, while it is set up, waits for a process that opens another library from disk: the daemon waits for that process, and the process for the daemon | shown on the base, and with the correction of F64 as well (R13); right on x86_64 | none; F64 only sees waiting for `lddemon` itself | I | **known insufficiency, put off by the owner 2026-12-27.** [No way to remove it keeps the classic behaviour whole](../docs/f69-classic-contract.md); stays, documented. [Impact, and when to take it up](../docs/lddemon-deadlock.md#a-limit-waiting-that-lddemon-does-not-see-f69) | open |
| **F70** | *upstream, m68k only:* the port of `lddemon` uses the signal of Ctrl-F, and a library is set up in that same process: a set-up that waits for Ctrl-F is let go by any request for a library | shown by our own test, [F66](../docs/design-part-1.md#f66-results); what `ramlib` uses is not known | none | I | independent; known, look at it together with F69 | open |
| **F71** | *upstream, m68k only:* `Exit()` of a C program writes A1 to the address in A2 minus 168. Its entry is made for BCPL, where A2 is the global vector | shown: `move.l %a1,%a2@(-168)` at `BCPL_Exit`; crashes 3 of 3, none of 28 ends with A2 pointing to own memory; the unchanged system crashes too. [Text](../docs/design-part-1.md#exit-on-m68k-writes-to-a-foreign-address-f71) | independent correction, small; not begun | I | owner decides; before m68k campaigns with `Exit()` | open |
| **F72** | *our own code, step 4:* **regression in between.** Each program that leaves by `Exit()` leaves its bases behind; before, programs with the same stack address shared one. m68k with `posixc` 15.8 KB each, x86_64 with `z1` 41 KB (34.4 `posixc` + 6.8 `z1`) | [measured](../docs/design-part-1.md#bases-left-behind-a-regression-in-between-to-be-resolved-in-part-2) | **mandatory in part 2, in [three parts](../docs/contract-decisions.md#2026-12-27-c-decided-f72-in-three-categories-f78-on-its-own):** a, opened by startup code: 0 bases, 0 bytes, no orphans (M0, G2); b, handed over: kept whole; c, explicit and abandoned: counted apart. [Ledger](../docs/part-2-results.md#ledger-of-f72); life cycle of the bases of `stdc` and `stdcio` checked, on which missing growth says nothing. No optimisation, no cost of M | M | **2** | a: **ended by step 3** (0 bases, three targets), in no base, except for F84; what the startup code keeps besides libraries is F82, F83. b kept. c counted, 113 KB |
| **F77** | the pool of a program that left by `Exit()` stays, and a later program in the same process whose stack has the same address allocates from it: 78 KB on x86_64 for each different address; what the later one leaves there never comes back. *In the unchanged code too.* The measurements of F72 did not show it | [shown on three targets](../docs/step-0-part-2.md#3-the-missing-pool-f72-is-larger-than-measured) | none | A | **part 2**, with F72, same criterion | [ended by step 1](../docs/part-2-results.md), in no base; what stays is now F72 alone |
| **F78** | *upstream, exec with TLSF:* `CreatePool()` does not notice that there was no memory for the index of the pool, and uses it: crash | [shown on x86_64 with exec alone](../docs/part-2-results.md#found-f78-exec) | none | I | independent repair, [criteria](../docs/part-2-results.md#found-f78-exec); **before the pressure tests of step 5** | open |
| **F79** | *our own code, step 1 of part 2:* **regression in between.** A library's memory stays for ever if a program that ended had a block of it and did not free it: T30 *e_one*, *u_one* passed before | [cause known](../docs/part-2-results.md#step-1-a-block-names-its-owner) | **mandatory in step 4 (holders)**, with recovery *and* keeping blocks that still have a user [shown together](../docs/part-2-results.md#step-1-a-block-names-its-owner) | M | **2** | open, bars step 1 from any base |
| **F80** | *upstream, genmodule and `posixc`:* an opening that fails half way gives nothing back: 12 KB for `posixc`, all bases of a library that opens others | [shown, also on the unchanged system](../docs/part-2-results.md#an-opening-that-fails-gives-back-what-it-took) | asked for by the design of part 2 | M | 2 | repaired in patch 0003, in no base; **280 bytes in 1 of 9 m68k guests open:** [criterion, and moment before the pressure tests of step 5](../docs/part-2-results.md#an-opening-that-fails-gives-back-what-it-took) |
| **F81** | *upstream, startup code for relative bases* (`relbases.c`): it opens `posixc.library` and never closes it, *also when the program ends as it should*: one set of bases for each process. Unchanged system 112 224 bytes, x86_64 | [measured on three targets, cause read](../docs/part-2-results.md#three-inherited-losses-that-are-not-f72) | none | A | part 2, [criterion](../docs/part-2-results.md#three-inherited-losses-that-are-not-f72); **with step 6** | open |
| **F82** | *upstream, startup code* (`commandline.c`): the copy of the command line and `argv` stay when a program leaves by `Exit()`: 32 bytes and more for each program on x86_64 and AArch64, 16 on m68k | [shown with and without](../docs/part-2-results.md#three-inherited-losses-that-are-not-f72) | none | A | part 2, same place; **after step 6, before the evaluation of step 7** | open |
| **F83** | *upstream, startup code* (`stdiowin.c`, `fromwb.c`): a program started from Workbench that leaves by `Exit()` leaves the three channels of its console window, its lock and its message unanswered; hosted x86_64 loses 48 bytes *also at a normal end*, origin not known | [measured on three targets, partly read](../docs/part-2-results.md#three-inherited-losses-that-are-not-f72) | none | A | with F82 | open |
| **F84** | *our own code, step 3 of part 2:* if a tool stands in front of `OpenLibrary()` and calls on, nothing is closed after `Exit()`: F72 as after step 2, 107 KB for each program on x86_64 | [measured on three targets; when, who, how much, alternatives](../docs/part-2-results.md#somebody-in-front-of-openlibrary-f84) | the startup code tells the system what it took, as an addition: candidate only. **First the contract of standing in front: documentation, classic ROMs, equal tests**, as for F64 and F69 | M | **2**, with F82 and F83, after step 6 | open; F72-a is not met in this case |
| **F73** | genmodule: the *parent* of a base was kept as an address and could be closed, freed, or the base of another task. Upstream, and in step 4 at first | shown with the test of #2904 by metaneutrons and with [`pfiles`](../tests/part-1/step4/pfiles.c), which crashes | [corrected by our own means](../docs/design-part-1.md#the-parent-of-a-base-f73), right on x86_64, m68k, AArch64 with four processors; legitimate use of a parent's files unchanged | A | **1, step 4** | corrected in `patches/part-1`; upstream open |
| **F74** | *upstream:* `pthread_mutex_timedlock()` on a free mutex takes it twice, or reports a timeout while it holds it | read; stated in its own BUGS; [note](../docs/upstream-prs-2026-12-27.md#threads-identity-locks-life) | upstream [#2857](https://github.com/aros-development-team/AROS/pull/2857), open | I | **4** | open |
| **F75** | *upstream:* two tasks that use a static mutex, condition or rwlock for the first time can both set it up | read; [note](../docs/upstream-prs-2026-12-27.md#threads-identity-locks-life) | upstream [#2812](https://github.com/aros-development-team/AROS/pull/2812), open; two limits noted | I | **4**, before several processors | open |
| **F76** | *our own code, steps 3 and 4:* **regression in between.** A library with one base can no longer write to the file of the client that loaded it: its `posixc` has a base of its own now | [T08 *a one*, *d one*](../docs/design-part-1.md#a-librarys-clients-file-a-second-regression-in-between-t08-to-be-resolved-in-part-3), 2 of 2 each; T20 *l one*, T23 *c one*. **T29 *c one*: with equal numbers the client's text goes into the library's own file** | **mandatory in part 3**, with F09: T08 *a* to *d*, T20 *l*, T23 *c*, T29 *c* in all forms. The prototype of M passes | M | **3** | open, bars step 4 from any base |
| **F59** | prototype: two semaphores (`runsem`, `__stdc_memsem`) are taken in both orders: two tasks can wait for each other for ever, one processor is enough | *by reading*, [S6](../docs/smp-design.md#the-places) | none | the prototype, not M | **4C**: rule 5 of the design | open |
| **F60** | with several processors: `Forbid()` protects `LibList` in `lddemon`, counts of bases in genmodule, and the end of a thread in `libpthread`; it does not keep other processors out | *by reading*, [S13, S15, S16](../docs/smp-design.md#the-places) | none | I | **before several processors are qualified** | open |
| **F61** | base and prototype: 13 to 22 bytes for each round of loading and unloading by another program (*aside*, form *each*) | seen, [M5](../docs/memory-within-limits.md#m4-and-m5); cause unknown | none | ? | **4C**, with the memory | open |
| **F32** | stdc and posixc can stay half unloaded: functions that return no value | read, [observation](../docs/meta-qualification.md#6-new-observations) | deadwood2's line corrected two *other* functions with the same fault | I | **own**, else **4** | open |
| **F33** | a late close changes the running program's slot | shown, [R0](../docs/r0-results.md) | [r1/0002](../patches/r1), experimental, needs #2904 | L | **3** | open |
| **F45** | `pthread_create()` reads and writes the thread's record after giving it free: may report failure for a detached thread that ran | read; stated in its own BUGS | upstream [#2929](https://github.com/aros-development-team/AROS/pull/2929), open | I | **3** | open |

## Functions that are missing or differ

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F34** | `pthread_sigmask()` does nothing: QA-100 is not met | shown, [P1](../docs/qualification-6.md) | none; jonx [announced one](../docs/upstream-prs-2026-12-26.md#1797-and-1799-withdrawn-in-october) | I | **own**, else **4** | open |
| **F35** | `rand()` without `srand()` starts anywhere, not as after `srand(1)` | read, [results](../docs/qualification-5.md) | none | I | **own**, else **4** | open |
| **F36** | a program's `FILE` in a library built on stdcio | read, [survey](../docs/external-software-survey.md#43-two-kinds-of-file) | none | ? | **5** | open |
| **F47** | `strerror()` of net.lib calls through a base that is not open yet | read, [#2924](https://github.com/aros-development-team/AROS/pull/2924) | the same, open | I | **5** | open |
| **F48** | `isatty()` calls a pipe a terminal | read, [#2928](https://github.com/aros-development-team/AROS/pull/2928) | the same, open; see F05 | I | **3** | open |
| **F49** | `rename()` deletes an existing target first; if the renaming then fails, the file is lost | stated by a maintainer in [#2244](https://github.com/aros-development-team/AROS/pull/2244), not checked by us | none; the way is described there | I | **own**, else **4** | open |

## C++: a front of its own

| | Finding | Evidence | Correction that exists | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F37** | no unwind tables: exceptions abort | shown, [ISSUE-0005](issues/ISSUE-0005.md) | each port has its own code | I | **own**, else **4** | open |
| **F38** | destructors of static objects never run | shown, same | same | I, *order depends on the architecture* | **own**, else **4** | open |
| **F39** | order of runtime, allocator, tables, constructors is left to each port | shown, same | same | L | **3** | open |
| **F46** | *programs*, not libraries: libc++'s `std::filesystem` needs `utimensat()`, which is missing; what else is missing is unknown | reported in [#2922](https://github.com/aros-development-team/AROS/pull/2922), not checked by us | the same, open | I | **5** | open |

## Outside the C library, met on the way

| | Finding | Evidence | Correction | Expected | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- | --- |
| **F40** | two handlers for one DOS device | shown, [ISSUE-0009](issues/ISSUE-0009.md) | none | I | **own**, else **4** | open |
| **F41** | `AllocAbs()` makes a free block of size 0 | shown, [ISSUE-0010](issues/ISSUE-0010.md) | upstream [#2895](https://github.com/aros-development-team/AROS/pull/2895), open | I | **own**, else **4** | open |
| **F42** | asking for all memory at once sometimes stops the guest early after the start | seen, [design of T22](../docs/complementary-test-set.md#changes-before-the-first-run-of-a-subject) | none; tests avoid it | ? | **5** | open |
| **F43** | 128 bytes missing once after an unloading with R1 | seen, [first comparison](../docs/qualification-1.md) | none | ? | **5** | open |
| **F44** | the m68k reload stops, partly at a ROM address not attributed | seen, [ISSUE-0006](issues/ISSUE-0006.md) | none | ? | **5** | open |

## Corrections and ideas of others, to be examined again

Reading them is no adoption. Their ground is another ownership model, so each needs its own test here.

| | Source | What it does | For | Revisit |
| --- | --- | --- | --- | --- |
| **C1** | deadwood2's line, `runcommand.c` | puts slots aside around `RunCommand()` | the start of a run; R1 tried it | 3 |
| **C2** | same, [c4af502d51](https://github.com/deadwood2/AROS/commit/c4af502d51), `90b917a214` | descriptors at `exec()` | F10, F12 | 3 |
| **C3** | same, [7e33c68df6](https://github.com/deadwood2/AROS/commit/7e33c68df6) | experimental shared base between library and client | F09, F20 | 3 |
| **C4** | same, [cc7496c858](https://github.com/deadwood2/AROS/commit/cc7496c858) | workaround for Mesa's streams | F09; shows that a base for each opener does not suffice | 3 |
| **C5** | same | return values of functions at unloading | F32 | own, with F32 |
| **C6** | upstream [#2904](https://github.com/aros-development-team/AROS/pull/2904), open | list of open bases | F27, F33, **F73** | **1, step 4**: [run against ours](../docs/upstream-prs-2026-12-27.md#2904-against-step-4) |
| **C7** | upstream [#2014](https://github.com/aros-development-team/AROS/pull/2014), [#2025](https://github.com/aros-development-team/AROS/pull/2025), [#2335](https://github.com/aros-development-team/AROS/pull/2335), drafts | life of descriptors, who may borrow a table | F07, F08 | 3, [compared with our candidate first](../docs/upstream-prs-2026-12-27.md#two-ways-to-come-together-for-later) |
| **C9** | jonx, withdrawn [#1797](https://github.com/aros-development-team/AROS/pull/1797) | leases on descriptors in `fd.library` | F01, F03, F05; competes with an extension of our candidate | **K1** |
| **C10** | jonx, [#2929](https://github.com/aros-development-team/AROS/pull/2929) | host test that acts at the moment a lock is released, and puts the fault back | technique for F03, F04 | 1, and each later candidate |
| **C8** | [PomAROS](https://github.com/pomaros/aros-core) | compares the process's handles before a base is used again | reuse by the next program; insufficient by reading | 3 |

## Gaps accepted provisionally

Accepted by the owner on 2026-12-26 **for experiments only**. None is a guarantee shown. *No decision named in the fourth column is taken while its gap is open.*

| | Not shown | Why | Before which decision | What would close it | Afterwards |
| --- | --- | --- | --- | --- | --- |
| **G1** | code shared by several runs of a program (QA-074) | no supported way to build such a C program on x86_64 is known | that a run may be recognised by its code or its segment; the end of stage 4 in any case | a resident program on m68k, or a small one written for it | open |
| **G2** | end of a run by a signal or a break (T25) | the case was not built | *what notices the end of a run* (entry 4 of each sheet): before a direction is chosen in stage 3 | a case in T25 with the same four properties as *l* and *e* | open |
| **G3** | that a library's memory *stays* after its client (T27 *m*, QA-053) | the test shows loss, never keeping | R or M, since they differ exactly here; and E4 | a check that the block was not given out again, with a wrong case | open |
| **G4** | two wrong ideas, "everything ends when the Shell's call returns" and "client's state not put back", were caught by our wrong cases only | no real system with them is known | that a pass of T24 *a*, T23 *c* or T27 *q* counts for a line | each prototype is changed once so that it has the fault, and the test has to report it | open |

## Limits and choices learned from upstream

No defects, but statements that bind or divide our work. Reviewed with the findings.

| | What | Source | Meaning for us | Revisit | Afterwards |
| --- | --- | --- | --- | --- | --- |
| **K1** | *choice:* extend our `close()` candidate inside posixc, or leases in `fd.library` | C9; [triage](../docs/upstream-prs-2026-12-26.md#1797-and-1799-withdrawn-in-october). **Never reviewed upstream** | two ways for F05, which compete. The high numbers of the [bare number](../docs/proposals.md#the-bare-number) need `fd.library` too, so this belongs together | **3**, before F05 is taken up; owner decides | open |
| **K2** | *limit:* no new public function or packet of dos.library that AmigaOS or MorphOS lacks | Kalamatee, [#2244](https://github.com/aros-development-team/AROS/pull/2244) | lines R and M need a notice of start and end from dos.library: private or existing means | **3**, when a prototype is designed; **6** | open |
| **K3** | *limit:* changes small, independent, building on master; reserved vectors filled, not appended; no new dependence of libpthread unsaid | Kalamatee, [#1799](https://github.com/aros-development-team/AROS/pull/1799) | form of every later proposal | **6** | open |
| **K4** | *change ahead:* exec returns to a design without a lock for each task | Kalamatee, [#2356](https://github.com/aros-development-team/AROS/pull/2356) | SMP results depend on the revision used | **3** (observation), **5** | open |
| **K5** | *others at work:* `pthread_sigmask()` announced by jonx; open pull requests for F27, F45 to F48 | [triage](../docs/upstream-prs-2026-12-26.md) | no double work: look at their state first | before each such front; at each **new base** | open |
| **K6** | *interaction:* #2922 changes the same area as our `close()` candidate; fits as text, not built together | same | build and test together, take its test into B1 | when merged, or **4** | open |

*Limit:* collected on 2026-12-26 from register, issues, audit and reports, by searching. Something may still be missing. Whoever finds it adds it.
