# What a demand that nobody made has cost us

2026-12-28, asked for by the owner. [The decision](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only): binary compatibility is owed to 68k programs of classic AmigaOS only, with the protection of D5. *Which alternatives did we discard, or make more complex, because native AROS binaries were to go on working without being linked again?*

**By reading of our own pages and code; nothing was run for this page. A proposal for deliberation: no design is changed by it.**

## In short

1. **One clear case of a discarded alternative: the end of a program that leaves by `Exit()` (F72).** The simple way was called "clean" and rejected *only* for old programs. The way taken guesses from return addresses, and F84 is its consequence.
2. **Two cases of added complexity:** one `stdc` for each program (step 2), and tables of functions (M6, step 6).
3. **Two ways were put aside partly for this:** a library that names itself when it opens something, and an owner named by the caller.
4. **Most of the complexity has another origin.** The holders in `lddemon` come from H1, H5, H6 and H8. *The decision does not make them superfluous.*
5. **We contradicted ourselves.** Since 2026-12-25 old binaries were [no criterion of exclusion](contract-variants.md#5-existing-software) on paper. The designs of parts 1 and 2 used them as one all the same.

## Three things that look alike

| | Owed? | Does linking again help? |
| --- | --- | --- |
| **a native binary** that was not linked again | **no;** only D5, no silent damage | yes, by definition |
| **source that says nothing** (a library calls `malloc()` and does not say for whom) | we want it to work | **no.** The generated code can say *which module* calls, never *for what purpose* |
| **behaviour** of classic AmigaOS and valid extensions of AROS ([principle 12](behavioural-compatibility.md)) | **yes, on every target** | no |

Only what rests on the first line falls away.

## 1. Discarded or made more complex because of it

### The end after `Exit()`: F72, F84

| | |
| --- | --- |
| **Rejected** | *the startup code tells the system what it opened:* "clean, but only for programs that are linked again; old ones would keep the loss" ([step 3](part-2-results.md#how)) |
| **Taken** | `lddemon` notes every opening of a starting program with its return address; `dos` looks for the place from which `stdc` was opened, and closes what came from there |
| **Price** | step 3 adds 301 lines, 141 of them in `lddemon` and 60 in `dos/run_support.c`; four states of a program; a list that has to be allocated, and without memory nothing is closed; **F84:** with a tool in front of `OpenLibrary()` nothing is closed, up to 107 KB for each program |
| **Open again** | the program hands over the list of libraries that it was linked with. *Read:* that list exists already. `compiler/autoinit/libraries.c` walks through it to open and to close, and closes only what is open. So it can be handed over *before* the first opening |

**H:** no return addresses, no allocation, no notes in `lddemon`, no F84. The same statement can carry the command line and the window (F82, F83) and the base of `relbases.c` (F81): *one mechanism in place of four repairs*, as we wrote ourselves and then left aside.

**To be shown:** the order of closing; a program whose code stays or goes on in a child; nested programs. **What stays outside:** programs not linked again lose as they do today. *That is loss, no damage, so D5 is not touched.* Classic 68k programs do not contain this startup code and see no difference.

### One `stdc` and one `stdcio` for each program: step 2

Old programs open `stdc` and `stdcio` themselves, and then exchange these bases with those inside `posixc`. So that they get the same base, genmodule received the option `ownerbase` (some 130 lines in genmodule), and the code of the exchange was kept "as long as old programs carry it".

**Not considered then:** a program that is linked anew opens `posixc` and *takes over* its two bases. **`relbases.c` does this today** for programs with relative bases. Then neither the option nor the exchange would be needed for programs with `posixc`.

**Against it:** a program that opens `stdc` by its own call in the source must go on getting a state of its own. The memory that step 2 saves has to stay saved. *Not tried.*

### Tables of functions: M6, step 6

- *Limited:* short bases only for what a library opens for itself, "a program gets full tables, for it shares its `posixc` base with old libraries". And a test of old against new in every pair: program, library, C library.
- **Open again:** state and table apart for *everybody*, programs included. [`lighttab`](step-0-part-2.md) has shown on three targets that functions work on a base without a table. Predicted for a library: 5.2 KB in place of 16.5 KB on x86_64. *For programs nothing is predicted yet.*
- **What stays:** `OpenLibrary()` has to return something that exec can close, and `SetFunction()` has to work.
- **Here D5 has a price.** `OpenLibrary(name, version)` asks for *at least* a version. An old module would therefore get the new library, call through a table that is not there, and jump anywhere. **A changed layout needs a clean refusal,** for instance another name or a number of the interface that is checked. *Raising the version is not enough.*

## 2. Put aside partly because of it

| Alternative | What we wrote | What is left of the objection |
| --- | --- | --- |
| **a library names itself when it opens something late** (fact C, F99) | "old ones do not: breaks S2 for them"; "old binaries do not do it" | **mostly gone.** The generated code or headers could say *whose code* opens, without a change in the source. *It does not say for what purpose.* Case *x* of `again` shows that the operation works if a library uses it |
| **the library asks for a base of its own by a new function** ([M.1](prototype-m.md)) | "new interface, and every library linked again" | no objection any more. *But no gain either:* the bracket around `InitResident()` does it in one place |
| **an owner named by the caller** ([families](binary-interface.md#5-the-families-seen-from-the-interface)) | "reaches only modules that are changed. A rule for all others is needed anyway" | half. Generated code reaches all modules that are linked anew. **A rule is still needed for source that says nothing** |
| **functions apart from state** (same place) | "the base may not become common to all programs", since programs write two pointers into it | the pointers can go. *A common base needs another way to tell library from client,* and today the base is that way. So: a small base for each, not one for all |
| **the open code of a library keeps the book of its clients** ([sketch](from-the-invariants.md#a-place-that-we-had-not-considered)) | "libraries not linked again would not take part; the refusal is the same" | the second half: **H5** |
| **the startup code reports beginning and end of a run** ([part 1](design-part-1.md)) | "old programs do not; `Exit()` and a crash pass it by" | the second half stands. `dos` stays the right place for the *end*; the startup code can say *what is to be ended* |

## 3. Not caused by it

*These we must not now blame on binaries.*

| What | Its real reason |
| --- | --- |
| holders in `lddemon`, most of its 1039 lines | H1, H5, H6, H8 |
| rule Q | libraries whose *source* keeps a block between two loadings |
| M: a library acts for itself | source that says nothing |
| the wish for a statement "this is mine" or "this is given" (S, S') | open because new interfaces need a decision, and because silent source gets the default |
| the owner object in part 1 | order at the end, threads, several CPUs. [Still to be shown on the small build](preserve-simplify-replace.md) |
| no change to `OpenLibrary()`, `SetFunction()`, `Exit()`; nothing in front of the vector (F84, way 3) | behaviour of exec and dos |
| F64, F69 | behaviour of classic systems, shown on them |
| a number for a library's files from `fd.library` | the simplest way, for new code too. D5 only forbids the silent write |
| one base for all clients in 49 modules | how they are built; to change one is a change of that module |

**The record in `IntETask`** was never held back by binaries: the structure is private.

## 4. What this suggests

| | Proposal | State |
| --- | --- | --- |
| | *Since then: 1 [has run](exit-by-statement.md) and holds on one CPU; F84 does not arise in it.* | |
| **1** | **The next experiment, the end of a program on the small build, uses the statement of the startup code,** and not the return addresses of part 2 | recommended. It was the next step anyway; only the means changes |
| **2** | F84 waits for that result. If 1 holds, F84 disappears with its cause, and its long programme (documentation, ROMs, tests with tools) is not needed for *this* purpose | recommended |
| **3** | taking over the bases of `posixc`, in place of `ownerbase` and the exchange | after 1, as a trial of its own |
| **4** | step 6 looked at anew: small bases for all, with a clean refusal, against the approved form | on paper first |
| **5** | generated code that names the module when it opens something | together with H1, whose ground is still examined |

**Nothing is to be changed only because it may be.** Each has to remove more than it adds, meet H1 to H9 and our own tests, and be explained to the community by its reasons. Part 2 stays as reference.

**What would refute 1:** if order, code that stays or a child that goes on need the notes in `lddemon` after all.
