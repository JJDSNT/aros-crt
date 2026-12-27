# What is open after the prototypes

**Newest state: [can the definitive implementation begin?](evaluation-before-4c.md), 2026-12-27.** Before it: **[what is still uncertain about M](evaluation-m-uncertainties.md), 2026-12-27.** Before it: [evaluation at the end of 4B](evaluation-4b.md). Before it: [maturity of M.2](prototype-m2-maturity.md). One list, kept up to date, so that nothing is lost between the prototypes and a definitive implementation. Findings outside the lines: [register of findings](../AI_context/findings.md).

## Results better than predicted, cause unknown

*Kept because an unexplained improvement can disappear as it came, or hide a change of the measurement.*

| | Seen | What we think, not shown |
| --- | --- | --- |
| P1 | T09 *d, e*, end of data: fail on the base, pass from R.1 on | the run's end closes the end of the pipe that a kept base held |
| P2 | T20 *r* no longer crashes from M.1 on; 4 of 8 properties pass | libraries no longer give the thread the base of its program |
| P3 | T27 *x one*, status: differs on base and R.1, as expected from M.1 on | the library's `exit()` path uses its own base |
| P4 | `norootreltest`: 20 of 20 runs end with M.1, 14 of 20 on the base | the foreign flush of [ISSUE-0003](../AI_context/issues/ISSUE-0003.md) |
| P5 | T15: no additional bytes, though predicted | the library of the test does not open `posixc` the way we thought |
| P6 | T20 *r0*, stream at exit: undecided, passes from R.1 on | files are closed by the end of the run |

## Of line M

| | Open |
| --- | --- |
| M-1 | `select()` and a library's numbers: [way shown on the prototype](s3-numbers.md), one space of numbers through `fd.library`, old binaries included. Price: `dup2()` to a library's number is refused. *Decision with the owner* |
| M-2 | what clients forget stays while the library stays |
| M-3 | libraries with a base for each client have to be linked again. *Idea, not tried:* `lddemon` sees every opening and could do it for them |
| M-4 | `bz2`, `z1`, `png` linked again: [the mechanism runs in them](real-libraries.md). No real library with state of its own was run |
| M-10 | memory from one client to a later one: [shown with s2](s2-holders.md); its cost is [within the limit M4](memory-within-limits.md) without pools; what that costs elsewhere: [P6](pending-matters.md) |
| M-11 | waiting under `Forbid()` at unloading: [solved on the prototype](unloading-without-waiting.md), without `stdcio`-only libraries; a failed opening loses 12 KB ([S4](s4-end-of-a-library.md)) |
| M-12 | a library's own threads after its client: [shown with w](s5-results.md#whose-is-a-thread-that-a-library-creates), for `pthread_create()`; other tasks open |
| M-13 | cost: `malloc()` in a library 1.43 times the base with [`p`](memory-within-limits.md) (1.76 before); a library in use 35.5 KB (*one*), 29.1 KB (*each*), base 13.1 and 20.5: **limit M6 of 8 KB not met, and set with a wrong measurement** |
| M-5 | `vfork()`, `exec()` and a library's number; memory that `posixc` takes for a library (`opendir()`, `getcwd(NULL)`) belongs to the running program |
| M-6 | C++ libraries whose constructors need a program |
| M-7 | a library that opens a console file while one program runs and uses it from another |
| M-9 | slot numbers used again: M is [affected](slots-and-m.md); its own slot *in a run* is read without a check |
| M-8 | libraries in the kickstart are not loaded by `lddemon` |

## Not accepted as a limit

**QA-107: a program whose thread computes, or waits by a function of `exec` or `dos`, does not end.** Mandatory, not met, no solution known ([L1](task-life-contract.md#part-2-what-aros-cannot-give-today)). *The owner has not accepted it as final.* Ways to look at: a point of cancellation in each waiting function of the C library; the asynchronous kind of cancellation for threads that promise to hold nothing; the program names the thread that holds it. **To be answered by name in 4D.**

## Of the core

| | Open |
| --- | --- |
| C-1 | end by `RemTask()`; plain tasks |
| C-2 | a thread that is created but has not started when `main()` leaves |
| C-3 | `free()` through the base of an ended run reads the header of a block that may be gone |
| C-4 | cost in time (`errno`, start of a program, `malloc()` in a library) and memory for each library |
| C-5 | more than one processor: [design on paper](smp-design.md); **not qualified on any platform**; hosted SMP is [exploratory only](smp-observation.md), a native and mature one is needed, preferably hardware. m68k and others. On m68k `lddemon` initialises libraries in its own process |
| C-6 | T20 *r*: mask, random, handler, exit function of a thread with `relbases.o` |
| C-7 | hooks found by a name in a public list: is this the interface we want in the end? *Answer proposed:* no; [design of part 1](design-part-1.md), approved 2026-12-27, being implemented |

## Independent repairs, not authorized

T05 (blocked thread at the end), T21 *k, r* and T22 (keys; candidate, [tested with `libpthread`](libpthread-in-libraries.md#results-1)), P1 (`pthread_sigmask()`), `exec()` and ignored signals, F05 and F06, C++.

## Of the instruments

`random_state_release` is classed provisionally as dependent on the earlier mechanism ([M.2](prototype-m2.md#random_state_release)). Data races in T05, T06 and T11 have to be repaired before more than one processor is looked at. The pair of compiler and guest cannot be downloaded by others, so nobody else has reproduced the results.
