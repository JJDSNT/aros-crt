# Compromises of the past: which can be overcome, and does the system get simpler?

2026-12-29, purpose consolidated by the owner ([decision](contract-decisions.md#2026-12-29-the-purpose-overcome-compromises-and-lower-the-complexity)): *understand the intention, remove the obstacles of the time, and lower the accumulated complexity, keeping the guarantees and the character of AROS.* **By reading and counting; no build, no choice, no contract changed.**

## 1. Where we stand: not simpler yet

Lines against `5e0716c030`, comments and test options included:

| | added | removed |
| --- | --- | --- |
| part 2, layer of ownership | 3172 | 312 |
| present line, small build | 996 | 84 |
| **synthesis** | **1264** | **96** |

**Until now we have added guarantees, not taken complexity away.** That was right for finding out what is needed. *It is no solution in the sense of this purpose.*

Lines are a poor measure. The accumulated complexity shows better in **how many ways there are to answer "whose is this?"**:

| Way, in unchanged AROS | Where | In the synthesis |
| --- | --- | --- |
| address of return of the program | `stdc` (`malloc`), genmodule | **gone there**, replaced by the number of the run. `dos` keeps it for its own use |
| slot of the task | genmodule, `stdc`, `posixc`, `libpthread`, `relbases` | *still there* |
| table of offsets for each task | genmodule, `relbases` | *still there* |
| registry of hooks for threads | `posixc` (265 lines), `libpthread` | *still there* |
| who happened to load | `stdc` since #1809 | told by `lddemon`, no accident any more |
| - | | **new:** number of the run |

*One way gone, one come.* The new one could make others superfluous. **That is the hypothesis to be tried; so far it only stands beside them.**

## 2. The compromises

*Kind:* **C** circumstance; **I** intrinsic; **?** to be shown.

| Compromise | Why it was made (on record) | Kind | What could go, *if it holds* |
| --- | --- | --- | --- |
| The run of a program is told from others by its return address | `RunCommand()` uses one task for many programs, and gives no name to a run | **C** | the comparisons; *done in the synthesis* |
| The base is found through a slot of the task, put aside and back | no register could be kept free by the compiler ([2008 to 2013](precautions-of-2013.md)) | **?** something must carry it in calls with C arguments; that it is *this* is C | part of the putting aside and back |
| `posixc` has a base for each task, so threads need hooks to get one | `errno`, files and `vfork()` in one place | **C?** what belongs to a thread, to a program, to a library was not told apart | most of the 265 lines, and `relbases` in part |
| Memory goes back to the pool of who *calls* `free()` | the block's pool was noted in 2001, taken back in 2002 | **C** | F20, and allocators made for it (section 3) |
| A library's state hangs on its first client | [the need of 2010](precautions-of-2013.md) | **C** | copies and replacements in modules |
| Nobody tells a module that a client has ended | 1996, 1997: the last step not written | **C** | invented ends, own `atexit()` |
| A pointer handed on is not seen | one address space | **I** | nothing |

## 3. The larger part lies outside the CRT

[Five families of workarounds](workaround-patterns.md) exist because of these compromises. **Taking them away is the simplification that counts,** also where the CRT itself grows a little. Three with a direct link:

- Mesa has one allocator compiled into 14 modules, "so allocations may cross the module boundary". *This is also a present, real need for a `free()` across modules, which we had only from our tests.* It does not show a need for G2 or G3. **It asks for more than our lines give so far as shown:** memory of modules that different programs loaded. Not run.
- `norootrellibs` in `usergroup`, `bz2`, `lzma`, `z1`, against bases that outlast their opener.
- Own `atexit()` in Mesa and EGL; cleaning up at close in Regina.

*A workaround is no proof that it can go.* Each has to be taken out in a test build and its program run.

## 4. How the synthesis is led from here

1. **For each mechanism added, name what it replaces.** If nothing: which guarantee needs it, and why nothing present can carry it.
2. **Replace, do not stand beside.** The next steps take away, with all tests as judge.
3. **Two sums are kept:** ways to answer "whose"; workarounds that become superfluous, *shown by taking them out*. Lines as a third, for information.
4. **No guarantee is dropped to improve a sum,** and no unproven conjecture about who will understand or maintain it limits a design. That is judged on a concrete solution.
5. *What would refute the purpose for a given compromise:* when it is taken out, a guarantee falls that only it had kept. Then it was no circumstance.

**First trials, proposed in this order** (experimental branch): **(a)** the slot and hooks for threads replaced by the number of the run and one base for each program in `posixc`; **(b)** Mesa's case of memory across modules as a test, then the allocator taken out; **(c)** one `norootrellibs` taken out.
