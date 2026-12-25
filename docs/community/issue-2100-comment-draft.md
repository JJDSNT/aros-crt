# Comment on upstream issue #2100

**Status: [published](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976) on 2026-12-25 with the owner's explicit authorization.** Written 2026-12-25 for [AROS#2100](https://github.com/aros-development-team/AROS/issues/2100). Replaces the [draft of 2026-12-24](issue-2100-comment-draft-2026-12-24.md), written before R1. Any further comment needs a new authorization.

Text between the lines:

---

Thank you, @tomaszstaniak, for the report and the traces, on which this builds. I looked into why a program can get the C library state of one that ended before it in the same Shell. These are findings and a question, **not a proposed patch**: the most direct correction works for this symptom, but has side effects that deserve discussion first.

**Where it comes from**

I did not find a single root cause. Three things of different age come together:

- **Since 2011/2012:** a task storage slot is a plain value. The autodocs of the slot functions cover storing and reading a value, warn that a parent task's value may already be freed, and say who owns a saved copy of the slots. I did not find a statement of who owns the object that a value points to, or how long it has to stay valid. If there is one, please point me to it.
- **Since 2023:** `RunCommand()` no longer saves and restores the slots around a command (added in c8079094cf; not carried over when the slots moved to task.resource in 09c971dcac). From the source, this is what had kept the state of consecutive commands apart.
- **Since August 2026:** errno, malloc, locale, pthreads and others use slots too. Before, I find only genmodule's bases as users in the tree. These have never run together with the restoration, although #1809 was designed with it in mind: its review already raised what happens to the caller's slot after a nested command.

A resident library is not required. A program that ends with dos `Exit()`, or leaves a library open, affects the next one in the same way.

**What I measured**

@jonx had already met the same problem in PomAROS and suggested three lines of work: restore the slots in `RunCommand()`, correct the life cycle in genmodule, and separate what a resident library owns from what its client owns. That gave the experiments their structure. I tested the first, and for the second #2904 together with a check jonx suggested: `CloseLib` changes the slot only if it still names the base being closed. The third is not built.

| Failures / runs | Unchanged | Restoration | Restoration, #2904 and check |
| --- | --- | --- | --- |
| Next command gets an ended program's base | 50/50 | 0/99 | 0/50 |
| Next command inherits the umask, with no resident library involved | 10/10 | 0/10 | 0/10 |
| Caller loses its own base after a nested command | 5/5 | 0/5 | 0/5 |
| Late close changes another program's binding | 10/10 | 20/20 | 0/10 |
| After an expunge during a command, errno is written to memory that is no longer the program's | 0/17 | **17/17** | **19/19** |
| Expunging the resident library flushes a file that another program opened later | 5/5 | 5/5 | 5/5 |
| Memory kept by each later command until the expunge | about 1 MiB | 0 | 0 |
| Memory lost per program that ends with `Exit()` | 12.8 KB | **125 KB** | **125 KB** |
| Memory lost per command, in a (test) library with its own libpthread | 0 | **528 bytes** | **528 bytes** |

- **Restoration** brings isolation back in these cases, but **is not sufficient by itself**. A restored slot can name something that was closed in the meantime. More memory is also lost. My reading of the source is that the slot then held the last reference to it. For pthreads an experiment supports this: a changed libpthread that also keeps its tables in a list loses nothing. For the bases left by `Exit()` I have only the measurement and the source.
- **#2904:** in the three cases that provoke a closed parent base, 6 of 56 runs crashed without it and 0 of 118 with it. I noticed no adverse effect, but these tests were not made to look for one, and cover one CPU on one architecture. **The check** corrected the late close. Neither changed the isolation results.
- **Ownership by resident libraries** (#1699) remains a separate question: the flush stays in every variant. It would not cover the cases without a resident library.

**The question: what is the contract of a slot?**

Users of slots seem to assume different things. pthread values follow the task. errno and the malloc context belong to a program's C library base. Some check a value before use, others do not. So:

1. What may a slot user rely on: whose state is it, how long is it valid, and who releases it? Can the answer differ between users, and should they then be able to say which one they need?
2. What should the system guarantee when a command ends, and what remains each user's responsibility? By convention, what a program leaves behind at `Exit()` is its own problem, but the effect on the next program seems a different matter.

I see several directions, and the results do not decide between them:

- restoring the slots, with rules for values that became invalid and for what a command leaves behind;
- an explicit identifier for each program run, as jonx also suggested;
- a base for each opener, passed on explicitly instead of found through a slot;
- a C library context, or a process, that belongs to the resident library.

They cover different parts and could be combined. Of these I have tested only plain restoration.

I would be glad to hear from people who know this infrastructure and its history better than I do:

- @Kalamatee, you have worked on task storage and the runtime around it for a long time. What were the slots designed to guarantee, what should their users be able to assume, and where do you see this going, now that more of the runtime relies on them? The idea behind the `NewStackSwap()` wrapper would also be useful to know.
- @tomaszstaniak, after `norootrellibs` (#1253) and the rebinding at program exit (#2587), where would you draw the line between what a library should own and what the system should guarantee? And does this match what you see with gl.library?
- @bsek, the shared malloc pool (#1809) finds its context through a slot. What does it need from a slot across nested and consecutive commands?
- @deadwood2, your line of AROS [saves and restores the slots in `RunCommand()`](https://github.com/deadwood2/AROS/blob/90b917a2144d7d68188f8ee30e8ec3c378dadf5c/rom/dos/runcommand.c#L162-L173), and in 2021 moved the C library from per-task to per-opener bases ([51b2569111](https://github.com/deadwood2/AROS/commit/51b2569111b76fca88dd2c2302b0cf127a736e90)). What do you rely on the slots for today, and what led you to that model?

**Limits**

The results in this comment are from hosted x86_64 with one CPU, on a system built from d02e9b6ff6 with the C libraries and dos.library of 5e0716c030. I also ran related tests of libpthread on AArch64 SMP (QEMU) and m68k, and of #2904 on m68k, but not the cases shown here. The libraries kept resident were freetype2 and expat, not gl.library. The tests provoke the conditions on purpose and do not show how often they occur. Statements about the time before 2023, and about other lines of AROS, come from reading the source. The errno row counts the runs that reached that test: of 20 in each column, two with restoration alone had already crashed on a closed parent base, and the others missing were stopped by a side effect of my own test program.

Details: [results](https://github.com/JJDSNT/aros-crt/blob/e1eff289a83663fbd7901d9a490e0fa5b11c66f5/docs/r1-results.md), [slot users and history](https://github.com/JJDSNT/aros-crt/blob/e1eff289a83663fbd7901d9a490e0fa5b11c66f5/docs/slot-ownership.md), [alternatives compared](https://github.com/JJDSNT/aros-crt/blob/e1eff289a83663fbd7901d9a490e0fa5b11c66f5/docs/r1-alternatives.md), [test programs](https://github.com/JJDSNT/aros-crt/tree/e1eff289a83663fbd7901d9a490e0fa5b11c66f5/tests/reproducers/r1). I can run the same cases against other approaches.

---

## Notes for the review

- **Checked on 2026-12-25:** master is still `5e0716c030`, #2904 is open at `5fa0fde8fc` with the genmodule part that was tested, #1699 and #2100 are open. All numbers compared with the evidence. Links are fixed to commits. #2904's 6 of 56 against 0 of 118: `expunge`, `expungecrt` and `orphan`, all variants, without the runs stopped by `AllocAbs()`.
- **Numbers:** each column is one variant, so errno shows 17 and 19 runs here; [the results](../r1-results.md) pool variants (56 of 56 against 0 of 56). Rows 1 and 4 are from the R0 matrix, the others from the cases.
- **errno:** the first version of that test could not tell a fault from legitimate reuse of the memory. It was replaced and its results are not used. Not in the comment, because nothing was published from it.
- **Kalamatee:** invited at the owner's request, for the intentions behind task storage and its evolution upstream. An open invitation: the text describes what changed and when, and asks nobody to account for it.
- **deadwood2:** invited at the owner's request, for historical and architectural knowledge, not to assess that implementation. Read, not run, on `master` of [deadwood2/AROS](https://github.com/deadwood2/AROS) on 2026-12-25: the save and restore in `rom/dos/runcommand.c`; `51b2569111` (2021-12-24, "Remove support for pertaskbase libraries"); `crt.conf` with `peropenerbase`. The slots there serve different users than upstream's, so the restoration there does not show that it would be enough here. More in the [history](../task-storage-restoration.md#why-it-was-disabled-in-2023).
- **Mentions:** `jonx` is the account that commits to PomAROS. The statements attributed to jonx are in [the messages](jonx-pomaros-2026-12-24.md). `tomaszstaniak` opened #2100 and wrote #1253 and #2587; `bsek` wrote #1809. All mentions notify people.
- **Left out:** who first thought of restoration; the `AllocAbs()` defect ([ISSUE-0010](../../AI_context/issues/ISSUE-0010.md)), which is a separate subject; our roadmap.
- **First contact:** a search finds no earlier comment by this account on #2100.
