# `norootrellibs`, seen from M

2026-12-27, asked by the project owner. An assessment by reading, with measurements of part 1 where named. **Nothing is changed: not the option, not `norootreltest`.** Taken up again in part 2.

**What it does.** A library with a base for each client has a *root* base too, made when the library is loaded. Without the option the root base opens all the libraries it needs, as `posixc`, and keeps them until the library is unloaded. With it only the clients' bases do. In the tree: `z1`, `bz2`, `lzma`, `usergroup`. Not: `png`, `jfif`, `tiff`, `zstd`.

**Why it was made.** Its own text (`tools/genmodule/config.h`) says: the root base got the `posixc` base *of the program that loaded the library*. That could not be freed when the program ended, and a later program could be given it, with the old contents.

## Is it still needed?

| Reason for it | With M | Shown |
| --- | --- | --- |
| **a program's base is held by a library** | **gone.** What a library opens while it is loaded belongs to the library | part 1: T01, T02 and `random_state_release` ([`hold`](../tests/part-1/step4/hold.c)): the library's `posixc` is its own |
| a later program is given a used base | **gone**, for the same reason | T01 |
| **the root's `posixc` still has the first program's input and output** (numbers 0 to 2) | ***not yet gone.*** When such a base goes, it can flush the output of a process that has ended. [Known cause](qualification-6.md#b1-the-state-before-any-change), seen with `png` | `norootreltest` did not end in 3 of 20 on the base and in 4 of 20 with part 1. *That it is the same cause there was not checked again* |
| **memory:** a root base that calls nothing costs a whole `posixc` | **stays, and may weigh more.** Before, the root shared the loader's base; now it has one of its own, some 34 KB on x86_64 and 16 KB on m68k for each such library | *derived* from [F72's sizes](design-part-1.md#bases-left-behind-a-regression-in-between-to-be-resolved-in-part-2), not measured for a root base |

**My assessment.** As a protection of life cycles it becomes unnecessary: *half so now, wholly when part 3 has settled whose input and output a library's base has.* It treats a symptom, and only for libraries whose root needs nothing. M treats the cause, for all. What remains is a **declaration by the author: "my root base uses nothing"**. That is worth keeping, for efficiency.

## Legitimate behaviour that goes with it

To be kept, whatever is done:

- The library loads without opening `posixc`. *So loading cannot fail for want of it, and is quicker.*
- With no clients left, `posixc` is not held by it and can be unloaded when memory is short. **This is what `norootreltest` checks**, so the test keeps its worth in M.
- The root's pointers are `NULL`, and code is written for that (`__stdio.c` and `__locale.c` in `stdc`).
- The option is accepted by genmodule: modules outside the tree may name it.

It has a price. Code that runs with the root base must not call the C library, *nor may code linked in from elsewhere*: that is [F58](../AI_context/findings.md), `libpthread` crashes in such a library. And **a library that needs memory, files or threads of its own cannot use it.** In M the root's bases are the natural place for just those.

## Does M make the C library simpler here?

Yes, but most of it does not come from the option itself:

| Could go | When | How sure |
| --- | --- | --- |
| the *need* for authors to know about first openers | part 3 | follows from the above |
| exchanging and putting back `StdCBase` and `StdCIOBase` in `posixc`, at the start and end of each program (`posixc_startup.c`), with its counterparts in `exec()` | **part 2, if there is one `stdc` and one `stdcio` for each owner** (E2): then program and `posixc` have the same, and nothing is exchanged | *a concrete opening, by reading.* `vfork()` and threads have to be looked at apart |
| 12.7 KB for each `posixc` base | the same | measured |
| the option itself, if a root base's libraries were opened when first needed | later | *an idea only.* Code reaches them through a fixed place in the base, with no call at which to open. It would need a new way, and saves only a line in four files |

**So: keep the option, take away what makes it necessary, and look for the simplification in E2, not here.**

## For part 2

1. Measure what a root base costs, with and without the option, on x86_64 and m68k; count it among the *legitimate residents*, apart from orphans.
2. Design E2 with the question: can the exchange in `posixc_startup.c` go?
3. Then, *as a choice of efficiency only*: should `png`, `jfif`, `tiff` and `zstd` have the option too?
4. Part 3: whose input and output has the base of a library? Only then is the first table finished.
