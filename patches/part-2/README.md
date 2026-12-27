# Part 2 of stage 4C: whose memory, and when it goes

*In work.* On top of [part 1](../part-1). **In no base, and not for upstream, without the owner's authorization.**

| | | State |
| --- | --- | --- |
| `0001` | `stdc`: a block names the memory it came from; the memory belongs to an owner, not to a task and an address. `task.resource`: a context says what kind of owner it has. `posixc`: threads need no arrangement any more | step 1, [*Green* on x86_64, m68k and AArch64](../../docs/part-2-results.md) |

Tests: [`tests/part-2`](../../tests/part-2).
