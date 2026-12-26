# M.2: three directed checks before the evaluation

2026-12-26, **predictions written before the code of the checks**. They answer the owner's wish that the evaluation tells apart what can still change the choice of an architecture. No new round: three small checks where the source already points to an answer. [What the words mean](slots-and-m.md#the-rule-of-this-investigation): *not reproduced* is not *safe*.

## 1. Memory from one client to another

Program A lets the library allocate a block, and the library keeps it. A ends. Program B asks for the block, closes the library, the library is unloaded, other memory is written over, B looks at the block. The owner's principle: valid while somebody legitimately has to do with it.

*By reading:* M.2 notes the run **in which the library allocated**. That is A. B only received something and is not noted.

| | base | R.1 | M.2 |
| --- | --- | --- | --- |
| *h1* B uses the block while the library stays | whole: the library's base keeps A's memory | lost: memory of A ended with A | whole |
| *h2* the library is unloaded, B still has it | lost | lost | **lost** |

*What it would mean.* The loss in *h2* belongs to "noted when it allocates", a decision of the prototype, not to line M: runs could be noted when they *open* the library. If no such way existed, it would touch the line. Whether the contract owes *h2* at all is open (QA-066 is unresolved; QA-044 speaks of the interface).

## 2. `select()` with a library's own number

A library's numbers begin at 16384. `FD_SET()` is a macro that writes a bit into a structure of `FD_SETSIZE` bits, without asking. *By reading:* a library that uses it with its own number writes far outside the structure.

*Prediction:* on M.2 the number does not fit; on the base it does and `select()` answers. The check **computes** whether the number fits and calls `select()` only if it does, for the write itself would damage the guest.

*What it would mean.* High numbers were a means of the prototype, not of the line. Another means that keeps numbers below `FD_SETSIZE` for everybody has to be found, or the contract has to say that `select()` is not for a library's own files.

## 3. A real library in the form that M needs

All stock libraries with a base for each client (`z1`, `bz2`, `png`, `jfif`, `tiff`, `lzma`, `zstd`) ran *unchanged*, as today. Only our test library was linked with the changed genmodule. Here `z1.library` is, and used by the tests that already use it: T08 *a, b, c, d* `z1`, and the own test `n`.

*Prediction:* T08 passes as with the stock library: `z1` acts for its client, on the client's descriptor. *Least sure:* `norootrellibs` and the parent's base, which other libraries (freetype2) rely on.
