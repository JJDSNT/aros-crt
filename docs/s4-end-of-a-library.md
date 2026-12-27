# S4: loading that fails, and the end of a library

2026-12-26, stage 4B. *Written before any run on M; the tests had been tried on the base.*

**Tests** ([`muse`](../tests/prototype-m/muse.c)), each with both forms of the library:

- **nth:** the *n*-th allocation that code of the C libraries asks for fails while the library is being opened, for each *n*. Afterwards the library is used if it opened, and unloaded. Bytes that do not come back are counted.
- **reuse** (G4 of the foundation): 25 times loaded, used and unloaded, with memory left behind and a file left open; does anything of a round before show, above all when the base gets the same address? *Wrong case `dirty`:* it is not unloaded.
- **rival:** the unloading task is stopped for 2 seconds inside `Close()`, which is called under `Forbid()`; another process opens the library meanwhile.

*Corrections before the runs:* the first form of *nth* let allocations of the whole system fail, and `emul-handler` crashed; that says nothing about the C library.

## Predictions

| | Base | M.2-b, s2p, s3 |
| --- | --- | --- |
| *nth* | (tried: no crash, 7 and 1 allocations, 5.2 and 4 KB lost) | no crash; it opens or it does not; **some bytes lost at some places**, for the prototype was not written with care for this. A crash is possible: *not sure* |
| *reuse* | fresh in 25 of 25 | fresh in 25 of 25, own numbers and memory right |
| *rival* | nothing to wait for: the file belongs to the program | the unloader waits, *so `Forbid()` is broken*; the rival gets **a second copy** of the library that works, for the first is off the list by then |

## Results

One run for each system and form, *reuse* on s3 three times ([evidence](evidence/s4/s4.txt)).

| | Found |
| --- | --- |
| *nth* | **No crash, no library that opened and did not work**, on any system: 20 to 27 allocations on M, 1 to 7 on the base. **M loses 12 KB for each opening that fails late** (from the 3rd allocation on), the base 0.2 to 4 KB at some places |
| *reuse* | **held:** nothing of the round before in 25 of 25, though the base had the same address in 20 to 24 of them. *dirty* reported |
| *rival* | **held:** the unloader waits, the rival gets a second copy that works, on M.2-b, s2p, s3, both forms |

*The rows of 78 and 16.7 KB in the evidence are no loss:* the test does not free the 100 bytes it was given, and so holds a pool ([S2](s2-holders.md)).

- **s3 crashed in form *each* at first:** it read the base of `fd.library` before that was opened. A fault of the throw-away patch, corrected; *reuse* and *rival* pass since.

## What follows

- **Shown:** no state of an ended library appears in its successor (G4 of the foundation).
- **Not met: an opening that fails gives everything back.** *What is missing:* somebody who takes back what was opened before the failure. 12 KB is the price of an empty pool, so probably a context stays; *the place was not looked for*. The base loses less at the same step, for there the memory belongs to the program. Implementation, not line.
- **Not met: nobody waits under `Forbid()`.** M closes a library's files when it is unloaded, and `Close()` waits. In the case tested nothing went wrong, for `genmodule` takes the library off the list first. *Missing:* the files of a module have to be closed *before* its end is decided, or by somebody who may wait. With several processors `Forbid()` protects even less; not run.
- **Not run:** unloading while a task stands inside `malloc()` itself. The library whose function runs is open and cannot be unloaded; what remains is the semaphore of the C library, for which the unloader waits as in *rival*. *By reading.*
