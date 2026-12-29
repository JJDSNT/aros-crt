# Compromises of the past: which can be overcome?

2026-12-29, purpose consolidated by the owner ([decision](contract-decisions.md#2026-12-29-the-purpose-overcome-compromises-and-lower-the-complexity)): *understand the intention, remove the obstacles of the time, and lower the accumulated complexity, keeping the guarantees and the character of AROS.* **By reading; no build, no choice, no contract changed.**

> **Revised the same day by the [owner](contract-decisions.md#2026-12-29-coherence-of-the-modules-is-meant-not-a-count).** This page first counted lines and mechanisms, and made sums a criterion. *That is withdrawn.* What is meant is coherence: duties in the right place, clear borders, legitimate dependences. **The answer to that is [a coherent C library](coherent-crt.md);** here stays the list of compromises with their reasons.

## 1. The compromises

*Kind:* **C** circumstance; **I** intrinsic; **?** to be shown.

| Compromise | Why it was made (on record) | Kind | What could go, *if it holds* |
| --- | --- | --- | --- |
| The run of a program is told from others by its return address | `RunCommand()` uses one task for many programs, and gives no name to a run | **C** | the comparisons; *done in the synthesis* |
| The base is found through a slot of the task, put aside and back | no register could be kept free by the compiler ([2008 to 2013](precautions-of-2013.md)) | **?** something must carry it in calls with C arguments; that it is *this* is C | part of the putting aside and back |
| `posixc` has a base for each task, so threads need hooks to get one | `errno`, files and `vfork()` in one place | **C?** what belongs to a thread, to a program, to a library was not told apart | most of the 265 lines, and `relbases` in part |
| Memory goes back to the pool of who *calls* `free()` | the block's pool was noted in 2001, taken back in 2002 | **C** | F20, and allocators made for it (section 2) |
| A library's state hangs on its first client | [the need of 2010](precautions-of-2013.md) | **C** | copies and replacements in modules |
| Nobody tells a module that a client has ended | 1996, 1997: the last step not written | **C** | invented ends, own `atexit()` |
| A pointer handed on is not seen | one address space | **I** | nothing |

## 2. The larger part lies outside the CRT

[Five families of workarounds](workaround-patterns.md) exist because of these compromises. They are compensation for duties that stand in the wrong place. Three with a direct link:

- Mesa has one allocator compiled into 14 modules, "so allocations may cross the module boundary". *This is also a present, real need for a `free()` across modules, which we had only from our tests.* It does not show a need for G2 or G3. **It asks for more than our lines give so far as shown:** memory of modules that different programs loaded. Not run.
- `norootrellibs` in `usergroup`, `bz2`, `lzma`, `z1`, against bases that outlast their opener.
- Own `atexit()` in Mesa and EGL; cleaning up at close in Regina.

*A workaround is no proof that it can go.* Each has to be taken out in a test build and its program run.
