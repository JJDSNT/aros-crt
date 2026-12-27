# Part 1 of stage 4C: who runs, and whose is it

*In work.* Written anew after the [approved design](../../docs/design-part-1.md); nothing is taken over from the prototypes. For `5e0716c030`, in this order. **Not for upstream without the owner's authorization.**

| | | State |
| --- | --- | --- |
| `0001` | `task.resource`: owners, contexts, clients (`owner_core.c` the rules, `owner_place.h` their place) | step 1 done on x86_64, one processor: [results](../../docs/design-part-1.md#step-1-results) |
| `0002` | `dos`: start and end of a program or process | [*Green* on x86_64](../../docs/design-part-1.md#step-2-dos); suite and m68k not judged yet |
| `0003` | `lddemon`: a library is its own owner | [*Green* on x86_64](../../docs/design-part-1.md#step-3-lddemon); the same. Includes [the key between a module and its owner](../../docs/design-part-1.md#the-key-between-a-module-and-its-owner) |

Tests: [`tests/part-1`](../../tests/part-1).
