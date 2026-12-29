# The original problem, on the four slices together

2026-12-29. Asked by the owner before the first experimental release: does what we have built solve the problem that this project began with, [#2100](https://github.com/aros-development-team/AROS/issues/2100)? [Output](evidence/part-2/issue-2100.txt), [steps](../tests/reproducers/issue-2100/README.md).

**In short:** yes, for what the report describes and we could run: hosted x86_64, one CPU, with the reporter's own programs, the real `gl.library` with Mesa, and `freetype2.library`. *Not shown:* drawing with GL, Mesa's own threads, the crashes of the report, real hardware, an official nightly.

## 1. Output of later programs

The reporter's programs. A program opens the library and ends; three more programs and a large one follow in the same Shell, each with its output sent to a file.

**The fault has a condition:** the next program must get the same place in memory (`pr_ReturnAddr`) as the opener. *Our first runs did not meet it, and unchanged AROS looked right.* They say nothing and were not counted. So the place is shown for each program:

| Lines of `stdprobe` that reached their file | same place as the opener | another place |
| --- | --- | --- |
| **unchanged AROS**, GL | **0 of 12** | 9 of 9 |
| **unchanged AROS**, FreeType | **0 of 37** | 5 of 5 |
| **slices**, programs linked again, GL | **15 of 15** | 12 of 12 |
| **slices**, programs linked again, FreeType | **27 of 27** | - |
| **slices**, *programs as they were*, GL and FreeType | **36 of 36** | - |

- The task is the same all the while; no line of the libraries was changed. **Programs need not be linked again for this.**
- "Unchanged" is `5e0716c030` with our separate repair of a race in `close()`. **Without that repair too:** 0 of 9 at the same place, 3 of 3 elsewhere.
- Emulated Raspberry Pi 3, FreeType, two guests: all outputs right on the slices, both runs. **No control of ours:** unchanged AROS did not come up there. The report has the fault on that machine, with another build.

## 2. What we had published ourselves in the issue

The driver of [R1](r1-results.md), FreeType, one run each:

| | Unchanged | Slices |
| --- | --- | --- |
| next command has the umask of an ended one | **yes** | no |
| the same after a program that left by `Exit()` | **yes** | no |
| the same, library expunged later below another program | **yes** | no |
| memory held by the commands that follow | **2.0 MB grows to 7.5 MB** | 0.85 MB, *does not grow* |
| after the expunge, slots name memory that has been freed | **3** | none reported |
| an expunge flushes a file that a later program opened (T04) | fail | pass |
| caller loses its own base after a nested command | not seen in this run | not seen |

## 3. What the report asks for

| Expected (2026-12-27, tomaszstaniak) | |
| --- | --- |
| consecutive and nested commands are isolated, also after `Exit()` | shown for output, umask, `errno`, memory |
| closing an old base does not harm a newer one; nothing dead is brought back | shown in the cases run |
| a resident library owns the state and streams that it keeps | shown with our test libraries. *For Mesa: its opening no longer binds the program's state* |
| task, program and ownership are three things | that is the organization of the slices |

## 4. Not shown

- **GL in use.** No context could be made in our guest, on any system. So nothing about drawing, or about Mesa's threads.
- **The crashes** after an opener with redirected output: they did not come in our single run, in either system. The stale handle that is behind them is gone; *that they are gone is inference.*
- Mesa's own replacements for parts of the C library are still in place.
- **The Mesa in the runs above is the binary of unchanged AROS,** on both systems. Built with the four slices it first crashed when opened, by a [fault of ours](slice-4-libraries.md) that is repaired. After that, on a complete build from the published patches, with its own Mesa, the reporter's programs were run again: **GL 18 of 18, FreeType 18 of 18** lines arrived, all at the opener's place (three runs each of the old and of the relinked programs). Drawing is still not shown.
- Several CPUs, real hardware, and the reporter's nightly.
- Unchanged AROS on the emulated Pi, as said above.

## 5. What can differ for programs that worked

See [slice 4](slice-4-libraries.md#8-tasks-without-a-program-blocked-threads): a block that a plain process has a library make is lost with that process (F125).
