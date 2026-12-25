# Draft comment for upstream issue #2100

> **Outdated since 2026-12-25.** R1 was run: "not implemented or tested" is no longer true, and restoration alone is no longer what we would propose. To be rewritten together with the owner from the [R1 results](../r1-results.md). Kept as a record.

**Status: draft, not published.** Prepared 2026-12-24 for [aros-development-team/AROS#2100](https://github.com/aros-development-team/AROS/issues/2100). Only the owner decides on publication.

Before publishing:

1. The owner's explicit authorization. (jonx's messages are not confidential, as the owner stated on 2026-12-25; see [the messages](jonx-pomaros-2026-12-24.md).)
2. **Refresh** the state of #2904 and of upstream master (checked here at `8ccf1f6826`). Since then #2904 was tested here on m68k: [ISSUE-0008](../../AI_context/issues/ISSUE-0008.md).
3. The text says that restoration is **not implemented or tested**. Update it if R1 has started.

Text between the lines:

---

I reproduced this on current master, including #2587 and with relinked programs, and would like to ask about the direction before anyone writes a patch.

**Results**

Hosted x86_64, one CPU, master `d02e9b6ff6`, unmodified `freetype2.library` and `expat.library` as the libraries that stay loaded. 17 scenarios, 10 runs each. The scenarios load the programs in advance so that `pr_ReturnAddr` repeats reliably; they show what happens then, not how often it happens in daily use.

| | Runs in which it happened |
| --- | --- |
| The next command gets the ended program's posixc base | 19/19 of the runs where the return address repeated |
| A parent loses its own base after a nested command | 10/10 |
| Expunging the library from a later command changes that command's base | 20/20 |
| Memory of every later command stays allocated until the library is expunged (about 1 MiB each here) | 20/20 |
| Four controls (no CRT library, library loaded by another process, library not retained, library without CRT) | 0/40 |

Results before #2587 were the same for these rows. The wrong output handle does not depend on the hosted file system: it also happens with output to `RAM:`, and direct `Write()` calls to `Output()` always arrived in the right file.

**What I think is happening**

These look like three separate problems:

1. **Isolation between commands.** `OpenLib` recognises a program by task and `pr_ReturnAddr`. That separates nested commands, but not consecutive ones, whose stack can land at the same address. Until 2023 `RunCommand()` also saved the task storage slots before a command and restored them afterwards (c8079094cf, 2012), so an ended command's base was no longer in the slot. 09c971dcac moved the slots to task.resource and removed those calls. The replacement, a `NewStackSwap()` wrapper, was added in the same commit but its installation is inside `#if (0)`.
2. **Late close.** The generated `CloseLib` checks that the closing task owns the base, but not that the base is still the one in the slot. It then writes the older value over the binding of the command that is running.
3. **Ownership.** A single-base library that stays loaded keeps using the CRT base of its first client (#1699). `norootrellibs` cannot be used for these.

*(PomAROS)* A PomAROS developer reached the same diagnosis independently. Their [genmodule](https://github.com/pomaros/aros-core/blob/09c4333db4118d80b75833556e08bed699981538/tools/genmodule/writestart.c#L1579-L1590) also compares `pr_CIS`, `pr_COS` and `pr_CES`, which they consider a partial workaround, because consecutive commands can share their handles too. They also pointed out the missing check in `CloseLib`, and recommend starting with the restoration in `RunCommand()` rather than in `NewStackSwap()`, since a stack swap does not always mean a new program.

**Proposal**

Restore the first part alone and measure it: save and restore the slots in `RunCommand()`, leaving the `NewStackSwap()` wrapper disabled. From the source I expect this to fix the first two rows of the table and stop the memory growth. I do not expect it to fix the late close or the library's own use of its first client's base; those would be separate changes. None of this has been implemented or tested yet.

One detail has to be solved first: `SaveTaskStorage()` returns NULL both when there are no slots and when there is no memory, and `RestoreTaskStorage(NULL)` clears the slots.

#2904 changes the same generated code. From reading it, it complements this: its list of open bases would also catch a restored slot that names a base closed in the meantime. It does not seem to cover the cases above, because the retained base is still open, belongs to the same task and has the same return address, and `CloseLib` still replaces the slot when another base is current. I have not tested it with these scenarios.

**Questions**

1. @Kalamatee: was it intended that `RunCommand()` no longer restores the slots, and is there a known reason why the `NewStackSwap()` wrapper stayed disabled?
2. Would a PR that restores them in `RunCommand()` be acceptable as a first step, with the late close and the ownership question handled separately?
3. @metaneutrons: would you prefer the late-close check (only change the slot if it still names the base being closed) as part of #2904, or as a separate change after it?
4. In the longer term, should AROS have an explicit identifier for each program run, instead of deriving it from the return address? #1968 asks for something similar.

The [test programs and scenarios](https://github.com/JJDSNT/aros-crt/tree/main/tests/reproducers/r0), [full results and limitations](https://github.com/JJDSNT/aros-crt/blob/main/docs/r0-results.md) and the [history of the mechanism](https://github.com/JJDSNT/aros-crt/blob/main/docs/task-storage-restoration.md) are public. Other architectures, SMP and native AROS were not tested. I can run the scenarios against a candidate patch.

---

## Sources of the claims

| Claim | Basis |
| --- | --- |
| Counts | "After" column of docs/r0-results.md: hold-freetype 10/10 + hold-expat 9/9; parent-binding 10/10; late-close and late-close-shared 20/20; growth 20/20 |
| Slot history | docs/task-storage-restoration.md |
| `CloseLib` | `tools/genmodule/writestart.c` at `8ccf1f6826`, `writecloselib()`; the same in PomAROS |
| #2904 | read as of 2026-12-24, not built |
| PomAROS code | `pomaros/aros-core` `09c4333db4`. Its `RunCommand()` does not restore the slots either |
| PomAROS opinion | two messages from jonx, forwarded by the owner on 2026-12-24 |

Left out of the comment: jonx's note that these resources must stay correct when a task moves between CPUs, which belongs to R1's SMP tests, and ISSUE-0006, which is a separate defect.
