# Memory that a client hands to a library

2026-12-26, stage 4B. For decision D4 and rules E1 and E3 of the [contract](task-life-contract.md). **No implementation is proposed.**

## What exactly is missing

| A block that a program got with its own `malloc()` | On M.2 |
| --- | --- |
| the library uses it while the program lives | works |
| the library frees it, or grows it, while the program lives | works (T30) |
| **the library goes on using it after the program has ended** | **lost** (*m0*: crash). With a living worker it survives, *for a wrong reason*: the worker keeps the whole state of the program |

Only the last row is open. The C library cannot see it happen: a pointer changes hands, nothing is called.

## What real libraries ask for

Searched in the sources that AROS builds, by the usual words for a transfer of ownership; *a search by words, not a proof:*

- **libpng** is the one public interface found that takes over memory: with `png_data_freer()` the library frees what the client allocated. Its manual: the client *"must have used png_malloc()"*, the **library's** function. That is known from systems where each module has a heap of its own.
- **libwebp** and **expat** give out memory with functions of their own to free it (`WebPFree()`, `XML_MemFree()`): the same rule the other way round.
- **FreeType, Brotli**: memory is *lent*, and the client has to keep it.
- **OpenGL** copies what it is given, *by its specification*.
- No library was found that keeps a block of the client's plain `malloc()` beyond the client.

## Ways

| | Who owns the block | Kept without a right | Price |
| --- | --- | --- | --- |
| **1. The library's own function gives it** | the library, from the start | nothing | none for libraries that have one; it is what they ask for already |
| **2. The library copies it** | the library | nothing | the copy |
| **3. The library reallocates it** | the library, if a new block is made | nothing | the copy. *`realloc()` returns the same block when the size hardly changes, and then nothing has changed hands* |
| **4. The library says so**, by a call to be made | the library | nothing, or the pool the block lies in, by implementation | a new interface, used by the libraries that need it |
| 5. The program's memory stays as long as a library that it used | nobody | **everything the program forgot, for as long as the library is loaded** | that is the base as it is. Against D7 and QA-007 |
| 6. The C library guesses from the caller of `free()` or by looking for pointers | - | - | not reliable; rejected |

**Model to be tested:** *a block belongs to whoever allocated it, program or library, whether a worker lives or not.* Then 1, 2 and 3 need nothing new. It is the rule that M has already.

## Test and predictions

T31, `lose` 200000 bytes in A as well, so that keeping A's memory is seen. *own, copy, grow*, each without (**m**) and with (**w**) a living worker; both have to hold.

| | Base | M.2-b, s5b |
| --- | --- | --- |
| block whole, all six | yes | **yes** |
| A's lost 200000 bytes back at A's end, **m** | no: kept while the library is loaded | **yes** |
| the same, **w** | no | **no:** a worker holds A's state, a fault known from T31 *a* |

## Mesa's form, and printing for B

`mesa3dgl.library` opens the C library for its root base (`rellib` without `norootrellibs`); `egl.library` has the form *one*. **Predicted** for M.2-b: Mesa's form can be loaded with `libpthread`, unlike *each*, and behaves as *one* does. *Less sure.* Printing for B by a copy of number 1 made in B's call (*pc*): B's output on M.2-b and s5b.

## Results

Three runs each ([memory](evidence/s5/memory-handed-over.txt), [Mesa's form](evidence/s5/t31-mesa-form.txt)). **All predictions held.**

| | Base | M.2-b | s5b |
| --- | --- | --- | --- |
| block whole: *own, copy, grow*, **with and without a worker** | 18 of 18 | 18 of 18 | 18 of 18 |
| A's 200000 bytes back at A's end, no worker | no | **yes** | **yes** |
| the same, a worker lives | no | **no** | **no** |
| *m0*, plain `malloc()` of the client, kept beyond the client | whole | **lost** | **lost** |

- **Shown, on the prototype:** a block that the *library* allocated belongs to the library. This does not rest on a worker, and nothing else of the client is kept for it.
- **Not met: a plain block of the client's that the library keeps beyond the client.** E1 and E3 ask for it where the interface says so. No such interface was found; the search was by words. **What would be needed:** a statement (way 4), or the rule *"what a library keeps beyond a client it has to own: allocate, copy or reallocate"*. Such a rule is one that the contract **asks for**, and the system **cannot enforce**: who breaks it reads memory that has gone. *For the owner's deliberation.*
- **Not met: a worker keeps A's memory after A's end.** The thread counts as one of A's program. It is the same fault as in T31 *a*, and the open centre of S5: who is responsible for a thread.

**Mesa's form** can be loaded with `libpthread` and gave the same as *one* in all 14 cases. **Printing for B by a copy of number 1** reaches B's output on all systems; by the bare number it is an error on s5b. *So a library can work for different clients, for files and output, if it makes a copy in the client's call.* That is known to the library's author, and to nobody else.
