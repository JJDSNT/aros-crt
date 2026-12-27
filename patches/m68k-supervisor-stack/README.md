# #2632: the supervisor stack of the m68k target

`pr2632-dispatch-drops-its-frame.patch` is the open upstream pull request [#2632](https://github.com/aros-development-team/AROS/pull/2632) by **WDrijver**, unchanged. It is **not ours**. It is kept here to be tested, authorized by the project owner on 2026-12-27, at first without any word to upstream; one comment with these results and the question below was [authorized](../../docs/contract-decisions.md#2026-12-27-2632-one-question-upstream) and posted the same day. **Not part of the common base.** Its subject is F67.

**State: it stops the loss, on 68000, 68020 and 68030. It is not qualified: it changes what may be on the stack when `Dispatch()` is entered, and AmigaOS has that differently.**

## Runs

[`sspprobe`](../../tests/reproducers/m68k-supervisor-stack/sspprobe.c): 200 processes end, then the stack pointer is read; repeated. Amiberry, `5e0716c030`, the same tree with and without the patch, [output](../../docs/evidence/m68k-supervisor-stack.txt).

| | Without | With |
|---|---|---|
| 68030, 8 times 200 | 1200 bytes each time; **below its own 8 KB after 1400 ended processes**, and it goes on without a word | 0 each time |
| 68020, 3 times 200 | 1200, once 1218 | 0 |
| 68000, 3 times 200 without: 2 read | 1200 each time | 0 |
| already lost when the test starts, 68030 | 126 bytes more than with the patch | |

## Who uses `Dispatch()`

*Read, on a question of the project owner: stopping the loss does not show that every way through the function keeps its meaning.*

| Way | Stack on entry | With the patch |
|---|---|---|
| `Switch()`, `Wait()`: `jmp __Dispatch_this` | what they leave | not touched: the patch adds its line before that label |
| `RemTask()` of the running task: `KrnDispatch()`, `Supervisor()`, exec's vector 10 | with the frame of `Supervisor()` | **right**, this is the fault |
| a program that replaces the vector with `SetFunction()` and goes on to the old one | as it came | the same |
| **a program that enters the vector itself, as on AmigaOS** | without status and program counter | **takes 6 bytes too many** |

`arch/m68k-amiga/kernel/dispatch.c` names a function that does not exist, and is not built. Nobody else in `arch/m68k-*`, `rom/exec` and `rom/kernel` enters it.

**AmigaOS 2.0 and 3.1:** the code that is run through `Supervisor()` takes status and program counter away itself, 6 bytes, and *then* jumps to the vector of `Dispatch()`. So there the caller cleans up. The format word of a 68010 and later stays, as `__Dispatch_this` expects it in AROS: **the entry of the unchanged AROS is the one of AmigaOS, and only `KrnDispatch()` does not keep to it.** *Read in the two ROMs at that one place, nothing run.* Under one flag of `AttnFlags` (2.0: `AFF_FPU40`; 3.1: bit 15) it takes 2 bytes more; why was not looked into.

The vector is private, but programs that replace the scheduler are known to work with private vectors of exec. Whether one enters this one directly is not known.

*Corrected on 2026-12-27: this said at first that AmigaOS takes 8 bytes on every 68010 and later, and that AROS differs from it there. The flag had been read wrongly.*

## What follows

- **The cause is `KrnDispatch()`,** which hands its frame on. Taking it away *there*, before the jump to the vector, would stop the loss as well, and leave the vector as AmigaOS has it. That is narrower ([invariant](../../docs/behavioural-compatibility.md)). **Proposed, not written, not run;** the question is put to its author, without a proposal of a patch.
- For our own m68k campaigns the patch may be used **in both arms**, since we do not enter the vector ourselves. It has to be named each time.
- *Missing:* F53 with and without it; 68040 and later; a program that enters the vector.
