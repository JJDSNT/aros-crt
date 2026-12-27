# Part 1 of stage 4C: who runs, and whose is it

*In work.* Written anew after the [approved design](../../docs/design-part-1.md); nothing is taken over from the prototypes. For `5e0716c030`, in this order. **Not for upstream without the owner's authorization.**

| | | State |
| --- | --- | --- |
| `0001` | `task.resource`: owners, contexts, clients (`owner_core.c` the rules, `owner_place.h` their place) | step 1 done on x86_64, one processor: [results](../../docs/design-part-1.md#step-1-results) |
| `0002` | `dos`: start and end of a program or process | [*Green* on x86_64](../../docs/design-part-1.md#step-2-dos); suite and m68k not judged yet |
| `0003` | `lddemon`: a library is its own owner | [*Green* on x86_64](../../docs/design-part-1.md#step-3-lddemon); the same. Includes [the key between a module and its owner](../../docs/design-part-1.md#the-key-between-a-module-and-its-owner) |
| `0004` | genmodule: a base is found by owner and task; `libpthread`: a thread works in the name of whoever it is linked with | [*Green* on x86_64, m68k and AArch64 with four processors](../../docs/design-part-1.md#step-4-real-libraries-s1-s2-failing-memory-other-targets); with [the parent of a base (F73)](../../docs/design-part-1.md#the-parent-of-a-base-f73), which also needs the last function of `0001`. **Two regressions in between, each to be resolved before this goes into any base:** [bases left behind](../../docs/design-part-1.md#bases-left-behind-a-regression-in-between-to-be-resolved-in-part-2) (F72, part 2) and [a client's file used by a library](../../docs/design-part-1.md#a-librarys-clients-file-a-second-regression-in-between-t08-to-be-resolved-in-part-3) (F76, part 3). [Suite](../../docs/design-part-1.md#the-whole-suite-on-steps-4-and-5) and cost judged |
| `0005` | `stdc`: `errno` belongs to one task in one run | [design and results](../../docs/design-part-1.md#step-5-errno-design-and-predictions), *Green* on x86_64, m68k and AArch64 with four processors; nothing worse in the suite |

Tests: [`tests/part-1`](../../tests/part-1).
