# The core's own tests of prototype R.1

They test the *core* of the [prototype](../../docs/prototype-r.md), before and beside the suite, so that a fault of the core is not taken for one of the line. They look at internal notices, so they say nothing about other solutions and are **not** part of the qualification suite.

`SDK=… PAIR=… ./run.sh NEW_OUT SYSTEM…` with systems from `../qualification/make-base.sh`; about 20 s. `core.c` prints facts (numbers are hexadecimal); this is what they should be:

| Line | Expected | Seen to fail |
| --- | --- | --- |
| `return`, `exit()`, `Exit()` | 100 starts (`64`), 100 ends, order wrong 0, unknown 0 | no |
| their `lost` | 0 bytes for each program | `Exit()`: all steps, see the design document |
| `nested` | 6 starts, 6 ends, order wrong 0, deepest 6 | no |
| `joined` | memory whole 1, malloc works 1, after three threads have come and gone | step c6b: 0, 0 |
| `process` | end told 1 | step c2b: 0 |
| `thread` | the thread writes to its program's file and finds its memory whole after `main()` has left with `Exit()`; the file is open until then and closed afterwards | step c2b: never closed |

*Seen to fail* matters: a line that has never failed has not shown that it can notice a fault. Not covered: `RemTask()`, a thread that has not started when `main()` leaves, a block freed by another run (T13 does that), more than one processor.
