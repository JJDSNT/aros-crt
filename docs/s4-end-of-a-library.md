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
