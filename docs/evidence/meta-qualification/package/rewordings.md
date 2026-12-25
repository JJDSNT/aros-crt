# Do these pairs of sentences mean the same?

For each: **same**, **weaker** (the second demands less), **stronger**, or **different**; what is lost or added, with one situation that shows it; and whether the second needs a notion that it does not name.

| | First | Second |
| --- | --- | --- |
| **W1** | A program starts with the start state of C, whoever ran before it. | When start code calls `main()`, the locale is "C", errno is 0, no exit function is registered, signals have their default, whatever code was executed earlier by the same task. |
| **W2** | What is promised to a run does not depend on whether others have let go. | What C or POSIX promises for a return from `main()` or a call of `exit()` has happened when control returns to whoever called the start code, whatever any library holds. |
| **W3** | A program finds its own state after a program that it ran. | When `RunCommand()` or `system()` returns, every C function gives the caller the results that it would have given without the call. |
| **W4** | Memory that a program does not free comes back at its end. | A block that was not freed is available again after `main()` returned or `exit()` was called. |
| **W5** | A stream belongs to the program, not to the thread that opened it. | A stream can be used from the return of `fopen()` until `fclose()`, a return from `main()` or `exit()`, by any thread, whether or not the thread that called `fopen()` still exists. |
| **W6** | A task that outlives its program does not reach the next program's state. | Code executed by one task does not change what a `main()` observes that was called later in another task and did not start it. |
| **W7** | A library loaded by one program serves a later one. | The effect of a library function on objects passed as arguments does not depend on which other callers used the library before. |
| **W8** | A program that detaches keeps its state until its own end. | State stays usable until `main()` returns, also if the command that started it has already returned to its caller. |
| **W9** | A library's own memory outlives its clients. | A block that a library allocated stays valid until the library frees it or is unloaded. |
| **W10** | For each kind of state it is fixed whether it starts fresh or inherited, and from whom. | For each kind of state it is fixed which value it has when `main()` is called, and of which earlier value it is a copy, if any. |
