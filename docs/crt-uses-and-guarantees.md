# What resident libraries need from the CRT, and what the CRT promises to programs

> **Consolidated on 2026-12-25** in the [architectural basis](architectural-basis.md), which holds where the two differ. This text is kept as written. Two statements below are corrected there: of the 28 modules "without state", 7 do touch some; and "no case needs the same base object" is true of interfaces, not of today's code.

Date: 2026-12-25. Two surveys asked for by the project owner after the [second-order review](foundation-review.md), which had found that our investigation knew the failures of the present model better than its legitimate uses.

**By reading only.** Source at upstream `5e0716c030`; symbol tables of the reference guest `d02e9b6ff6` ([data and script](evidence/crt-use-survey/README.md)); sources of the ported libraries as AROS fetches them. Nothing was run, no mechanism is chosen, the [roadmap](roadmap-2026-12-26.md) is unchanged.

Marks: **D-src** read in the source or in a symbol table, **D-exp** shown by an earlier experiment of ours, **I** interpretation or prediction, **Q** open.

## Result

1. **Most resident modules need no CRT state.** Of 49 modules that link the CRT, 28 link only functions without state that matters here: strings, mathematics, formatting, `setjmp`. They still open a base, and hold it.
2. **The CRT promises things "at program exit" and does them at "last close".** The two are the same moment only while nobody else holds the base. This is the most precise statement of the lifetime problem that we have, and it comes from upstream's own documentation.
3. **Sharing between a program and the libraries it calls is a purpose of the per-task base, not an accident.** Passing a `FILE *` or a descriptor to bz2, png or z1 requires it. What is needed is that they reach the same *contents*. We found no case that needs the same base *object*.
4. **Upstream has already moved several kinds of state from "whichever base" to an owner of their own:** descriptors, errno, the memory pool, the thread's locale. The direction exists; it was never stated as a rule.
5. **Modules that act for no client avoid the CRT,** and say why in their source. That is a need the present model does not serve.
6. **Two documented limits are not followed:** exit and file functions "must not be used in a shared library", and posixc is meant for ported programs. Nobody has withdrawn or enforced them.
7. The five determining questions remain useful, but **question 3 should be reworded and two questions are missing** (section 5).

## 1. What resident libraries need

### 1.1 How many, and what for

| Links | Modules | Which |
| --- | --- | --- |
| Nothing with state | **28** | muimaster, FreeType, pam, Envoy, most Zune classes, network devices, the PNG, JPEG and TIFF datatypes |
| Only memory or errno | **4** | webp datatype, lzma, usergroup, utf8proc |
| Only a function with hidden storage | **2** | Balance.mui, tap.device |
| Files, streams, environment, exit functions | **15** | bz2, z1, png, tiff, jfif, zstd, expat, glu, egl, Mesa, softpipe, zink, m68kemu, heic and jpegxl datatypes |

(D-src: a function is linked. Whether it is reached was read only for the cases below.)

**Holding without needing.**

- 20 of the 49 open posixc. Four of them use `norootrellibs`; the other **16 hold a posixc base from load to expunge** (D-src for how they are declared or linked; the mechanism is D-exp).
- Four of the 16 call **no posixc function at all**: FreeType, utf8proc and the PNG and TIFF datatypes. Their `.conf` asks for `rellib posixc` (D-src).
- lzma links posixc only for `assert()` (D-src).
- The hold is **transitive**. FreeType's root opens z1 and png, and those open posixc for that new base. Removing `rellib posixc` from FreeType, or adding `norootrellibs` to z1, would therefore not free the base (I, from the generated code). Among the four, only utf8proc has no such second path.
- A module that needs only `strlen()` opens a stdc base, and since #1809 every stdc base holds the memory pool of the run in which it was opened. A string function can so keep a whole program's heap until expunge. #1809 mentions the effect and calls it safe (D-src).

### 1.2 On whose behalf

The review could not formulate this question. The uses found fall into four groups:

| Role | Examples (D-src) | What it needs |
| --- | --- | --- |
| **Pure** | the 28 modules | code and constant tables; no owner at all |
| **For the calling client** | `BZ2_bzWriteOpen(FILE *)`, `png_init_io(FILE *)`, `gzdopen(int fd)`, `gzopen(path)`, messages on `stderr`, errno after a failure | the client's descriptors, streams, path mode and errno, **at the time of the call** |
| **For itself, across clients** | Mesa's cached log stream and options, `atexit` lists, C++ destructors | state that no client's end can take away |
| **For nobody in particular** | display drivers, called from any task, also from tasks that are not processes | time, a log, memory, an end for a fatal error; **no** per-task base |

One library can have several roles, and so can one function (F4 in [our findings](openal-findings.md)).

**In-tree clients of the second group:** `C:bzip2` passes its `FILE *` to bz2.library; the zlib interface offers the same for descriptors. These libraries keep nothing of the CRT between clients: their state is in objects that the client creates and destroys. That is why `norootrellibs` fits them.

### 1.3 Where AROS already goes around the CRT

Written by different authors, independently of our work (all D-src):

| Module | What it replaces | Reason given in the source |
| --- | --- | --- |
| Mesa, `aros_drm_shim.c` | `fprintf`, `fputs` | "going through posixc stdio from library context crashed (its per-task FILE state is unusable there)" |
| same | the function that finds the stdc base | the first caller's base stays in a global: "after that process dies, Mesa's libc calls … go through the dead base and crash the next GL app run". Its own version opens one per task and never closes it |
| same, and amdgpu | `abort` | it must not be used from a shared library; they end the calling task instead |
| amdgpu, `amdgpu_stdio.c` | all output | "posixc stdio, which cannot be used from the hidd's context" |
| `radeonsi.amdd`, `amdd_posix.c` | files, time, environment | "so that radeonsi.amdd needs no per-task C runtime (posixc) and any task may open and call it" |
| Mesa, `emul_arosc.c` | `malloc` and relatives | each module had its own pool, so memory crossing between modules corrupted it. Predates #1809 |
| glu, egl, Mesa | `atexit` | "library code AND library data is shared"; running handlers at `CloseLibrary` "would free shared data and crash other users", so they run at expunge. Marked TODO |
| sshd (a program) | one instance per session | several processes sharing its bases "ended in a double free" |

**What this shows.** Faults of the kind that we measured were met in several places, and each made a private substitute. It also shows **needs, not only faults**: a log without a stream, an exit function tied to the library, a fatal error that does not assume a program, calls from any task.

**What it does not show.** That these substitutes are right. Never closing a base is a leak by design; ending the client's task is severe. Some comments may be out of date: errno became per thread and the pool shared after they were written.

### 1.4 Other observations

- **`FILE *` has two meanings.** In posixc a stream holds a descriptor number, in stdcio a DOS handle, in the same field of the same structure (`file_s.h`). jfif.library is built against stdcio. A posixc program that passes its stream to `jpeg_stdio_src()` with the standard reader would have a small number used as a handle (I; the only in-tree caller found, the JPEG datatype, replaces the reader and is not affected). Independent of lifetime, but it limits "a client's stream".
- **Default error handlers end the program.** bz2, jfif, png and glu contain `exit()` or `abort()`. A library's own stdc base was never given an exit point, and `__stdc_jmp2exit()` then raises an alert instead of returning (D-src for the code, I for the path through each library).

## 2. What the CRT promises to a program

### 2.1 Promised, and where it is carried out

| Promise | Source of the promise | Carried out at |
| --- | --- | --- |
| Functions registered with `atexit()` run at normal end | C standard, autodoc | **program's end code** |
| Changes to environment variables do not reach the caller | comment in `__posixc_nixmain.c`; **only programs built with `nix=yes`** | **program's end code** |
| The stdc and stdcio bindings of a retained posixc base return to their earlier values | #2587, `__exec.c` | **program's end code** |
| "At program exit, the current working directory will be changed back" | autodoc of `chdir()` | last close of the base |
| Memory "will be freed for you when the application exits" | autodoc of `malloc()` and its relatives | last close of the last base that shares the pool |
| A file lock is released by "the program's exit" | autodoc of `flock()`; upstream test `flock_description` | last close |
| Open files are closed, streams flushed | C standard; autodoc of `_Exit()` | last close |
| A program begins with locale "C", no exit functions, a fresh `strtok()` and random sequence | C standard; comment in `__locale.c` | **creation** of a base |
| Descriptors 0 to 2 are this command's input and output | C and POSIX | creation of a base |

(D-src.) **This is the central finding.** The first three hold even if somebody retains the base. The others hold only if the program was the sole holder, and at the start only if its base is new.

- It explains with one sentence what we measured separately: a retained base gives the next program the old umask, streams and memory (D-exp).
- It predicts, not run: after a program that used `chdir()` or `flock()` and loaded a library that holds posixc, the Shell stays in the program's directory and the lock stays held until expunge (I). Both would contradict **documented** behaviour. For the directory this strengthens [the review](foundation-review.md#31-a-cleanup-acts-on-the-process-that-runs-it), which had inferred the intent from code.
- It is **not** the whole problem. `Exit()` skips the program's end code as well, and its autodoc says so.

### 2.2 Promised to a program with threads, children and libraries

| Promise | Source | Kind |
| --- | --- | --- |
| Workers use their creator's descriptors | comment in `__init_fd()`; POSIX | explicit |
| errno belongs to the thread, whichever base is used | `__stdc_threaderrno.c` | explicit |
| Memory may cross between all bases of a program | `malloc.c`, test `mempool` | explicit |
| A `vfork()` child gets a copy of the descriptors and a heap of its own; "other resources … may not be relied on" | autodoc of `vfork()` | explicit, with a limit |
| A pointer from `getpwnam()` stays valid until the program ends | comment in `__optionallibs.c` | explicit in a comment |
| A global variable of a library is the same for the program and for other libraries it uses | header of the test `pertaskvalue.h`, as on systems with shared objects | explicit as purpose |
| A library opens paths in its client's path mode (`/RAM/x` or `RAM:x`) | follows from sharing the base (`doupath`) | **implicit** |
| A library's own changes to umask or directory affect its client | follows from sharing | **implicit**, probably never intended (I) |

### 2.3 What is not promised

- **The process's state.** `CD` and `CurrentDir()` change the Shell on purpose; the autodoc of `chdir()` names `CurrentDir()` as the way to do so. `setenv()` in a program built **without** `nix=yes` changes the Shell's local variables and leaves them so (D-src; whether by intent, Q).
- **Anything after `Exit()`.** "Automatically opened libraries will not be closed, destructors will not be called".
- **exit, abort, `open`, `fopen`, `dup`, `setenv` and others in a shared library.** Eighteen autodocs say "must not be used in a shared library", sixteen of them adding "or in a threaded application". The text is from 2000, before per-task bases. Today bz2, z1 and png use these functions by design.
- **posixc for AROS programs.** Its introduction calls it a layer for porting, on which "real" AROS programs "should not depend", while stdc was planned "so that all modules, also those in ROM can use it".

## 3. Legitimate behaviour that depends on sharing

| Behaviour | Depends on | Needs the same base object? |
| --- | --- | --- |
| Program passes `FILE *` or descriptor to bz2, png, z1 | library finds the caller's descriptor table | no: the table can belong to another base, as it does for workers |
| Library prints to the client's `stderr`, opens files in its path mode | library finds the caller's streams and mode | no, but nothing else offers it today |
| Client frees memory from a library, or a library frees the client's | common pool | no: found through a slot since #1809 |
| Client reads errno after a library call | errno per thread | no: found through a slot |
| Libraries use each other within one run (tiff with jfif and z1) | repeated opens return one base | convenient; no failure without it was found |
| Workers and `vfork()` children continue the program | finding the creator's base | no: they have bases of their own already |
| Several opens in one run cost one base | per-task reuse | economy, not meaning |

**Does anything rely on finding a left-over base of an *ended* program?** We found nothing. The test `random_state_release` runs with one, but checks that this does no harm. The search covered the AROS tree and its tests, not third-party programs, so this is absence of evidence (Q).

**Where the line runs.** Every legitimate dependency found is **within one run**. Every fault that we measured comes from the same mechanism reaching **across** runs, or into the time when no client is there. The mechanism does not see the difference. That supports keeping the sharing and bounding it, and speaks against removing it (I).

## 4. What kind of thing each characteristic is

| Characteristic | Class | Why |
| --- | --- | --- |
| Commands run in the Shell's process | **architecture** | AmigaDOS; `CD` depends on it |
| Library code and data exist once for all clients | **architecture** | Exec; the reason why per-process library data needs a mechanism at all |
| `CloseLibrary()` names no holder; any task may expunge | **architecture** | Exec |
| Library reaches its caller's descriptors, streams, errno, memory within a run | **requirement** | interfaces of ported libraries, C and POSIX |
| A run starts and ends clean for the state in 2.1 | **requirement** | C standard and AROS's autodocs |
| stdc for modules, posixc for ported programs | **convention**, explicit, eroded | introductions of 2013 against today's practice |
| "Not in a shared library" | **convention**, outdated in part | still right for `exit()` and `abort()`; contradicted by use for files (I) |
| Per-task base standing for "per run" | **implementation** | 2008; the return address was added to tell runs apart |
| One base bundles all kinds of state | **implementation** | already partly undone |
| End-of-program work done at last close | **implementation** | equal to the promise only with one holder |
| `rellib` opens at the root as well | **implementation** | `norootrellibs` removes it without loss where no root code uses the CRT |
| Library's `atexit` at expunge | **implementation**, provisional | three copies, each with a TODO |
| First client's streams, umask, environment serve all later clients of a single-base library | **incidental** | follows from who loaded it; no text wants it |
| A module that needs `strlen()` holds a heap | **incidental** | follows from one base for everything |
| Next command adopts the previous one's base | **incidental** | contradicts 2.1 |

The classes are our judgement (I), most open to dispute in the two "convention" rows. A characteristic being incidental does not mean that it can be removed without consequence.

## 5. Consequences for our foundation

### 5.1 Conditions and invariants

| Item | Effect |
| --- | --- |
| **V1**, too broad according to the review | can now be worded: a run starts and ends with the state that 2.1 lists, and process state is excluded. The list is a first version |
| **V9** sharing | rests on much more than two tests; and has a limit: **within one run** |
| **V8** state that outlives a client | concerns fewer modules than we assumed: 9 of the 49 have one base for all clients and link files, streams or environment (Mesa, softpipe, zink, egl, glu, expat, m68kemu, heic, jpegxl) |
| **C2, C9** state by kind | supported: upstream has done it four times. The roles in 1.2 are missing from C2 |
| **C6** telling holders apart | weaker. For promises on *contents*, the program's end code needs no such knowledge. It remains necessary for freeing the base |
| **C7** the end is known on every way out | the promise is narrower: `Exit()` is documented as an exception. What must hold after it is isolation of the **next** run, not cleanup |
| **C8** borrowed handles | confirmed for the third group in 1.2; the second never needs it |

### 5.2 Earlier propositions

| Proposition | State after this survey |
| --- | --- |
| **P8, P9** a resident library gets an owner of its own | **used, narrower:** needed by the third group. The first needs no owner; the second must not get one, or a client's `FILE *` would be looked up in the wrong table |
| **P3** restoring slots around a command | **open.** Consistent with "within one run". It does not carry out the promises that wait for a last close |
| **P12** detach a program's bases when it ends | **open, for a new reason:** the end code is where the kept promises are carried out already |
| **P10** three lifetimes | **used**, but the first group has none |
| **P11** thread values | **not touched** by this survey, open |
| `norootrellibs`, forgotten in the foundation | **used:** right for the second group. Limited by single-base modules and by transitive holds (1.1). jfif, png, tiff and zstd have the needed form and do not use it; whether their root code allows it was not verified |
| Separate bases for every opener | **rejected as before**, now with a reason from use: a base per opener alone would cut the second group from its client, unless the contents are shared by other means |

**An alternative that we had not considered:** do the promised work in the program's end code, and leave only the freeing of the object to the last close. #2587 did this for two bindings. *Against:* it needs programs to be linked again, does nothing after `Exit()`, and a library in the third group would lose contents that it wrongly relies on. We record it as a possibility, not a proposal.

### 5.3 The determining questions

| Question of the review | After the survey |
| --- | --- |
| **1.** A program's state, and the process's | **largely answerable from upstream's own texts** (2.1, 2.3). Open: environment variables without `nix=yes`; umask |
| **2.** Is a run known to the system | **stands.** Sharper: the promises need the *beginning* and the *end* of a run, and today both are inferred from open and close |
| **3.** May library and client share one base object, or only its contents | **should be reworded.** Sharing contents is required, sharing the object is not, in every case found. The question becomes: **which contents does a library reach through its caller, at each call, and which has it of its own?** |
| **4.** Where cleanup may run | **stands**, and gains a case: what a library's `atexit` and C++ destructors mean |
| **5.** Binaries that declare nothing | **stands.** Smaller in practice: 28 of 49 modules have no state to assign. They still hold bases |

**Two questions to add:**

- **6. Which parts of the CRT may a resident module use, and with what guarantee?** The written answer of 2000 and 2013 and today's practice disagree. A contract on ownership presupposes an answer. If modules without state did not have to open a base with state, a large part of the holding would disappear.
- **7. What does the CRT offer to code that has no client?** Drivers called from any task now replace it. This may be a different facility rather than a rule for the present one.

Neither the five nor the seven are final.

## 6. What we still do not know

- Which linked functions are reached, and in whose task. Only the cases named here were read.
- Third-party programs and libraries, including binaries for m68k. All statements on use concern the AROS tree.
- Modules missing from the scanned system: kernel packages, lavapipe, llvmpipe, Vulkan, `radeonsi.amdd` (the last read in source only).
- Whether the "must not be used in a shared library" notes are considered valid today. Only upstream can say.
- Whether `setenv()` reaching the Shell is intended.
- The two predictions in 2.1.

**Limits of the method.** The four roles and the classes in section 4 come from us, after reading, and were fitted to the cases found. The survey was made by those who wrote the foundation. It may favour what the foundation already said: the strongest points against that are the outcomes that reduce its scope (V8, C6, C7).
