# What the binary interface allows

Date: 2026-12-25, at the project owner's request. By reading only: upstream source `5e0716c030`, and the symbol tables of two existing images. Questions, classes and predictions were [fixed beforehand](evidence/binary-interface/protocol.md). **No mechanism is proposed or preferred.**

## Result

1. **A call can show which module makes it, but never for whom.** The first holds for some calls, the second for none. So AQ-07 and AQ-08 cannot be answered by looking harder at a call. They need a rule for the ordinary case.
2. **Existing programs write into the base that they receive**, and keep pointers into it. Whatever stands behind it, that object has to belong to one run.
3. **Most of what we took for part of the interface is not.** Private state, the place where the current base is kept, and the moment at which state is created can change without linking anything again. Upstream has already done so.
4. **Every existing program announces its start and its normal end.** Both announcements come at the wrong time for some purposes, and the end is missing after `Exit()`.
5. **G-feasible is closed as a question of principle.** None of the families that we know is excluded by the interface. Each meets different limits.

## 1. What is inside an existing program

Counted in the images of the two [central pairs](evidence/binary-interface/counts.txt), without tests and without the C libraries themselves ([script](evidence/binary-interface/read_binaries.py)). Older than the source that we read, which is the point: this is what a change would meet.

| Contained in the binary | hosted x86_64 | amiga-m68k |
| --- | --- | --- |
| programs that use the C libraries | 187 | 218 |
| ... with the calls that announce start and normal end | 187 | 218 |
| ... that use `posixc.library` | 121 | 121 |
| ... of these, seen to contain code that **writes** two pointers into the posixc base at their start | names not kept | 120 |
| ... with pointers **into** the stdc base, for `<ctype.h>` | 25 | 25 |
| ... that read `stdin`, `stdout` or `stderr` from a base | 37 | 37 |
| modules (libraries, drivers, classes) that use them | 52 | 49 |
| ... in the ordinary way, with **one base for all their clients** | 27 | 22 |
| ... in the relative way, with a base for each of their own bases | 25 | 27 |

The writing was checked in the machine code of one program: it loads the posixc base and stores its own stdc and stdio bases at offsets 34 and 38 (m68k). In the pair for x86_64 the source is the same, but the symbol is not kept.

**What this means.** The base is not only a table of functions with something private behind it. For an existing program its first fields are shared memory. Two programs that were given the same posixc base would overwrite each other's pointers, even if every function of the library were free of state.

## 2. What a call brings with it

| Arrives at the function | Says | Does not say |
| --- | --- | --- |
| arguments | what is passed: a `FILE`, a descriptor, a block | anything about state that is not passed |
| **base**, in a fixed register for each processor | through which opening the call was made | why |
| **task** | which thread | which program, unless something connects the two |
| return address | which code calls, if the module is looked up | for whom that code works |
| for `OpenLibrary()`: name and version, task | that somebody opens | whether it is a program's start or a library |

### 2.1 Which module calls?

| Case | Base that arrives | Distinguishable |
| --- | --- | --- |
| program calls stdc; a library calls stdc | two different bases, because each opener gets its own | **yes** |
| library linked in the ordinary way, two clients | the same base for both clients | module yes, client **no** |
| library linked in the relative way with a base for each client | different bases | **both** |
| program and library call **posixc** in the same run | **the same base**, by design | **no** |
| code of a link library inside the program | the program's base | no, and it is the program |
| worker of a program linked in the ordinary way | the program's base; the task differs | thread by the task |

### 2.2 For whom?

A library calls `malloc()` twice: once for a string that it returns and that its client frees, once for a table that it keeps. Module, base, task and argument are the same. **So the purpose cannot be seen**, not in some cases but in all: nothing in the C language or in the interface carries it. The same holds for `fprintf(stderr)` and `getenv()`.

By the outcomes fixed beforehand, the answer is *in some cases* for the module and *not at all* for the purpose. We had asked one question where there are two.

**Consequences for the two questions, without answering them:**

- A rule for the ordinary case is unavoidable, and any rule will be wrong for some calls. The text on `malloc()` is such a rule ("the application").
- For stdc a rule *by module* is possible within the interface: a library's memory is the library's. It would meet the needs of QA-053, and contradict the text. It would also have to leave QA-044 intact: blocks pass between a program and a library in both directions.
- For posixc, a rule by module would first need two bases where there is one today, and this one base is what makes QA-043 and QA-049 work.
- Where the rule is wrong, only a deliberate statement by the caller helps. The interface has room for new functions. Existing modules will not call them.

## 3. Who notices a beginning and an end?

| Event | Where the code is | Normal end | `Exit()` | Nested program | Process of its own | `RemTask()` | Limit |
| --- | --- | --- | --- | --- | --- | --- | --- |
| library is opened and closed | program | yes | **no close** | yes | yes | no | does not say whether a program or a library opens |
| `__stdc_program_startup()` | program | yes | yes | yes | yes | yes | comes **after** libraries were opened and constructors ran |
| `__stdc_program_end()` | program | yes | **no** | yes | yes | no | comes **before** destructors, exit code and closing |
| entry and return of `RunCommand()` | dos.library | yes | **yes** | yes | **no** | no | knows nothing about C |
| end of a DOS process | dos.library | yes | yes | no | yes | no | a process may run many programs |
| a task is added or removed | task.resource, `AddTaskNotifyHook()` | yes | yes | no | yes | yes | a task is not a program; the hook runs for every task of the system |

1. **No single event covers all ends.** Events in the program's binary miss `Exit()`. Events outside it do not know about C.
2. **The two announcements enclose `main()`, not the run.** Between opening and announcement, constructors already allocate memory. Between the end's announcement and closing, destructors may still write to streams. State that disappeared at the announcement would break them.
3. **A correction in the program's part does not reach programs that exist.** A correction in the libraries, dos.library or task.resource does.
4. **After `Exit()` somebody does notice.** Whether AROS wants to act there is still AQ-15. That it cannot is not true.

## 4. Kinds of restriction

By the classes fixed beforehand. "If changed" names what would follow, not a recommendation.

### 4.1 Fundamental

| Restriction | If one tries to go around it |
| --- | --- |
| A C call carries no purpose (section 2.2) | a rule and an additional explicit act |
| A program can end without running any of its own code (`RemTask()`, crash) | cleanup from outside, or a remainder |
| Code may not be unloaded while a pointer to it will still be used | exit functions and destructors have to run or be dropped before |
| All threads of a program that is linked in the ordinary way read one pointer to the base | what belongs to a thread has to be found through the task |

### 4.2 Public commitments

| Commitment | Source | If changed |
| --- | --- | --- |
| vector numbers | function lists of the modules; new functions go to the end | every existing program calls something else |
| the first fields of the three bases | headers: "Take care of backwards compatibility when changing something in this file" | see section 1. Upstream keeps fields up to date for older code (`__lc_sync_base()`) |
| `OpenLibrary()` passes name and version | Exec | affects every library, not only C |
| `Exit()` skips the ordinary end | its autodoc | the text would have to change; no program needs it to *leave* something behind, as far as we know |

### 4.3 Needs of compatibility

> **Since 2026-12-28 these are facts to be known, no limits to our design:** native binaries may have to be linked again. What remains is that a mixture must be refused, and not corrupt silently ([decision](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only), [what follows](what-binaries-cost-us.md)). *The same holds for "every existing program" in 4.2.*

| Need | Contained in | If changed |
| --- | --- | --- |
| the register in which the base arrives, different on each processor | every calling module | new and old modules could not be mixed. A new way *beside* the old one is possible: upstream added one for functions that return structures on m68k, and existing calls kept working |
| order of start and end (section 3), and the call names | every program | the library cannot rely on another order |
| the object behind the base is writable, stays at its address and belongs to one run | programs that use posixc or `<ctype.h>` | overwriting between programs |
| modules with one base for all clients | 27 and 22 modules | they cannot tell their clients apart until they are linked in another way |
| private functions and the thread hook that libpthread uses (`__stdc_set_taskexit()`, the list named `crt.thread-hooks.v1`) | modules and programs that contain libpthread | threads of those binaries would start without their C state |

### 4.4 Historical conventions

| Convention | Note |
| --- | --- |
| `posixc.library` gives one base to all openers in one run | part of its design (`pertaskbase`), written down in the generator, not promised to programs. **Something outside does notice:** a library works on its client's descriptors and path mode through it |
| `FILE` is an opaque object made by the runtime | its fields are visible in a header. We found no macro that reads them. Upstream adds fields at the end |
| a program's bases are closed in reverse order of opening | assumed by the generator; broken by a library that keeps its base |

### 4.5 Present implementation

| Limitation | Evidence that it can change without linking again | What would notice |
| --- | --- | --- |
| private state lies in the base | functions find it by a call of their own; upstream took errno, the memory pool and the global locale out of single bases in 2026 | nothing in a program, as long as the first fields stay |
| state is created when the library is opened | errno for a task without a base, timers, the pool for streams and the table in `relbases.c` are created at first use already | functions that cannot report a lack of memory; contents that must reflect the *start* (section 5) |
| the current base is kept in a slot of the task | the generator's own text says that a register could replace it "without breaking backwards compatibility" | code that uses `__aros_setoffsettable()` by name |
| slots are not saved when a program is run | experiment R | **others do notice:** every user of slots. R turned contamination into loss of memory |
| validity of a slot is decided by reading the object in it | `malloc()` uses a list of living contexts instead | nothing |

## 5. The families, seen from the interface

Known from [earlier comparisons](r1-alternatives.md) and the [external survey](architectural-basis.md). This is what the interface says about them, no ranking.

| Family | Not excluded, because | What it meets |
| --- | --- | --- |
| **Functions apart from state** | most files of the C libraries never ask for a base (stdc: 61 of 676 name one, posixc 71 of 340; errno comes in addition) | the base may not become common to all programs, see section 1. The object has to stay, though it could become small |
| **State at first use** | done in several places | umask, directory and time of start must be those of the *start*. A program linked in the ordinary way opens its libraries before its own code runs, so a fixed moment exists. Failure has to be reported by functions that have no way to report it |
| **A separate end of findable** | section 3 offers several events | none covers all; the announced end is too early for destructors |
| **Identity of a run given from outside** | `RunCommand()` and process start see every program | they do not see the C libraries; a program that detaches changes its process |
| **An owner named by the caller** | room for new functions | reaches only modules that are changed. A rule for all others is needed anyway |

**G-feasible is therefore closed:** the question was whether these are possible at all. Whether one of them *satisfies the catalogue* is what a confrontation would have to show.

## 6. Processors

- The register for the base differs everywhere (x86_64 `r11`, i386 `eax`, m68k `a0`, or `a1` where a structure is returned, ARM `r12`, AArch64 `x16`, PowerPC `r12`, RISC-V `t6`). All are free between caller and function, so none keeps the base *during* the function. That is why it is stored in the slot.
- On x86_64, AArch64, ARM, PowerPC and RISC-V the relative way has to save the registers with arguments around an additional call. On m68k and i386 arguments are on the stack, so nothing has to be saved (m68k: except where a structure is returned).
- What is said about order and simultaneous access rests on `Forbid()` with one CPU and on spin locks with several (`task_SlotsLock()`). Reading a task's own slot takes no lock in either.
- Nothing in sections 1 to 5 depends on byte order or word size. Offsets differ, the constraints do not.

## 7. A new predicted fault

Each entry into a C library notes the caller's base in a slot of the task, and nothing puts the earlier value back. If a library function calls back into the program, and that code uses another library which calls the *same* C library through its own base, the first function continues with the wrong base.

Known case (D-src, not run): `exit()` runs a list of exit functions and asks for the exit status before each one registered with `on_exit()`. If an earlier function in the list used such a library, the status is read from that library's base, and the function receives 0. The effect is small. The pattern is general, and matters for every solution that keeps the current base outside the call: [QA-101](qualification/catalogue.md#qa-101). It answers part of our old gap G5.

## 8. Predictions

| | Prediction | Result |
| --- | --- | --- |
| 1 | a call shows for whom it is made *in some cases* | **no, badly asked.** The module in some cases, the purpose never |
| 2 | something treated as fixed is only present implementation | **yes**: slot, private fields, moment of creation. We had listed them as unexamined rather than as fixed |
| 3 | something treated as free is fixed in binaries | **yes**: programs write into the base |
| 4 | part of the end is in the program's binary | **yes**, and the start as well |

## 9. Limits

- Two images, both of AROS itself. Software of others may contain more, for example old programs that read `errno` or `MB_CUR_MAX` from a base.
- Symbol tables show what is contained, not what is reached. One program was read as machine code.
- "Can change without linking again" is derived from the source. Nobody has tried it for all state together.
- AROS versions with another binary interface (ABIv0) and emulated m68k programs were not examined.
