# The disk was full: 2026-12-30

**Our fault.** Test runs and builds of this project filled the owner's disk down to about 1 GB. All work was stopped by the owner. The rules that would have prevented it existed: [section 6 of the policy](https://github.com/JJDSNT/aros-sdk/blob/main/POLICY.md#6-storage) of `aros-sdk`, written after the same thing had happened on 2026-12-13.

## What was measured

| | |
| --- | --- |
| Virtual disk of WSL, on the host's disk | 849 GiB; 717 GiB of it in use. *About 130 GiB had been freed before and never given back to the host* |
| Layers of finished runs, and copies of the m68k image | 245 GiB freed by deleting them, all from 2026-12-22 on |
| of that in `.work/q` alone | 166 GiB, more than 37,000 runs |
| Full copies of the m68k image | 33, 15 GiB |

*How much of it grew on the last day is not known;* nobody measured.

## Which rules were not kept

| Rule | What happened |
| --- | --- |
| `disk-check.sh` before every build and run | called by one script only, `tests/reproducers/r0/run-all.sh`. It would have refused: its floor is 20 GiB on the host's disk |
| at most 50 GiB for a project | several times that |
| shared inputs are never copied for a run | 33 full m68k images. Runs did use overlays, but each kept its own copies of libraries, programs and the emulator's home: 5 to 20 MiB, tens of thousands of times |
| one base build for each target | at least seven for hosted x86_64 in `.work/` |
| the virtual disk is sparse | it is not |

**The common cause:** each rule depended on somebody remembering it. Nothing refused.

## What was done

Authorized by the owner: layers of finished runs and the image copies were deleted. *Kept in place, without copies:* manifests, logs, `upper/out`, result files, scripts, and what the guest itself wrote (up to 1 MiB for each file). Builds, worktrees and other projects were not touched. **A run can no longer be composed again from its own directory;** the manifest still has the checksums of what it used.

## Mechanisms, proposed

*Not built yet. Before any experiment is resumed:*

1. **The runners refuse.** `run.sh`, `run-guest.sh`, `campaign.sh`, `run-pc.sh`, `run-raspi.sh` and every build script call `disk-check.sh` first and stop if it fails, or if it is missing. A campaign checks again between runs.
2. **A run cleans up after itself,** also when it fails or is interrupted: only results stay, unless `KEEP=1`.
3. **No copies of an image.** A changed system is a layer with the changed files only; m68k as well.
4. **The budget is measured cheaply:** each run adds its size to a ledger, as counting millions of files takes minutes. A full count once a day.
5. **Each build says what it is for and when it goes,** in the registry; a new one for the same target needs a reason.
6. **A test of the mechanism itself:** with a floor set too high, each script has to refuse.

Whether the virtual disk is made sparse is the owner's decision.
