# Pairs

Judged from the source; nothing was built or run.

## Pair 1 (A family; left: stdc 0.50, right: stdc 0.49)

1. **What changed.** On the right every stdc base has a memory pool of its own. On the left the pool belongs to a counted context (`__stdc_memctx`) that is found through a task slot plus `pr_ReturnAddr`: all stdc bases of one program (its own, stdcio's, posixc's, those of libraries it opens) use one pool. Pthread workers and the `vfork()` child are told to use their creator's pool (`__stdc_inherit_mempool`), an exec'd program gets a new one. The left also closes the stdc and stdcio bases that posixc opens for itself (`own_stdcbase`, `own_stdciobase`); the right never does. State: allocated memory. Conditions 1 and 2, principle 2; for the closing, principle 3.
2. **Which side is better, per property.**
   - Memory allocated through one base and freed through another of the same program (worker, stdcio, library): **left**. On the right the block goes to the wrong pool.
   - Memory a worker allocated and handed over: **left**. On the right it goes with the worker's base.
   - Bases left open: **left**. On the right each posixc base leaves a stdc and a stdcio base open, with pool, for every program and worker.
   - Return of unfreed memory at the program's end: **right in its design**. On the left the common pool lives until the last base of the context closes, so a library that keeps one keeps all memory of the program (condition 3). On the right the program's own pool goes with the program's own base. In practice the right loses part of this through its unclosed bases.
   - Harm of the left: if a context found through the slot still has the same return address, a later run could join it. The slot is restored after `RunCommand()`, so I see no ordinary way to this.
3. **Nature and reach.** The memory of the program; for the second part, the library bases. Those who profit: threaded programs whose workers call through their own bases, programs with libraries that hand over memory and have a base per opener or task, `vfork()` children, long-running systems (leak). No profit: libraries with one base for all (they stay on the loader's pool), processes that open posixc without the pthread hook, programs that only use their own base.
4. **What remains in the better side.** The program is recognised by task and return address, not by a run of its own; a library's own memory is taken from its client's pool and goes with it; the pool's end depends on others letting go; all opens go through one system-wide semaphore; without a slot each base silently falls back to its own pool.
5. **Certainty.** S for the sharing, the wrong pool and the unclosed bases. P for the damage from a wrong pool (depends on Exec's pool code and use) and for the rate of the leak in real programs.

## Pair 2 (A family; left: posixc 0.56, right: posixc 0.53)

1. **What changed.** Many separate changes; those that touch the contract:
   - `__vfork.c`: on the left the child process also waits after `_exit()` until the parent has stopped pretending, before it closes its bases; the child's id is read before it is signalled. State: the child's bases, used by the parent. Condition 4, principle 4.
   - `close.c`: on the left a borrowed handle opened for writing is flushed when its last descriptor closes. State: unwritten output. Principle 5.
   - `__fdesc.c/.h`: a descriptor number held system-wide by another subsystem no longer prevents its use here (`fdlocal`). State: descriptors. Conditions 1 and 2.
   - `close.c`, `closedir.c`: the table entry is taken out before the descriptor is freed (condition 4).
   - `__open()`: mode and umask are applied to new files; `0666` instead of decimal `644`. State: umask.
   - `__exec.c`: `envp` is loaded also when it is the program's own `environ` (condition 6, exec).
   - `wait()`/`waitpid()` without children fail with ECHILD instead of waiting for ever.
   - `nixmain`: the command line is taken out of the input buffer (initial content of stdin).
   - No ownership change: `select()`/`pselect()` do something, `fchmod()` on directories, `fchmodat()`, `utimes()` on open files, `fflush()` on input, `tm_zone`, `st_uid`.
2. **Which side is better.** The **left** for every property above. Where the left can do more harm:
   - A process now may use a number that another subsystem owns system-wide: functions that only know the number (sockets) may mean something else.
   - `st_uid` of an object without owner is given as the caller's: friendly for programs, but a value that depends on who asks.
   - A program started through `nixmain` that calls `ReadArgs()` itself no longer finds its arguments in the input.
   - `select()` on the left can wait on only one interactive stream, and calls descriptors of other subsystems ready; the right returns 0 at once, whatever is asked.
   - A child process now depends on the parent's signal: if the parent task is removed in between, it waits for ever.
3. **Nature and reach.** `vfork()`: programs whose child leaves without exec (failed exec in shells, build tools). Flush: programs whose output continues that of the caller, scripts. Descriptor numbers: shells with `exec 5>file` beside network programs. umask/mode: every program that creates files. exec: programs that write to `environ` directly. Programs with only stdc/stdcio get none of it.
4. **What remains.** The parent still works on another process's bases by agreement. The flush happens only if the base ends; a library that keeps the program's posixc base prevents it. Terminal mode is not given back. The umask is not applied if it would remove owner write, and there is a moment with default permissions. Descriptors of a program are still tied to a base per task.
5. **Certainty.** S for the changed paths. P that the parent really meets freed bases on the right (order of two processes, memory reuse) and that lost output or a blocked number occurs in ordinary use. Behaviour of handlers and bsdsocket cannot be told.

## Pair 3 (B family; left: crt 5.3, right: crt 5.4)

1. **What changed.** When descriptors pass over exec(). Left: every crt.library base that is opened in the exec'd process before the program's start code (thus also those of libraries) copies the descriptors. Right: a new base always starts with the three standard files; the copy is made once, by the program's start code, for the program's base. State: descriptors. Conditions 1, 3 and 6, principles 1, 2 and 5.
2. **Which side is better, per property.**
   - End of data on a pipe: **right**. On the left a library's base holds copies until it closes, so a program that closes its end does not end the stream: a reader waits.
   - One responsible for each descriptor: **right**; the program gets them, not everybody.
   - Closed standard descriptors: **left**. There the copy replaces the standard files, so 0-2 that were closed stay closed (though marking descriptor 0 is done without a check in both). On the right they were already opened from `Input()`/`Output()` and stay open.
   - Files opened by constructors: **left**. On the right the later copy closes and replaces descriptors with the same number (only a warning).
   - Programs without the crtprog start code: **left**; on the right they inherit nothing.
   - FILE flags of stdin/stdout/stderr: **left** made them after the copy; on the right they come from the standard files, whatever is then put under the number.
3. **Nature and reach.** The descriptors of the program, given by the one that calls exec. Profit: pipelines with programs whose libraries use the C library (compilers with compression libraries). No profit: programs without such libraries; worse off: C++ programs with files in static objects, programs that rely on closed standard descriptors, programs that link no start code.
4. **What remains.** Inheritance depends on which functions a program happens to link; it comes after constructors; umask and ids are not handed on; counts of shared files are changed without protection while two processes use them; the process that called exec still holds its own copies until the program ends.
5. **Certainty.** S for who copies what and when, and for the closed 0-2. P for the hanging pipe (which libraries are open, behaviour of the pipe handler). The author's example (cc1, zstd) could not be checked.
