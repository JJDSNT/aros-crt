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

## Results and what follows

Run on 2026-12-26, one run each, both forms of the library where M.2 is concerned.

| | base | R.1 | M.2 |
| --- | --- | --- | --- |
| *h1*, library stays | whole | lost | whole |
| *h2*, library unloaded, one Shell | **whole** (predicted: lost) | lost | **lost** |
| *h2*, A in another process | lost | not run | lost |
| `select()` | number 4, answers | number 4, answers | number 16384 or 16385, the set has room for **64** |

Third check, libraries linked again: [real libraries](real-libraries.md).

On the base the block survives in one Shell only because B wrongly shares A's state; with A in another process it is lost there too.

### Whether *h2* is owed is not a question about the base

*Corrected after the owner's remark, 2026-12-26: what a system does today, the base included, is no measure of what it owes* ([principle 2 and 6](../AGENTS.md)). The text above called it "open whether the contract owes h2" and leaned on the base. By the contract:

1. **C (C99 7.20.3):** *"The lifetime of an allocated object extends from the allocation until the deallocation."* Nothing ends it in between, no matter which function of which module called `malloc()`.
2. **AROS's own text** for `malloc()` ends it when *the application exits*. It names no library, and here the application that holds the block has not ended.
3. **QA-044**, mandatory where the interface states the exchange: *"Each client, the first or a later one"*.
4. **The owner's principle:** valid while somebody legitimately has to do with it, recovered afterwards.

**So: where the interface of the library hands a block to a client, the block has to stay valid until this client frees it or ends, whoever caused its allocation, and also if the library is unloaded.** *h2* is a **known insufficiency against a grounded expectation**, on all three systems. Who it does not cover: a block that a program passes on to another program *without* the library; nothing can see that.

*The way to it* is **possible, not demonstrated:** note a run when it **opens** the library, not only when the library allocates. A client has to open the library to be given anything. *What has to be shown:* that every opening is seen (one base for all: only `lddemon` or the library's code sees it); that a client which lives long does not hold back too much; T30 *u, e* still pass. It does not change the line: library and runs stay the owners.

### `select()` and the numbers: is there a way, or do we only hope for one?

What M needs: *a library's file and the program's file are never taken for one another, though both sides hand each other bare numbers.* The high numbers do that. `select()` adds: *every number fits into the set*.

| | Way | Consistent? | State |
| --- | --- | --- | --- |
| S1 | numbers of libraries low, in the program's table | no: this is T07, the defect itself | refuted by runs |
| S2 | a table for each library, the same small numbers | no: a number that crosses the boundary has two meanings, T08 | refuted on paper, [the bare number](proposals.md#the-bare-number) |
| S3 | **one space of numbers, divided, all below a larger `FD_SETSIZE`** (for example 1024, libraries in the upper half) | **yes for code that is compiled anew.** `select()` looks only at `nfds` bits, so a program with the old small set goes on working. *No for a library compiled before*, which sets a bit in its old set of 64 | **possible, not demonstrated.** Limits how many files libraries may have open together. Changes a public header |
| S4 | the same, with [`fd.library`](../AI_context/findings.md#limits-and-choices-learned-from-upstream) giving out all numbers, as for sockets today | yes, as S3, and one authority instead of two | **possible, not demonstrated**; choice K1 |
| S5 | the contract says: not for a library's own files | consistent, but gives up something that works today | a decision, no solution |

**Answer:** there is a consistent way for code that is compiled anew, S3 or S4. It has been thought through, not run. **For libraries that exist as binaries no way is known**, and there the harm would be silent: a write outside the set. How likely is it?

- *Sockets are not concerned:* their numbers come from `bsdsocket.library` and `fd.library`, not from the C library's table (read). `mbedtls.library` waits for sockets only.
- For ordinary files `select()` always says *ready*; it is useful only for a console. In the tree of AROS we found **no library that uses it for a file of its own** (search by name, no proof).

**So the ownership of descriptors has a demonstrated part** (own file, client's file, no mixing: T07, T08, T29) **and a part that is only designed** (`select()`), with small use known and a harmful failure. It does not refute M. *Before M is chosen, S3 or S4 has to be accepted as the intended way, with its cost; before the definitive code is fixed, it has to be run.*
