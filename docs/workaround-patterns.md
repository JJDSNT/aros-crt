# What the workarounds say about the CRT

Date: 2026-12-25, at the project owner's request. By reading; nothing new was run. Upstream at `5e0716c030`, contrib at `3ad0e5cb1`, external sources as in the [survey](external-software-survey.md). Marks: **D-exp**, **D-src**, **I**, **Q** as in the [basis](architectural-basis.md).

The rule followed, now [principle 10](../AGENTS.md#principle-of-investigation-and-development): a workaround does not remove a defect. Where its causal link is shown, it is further evidence of the defect. Software that works because it compensates says nothing about the absence of the problem.

> **Revised the same day** by the [adversarial review](adversarial-review.md): the common cause of section 3 does not hold as worded. Taking the owner from the context is right for threads and processes; what is missing is a rule, for each kind of state, from what the owner follows. The families, their evidence and their costs stand.

## Result

1. **Five families of workaround recur**, in AROS itself, in contrib and outside, between 2003 and 2026 (section 2).
2. **Four of them do the same thing by hand: they state who owns a piece of CRT state, or who it serves.** The CRT takes this from circumstances: which task opened, in which process, through which module. It has no public way to say otherwise. This is the common cause that we propose (I), with its limits in section 3.
3. **The cause was written down in upstream's tree in June 2010** and survived three designs of the CRT.
4. **The workarounds have costs, and some made new faults** (section 4).
5. **Our foundation was too mild in four places and too strict in one** (section 5). In particular, a driver in the AROS tree *deliberately* keeps CRT bases after its program has ended.
6. **The converse does not hold.** A workaround is no proof of a *present* CRT defect: some have other reasons, some have outlived theirs (section 6).

## 1. What counts as evidence

| Grade | Meaning |
| --- | --- |
| **1** | compared with and without the workaround, by us or by its author with a stated result |
| **2** | the author states the reason, and the source agrees |
| **3** | the author states the reason; not checked, or the source agrees only in part |
| **0** | no reason stated. **Not used as evidence** |

Modules that share one file count as one case. Cases by one author, or copied from each other, are not independent.

## 2. The families

### 2.1 A task is given its owner by hand

| | |
| --- | --- |
| **Manifestation** | crash on the first C call in a task that a library or program created |
| **Cause** | a base is attached to a task only by program startup or by a call through a library's entry. A new task gets nothing, though it plainly works for somebody |
| **What masks it** | the creator hands its base over, with the private `__aros_setoffsettable()`, or gives the task a base of its own, or the task avoids C functions |
| **Cost to the consumer** | knowing private names; knowing which tasks need it; carrying the base along |

| Case | Date | Grade |
| --- | --- | --- |
| FreeType: own memory and file functions, against crashes when used "from a process that didn't initialize arosc" | 2003 | 3 |
| Regina: one task stops using C functions, another receives the parent's base | 2024 | 2 |
| SDL 1, 2 and 3: the creating client's base is handed to each thread | to 2026 | 2 |
| `thread.library`: "give each thread its own C library" | old | 2 |
| pthread and posixc: a registry of hooks that opens a base in each worker; a table of bases per task for programs | 2026 | 2 |
| ACPICA: installs its base before work in a reset handler | – | 2 |

**The last case has nothing to do with C state.** So this family belongs to genmodule's relative bases, and the CRT is its most frequent victim (I).

### 2.2 A library escapes from its first client

| | |
| --- | --- |
| **Manifestation** | works the first time; the *second* program crashes, loses output or inherits settings |
| **Cause** | the library's only base is the one that its first client's task had or created, with that client's streams, `umask` and end |
| **What masks it** | replacing the streams; replacing the lookup of the base; a process that belongs to the library; not opening the CRT for the root base; doing without the CRT |
| **Cost** | lost diagnostics; bases never closed; a process and a stack per library; a proof by hand that no code of the root base calls the CRT |

| Case | Date | Grade |
| --- | --- | --- |
| Mesa drivers, 2010: "arosc.library context is bound with caller task and gets destroyed when the task exits" | 2010 | 2 |
| IntelGMA: opens stdc and stdcio by hand "so that they won't be closed when the monitor program terminates" | 2014 | 1, author: "3D works again" |
| Mesa: own `fprintf()`, and an own version of the function that finds the base, since the stock one keeps the first caller's and "after that process dies" the next GL program crashes | 2026 | 3 |
| Nouveau: "Workaround for standard streams being bound DOS files of first opener of library" | 2026 | 2 |
| radeonsi: answers POSIX calls itself, "so that any task may open and call it" | 2026 | 2 |
| usergroup, bz2, lzma, z1: `norootrellibs` | 2026 | **1**, authors |
| Inference and OpenAL: a runtime process of the library's own (both ours, one file) | 2026 | **1**: `umask` 123 leaked without, 022 with it ([F2](openal-findings.md#f2-the-loaders-umask-and-ownership-by-a-process)) |
| arospkg: does not open a library in order to look at it | 2026 | 2 |

This is the best supported family. It agrees with our own measurements of R0 and R1.

### 2.3 Memory and errors carried across modules

| | |
| --- | --- |
| **Manifestation** | damaged memory, or blocks never freed; an error that arrives as another one |
| **Cause** | memory belongs to the base through which it was allocated, not to those who share it. errno belongs to a side of the boundary |
| **What masks it** | an allocator directly on Exec; error codes as return values; a pointer to the client's errno; the client performs the operation |
| **Cost** | a second allocator to maintain, identical in all modules, covering every function that allocates |

| Case | Date | Grade |
| --- | --- | --- |
| Mesa: one allocator compiled into 14 modules, "so allocations may cross the module boundary" | 2026 | 2 |
| vc4 driver: negative error numbers, as "each side has its own stdc errno" | 2026 | 2, before errno per thread |
| AmiSSL: errno pointer, streams turned into DOS handles; SDL2: operations supplied by the client | to 2026 | 2 |

**The correction upstream does not make Mesa's allocator superfluous** (D-src, I). Since `5e23fd2970` memory is shared *within a program*. Mesa's modules are resident and each may be loaded by a different program. They need memory that belongs to *them together*.

### 2.4 A library's end is invented

| | |
| --- | --- |
| **Manifestation** | cleanup never runs, or runs and destroys what others still use |
| **Cause** | end of run, exit functions and the exit point exist only for a program with startup code |
| **What masks it** | own `atexit()` run at expunge; cleanup moved to the close function; `abort()` replaced; exit point saved and restored by hand |
| **Cost** | choosing the moment, for each library; ending a client's task |

| Case | Date | Grade |
| --- | --- | --- |
| Mesa and EGL: own `atexit()`. The comment explains why the end of a process is wrong and calls expunge "the best approximation" | 2011 | 2 |
| Regina: cleanup at close, since exit functions in a library are "never called" | 2014 | 2 |
| Mesa: `abort()` removes the calling task | 2026 | 3: it says that `abort()` returns; today's source raises a fatal alert instead. Neither is an end |
| `openzfs.library`: restores the exit point around a hosted program | 2026 | 2 |
| posixc itself: an exit function that queues itself again to run last, to break a cycle with usergroup | 2026 | 2 |
| OpenAL (ours): registers destructors for expunge | 2026 | **1**: they never ran otherwise ([F6](openal-findings.md)) |

### 2.5 Isolation by a new program

| | |
| --- | --- |
| **Manifestation** | parallel sessions end in a double free; state shared by accident |
| **Cause** | processes that run one program's code share its base, and nobody can ask for a fresh one |
| **What masks it** | a new instance of the program for each session; expunging the library to get fresh state |
| **Cost** | finding one's own file, passing on the socket, starting a program for each connection |

| Case | Date | Grade |
| --- | --- | --- |
| sshd: one instance per session. A shared one "would share its C library bases (the posixc descriptor table, its path mode)", libssh's and mbedTLS's variables | 2026 | 2. **Only partly the CRT's**: two of three causes are the libraries' own |
| `openzfs.library`: asks to be expunged after use | 2026 | 2 |
| Unvanquished: leaves through `_Exit()`, since posixc's state "is not always the one the program was started with" | 2026 | 3 |

This is the weakest family: few cases, mixed causes.

## 3. One deficiency behind several?

### 3.1 The proposal

> **The owner of CRT state is inferred from circumstances and cannot be stated.** The circumstances are the opening task, its process and the module through which the call comes. Where they do not describe the real relation, the consumer has to correct them by hand.

| Family | Circumstance used | Real relation | How the consumer states it |
| --- | --- | --- | --- |
| 2.1 task | a new task has none | works for its creator | hands over the base |
| 2.2 first client | the task that loads | the library itself | a process, own functions, "root owns nothing" |
| 2.3 memory | the base used | a group of modules | a common allocator |
| 2.5 isolation | one program, one base | each session | a new program |
| 2.4 end | – | – | **does not fit**: here the *end* is missing, even if the owner is known |

So four families answer one deficiency, and the fifth a second one: **only a program has an end.** They meet in 2.2, where the wrong owner also brings the wrong end.

### 3.2 Attempts to refute it

| Against it | Outcome |
| --- | --- |
| **deadwood2's line passes bases explicitly and still needed the stream workaround** ([evidence](community/issue-2100-discussion.md)) | **limits it.** There the *base* has a stated owner, but its streams are still taken from the opener's process. The owner must be statable for *each content*, not for the base |
| **`Exit()`** with a single program and no library loses state (D-exp) | **not explained.** Owner and circumstance agree; the end is missed. Belongs to the second deficiency |
| **FryingPan** has its own allocator, with a pool per module, and met the same fault among its own modules | **limits it.** Memory owned by a module is a fault in any design, not only in the CRT |
| **Stale references** (errno into foreign memory) | not explained; as before |
| **SDL** kept its state in common variables | its own design. Not counted |

### 3.3 Its relation to "one act carries three meanings"

They do not compete. That one says *what* is bundled in one opening. This one says *who decides* for whom it is opened: nobody. It adds something that can be checked: a correction that only improves the guess should leave a remainder where the circumstances mislead. That is what the return address as a key, the shared pool and `norootrellibs` show. It would be weakened by a better guess that made families 2.1 to 2.3 superfluous.

**No mechanism follows from this.** "Can be stated" may mean a call, a configuration, a rule or something else.

## 4. What the workarounds cost

**Responsibilities that moved to the consumer:** attaching tasks to owners; choosing when a library ends; allocating across modules; keeping bases alive; finding an output for diagnostics; proving that initialization code does not touch the CRT; starting programs in order to be isolated.

**New faults and leftovers:**

| Workaround | What it brought |
| --- | --- |
| Mesa's allocator | functions it had not covered lost each block: 10 MiB per Vulkan device, until `6a8e3b0dac` (author's figure) |
| Mesa's lookup of the base | opens "deliberately never closed". One common variable for all tasks: two tasks at once can get each other's base (D-src, not run) |
| Bases per task for the socket library | bases left open kept the network from restarting, until `aab4d10135`. A neighbouring interface with the same pattern |
| Nouveau's stream | copied upstream without its other half in the CRT, which gave the special number a meaning. Whether the copy is reached was not established (Q) |
| `thread.library` | still opens `arosc.library`, which was removed in 2013 (D-src) |
| Emulation in Mesa drivers | about 1100 lines removed in 2013 when the CRT was split; a common allocator is there again in 2026, for memory across modules |

The last row is the clearest history: one deficiency was corrected, the workaround went, and another deficiency brought it back.

## 5. Our foundation in this light

| Statement | Now |
| --- | --- |
| **Need** gives no condition for correctness | holds, but **our count misleads**. 21 modules "without state" and 127 with functions of their own include some that *left* the CRT. Mesa and radeonsi need streams and environment and do without. The numbers show what is used, **not what is needed** |
| A library acting for itself: "memory works" ([consumers](state-ownership.md#4-for-whom-is-the-crt)) | **too mild.** Not when it crosses modules |
| Owners are thread, program, library, process, system | **incomplete.** A **group of modules** also owns state (Mesa) |
| **Condition 2** reach the client's contents | **wider:** also from tasks that a library creates on behalf of a client |
| Exit point: owner settled | **reopened for libraries.** What an abnormal end means there is undefined. 15 of 22 kinds are settled, not 16 |
| Exit functions of a library: open | still open, with evidence: **nobody chose the client program's end.** Regina chose close, EGL and OpenAL expunge |
| **A program's state is private to its run; it ends with the run** | **too strict as worded.** IntelGMA keeps bases on purpose for the driver that remains. Not a *later program* using state, so no counterexample as we had defined it. But a rule that ends everything with the run would break it. A run must be able to **hand state over** |
| Frequency unknown (G13) | still. But working software cannot be used to argue that the problem is rare |
| Predictions and measurements of R0, R1 | **confirmed from outside**: "the second time" recurs in Mesa, Regina, Nouveau and our own tests |
| Conditions 1, 3, 4, 5 | hold; 1 with the group as possible owner |

**On existing software (G-compat):** workarounds rest on private names and on today's behaviour. A correction could break them. They are the first concrete list of what a trial has to include: Mesa's modules, IntelGMA, Regina, SDL, the four `norootrellibs` libraries, Inference and OpenAL.

**On maturity:** this round again changed a condition and found a new kind of owner. By our criteria of that time the foundation was still moving; that criterion has since been [withdrawn as flawed](foundation-maturity.md#41-what-was-wrong-with-the-first-set). It moved by adding, not by contradiction, with one exception: the hand-over.

## 6. What is not evidence

| Case | Why not |
| --- | --- |
| Static C functions in boot modules | they run before `stdc.library` can be loaded. A need of booting, not a compensation |
| Static core commands | stated reasons: space on the m68k floppy, recovery without `LIBS:` |
| BebboSSH without posixc | the reason was a real fault, since corrected by source. The workaround remains: **evidence of the past, not of today** |
| AmiSSL's own C library | no reason found; it serves several systems |
| `-noposixc` in lcms2, JPEG and WebP | no reason stated |
| Regina 2011, Scalos 2013: other base types | the messages do not say what failed |

## 7. Limits

- **We searched for workarounds, so we found them.** Their number says nothing about how much software needs none.
- Reasons are the authors' own. Where grade 3 is given, they differ from the source or were not checked.
- Independence is limited: much of the graphics code has common authors and files. Convergence is strongest between Regina, SDL, Mesa, FreeType and our own ports, which share neither.
- The common cause was formed on these cases by us. A test on others is missing. It should be the hostile search that the [maturity assessment](foundation-maturity.md#5-what-we-still-need-to-understand) puts first.
