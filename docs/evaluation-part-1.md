# Evaluation of part 1: who runs, and whose is it

> **Environment, added 2026-12-28.** "AArch64 with four processors" here means a guest with four virtual CPUs in QEMU. That the tasks ran on several was not shown, so these runs count as one CPU until they are repeated; none is a qualification on hardware. [What each environment can show](validation-environments.md)

2026-12-27. Part 1 of the [definitive implementation](evaluation-before-4c.md#order-proposed), [design and results](design-part-1.md), [patches](../patches/part-1/README.md) `0001` to `0005` for `5e0716c030`. For the project owner, before part 2.

## In short

**Part 1 does what it was made for.** A run of a program and a loaded library are owners; each task knows in whose name it works; bases, threads and `errno` are found by that and no longer by addresses. All predictions of the design held, **except P12**. It is right on x86_64, m68k, and AArch64 with four processors in QEMU.

**It must not go into any base alone.** Two regressions in between are its own, both measured, both mandatory:

| | | Due | Accepted when |
| --- | --- | --- | --- |
| **F72** | a program that leaves by `Exit()` leaves its bases behind: 34 to 41 KB each on x86_64, 15.8 KB on m68k | **part 2** | 0 bases, 0 bytes, no orphans; life cycle of the bases of `stdc` and `stdcio` shown |
| **F76** | a library with one base cannot write to the file of the client that loaded it. **With equal numbers the text goes into the library's own file** | **part 3** | T08, T20 *l*, T23 *c*, T29 *c* in all forms, with their controls |

**F76 is the more serious one:** it can put data into the wrong file, and part 1's predictions did not see it. The prototype of M passes these cases, so the direction is not in question. Until part 3 the system is one for tests only.

## What was asked, and what is shown

| Condition of the [approval](contract-decisions.md#2026-12-27-part-1-approved-implementation-begins) | State |
| --- | --- |
| mechanism apart from its place | rules in `owner_core.c`, which also run on the build machine; the place in `owner_place.h` |
| refusal instead of the old behaviour | libraries with a base for each task, and `stdc`, do not load without owners. Seen by accident: a wrong count of vectors stopped all of them |
| end functions when their library is unloaded | a count of clients keeps the code; `loadtest` 56 of 56 |
| ends at the same time; circles; numbers used again | rules under two sanitizers, eight threads; seven faults put in on purpose, each caught. Numbers have 64 bits |
| no invalid reference | **was broken by the parent of a base (F73), corrected.** Found by the test of metaneutrons in upstream #2904, not by us |
| old libraries that open another one late: provisional | no crash, no foreign resource in S2; *final word in part 2, as agreed* |
| legitimate behaviour stays | parents' files, `vfork()`, `exec()`, nested runs: the same. **Exceptions: F76; F66, accepted.** New and seen: a program inside another begins with `errno` 0 |

## Suites

- **Ours, 2.7, 244 verdicts:** [19 from fail to pass, 5 for the worse, all F76](design-part-1.md#the-whole-suite-on-steps-4-and-5).
- **Upstream's own, B1, 131 tests, 2 runs each:** 129 the same. [Numbers](evidence/part-1/b1-part-1.txt).
  - `random_state_release` **says FAIL, and is no regression.** It looks inside: a library that keeps the *program's* `posixc` must have that base bound back when the program ends, so the test asks that the binding *changes*. Now the library has a `posixc` of its own that was never bound to the program: nothing to put back. [`hold`](../tests/part-1/step4/hold.c) shows both. What the test protects, *no binding to a program that has gone*, holds. The test is left as it is; it would have to ask for that instead.
  - `norootreltest` ends in 17 of 20 on the base and in 16 of 20 now: no difference to be seen. Known to be unstable; [what it has to do with M](norootrellibs.md).
- Programs of both suites were built before part 1: they are the *old binaries* of P12.

## Cost

| | Base | Part 1 | Aim |
| --- | --- | --- | --- |
| start and end of a C program, x86_64 | 108 to 116 µs | 112 to 116 | at most 118: **met** |
| the same without a C library | 2.8 to 3.0 µs | 3.2 to 3.4 | 2 µs more: **met** |
| one `errno`, x86_64 | 15 to 16 ns | 11 to 12 | not slower: **met** |
| memory for each run | - | 144 bytes | 256: **met** |
| start and end of a C program, m68k emulated, 7 runs each | 43.8 to 51.4 ms, median 46.6 | 36.2 to 53.8, median 47.6 | none was set. **No difference to be seen;** the noise is larger |
| one `errno`, m68k | 28 to 29 µs | 19 | not slower: **met** |

*2026-12-28, a fault of our test:* `ownertest`'s loop "with one client" added the same client again to each new owner without taking it out. No verdict and no figure in this table comes from it; *the 0.48 to 0.66 µs "with one client" in the [design](design-part-1.md) does*, and is measured again [there](identity-in-aros.md#2-form-c-is-the-separation-real). Corrected, as another form of the core [failed on it](identity-in-aros.md#2-form-c-is-the-separation-real).

## Efficiency step

| Looked at | Result |
| --- | --- |
| four mechanisms replaced by one | bases by `pr_ReturnAddr` and task; thread identity; the slot of `errno` with its blocks; notes of the opener in `stdc`. *The price: about 2100 lines added in all, documentation included; half of them in `task.resource`, a third in `lddemon`* |
| owner and first context in one block | **not done.** Its condition was a gain larger than the noise. At most 0.18 ms of 47 ms on m68k, 0.4 %; nothing measurable on x86_64 |
| `stdc` opened three times for one owner (E2) | confirmed: 12.7 KB of the 34.4 of `posixc` are bases of `stdc` and `stdcio` of its own. **Part 2**, where F72 needs the same answer |
| search in the list of all open bases (F73) | only when a base is opened. Short once there are no orphans |

## What stays open

- **Not shown:** the native PC with several processors, a real machine, real PPC or ARM 32. QEMU does not show faults that need weakly ordered memory. m68k: suite not run, single runs of the tests of steps 4 and 5.
- **Independent, with their own moment:** F64 (alternative **f** to compare), F69 and F70, F71 (before m68k campaigns with `Exit()`), F65, #2632 (waits upstream).
- **What we predicted wrongly:** F73, F76, how many cases ask for `errno` 0, and that nothing reaches another file. *Common to the first two:* we asked what changes for the one who opens, not for those who had used the same base by accident. **Part 2 begins with that question: who uses a pool today that is not theirs?**

## Proposed

1. Part 1 is closed as *qualified within the limits above*, in no base, with F72 and F76 binding.
2. Next: the **design of part 2**, memory, with predictions, brought to you before any code: F72 first, then E1, E2, E8, E9, E11, E14, P6, and the late openings of old libraries.
