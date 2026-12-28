# Part 2, step 4: closing report

2026-12-28. *Who holds what a library hands out.* Patches [`0005` and `0006`](../patches/part-2), on the branch `part-2` only. **In no base, not for upstream.** The owner has [authorized the closing](contract-decisions.md#2026-12-28-f91-is-a-mandatory-requirement-of-step-5-and-step-4-may-close) once the pending checks have ended satisfactorily. They have.

**State: CLOSED as a stage of implementation, 2026-12-28, with one open nonconformity (F91).** No regression by step 4 was found on the three targets. The regressions registered as F76 (a client's file used by a library with one base) come from part 1 and bind in part 3.

*Closing the stage of implementation is not a qualification for SMP.* What ran on several CPUs ran in QEMU; [what that can show](validation-environments.md).

## Guarantees

| | Evidence | Environment |
| --- | --- | --- |
| What a library handed out stays whole as long as one who opened it, or works in his name, lives; also after the library has gone | [`hand`](part-2-results.md#results-of-step-4-so-far) | one CPU: x86_64, m68k, AArch64 |
| What was forgotten comes back with the last of them: 0 bytes (F79). *With memory for the records* | the same; T30 of the suite | the same |
| Also when he could not be noted: the block is not lost (F87) | [each allocation fails in turn](handed-on-contracts.md#4-missing-memory-the-hypothesis-holds-a-defect-of-step-4-f87) | x86_64, m68k; `hrace` *u* four CPUs in emulation |
| The reserve for that: freed if not needed; its own failure harmless | [three guarantees](handed-on-contracts.md#the-reserve-of-f87-three-guarantees-and-their-evidence) | x86_64, m68k, AArch64: 0 bytes in normal use, 0 blocks lost when each allocation of the loading fails (13, 11 and 13 cases), 0 bytes if the block is freed. [Output](evidence/part-2/step-4-final.txt). *Forgotten and no memory: F91.* On several CPUs, with `free()`: 2 760 openings that could not be noted, 0 bytes, nothing lost |
| One end, once; nothing waits; `Forbid()` holds | `oheld`, rules on the build machine with twelve faults, `hand` *l* | host; one CPU |
| Last block, last holder and unloading at the same time | [`hrace`](handed-on-contracts.md#on-several-cpus) *a*, *f*, *n*, *u* | four CPUs in emulation |

## Checks of the final build

| | x86_64 | m68k | AArch64 |
| --- | --- | --- | --- |
| Suite 2.7, 1 run, [verdicts](evidence/part-2/suite-step-4-final.txt) | 172 verdicts, none different from step 4 before `0006`; that one beside step 3: two, both to the better (F79) | beside the unchanged system: T30 *u one*, *e one* to the better. T07 *bs each* differs, see below | beside the unchanged system: 24 lines better, worse only T08 *a*, *d*, T20 *l*, T29 *c one* (F76), and T07 *cs each*, see below |
| Part 1 | 93 of 93 | 93 of 93 | 93 of 93 |
| Own tests of steps 1 to 4 | as before, some tens of bytes apart | as before | as before |

**What had to be explained:**

- **T07 *bs each* (m68k), *cs each* (AArch64),** pass on the unchanged system, fail on ours. *No regression:* the unchanged system passes because the library's text could not be written at all ("ownprint FAILED"). On ours it is written, into the client's file; T07 *cn each* shows that same fault on the unchanged system of both targets.
- **T16 *a* on m68k** damages memory on all systems: F71, below.
- **T18 *pass* on m68k** needs 164 to 170 s and met the limit of 170; with 400 s it ends, 2 of 2.
- **T14 *a* on AArch64,** `vfork()`: F92, below.
- **Do not count on m68k:** T14, T20 *r*, T21 in part, T23 *p*, T24 *b* and others, 55 of 118 lines, are inconclusive on both systems. The suite shows less there than on the other two.

### An error of ours in the AArch64 control

2026-12-28. The first run of the suite on AArch64 is **void**. The libraries laid over the "unchanged" system held one of ours, `stdcio.library` of step 3; every C program restarted that guest. With the libraries of the unchanged card it runs. So every earlier AArch64 run of the *unchanged* system with those libraries is repeated (`hrace`, `loadmany`, used for F86, the refusals and the opening window). [Results](evidence/part-2/aarch64-control-again.txt): the findings stay. Use of a library that has gone crashes 3 of 3, without use 0 of 3; `loadmany` without exclusion ends in 0 of 3, with it in 3 of 3, 0 of 1 800 refused; refused openings 91 of 1 500, beside 81 with step 4. *One does not stay:* the opening window, in turn, is 609, 715, 733 ticks with ours and 647, 1 019, 513 unchanged. The "4 us more" on AArch64 were not there. Ours was not touched by it. Second error, in the suite: its libraries need `-mcmodel=large` on that target; without it they do not open, on either system.

## Accepted differences

[*c2* and F85](contract-decisions.md#2026-12-28-c2-and-f85-are-accepted-differences), open to revision if a legitimate consumer is found.

## Open nonconformity

**F91.** Under missing memory, a block that is forgotten stays for good, once for each such loading. *Not accepted, and no relaxation of the invariants.* Mandatory in step 5, before any integration. [Assessment](holder-without-memory.md).

## Inherent, or ours?

| | Inherent in the classic model | From our strategy |
| --- | --- | --- |
| A forgotten block and one in the hands of somebody unknown look the same | yes: it must stay while he may live | |
| It stays *for good* | | **yes** (F91) |
| A block handed on to somebody who never opened the library is not known to the system (*c2*) | yes | that it goes at the unloading is our choice, accepted |
| 78 KB for one forgotten 20 000 bytes | | yes: size of the pool; step 5 |
| An opening needs memory (F90) | no: classic opens again without | AROS as it is, not ours |

## Defects that are not of this step

| | |
| --- | --- |
| **F86**, inherited | opening and unloading at the same time on several CPUs. *Dependency of the qualification of M on SMP.* A front of its own, design first |
| **F89**, inherited | opening `stdc.library` without memory crashes in two places |
| **F90**, inherited | an opening always allocates. Reference: Kickstart 2.0 and 3.1 open the libraries tried again without |
| **F71**, inherited, m68k | `Exit()` of a C program writes to a foreign address. The suite's T16 *a* breaks by it on all four systems: 25 of 32 runs. [Shown as the cause](evidence/part-2/t16-exit-m68k.txt), as predicted: 12 of 12 with it, 0 of 12 without. Then 50 programs leave 439 600 bytes on the unchanged system, 1 600 on ours. *This should have been looked at before the campaign, as F71 itself says* |
| **F92**, inherited, AArch64 | `vfork()` and `_exit()` (T14 *a*) work or crash according to where program and system lie in memory: each pair gives the same each time. Unchanged 0 of 12 right, the last state of part 1 0 of 4, step 3 2 of 4, step 4 2 of 4, repaired 3 of 12. *Cause not known, front of its own* |
| F76 | ours, part 1, resolved in part 3, mandatory |
| F81 to F84 | registered, their moment is after step 6 |

## Limits of qualification

- **SMP: not qualified.** No run on hardware with several CPUs. Order of memory, caches and time are read, not shown.
- Open on several CPUs, *ours until shown otherwise* (F88): the end of a holder takes 3 ms on the PC; three runs with many refusals; a semaphore in an illegal state in `hrace` *e*, whose relation to F86 is not shown.
- m68k ran in an emulator with a 68030. AArch64 weakly ordered memory is not reproduced by TCG on this host.
- One run for each case of the suite.
- The suite for AArch64 was built with `-mcmodel=large`, programs too; only the libraries need it.
- The cost target for m68k, 24.8 ms, is not met (29.4 ms); the new limit is proposed, not accepted. `0006` adds one allocation for each loading of a library that hands out memory; not measured apart.
- Classic behaviour: libnix only; ROM libraries only for the opening.

## Where to resume: step 5, the form of memory

*Begun 2026-12-28 with the [contract](step-5-contract.md).* In this order:

1. **F78**, the repair of the pool's index, as a patch of its own, and the campaign on the 280 bytes of m68k (F80): 40 guests.
2. **Contract before code** for: F91, with the four criteria; one block that can change its owner or be let go alone, without a copy, *with no new API authorized*; M4, at most 5 KB instead of 78 KB for a forgotten block; M6, 8 KB.
3. **For F91** look at: tasks without an owner; blocks held too long; contention on one place for all; cost of keeping the records; ends that run at the same time. *Candidate, not approved:* a mark in the owner, without an allocation. Allocations 8, 9 and 16 may move to the beginning of the loading.
4. **Red tests exist:** `hand` *q*, *z* (0 bytes after A's end is what they must show), *g* (M4). To be written: a task without an owner; a marked owner that lives long; ends at the same time under missing memory (from `hrace` *u*, without the `free()`).
5. **References:** F90 for efficiency: an opening of what is loaded needs no memory on classic systems.

**Binding before any integration:** F91, F76, and the owner's authorization. **Before SMP is called qualified:** F86, F88, class P runs.
