# Facts about the present system

Observed by reading the sources, or by experiment where it says so. No proposal. `src/model-A` and `src/model-B` are two existing implementations; look there if you want to check.

## Calls
- A C function receives its arguments, a library base in a register, and runs on a task. The return address shows which code calls. **Nothing shows for whom** a module calls: a library that allocates a string for its client and a table for itself makes twice the same call.
- A program and a library that it uses have different bases for one part of the C library (`stdc`) and the same base for another (`posixc`, model A). In model B every opener has its own.
- Some libraries have one base for all their clients, others one for each client or task. For existing binaries this is fixed until they are linked again. About half of the examined modules are of the first kind.
- A block of `malloc()` has a small header with its size. `free()` uses the pool of the base through which it is called.
- A descriptor is a number, looked up in the table of the base through which the call comes (or of the base that created it). A stream of `posixc` holds such a number. In model A a registry of numbers for the whole system exists besides (`workbench/libs/fd`).
- Existing programs write into the first fields of their base and keep pointers into it.
- While a library function runs it may call back into its client.

## Beginnings and ends
| Event | Noticed by | Misses |
| --- | --- | --- |
| library opened, closed | the library | `Exit()`; does not say whether a program or a library opens |
| announcement of the C start code, before `main()` | the C library | comes after libraries were opened and constructors ran |
| announcement after `main()` or `exit()` | the C library | `Exit()`; comes before destructors |
| `RunCommand()` begins and returns | dos.library | programs in a process of their own; knows nothing about C |
| a DOS process ends | dos.library | a process may run many programs |
| a task is added or removed | the system | a task is not a program |
| a library is unloaded | the library; in the process of whoever needs memory | - |

- `RunCommand()` runs a program in the calling process; that process may be running another program at the time.
- A program can go on in another process after its command returned; some do so without any sign. Drivers of AROS are installed by a program that ends, and keep C memory and streams.
- `RemTask()` ends a task without running any of its code.

## State
Memory, streams, descriptors and what is behind them; umask, user ids, global locale, signal handlers, random sequence, exit functions; errno, a thread's locale and signal mask; current directory and variables (kept by the DOS process); file locks; output that is not yet written (kept in the handle).

## Users
Programs; their threads made by `pthread_create()` and plain processes and tasks; libraries that act for a caller, for themselves, or both in one call; groups of modules loaded by different programs that exchange memory; drivers; handlers without a command; a library that hosts a program.
