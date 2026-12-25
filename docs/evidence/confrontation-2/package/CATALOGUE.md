# Catalogue, the entries used here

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

### QA-014

**A task that outlives its command does not reach the next command's state**

| | |
| --- | --- |
| Role, tags | `fault`; run, task |
| Origin | basis 1.3; ISSUE-0008 (source read) |
| Need | Tasks belong to the run that started them |
| Conditions | 1, 4 |
| Situation | A starts a process, ends without waiting; B runs. The process goes on calling C functions |
| Expected | B's state is unchanged. What the process itself may still do is open |
| Basis | `open`: condition 4 for B; no text for the process |
| Class | `unresolved` |
| Present system | `predicted` |
| Open | AQ-10, AQ-12 |
| Coverage | `probe`: slots:closed |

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

### QA-044

**Memory passes between a program and a library**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, memory |
| Origin | promises 2.2; #1809 (upstream's correction or a text) |
| Need | asprintf() style interfaces |
| Conditions | 1, 2 |
| Situation | The library allocates, the client frees; and the reverse, also from a worker |
| Expected | No damage, nothing lost This holds for a library that this program opens |
| Basis | `assumption`, weak, C: comment in malloc.c |
| Class | `preserve` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:mempool (bases of one program) |

### QA-048

**A message that a library writes to stderr**

| | |
| --- | --- |
| Role, tags | `decide`; library, client, streams |
| Origin | principles 1; Mesa log; Nouveau (source read) |
| Need | Diagnostics must reach somebody |
| Conditions | 2 |
| Situation | The library reports an error, during a call and from a thread of its own |
| Expected | During a call for a client: that client's stderr. Otherwise open. Never a closed handle |
| Basis | `open`: condition 4 for the last sentence |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-08 |
| Coverage | `none` |

### QA-050

**A task that a library starts on behalf of a client**

| | |
| --- | --- |
| Role, tags | `fault`; library, client, task |
| Origin | workarounds 2.1 (FreeType, Regina, SDL) (source read) |
| Need | Libraries that work in the background |
| Conditions | 1, 2 |
| Situation | The library starts a task that reads the client's file and allocates memory for it |
| Expected | It works without passing private bases, and errors are not mixed |
| Basis | `assumption`, weak, V: condition 2 |
| Class | `proposed` |
| Present system | `predicted` |
| Open | AQ-12 |
| Coverage | `none` |

### QA-053

**A library's own memory outlives its clients**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, memory |
| Origin | consumers; survey 1.2 (source read) |
| Need | Caches, tables, open devices |
| Conditions | 1 |
| Situation | The library allocates for itself while called by A; A ends; B uses the data |
| Expected | Intact |
| Basis | `assumption`, weak, V: condition 1; the autodoc of malloc() speaks against it |
| Class | `proposed` |
| Present system | `unknown` |
| Open | AQ-07 |
| Coverage | `none` |

### QA-054

**A library's own files and streams outlive its clients**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, streams |
| Origin | Mesa log; workarounds 2.2 (source read) |
| Need | Logs, open data files |
| Conditions | 1, 4 |
| Situation | The library opens a file for itself while called by A; A ends; it goes on writing |
| Expected | The need is real; the expected result depends on AQ-07 and AQ-08 |
| Basis | `open`, weak, V: only condition 1 |
| Class | `unresolved` |
| Present system | `predicted` |
| Open | AQ-07, AQ-08 |
| Coverage | `none` |

### QA-055

**What a library creates for itself does not depend on who loaded it**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, permissions |
| Origin | OpenAL F2; #1699 (experiment) |
| Need | Predictable libraries |
| Conditions | 1, 6 |
| Situation | Loaded once by a program with umask 077 in another directory, once by a plain one; it creates a file |
| Expected | The same result in both cases |
| Basis | `assumption`, weak, V: condition 6. Which values it starts from is open |
| Class | `proposed` |
| Present system | `failed` |
| Open | AQ-08 |
| Coverage | `probe`: openal findings F2 (observed in the port) |

### QA-056

**A library's own threads go on after its clients**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, task |
| Origin | Mesa; OpenAL; Inference (source read) |
| Need | Worker pools |
| Conditions | 1, 4 |
| Situation | The library starts threads while called by A; A ends; B uses them |
| Expected | They work, and end before the library is unloaded |
| Basis | `assumption`, weak, V: conditions 1, 4 |
| Class | `proposed` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none`: keys:mix |

### QA-057

**Exit functions that a library registers for itself**

| | |
| --- | --- |
| Role, tags | `decide`; library, own, end |
| Origin | workarounds 2.4 (Mesa, EGL, Regina, OpenAL) (experiment) |
| Need | A library must be able to clean up |
| Conditions | 1, 5 |
| Situation | The library calls atexit(); several clients come and go; it is unloaded |
| Expected | Open. A function must not be called after its code is gone |
| Basis | `open`, weak, V,N: the autodoc of atexit() names the end of the process |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-04 |
| Coverage | `probe`: openal:client state |

### QA-068

**A driver stays after the program that started it**

| | |
| --- | --- |
| Role, tags | `keep`; handover, driver |
| Origin | IntelGMA; SDL and Cocoa display drivers (source read) |
| Need | Display drivers |
| Conditions | 1, 3 |
| Situation | A program installs a driver that uses C memory and streams, keeps its code loaded, and ends. Other programs run and use the driver |
| Expected | Later programs have a clean start state. A driver that is part of AROS goes on working. Whether any program may rely on this: open |
| Basis | `assumption`, weak, V,B: C for the later programs; for the driver, present use |
| Class | `preserve` |
| Present system | `unknown` |
| Open | AQ-06 |
| Coverage | `none` |

### QA-070

**A program goes on in its own process without telling anybody**

| | |
| --- | --- |
| Role, tags | `decide`; handover, run |
| Origin | FileX; principles 2 (source read) |
| Need | Old applications |
| Conditions | 1 |
| Situation | main() starts a process with the program's own code, takes the code from the Shell and returns |
| Expected | Today it works if the C functions are linked statically |
| Basis | `open`: nothing can be observed |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-10 |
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
