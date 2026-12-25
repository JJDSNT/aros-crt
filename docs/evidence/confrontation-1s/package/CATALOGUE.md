# Catalogue, the entries used here

### QA-002

**A program after one whose library stayed loaded has the default umask and its own user ids**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, permissions |
| Origin | R1; heir umask; OpenAL F2 (experiment) |
| Need | Permissions do not depend on who ran before |
| Conditions | 1, 3, 6 |
| Situation | Program A sets umask 077, changes its ids, uses a library that stays loaded, and ends. Program B runs in the same process |
| Expected | B does not have A's umask or ids. (Today a program starts with 022.) |
| Basis | `grounded`, medium, N,C: POSIX: inherited from the parent process, and A is not B's parent |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:heir umask; r1:sequence |

### QA-003

**A program after one whose library stayed loaded has the start state that C prescribes**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, start |
| Origin | promises 2.1; R1 (source read) |
| Need | A defined beginning |
| Conditions | 3, 6 |
| Situation | A sets locale, signal handlers, exit functions, errno and a strtok() position, uses a library that stays loaded, and ends. B runs in the same process |
| Expected | B: locale "C", default or ignored signals, errno 0, none of A's exit functions run |
| Basis | `grounded`, strong, N: C: program startup |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `part`: stdc:locale_native (fresh program only) |

### QA-005

**File locks end with the program, also if a library stayed**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, locks |
| Origin | promises 2.1, prediction (source read) |
| Need | What acts outside ends with the program |
| Conditions | 3 |
| Situation | A locks a file with flock(), uses a library that stays, ends |
| Expected | Another program gets the lock at once |
| Basis | `grounded`, strong, D: autodoc of flock() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `part`: posixc:flock_description (without a retained base) |

### QA-006

**Files are closed and data written when the program ends, also if a library stayed**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, streams |
| Origin | promises 2.1 (source read) |
| Need | What acts outside ends with the program |
| Conditions | 3 |
| Situation | A writes with stdio, does not close the file, uses a library that stays, ends |
| Expected | The file is complete, and can be deleted or renamed |
| Basis | `grounded`, strong, N,D: C: exit() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-007

**Memory not freed by a program comes back**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, memory, cost |
| Origin | R0 growth-*, leak-*; R1 pool (experiment) |
| Need | Many commands do not fill the memory |
| Conditions | 1, 3 |
| Situation | Many programs in one process, each leaves memory unfreed; the first uses a library that stays |
| Expected | After a warm-up, memory in use does not grow with the number of programs |
| Basis | `grounded`, strong, D: autodoc of malloc() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-13 |
| Coverage | `probe`: r0:growth-*; r1:pool |

### QA-008

**A program after one that left through Exit()**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, abnormal |
| Origin | R1 exitonly, exit (experiment) |
| Need | One program's way out does not harm the next |
| Conditions | 3 |
| Situation | A sets umask and locale, allocates, leaves by dos.library Exit(). B runs in the same process |
| Expected | B has a clean start state. A's own losses are allowed |
| Basis | `grounded`, strong, N,D: C for B; autodoc of Exit() for A |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-15 |
| Coverage | `probe`: r1:exitonly; r1:exit |

### QA-010

**A program finds its own state after a program that it ran**

| | |
| --- | --- |
| Role, tags | `fault`; run, nested |
| Origin | R0 parent-binding; R1 nested (experiment) |
| Need | A caller goes on undisturbed |
| Conditions | 2, 3 |
| Situation | A runs B through RunCommand() or a Shell in its own process; B uses a library that stays |
| Expected | A's umask, locale, streams, errno address, handlers and exit functions are as before |
| Basis | `grounded`, medium, N,C: C, POSIX: system(); purpose of the mechanism of 2012 |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:parent-binding; r1:nested |

### QA-012

**Unloading does not touch files opened by others**

| | |
| --- | --- |
| Role, tags | `fault`; library, expunge, streams |
| Origin | heir flush (experiment) |
| Need | Nobody's cleanup is another's fault |
| Conditions | 4, 5 |
| Situation | A writes to its redirected output and ends. Another program opens a file and leaves data in the buffer. A's library is unloaded |
| Expected | After A's output is closed, nothing is done through its handle; the other program's file and buffer are untouched |
| Basis | `grounded`, medium, C: corrections of upstream; use after Close() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:heir flush |

### QA-019

**exec() hands on what POSIX names**

| | |
| --- | --- |
| Role, tags | `keep`; exec, inherit |
| Origin | cases 7d724426ab, 397b5dde5f, 82a2f0a406, d649ad4cd3 (upstream's correction or a text) |
| Need | Programs that start programs |
| Conditions | 6 |
| Situation | A process sets ids, umask, directory, variables, closed and open descriptors, then exec() |
| Expected | The new program finds them as set |
| Basis | `grounded`, strong, N: POSIX: exec |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:exec_credentials; posixc:exec_closed_stdin; posixc:exec_empty; posixc:execl2 |

### QA-020

**exec() does not hand on the rest**

| | |
| --- | --- |
| Role, tags | `keep`; exec, start |
| Origin | state 14, 16 (upstream's correction or a text) |
| Need | A clean program image |
| Conditions | 6 |
| Situation | Before exec(): caught signals, exit functions, unwritten stdio data, memory |
| Expected | Handlers are default; the old exit functions do not run |
| Basis | `grounded`, strong, N: POSIX: exec |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-021

**Parent and child after vfork() share files as copies**

| | |
| --- | --- |
| Role, tags | `keep`; vfork, descriptors |
| Origin | promises 2.2; case 75ad41e574 (upstream's correction or a text) |
| Need | Shells, build tools, pipes |
| Conditions | 1, 6 |
| Situation | The child closes and duplicates descriptors, then exec() or _exit(); the parent goes on |
| Expected | The parent's descriptors are unchanged; the pipe between them works and ends |
| Basis | `grounded`, strong, D: autodoc of vfork() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:vfork_execl; posixc:vfork_context; posixc:pipe |

### QA-022

**A vfork() child that only calls _exit()**

| | |
| --- | --- |
| Role, tags | `keep`; vfork, end |
| Origin | heir vfork; #2337 (experiment) |
| Need | Shells, build tools, pipes |
| Conditions | 1, 4 |
| Situation | vfork(), then _exit(7) in the child |
| Expected | The parent reads 7 and goes on |
| Basis | `grounded`, strong, D,N: autodoc of vfork(); POSIX.1-2001 |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: posixc:vfork; r0:heir vfork |

### QA-027

**Memory passes between threads in both directions**

| | |
| --- | --- |
| Role, tags | `keep`; worker, memory |
| Origin | #1809; case 5e23fd2970 (upstream's correction or a text) |
| Need | Threaded programs |
| Conditions | 1, 3 |
| Situation | A worker allocates and ends; the program uses, resizes and frees the block; and the reverse |
| Expected | Contents are intact, nothing is lost |
| Basis | `grounded`, strong, N,C: POSIX: pthread_exit(); comment in malloc.c |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: posixc:mempool |

### QA-028

**A stream opened by a worker survives the worker**

| | |
| --- | --- |
| Role, tags | `fault`; worker, streams |
| Origin | found while writing this catalogue (source read) |
| Need | Streams belong to the program |
| Conditions | 1, 3 |
| Situation | A worker calls fopen(), hands the FILE over and ends. The program writes and closes it. Linked in the ordinary way (one C library base for the program) and with relbases.o (one for each thread) |
| Expected | Data is complete, no memory is damaged. fflush(NULL) and exit() include the stream |
| Basis | `grounded`, medium, N: POSIX: pthread_exit() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-036

**A program ends while its threads wait**

| | |
| --- | --- |
| Role, tags | `keep`; worker, end |
| Origin | cases c31d3294fb, 4d9c50bf86 (upstream's correction or a text) |
| Need | Programs return to the Shell |
| Conditions | 3, 5 |
| Situation | Threads wait on a condition, a mutex, a pipe; main() returns |
| Expected | The program ends in bounded time; nothing outside the program stays locked |
| Basis | `grounded`, strong, N: POSIX: return from main() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: misc:pthreadcondexit |

### QA-043

**A library uses the descriptor of its caller**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, descriptors |
| Origin | zlib gzdopen(); survey 1.2 (source read) |
| Need | z1, usergroup |
| Conditions | 2 |
| Situation | A program passes a descriptor to a library that works on it, then goes on using it; also from a pthread of the program |
| Expected | One file position, in order, for both |
| Basis | `grounded`, medium, I: interfaces of the ported libraries |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-045

**The caller reads errno after a library call**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, errno |
| Origin | promises 2.2; vc4, AmiSSL (upstream's correction or a text) |
| Need | Error reporting |
| Conditions | 2 |
| Situation | A library function fails in a C function |
| Expected | errno in the caller has the value |
| Basis | `grounded`, strong, N,C: POSIX; comment in __stdc_threaderrno.c |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-061

**A library that needs no state prolongs nobody's**

| | |
| --- | --- |
| Role, tags | `fault`; library, cost |
| Origin | survey 1.1 (28 of 49 modules) (source read) |
| Need | strlen() costs no program its memory |
| Conditions | 1, 3 |
| Situation | A uses much memory and a library that calls only string functions, and ends |
| Expected | A's memory is available again while the library stays |
| Basis | `grounded`, strong, D: autodoc of malloc() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:growth-freetype2 |

### QA-069

**A program detaches from the Shell**

| | |
| --- | --- |
| Role, tags | `keep`; handover, run |
| Origin | detach.c; GfxControl (source read) |
| Need | Background applications |
| Conditions | 1, 3 |
| Situation | A program built with detach returns to the Shell at once and goes on; the Shell runs others, then ends |
| Expected | The program works to its end; the others are not disturbed; its state ends with it |
| Basis | `grounded`, strong, D: documented startup option |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-081

**Descriptors under simultaneous use**

| | |
| --- | --- |
| Role, tags | `fault`; concurrency, descriptors |
| Origin | cases 2019d01939, dadc348f46, 321b7aae11; #2016 (upstream's correction or a text) |
| Need | Threaded programs |
| Conditions | 5 |
| Situation | Threads open, duplicate and close files, pipes and sockets at once, also with vfork() |
| Expected | No number is given twice; no data goes to a foreign file |
| Basis | `grounded`, medium, N,D: POSIX |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `test`: posixc:fd_concurrent; posixc:fd_reservation; repro:fdtrace |

### QA-082

**Memory functions under simultaneous use**

| | |
| --- | --- |
| Role, tags | `keep`; concurrency, memory |
| Origin | #1809 (source read) |
| Need | Threaded programs |
| Conditions | 5 |
| Situation | Threads and libraries allocate and free at once |
| Expected | No damage |
| Basis | `grounded`, strong, N: POSIX: thread safety |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:mempool; smp:smppthreads |
