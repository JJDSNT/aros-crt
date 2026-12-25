# R1 results: restoring the storage slots, alone and combined

Date: 2026-12-25. Ended by the criteria set beforehand in the [plan](r1-plan.md). Hosted x86_64, one CPU, guest `2026-12-22-d02e9b6ff6-gcc10.5` with dos.library and the C libraries built from upstream `5e0716c030`. **Nothing here is a qualified solution.** Analysis of ownership: [slot ownership](slot-ownership.md). Approaches: [alternatives](r1-alternatives.md). Roadmap: [assessment](roadmap-assessment.md).

| Factor | What it is |
| --- | --- |
| **R** | [`RunCommand()` saves and restores the slots](../patches/r1/0001-runcommand-restore-slots.patch); jonx's first front |
| **L** | upstream PR #2904, not ours: genmodule keeps a list of open per-task bases |
| **C** | [a check in `CloseLib`](../patches/r1/0002-closelib-late-close-check.patch), on top of L: the slot is changed only if it still names the base that closes; part of jonx's second front |
| **P** | our [pthread rework](../patches/pthread-keys/rework), in one test library |

570 guests for the [cases](../tests/reproducers/r1/r1driver.c), all started, and 340 for the R0 matrix (unchanged 85, R 170, R+L+C 85). Unchanged dos.library was rebuilt in the same way as the changed one.

## Results

Failures over runs. "No R" is the same with nothing, L or L+C, unless stated.

| | No R | R | R+L | R+L+C |
| --- | --- | --- | --- | --- |
| **State of another run** | | | | |
| R0: program gets an ended program's base | 50/50 | 0/99 | | 0/50 |
| the same without any resident library (`exitonly`, `unclosed`) | 30/30 | 0/10 | 0/10 | 0/10 |
| wrong permissions on the next program's file | 15/15 | 0/5 | 0/5 | 0/5 |
| caller loses its base after a nested run | 15/15 | 0/5 | 0/5 | 0/5 |
| R0: interrupted runs, crash or hang | 14/85 | 0/170 | | 0/85 |
| **Memory** | | | | |
| each later command keeps its memory (R0 growth) | 1058 KiB | 0 | | 0 |
| the first program's memory, until the expunge | yes | yes | yes | yes |
| after the expunge | all back | all back | all back | all back |
| lost for ever per program that ends by `Exit()` | 12.8 KB | **125 KB** | **125 KB** | **125 KB** |
| lost per command in a library with its own libpthread | 0 | **528 bytes** | **528 bytes** | **528 bytes**; with P: 0 |
| **Late close** | | | | |
| changes the running program's binding (R0) | 10/10 | 20/20 | | **0/10** |
| **Life time** | | | | |
| slot names freed memory after an expunge | 0/60 | **60/60** | **20/20** | **20/20** |
| a program writes its errno into memory of another owner | 0/56 | **56/56** | **20/20** | **19/19** |
| trap from a closed parent base | 2/27 | 4/29 | 0/30 | 0/29 |
| **Library ownership** | | | | |
| a foreign file is flushed at the expunge | 15/15 | 5/5 | 5/5 | 5/5 |

In the two life-time rows, "No R" adds up its three variants and the column R adds up all three with R; R+L and R+L+C are part of it. The trap row counts variants without L under "No R" and leaves out the runs of the next section. In a first round of 5, the unchanged system also trapped twice in `expungecrt`.

Four controls of R0: no failure in 80 runs. `vfork()`: works everywhere.

## Runs that did not get to the errno test

An interim message to the owner said "13 of 13". That was a miscount: it was 10 of 10. In the final campaign, 60 runs with R reached the restoration, and **all 60 showed the stale slot**. 56 went on to the errno test; all 56 failed it. The other 4 ended between the two:

| Runs | Why | Treated as |
| --- | --- | --- |
| 2 (R without L) | trap in `__init_fd()`: flags of a closed parent base were read | **a failure of that arm**, another form of the same life-time fault |
| 2 | trap in `AllocAbs()`, provoked by our probe | excluded |

`AllocAbs()` stopped 6 runs in all, 4 of them without R ([ISSUE-0010](../AI_context/issues/ISSUE-0010.md)). They end in the probe's own check and hold no information on the CRT. They change no conclusion: even if the 4 missing runs had passed, it would be 56 of 60 against 0 of 56.

An earlier errno test was unsound: it also reported the fault without R, because the address had been legitimately used again. It was replaced by one in which the driver owns the memory. Results of the first form are not used.

## Three phenomena, and how they are connected

| | Condition | Object | Removed by |
| --- | --- | --- | --- |
| **Contamination** (isolation) | a base has no living owner, is **alive**, and the next run can find it | used by the wrong program | R: it can no longer be found |
| **Inconsistent ownership** | the open count stands for a program that has ended | without an owner | nothing tested. R makes it invisible, not consistent |
| **Life-time violation** | a reference outlives its object | **dead** | L for bases; nothing tested for errno |

- **Causal, demonstrated:** left-over ownership is necessary for contamination, together with the slot. Remove either and it ends: the control in which nothing is retained, and R.
- **Causal, demonstrated:** R turns contamination into a loss. The same left-over base that the next program used to take over is now lost (125 KB). R treats the effect on the *next* program, not the cause.
- **Not causal:** contamination does not lead to life-time violation or the reverse. They need opposite conditions, a living and a dead object. Both occur without the other.
- **Common ground, an interpretation:** in each case no rule says who owns what a slot names, and until when. That is a missing contract, not a single faulty line, and it does not follow that one change would correct everything.

## Each measure, and the combinations

| | Alone | Needs | Side effects |
| --- | --- | --- | --- |
| R | ends contamination and growth | P, or tables are lost; L, or stale parents trap; **something not yet built** for errno and for `Exit()` | the four in the table |
| L | ends the parent traps: 0 of 118 runs of `expunge`, `expungecrt` and `orphan` with it, 6 of 56 without | - | none seen **in these cases**, which were not made to look for regressions of #2904: one CPU, hosted x86_64. Improves no isolation row |
| C (with L) | the late close no longer touches a foreign binding | L, for a safe older value | none seen. Improves no isolation row without R |
| P | ends lost tables | - | none seen here |

**Interactions.** R makes L and P necessary, which without R are independent improvements. L and C do not disturb R.

**Most favourable combination, R+L+C+P.** Rules restored: a run gets no state of another; the caller finds its state again; a late close stays in its own run; bases are never taken for alive after their close. **Not** restored: every slot value refers to something alive (errno); what a run leaves behind is released (`Exit()`); a library's resources are its own. Its 85 of 85 in R0 shows that it cures what R0 tests. R0 does not test the other three.

**Measured and inferred.** That memory is lost was measured, also after an expunge. That the slot held the *last reference* is read in the source. For the pthread tables an experiment supports it: the rework keeps the tables in a list as well, and the loss ends. For the bases left by `Exit()` there is no such experiment.

## Hypotheses

| | |
| --- | --- |
| Restoration ends contamination and gives the caller its state back | **confirmed** |
| It stops the growth, while the first base stays until the expunge | **confirmed**. jonx expected retention to need separate handling: right for the first base, not for the growth |
| It does not correct late close or the foreign flush | **confirmed** |
| Late close is corrected by jonx's check | **confirmed** in the cases tested, on top of #2904 |
| #2904 covers restored slots that went stale | **partly**: bases yes, errno no |
| The pthread fault is independent of R1 | **refuted**: it is a dependency of R |
| Restoration returns to a known, tested state | **refuted**: seven of today's eight slot users came after it was removed |
| Isolation fails only because of resident libraries | **refuted** |
| Correct library ownership alone would be enough | **refuted** by the same cases |
| A new identity for a program run is needed for isolation | **not needed** in the cases tested |
| The late close, stale copies and lost objects have one cause | **open**; common ground, but separable |

## Limits

One architecture, one CPU, hosted. No SMP, m68k or native system. No system of 2012 to 2023 was run: statements about it come from its source. The cases provoke the conditions on purpose and do not say how often they occur. Two retaining libraries. The failure of `SaveTaskStorage()` for lack of memory, a task removed during a command, and m68k programs under emulation were not tested.

Evidence: [evidence/r1](evidence/r1) (R0 verdicts, a summary and the complete output of the cases, how they were run).

## Recommendation

1. Do not propose R alone. It brings isolation back, and exchanges faults if nothing else changes. Whether it is part of the solution is open.
2. Bring to #2100 the **finding**, not a patch: what restoration cures, what it costs with today's slot users, and the question what a slot value is meant to belong to, the task or the run. The answer decides between the [alternatives](r1-alternatives.md).
3. Support #2904 as it stands, with our results, and mention the check in `CloseLib`.
4. Build nothing more until the owner has decided on the direction.
