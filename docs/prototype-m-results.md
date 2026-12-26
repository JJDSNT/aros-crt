# M.1: results of the prototype

2026-12-26. The [design and its predictions](prototype-m.md) were published before the code and are unchanged. **An experiment, not a choice of architecture.** Hosted x86_64, one processor, suite 2.4. M.1 = R.1 with [patches 0001 to 0004](../patches/prototype-m), system `5e07+close1+M.1-d`.

**In short.** A library can have files and memory of its own beside those of the program that calls, without a change of a public function or of the source of programs and libraries. All of T07 passes, which R could not do. Against the base, **39 failures of the suite are gone and no judged verdict is worse.** The prototype has one loss that the suite does not see: a block that a library gave to a program goes when the library is unloaded.

## What was run

| | M.1 | Compared with |
| --- | --- | --- |
| Suite 2.4, final form | 2 runs | stored: base and R.1, 5 runs each |
| Suite 2.4, form before the last correction (`-c`) | 5 runs | the same |
| B1, 131 tests | 1 run; `-c` 3 runs | base, 3 runs |
| `norootreltest` | `-c` 20 runs | base, 20 runs |
| Sample of base and R.1 beside it (S0, I1, T07) | 1 run | as stored: no difference |
| [Own tests](../tests/prototype-m/README.md) | 1 run | base and R.1 |

Between `-c` and the final form only the two verdicts that the correction was for differ. No run is missing. [Verdicts](evidence/prototype-m/m1-final).

## Compared with the predictions

| Test | Predicted | Seen | |
| --- | --- | --- | --- |
| T07 *one*, isolation; *a* continuation | pass | pass | right |
| T07 *one* *b, c*, continuation (reported) | goes on | goes on | right |
| T07 *each*, the same | pass | pass | right |
| T07: number refused to the program | yes | *one* yes | right |
| T27 *m one* | intact | intact | right |
| T27 *m each* | intact | intact | says little, R.1 showed no loss either |
| T29, T08, T17, T13, T03 *b*, T18, T28 | pass | pass | right |
| **T20 *l*** | pass | **fail in `-c`**, pass after a correction | prediction wrong, *this implementation* |
| T15 | more bytes once | no difference | wrong, for the better |
| T16 | 46 KB | 46 KB | right, core |
| T20 *r* (not named: no change) | crash | no crash; 4 of 8 properties pass, 4 fail | wrong, for the better; reason not looked at |
| T27 *x one* (not named) | differs | as expected | wrong, for the better; reason not looked at |
| B1 | the same | **`random_state_release` fails** | below |

**The feared silence of stock libraries (risk 2) was not seen:** a library that was loaded by one program prints for the program that calls it. The reason is that the number of its stream is looked up in the running program's table. Tried with a library of our own; no test of B1 shows it either.

## Two findings of the long run

**T20 *l*: a thread that calls through a library.** The library's base was taken for the thread's program, so its number led nowhere. Corrected in patch 0004: such a call means the program of the thread. *Seen neither by the short runs nor by the own tests.*

**B1 `random_state_release` fails, and we do not count it as a violation, but it is the owner's to judge.** The test compares pointers: the `stdc` and `stdcio` bindings that a library sees while it is loaded have to be *others* after the program has ended, for today they are the program's. In M they are the library's from the start and never change. What the test protects is seen to hold in the same run: both programs end with 0, and the library is unloaded after the program's memory was used again. *Class: the test asserts a mechanism.* The test was not changed.

## Whose fault is what

| Seen | Belongs to |
| --- | --- |
| a block given by a library is lost when the library is unloaded; base and R.1 keep it ([`outlive`](evidence/prototype-m/m1-final/core-tests.txt)) | **this implementation**, by a simplification stated in the design: memory belongs to the module. The line itself says *module and run together, until neither is left*. **It is a loss of legitimate behaviour, so M.1 as it stands does not meet the guarantees** |
| 46 KB after `Exit()` | core |
| T20 *r*; T05; T21 *k, r*; T22; P1 | not of this line |
| `select()` with a library's number | M with high numbers, by definition. No test |

## Better than expected

- **Loading and unloading a library 20 times loses nothing**; the base loses about 19 KB, R.1 about 11 KB.
- **`norootreltest` ended in 20 of 20 runs**, on the base in 14 of 20. By chance alone that would be rare (about 1 in 50), but the cause was not shown, so it is an observation and not a result.
- Libraries with one base for all need *not* be linked again; the bracket is in `lddemon`. Only those with a base for each client do.

## What this does not show

- Stock libraries with a base for each client (`z1`, `png`, `jfif`) ran unchanged, so they behaved as in R.1.
- Cost in time, and in memory for each loaded library: not measured.
- `vfork()` and `exec()` with a library's number, consoles opened by a library, C++ libraries with constructors that need a program: not tried.
- More than one processor, m68k: not looked at. *On m68k `lddemon` initialises libraries in its own process, so what "the first client" is there differs today already.*
- The suite does not see the block that outlives its library, nor `select()`.

## Side by side

| | Base | R.1 | M.1 |
| --- | --- | --- | --- |
| judged verdicts against the base | | 29 better, 6 worse | **39 better, 0 worse** |
| library's own file (T07) | in part | no | **yes** |
| library's own memory (T27 *m one*) | intact | lost | **intact** |
| block outlives its library | yes | yes | **no** (implementation) |
| `Exit()` | 12.7 KB | 46 KB | 46 KB |
| linked again | | nothing | libraries with a base for each client |
| parts of the system touched beyond the C libraries | | genmodule, `dos` | and `lddemon` |

## Suggested next steps

1. **M.2:** memory held by library *and* run, as the line defines it; first a test for it in the suite (T30), tried on M.1, which has the fault.
2. **The 46 KB of the core**, for they are the only measured value that is worse than today.
3. Then the questions that decide whether M can become a proposal: `select()`, cost, stock libraries linked again, m68k.
