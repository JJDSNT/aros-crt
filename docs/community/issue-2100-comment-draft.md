# Draft comment for upstream issue #2100

**Status: draft for the owner's review, not published.** Written 2026-12-25 for [AROS#2100](https://github.com/aros-development-team/AROS/issues/2100). Replaces the [draft of 2026-12-24](issue-2100-comment-draft-2026-12-24.md), written before R1. Publication needs the owner's explicit authorization.

Text between the lines:

---

Thank you, @tomaszstaniak, for the report and the traces, which were the starting point for this. I looked into why a program can get the C library state of one that ended before it in the same Shell. These are findings and a question, **not a proposed patch**: the most direct correction works for this symptom, but has side effects that deserve discussion first.

**Where it comes from**

I did not find a single root cause. Three things of different age come together:

- **Since 2011/2012:** a task storage slot is a plain value. I found nothing that says who owns the object it points to, or how long it stays valid.
- **Since 2023:** `RunCommand()` no longer saves and restores the slots around a command (added in c8079094cf; not carried over when the slots moved to task.resource in 09c971dcac). This had kept the state of consecutive commands apart.
- **Since August 2026:** errno, malloc, locale, pthreads and others use slots too. Before, only genmodule's per-task bases did. The newer users have never run together with the restoration, although at least one was designed with it in mind: the review of #1809 already raised what happens to the caller's slot after a nested command, and the answer relied on the slots being restored.

A resident library is not required. A program that ends with dos `Exit()`, or leaves a library open, affects the next one in the same way.

**What I measured**

@jonx from PomAROS found the same problem independently and suggested three lines of work: restore the slots in `RunCommand()`, correct the life cycle in genmodule, and separate what a resident library owns from what its client owns. That gave the experiments their structure. I tested the first, and for the second #2904 together with a check jonx suggested: `CloseLib` changes the slot only if it still names the base being closed. The third is not built.

| Failures / runs | Unchanged | Restoration | Restoration, #2904 and check |
| --- | --- | --- | --- |
| Next command gets an ended program's base | 50/50 | 0/99 | 0/50 |
| Next command inherits the umask, with no resident library involved | 10/10 | 0/10 | 0/10 |
| Caller loses its own base after a nested command | 5/5 | 0/5 | 0/5 |
| Late close changes another program's binding | 10/10 | 20/20 | 0/10 |
| After an expunge during a command, errno is written to memory that is no longer the program's | 0/17 | **17/17** | **19/19** |
| Resident library flushes a file of an ended program | 5/5 | 5/5 | 5/5 |
| Memory kept by each later command until the expunge | about 1 MiB | 0 | 0 |
| Memory lost per program that ends with `Exit()` | 12.7 KB | **125 KB** | **125 KB** |
| Memory lost per command, in a library with its own libpthread | 0 | **528 bytes** | **528 bytes** |

- **Restoration** brings isolation back, but **is not sufficient by itself**. A restored slot can point to something closed in the meantime, and dropping a slot can drop the last reference to what it named.
- **#2904** ended the crashes from closed parent bases in these tests, and I saw no side effect. It is useful whatever is decided here. It does not address isolation, and is not meant to.
- **The check** corrected the late close.
- **Ownership by resident libraries** (#1699) is still needed, but would not cover the `Exit()` case.
- **pthreads:** the 528 bytes are an existing leak, once per foreign task, that restoration turns into once per command. An experimental change to libpthread removes it.

**The question: what is the contract of a slot?**

Users of slots seem to assume different things. pthread values follow the task. errno and the malloc context belong to a program's C library base. Some check a value before use, others do not. So:

1. What may a slot user rely on: whose state is it, how long is it valid, and who releases it? Can the answer differ between users, and should they then be able to say which one they need?
2. What should the system guarantee when a command ends, and what remains each user's responsibility? By convention, what a program leaves behind at `Exit()` is its own problem, but the effect on the next program seems a different matter.

I would be glad to hear from people who know this infrastructure and its history better than I do:

- @Kalamatee, you have worked on task storage and the runtime around it for a long time. How do you see the contract of the slots: what were they designed to guarantee, what should their users be able to assume, and where do you see this going, now that more of the runtime relies on them? The idea behind the `NewStackSwap()` wrapper in task.resource would also be useful to know.
- @tomaszstaniak, you traced this issue and also wrote `norootrellibs` (#1253) and the rebinding at program exit (#2587). From that work, where would you draw the line between what a library should own itself and what the system should guarantee to it? And do these results match what you see with gl.library?
- @bsek, the shared malloc pool (#1809) finds its context through a slot. What does it need from a slot across nested and consecutive commands, and would a clearer contract make it simpler?
- @deadwood2, your line of AROS saves and restores the slots in `RunCommand()`, and in 2021 moved the C library from per-task to per-opener bases, so that code that needs a base of its own opens and manages it explicitly. What do you rely on the slots for today, and what led you to that model?

The results suggest one direction: the system knows which slots belong to a program run, and can invalidate or clean them up. I have neither built nor tested that. An explicit identifier for each run, which jonx also raised, or per-opener bases may be better answers.

**Limits**

Hosted x86_64 with one CPU only, C libraries and dos.library from 5e0716c030; no SMP, m68k or native test. The libraries kept resident were freetype2 and expat, not gl.library. The tests provoke the conditions on purpose and do not show how often they occur. What I say about the time before 2023 comes from reading the source. The errno row counts the runs that reached that test: of 20 in each column, two with restoration alone had already crashed on a closed parent base, and the others missing were stopped by a side effect of my own test program.

Details: [results](https://github.com/JJDSNT/aros-crt/blob/main/docs/r1-results.md), [slot users and history](https://github.com/JJDSNT/aros-crt/blob/main/docs/slot-ownership.md), [alternatives compared](https://github.com/JJDSNT/aros-crt/blob/main/docs/r1-alternatives.md), [test programs](https://github.com/JJDSNT/aros-crt/tree/main/tests/reproducers/r1). I can run the same cases against other approaches.

---

## Notes for the review

- **Before publishing:** check #2904 and upstream master again. On 2026-12-25 master was `5e0716c030`, and the genmodule part of #2904 was the one tested. Pin the links to a commit.
- **Numbers:** each column is one variant, so errno shows 17 and 19 runs here; [the results](../r1-results.md) pool variants (56 of 56 against 0 of 56). Rows 1 and 4 are from the R0 matrix, the others from the cases.
- **errno:** the first version of that test could not tell a fault from legitimate reuse of the memory. It was replaced and its results are not used. Not in the comment, because nothing was published from it.
- **Kalamatee:** invited at the owner's request, for the intentions behind task storage and its evolution upstream. An open invitation: the text describes what changed and when, and asks nobody to account for it.
- **deadwood2:** invited at the owner's request, for historical and architectural knowledge, not to assess that implementation. Read, not run, on `master` of [deadwood2/AROS](https://github.com/deadwood2/AROS) on 2026-12-25: the save and restore in `rom/dos/runcommand.c`; `51b2569111` (2021-12-24, "Remove support for pertaskbase libraries"); `crt.conf` with `peropenerbase`. The slots there serve different users than upstream's, so the restoration there does not show that it would be enough here. More in the [history](../task-storage-restoration.md#why-it-was-disabled-in-2023).
- **Mentions:** `jonx` is the account that commits to PomAROS. The statements attributed to jonx are in [the messages](jonx-pomaros-2026-12-24.md). `tomaszstaniak` opened #2100 and wrote #1253 and #2587; `bsek` wrote #1809. All mentions notify people.
- **Left out:** who first thought of restoration; the `AllocAbs()` defect ([ISSUE-0010](../../AI_context/issues/ISSUE-0010.md)), which is a separate subject; our roadmap.
- **First contact:** a search finds no earlier comment by this account on #2100.
