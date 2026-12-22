# R0 results: before and after

Date: 2026-12-22. Hosted x86_64, uniprocessor guests, no heavy build running. All 17 scenarios, 10 runs each, in three sets with the same scenarios, analyser and criteria:

| Set | Pair | Probes built with |
| --- | --- | --- |
| before | `2026-12-12-37ec9a91d0-image` (without #2587) | the same pair |
| after | `2026-12-22-d02e9b6ff6-gcc10.5` (with #2587) | the same pair, so relinked |
| after, old probes | the new pair | the old pair |

Per-run verdicts: [evidence/r0](evidence/r0). The full guest logs stay in the ignored `.work/runs`.

## Conclusion

The defect is present in upstream master `d02e9b6ff6`. #2587 changed none of the phenomena measured here. This does not contradict #2587: it corrects specific consequences (bindings after exit, random state, path buffer) that these scenarios do not test one by one.

## Matrix

Counts are failures over runs in which the condition arose.

| Phenomenon | Scenario | Before | After | After, old probes |
| --- | --- | --- | --- | --- |
| **Context:** a command receives an ended program's posixc base | hold-freetype | 8/8 | 10/10 | 9/9 |
| | hold-expat | 10/10 | 9/9 | 8/8 |
| **Context:** inherited umask | hold-freetype | 8/10 | 10/10 | 9/10 |
| | hold-expat | 10/10 | 9/10 | 8/10 |
| **Bases:** posixc's stdc base is not the program's | hold-expat | 10/10 | 10/10 | 10/10 |
| **Bases:** a parent loses its base after a nested command | parent-binding | 10/10 | 10/10 | 10/10 |
| **Bases:** late close changes the running command's base | late-close, late-close-shared | 20/20 | 20/20 | 20/20 |
| **Retention:** unfreed memory kept by each command | growth-freetype2, growth-expat | 20/20 | 20/20 | 20/20 |
| **Retention:** not recovered by the expunge | the same | 0/20 | 0/20 | 0/20 |
| **Stdio:** descriptor 1 is not the program's output | all | 32/170 | 48/170 | 37/170 |
| **Interrupted runs** (crash or no end) | all | 19/170 | 37/170 | 26/170 |
| Any failure in the four controls | control-* | 0/40 | 0/40 | 0/40 |

In `shell`, where address reuse is left to chance, the condition never arose in 30 runs. That says nothing about reuse in ordinary use, except that it depends on the allocator.

## Memory

KiB missing in the driver relative to before the retention; negative means more free memory. Each of nine programs leaves 1024 KiB unfreed.

| | After the last command | After the expunge | After a quiet period |
| --- | --- | --- | --- |
| growth-freetype2, before / after | 10446.5 / 10444 | -271 / -273 | -271 / -273 |
| growth-expat, before / after | 9879 / 9877 | -271 / -273 | -271 / -273 |
| both controls, before / after | -271 / -273 | -271 / -273 | -271 / -273 |
| **growth-freetype2 minus control** | **10717.5 / 10717** | **0 / 0** | **0 / 0** |
| **growth-expat minus control** | **10150 / 10150** | **0 / 0** | **0 / 0** |

- Kept per command: mean 1049 KiB, standard deviation 24. The first keeps 981 and every later one 1058, identically in every run.
- No residue beyond the controls. This is cumulative retention through an undue extension of the runtime resources' lifetime, not a permanent leak.
- Root opens of posixc/stdc/stdcio stay at 4/36/8 while retained, however many commands run, and return to 3/31/7 at the expunge. One retained context collects all the memory.

**Who owns the pool.** From the source: the library's root base keeps posixc open; posixc closes the stdc base it opened only when it closes itself (`own_stdcbase`, `__threadhook.c`); each stdc base holds a reference to the pool; the pool is deleted at zero references (`malloc.c`). Later commands match the slot's task and return address, so they allocate in the same pool. The constant open counts and the full release at the expunge agree with this. The pool's reference count itself was not instrumented.

## Interruptions

- All 82 interrupted runs had descriptor 1 pointing at something other than the program's output. None of the 393 runs with a correct descriptor was interrupted. Another 35 runs had the wrong descriptor and finished.
- The increase from 19 to 37 is not attributed to a change in AROS. The two sets on the new pair, which differ only in the probes, also differ (37 and 26), and whether a stale handle does harm depends on what reuses its memory. The comparison of 19 with 26 is compatible with chance (Fisher p = 0.34); 19 with 37 taken alone is not (p = 0.012), so it is recorded as open.

## Inference sequence (integration regression)

Inference `a0983c6`, without the workaround; same commit and options, each build with its own pair.

| Sequence | Before | After |
| --- | --- | --- |
| original | 10/10 finished | 8/10 finished, 2 Shell crashes |
| separate process | 10/10 | 10/10 |
| expunge between | 3/3 | 3/3 |

Both crashes come after `second` had printed its result. The allocator reports a damaged free block whose list pointers are `6c20646e6f636573 746174732064616f`, which is the text `second load stat`. The second program's output was therefore written into a block that had already been freed, and the Shell failed on a later allocation. That is what a stale stream would do; the write itself was not traced. The separate-process control never failed. Two in ten against none in ten does not show that the pairs differ.

The hang first reported in ISSUE-0029 was not seen. All programs returned status 0, including in the crashed runs, so a passing status is not evidence of isolation.

## Limitations

- One architecture, hosted, one CPU. No m68k, no SMP, no real hardware.
- The scenarios other than `shell` arrange for the return address to repeat. They show what happens then, not how often it happens in daily use.
- Only freetype2 and expat act as retaining libraries.
- #2587's own fixes were not tested individually.

## What this gives R1

Three separate faults, each reproducible in every run: reuse by the next command, loss of the parent's base, and late close. The [slot restoration experiment](task-storage-restoration.md#proposed-r1-experiment) predicts that the first two and the growth disappear and that late close stays.
