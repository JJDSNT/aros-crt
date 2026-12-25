# R0 probes: one program, one set of rules, any pair

`run-all.sh PAIR LABEL [REPEAT [JOBS]]` builds the probe with the pair's own compiler and SDK, boots every scenario on an overlay of the pair's read-only guest and judges the logs with `analyse.py`. Nothing depends on which pair it is.

- `crtprobe.c` reports through dos.library, never through the C library. Its only stdio call is one `printf()` whose destination is itself an observation.
- The retaining modules are unmodified system libraries: freetype2.library (single base, `rellib posixc` and `stdc`) and expat.library (single base, `rellib stdc`).
- `isolation` is N/A unless a program really got the task and return address of the retained base. `pr_ReturnAddr` is an address in the stack block RunCommand() allocated, so whether two commands collide depends on the allocator. Programs started from a driver with their segments loaded in advance collide reliably; Shell commands (scenario `shell`) may not, and a run without collision proves nothing.

## Scenarios

| Scenario | Question |
|---|---|
| `hold-freetype`, `hold-expat` | original conditions, output redirected per program: context reuse, stdio corruption, crashes |
| `leak-freetype`, `leak-expat` | the same with unfreed memory |
| `parent-binding` | does a program keep its own base after a nested command left a retained one |
| `late-close` | does expunging the retaining library from a later program change that program's base |
| `stack-size` | a different stack block (no collision expected for B1) |
| `shell` | ordinary Shell commands, collision left to chance |
| `control-no-crt-library`, `control-other-process` | negative controls |
| `growth-freetype2`, `growth-expat` | memory kept as a function of the number of commands, and after the expunge and a quiet period |
| `control-growth-not-retained` | the same series with the same library loaded and expunged before its first user ends |
| `control-growth-asl` | the same series with a resident library that does not use the C runtime |
| `method-original`, `method-silent`, `late-close-shared` | do the adapted scenarios measure the same thing (below) |

`heir.c` is separate from these scenarios: what a retained base does to files that are not its own (`heir flush|umask|vfork LIBRARY`, `none` for the control). Run it with [run.sh](../pthread-keys/run.sh); results in the [contract analysis](../../../docs/crt-contracts.md#5-retained-base-and-upstreams-recent-changes).

## Two methods, kept apart

**Original.** Each program's output is redirected to its own file, which is closed when the program ends, as the Shell does. A later program that was given the retained base writes to the closed handle, so these runs show stdio corruption and crashes, and usually crash before a long series ends.

**Controlled (`growth-*`).** The programs write to the driver's output, which stays open. This removes the dangling handle on purpose, so these scenarios say nothing about stdio (`stdout` is N/A) and must not be used to claim its absence.

Checks that the adaptation does not change what is measured, on pair `37ec9a91d0`, two runs each, 2026-12-22 (repeated in the definitive run set):

| | original, redirected | controlled, driver's output | redirected, no stdio call at all |
|---|---|---|---|
| Kept per command after retention | 1058 KiB (until the crash) | 1058 KiB | 1058 KiB |
| Root opens posixc/stdc/stdcio before retention | 3/31/7 | 3/31/7 | 3/31/7 |
| While retained, constant from the first to the last command | 4/36/8 | 4/36/8 | 4/36/8 |
| After the expunge | not reached | 3/31/7 | 3/31/7 |
| Shortfall before / after the expunge | not reached | 10447 / -271 KiB | 10447 / -271 KiB |
| Runs that crashed | 2 of 2 | 0 of 2 | 0 of 2 |

So the shared output adds no reference to posixc, stdc or stdcio, and does not change who owns the pool or what the expunge releases. The third column is the independent diagnosis: no stdio call in the programs, only dos.library. The late close is not masked either: `late-close` and `late-close-shared` both lose the base in every run.

## Terms

- **Context corruption:** a program runs with another program's state (base, umask, streams).
- **Lifetime extension:** a program's resources outlive it because a library retains their owner; the expunge gives them back.
- **Leak:** memory still missing after the expunge and a quiet period, beyond the controls.
- **CRASH / HANG:** the run ended early; the checks of later programs are missing, not passed.
