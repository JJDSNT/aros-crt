# Part 1 of stage 4C: who runs, and whose is it

*In work.* Written anew after the [approved design](../../docs/design-part-1.md); nothing is taken over from the prototypes. For `5e0716c030`, in this order. **Not for upstream without the owner's authorization.**

| | | State |
| --- | --- | --- |
| `0001` | `task.resource`: owners, contexts, clients (`owner_core.c` the rules, `owner_place.h` their place) | step 1 done on x86_64, one processor: [results](../../docs/design-part-1.md#step-1-results) |
| `0002` | `dos`: start and end of a program or process | [*Green* on x86_64](../../docs/design-part-1.md#step-2-dos); suite and m68k not judged yet |
| `0003` | `lddemon`: a library is its own owner | [*Green* on x86_64](../../docs/design-part-1.md#step-3-lddemon); the same. Includes [the key between a module and its owner](../../docs/design-part-1.md#the-key-between-a-module-and-its-owner) |
| `0004` | genmodule: a base is found by owner and task; `libpthread`: a thread works in the name of whoever it is linked with | [*Green* on x86_64, m68k and AArch64 with four processors](../../docs/design-part-1.md#step-4-real-libraries-s1-s2-failing-memory-other-targets); suite and cost not judged yet |

Tests: [`tests/part-1`](../../tests/part-1).
