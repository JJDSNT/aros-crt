# Assessment by jonx (PomAROS), 2026-12-24

Two messages from jonx, a PomAROS developer, after reading this repository. Forwarded by the project owner on 2026-12-24, who stated on 2026-12-25 that they are not confidential and may be published here. Greetings and closing lines are left out; layout adapted; the wording is unchanged.

They agree with the project's direction (isolation first, then late close, then ownership). Like our own analysis they are input, not an oracle. The first experiment they recommend is the one in [ISSUE-0002](../../AI_context/issues/ISSUE-0002.md), not yet run. What we read in PomAROS's public code is in the [audit](../upstream-audit.md#update-2026-12-24).

## First message

> We've run into the same problem in PomAROS, and we already have a partial workaround.
>
> **1. Base reuse.** Your diagnosis matches what we found. In PomAROS, we added checks for `pr_CIS`, `pr_COS` and `pr_CES` alongside `pr_ReturnAddr`. Even our comment describes exactly the scenario you're reporting. However, this is still a heuristic, since successive commands can also share the same standard handles.
>
> **2. Late CloseLib.** I think there's another problem here.
>
> ```c
> if (dupbase->task == FindTask(NULL))
>     __GM_SetPerTaskBase(dupbase->oldpertaskbase);
> ```
>
> It checks whether we're the owning task, but never checks whether the base being closed is still the current one. That would explain your late-close scenario.
>
> **3. NewStackSwap.** The wrapper implementation is there, but its installation is disabled. It was already disabled in the original 2023 commit. I couldn't find an explanation for why. I'd start experimenting with `RunCommand()` too. A stack swap doesn't necessarily mean a new program is being executed.
>
> **4. Memory retention.** Looking at `RestoreTaskStorage()`, it restores the slot array and frees the previous array. It doesn't release references held by resident libraries. So I'd expect that issue to require separate handling.
>
> Longer term, I think we need to distinguish task lifetime, program invocation lifetime and resident library lifetime. An explicit invocation ID might be worth exploring.
>
> Please do share your test programs! I'd love to run them against our implementation as well. They could help us identify the remaining gaps in our workaround and work towards a generic upstream solution together.

## Second message

> I've actually encountered the same problem in PomAROS and already have a partial workaround in our genmodule implementation. We additionally check `pr_CIS`, `pr_COS` and `pr_CES` before reusing a base. However, that's still a heuristic and doesn't address the underlying ownership problem.
>
> Having read your analysis, I'd approach this in three stages.
>
> **1. Restore task storage around RunCommand().** I'd definitely start there. Your historical investigation makes a convincing case that half of the original isolation mechanism was effectively lost in 2023. I'd favour `RunCommand()` over globally enabling the `NewStackSwap()` wrapper, since a stack swap doesn't necessarily represent a new program invocation.
>
> **2. Fix the lifetime handling in genmodule.** Looking at `CloseLib`, it checks whether the closing task owns the base, but doesn't check whether that base is still the active one. A delayed close should never overwrite another invocation's active binding or restore an expired one. Longer term, I'd consider introducing an explicit program invocation ID. That would give us a much cleaner way of distinguishing successive commands than relying on return addresses or standard handles.
>
> **3. Separate resident library ownership from client ownership.** I think this is the fundamental architectural issue. We have three distinct lifetimes to deal with: the Amiga task, the program invocation, the resident library. A resident library requiring persistent CRT resources should have a well-defined ownership model independent of its first client. For simpler libraries, existing mechanisms such as `norootrellibs` might already be sufficient.
>
> Restoring task storage alone won't release references held by resident libraries, so I'd expect memory retention to require separate attention.
>
> Overall, I agree with your working hypothesis of A + B, but I'd qualify A independently first. Your existing test suite should give a very good indication of how much can be solved without introducing a larger architectural change.
>
> One thing I'd also keep in mind from our SMP work is that execution context must remain independent of CPU affinity. A task may migrate between cores, and the lifetime and synchronization of these resources must remain correct throughout.

## Where we differ, to be settled by the experiment

jonx expects memory retention to need separate handling. Our prediction in ISSUE-0002 is that the memory kept by each **later** command goes away with restoration, because those commands would get bases of their own, while the retained first base itself stays until the expunge.
