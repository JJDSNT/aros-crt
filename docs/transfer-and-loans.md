# How a transfer is said, and how a loan ends

2026-12-29. By the [owner's question](contract-decisions.md#2026-12-29-how-a-transfer-is-said-the-border-of-dos-the-three-slices-as-one-whole), after [slice 3](slice-3.md#11-to-ask-to-hand-over-to-transfer). **Experiment and reading. No interface is proposed, nothing in DOS is changed.** Sections 1 and 2 were written before the runs.

## 1. The hypothesis: the words exist already

By reading. Classic AmigaOS and C have several ways to say who answers for a thing afterwards. *None is a call named "transfer".*

| Way | Where it exists | What is said |
| --- | --- | --- |
| **a reference of one's own** | `OpenLibrary()`, `DupLock()`, `dup()` | "I hold it too" |
| **it is used up by success** | `OpenFromLock()`: "If all went well the lock will be gone", otherwise it "must still be freed" | "it is yours now, if you took it" |
| **stated at the handing over** | `NP_CloseInput`, `NP_FreeSeglist`, `SYS_Asynch`; `png_data_freer()` | "you close it" |
| **by the kind of memory** | `AllocVec()` and `FreeVec()` | "it belongs to whoever has it" |
| **by who asks** | COM's allocator, NetWare's tag, `png_malloc()`; 1996: *for whom* the code works | "I ask, so it is mine" |
| **asked for again** | `realloc()`. ISO C 7.22.3.5: it "deallocates the old object" and "returns a pointer to a new object" | "from now on I am the one who asked" |

**T-1.** Every transfer in the [table of slice 3](slice-3.md#11-to-ask-to-hand-over-to-transfer) can be said by one of these, by the party that knows.
**T-2.** `realloc()` is such a word for memory of C, *if the system takes it at its word.* Today, in slice 3, it does so by accident: a block that moves gets the name of who calls, one that stays in place keeps the old name. *Tried on the branch: the name is written anew in both cases.*
**T-3.** For F113, DOS has no way to ask whether a handle is still valid, and needs none: who wants to outlive a loan takes a reference of its own.

## 2. Predictions

| | Case | Predicted |
| --- | --- | --- |
| **U1** | `keepx h`, as before: C hands Y's block to D and ends | lost |
| **U2** | `keepx o`: D opens Y before C ends, and keeps it open | whole, until D closes Y and it is unloaded: then lost |
| **U3** | `keepx t`: D says `realloc()` with the same size on receipt | in place: lost before the change, **whole after it** |
| **U4** | `keepx s`, a *stock*: a library takes a block in A's call, A ends, B gets it, library unloaded | lost. *The strongest case against "asked for":* the library's author has done nothing unusual |
| **U5** | `keepx r`: the same, and the library says `realloc()` in B's call when it gives the block | whole after the change |
| **U6** | `keepx z`: a thread that goes on after its program's `main()` asks a library for a block | whole as long as the thread lives; not known afterwards |
| **U7** | a child of `vfork()` enlarges a block of the parent (`tforkx A`) | whole, as before: *the block stays in the memory it is in* |
| **V1** | a handle on a file opened with `MODE_NEWFILE`: `DupLockFromFH()` | refused, the lock is exclusive |
| **V2** | the same with `MODE_READWRITE`; `OpenFromLock()`; the first handle closed | the second one is valid, **with a position of its own** |
| **V3** | console, `PIPE:`, `NIL:` | refused, or not known |
| **V4** | the same program on AmigaOS 3.1 | as V1 to V3 |
| **W1** | `updatestdio()` after `dup(1)`, upstream | the copy follows to the new output, as in F113 b |
| **W2** | the real `find -exec`, whose child fails to `exec()` | with the block of the child lost: a wrong or damaged name in a later message of the parent |
| **W3** | missing memory, `scant` | no block wrong |

**What would refute T-1:** a transfer that both sides intend and that none of the six can say, or only at a price that nobody would pay.

## 3. Results

[Output](evidence/part-2/transfer-and-loans.txt). Hosted x86_64 with one CPU; [the other targets](#7-the-reduced-matrix) below. One run each unless said.

| | |
| --- | --- |
| **U1, U2, U4, U7** | **held** |
| **U3, U5** | **held:** with `realloc()` on receipt the block is whole, 5000 of 5000; without it lost. *Unchanged AROS: lost in both, as in U1 and U4* |
| **U6** | **held** for a thread of `pthread_create()`. *Unchanged AROS loses it (20 of 5000)*. A task made with `CreateNewProc()` got its block too, and crashed afterwards: its code had gone with the program. That is a fault of the test |
| **V1, V2** | **held** on AmigaOS 3.1 and 2.0, and on AROS with `RAM:` |
| **V3** | **refuted for AROS:** `CON:` and `NIL:` do give a second handle there. On AmigaOS they refuse, but `Open("*")` at the same console works |
| **V4** | **held** but for that |
| **W1** | **held:** after `updatestdio()` the copy made before writes to the new output, *upstream and ours* |
| **W2** | **held, and worse: the parent crashes** ([5](#5-the-child-of-vfork-our-rule-is-refuted-by-a-real-program)) |
| **W3** | **held:** 16 allocations failed in turn, 8 openings refused, no block wrong, nothing left behind |

## 4. How a transfer is said

> **Corrected the same day** ([rights before mechanisms](rights-before-mechanisms.md#2-what-the-operations-mean-and-what-they-do-not)): `realloc()` replaces an object and says nothing about whose it is. As a word for transfer it made a program lose its own block, and is withdrawn. Keeping a library open and a reference of one's own are not transfers either. *Read the table below as ways to be safe.*

**No new interface is needed for the cases we know.** In each, the party that knows has a word already:

| Transfer | Who speaks | By what | Price |
| --- | --- | --- | --- |
| a library hands a block to its client | nobody needs to | it was asked for in the client's name | none |
| a program hands it on to another (`keepx h`) | the receiver | `realloc()` on receipt, *or* it opens the library and keeps it open | none |
| a library gives from a stock (`keepx s`) | the library | `realloc()` when it gives | none |
| a library keeps another library's block | the library that keeps it | it keeps the other one open (G1), or `realloc()` in its own name | none |
| a library keeps a client's block (F85) | the library | a copy of its own; or a function of its own that allocates, as libpng asks for | a copy |
| memory between programs | both | `AllocVec()`: it belongs to whoever has it | none |
| a file | who wants to keep it | `dup()` | none |
| a file handle of DOS | who creates the process | `NP_CloseInput`, `NP_CloseOutput` | none |

**Why `realloc()` is no trick.** By ISO C it ends one object and gives a new one. *Who asks for the new one is who calls.* So the word had this meaning already; the system only did not listen when the block stayed in place. The change writes one word in the block. *Elsewhere the same call does no harm.*

**Its limits, not to be hidden:**

- It does not take a block out of the memory where it lies. A **program's** block still goes with the program (F85), a child's `realloc()` of its parent's block stays the parent's.
- One has to know the size, and to know that one may say it. *No existing program does it for this purpose.* It gives the careful a word; it does not save who says nothing.
- **The stock is the honest case against us:** a library that keeps blocks ready, and gives one that was asked for in another client's call, does nothing unusual. Its block is lost once both that client and the library are gone. *Unchanged AROS loses it too, so nothing gets worse;* but G3 by its words would keep it.

**Against the archaeology and the parallels.** 1996 noted *for whom*, and marked what was borrowed; that is "who asks". 2001 noted *where from*, so that anyone could free; it lacked the word for *from now on mine*, and so depended on the first owner to live. COM and NetWare let the receiver's side speak through the choice of the allocator. **All agree in one thing: a transfer is said by a party, and never found out by the system.** Classic DOS adds two forms of its own: used up by success, and stated at the handing over.

**T-1 holds for these cases;** it would fall by a transfer that both sides mean and none of the words can say. **T-2 holds as an experiment.** *Whether the documentation of `realloc()` may promise this is the owner's.*

## 5. The child of `vfork()`: our rule is refuted by a real program

GNU `find` 4.11.0 was [built](../tests/part-2/find.sh) with the port of contrib and run (`-exec` of a command that does not exist, with a name longer than 256 characters). [One change of ours](#8-limits): how it remembers its directory, for it does not start otherwise on the AROS of our base, unchanged or not.

| Memory of the child | Same name twice | Names of growing length |
| --- | --- | --- |
| unchanged AROS: the program's | right | **right** |
| slices 1 and 2: its own, gone with it (*run as value 17 of slice 3*) | **crash** | - |
| slice 3 as proposed: its own, *asked for by the child* | right, *by luck* | **crash** |
| kept for the parent (value 1) | right | right |
| **the program's (value 8, new)** | right | **right** |

The child puts a block into a static table; the parent, or the next child, goes on using it. **So a behaviour that works in AROS today is broken by slices 1, 2 and 3 as they were.** In [slice 3, section 12](slice-3.md#12-the-child-of-vfork-three-things-to-be-kept-apart) we had it as a possibility. It is a fact.

**What we had confused.** We took the child for a program because it has an end of its own. But until `exec()` it runs *the code of its program, on its data*. The manuals of BSD say what is shared and what is not: the child ["borrows the parent's memory and thread of control"](https://man.netbsd.org/NetBSD-6.1.1/vfork.2) until `execve()` or its exit, and it has [copies of the file descriptors](https://www.man7.org/linux/man-pages/man2/vfork.2.html). Perl says it from practice: ["free any memory malloced by child on vfork"](https://github.com/Perl/perl5/blob/perl-5.8.0/util.c#L2168).

| | Child of `vfork()` until `exec()` |
| --- | --- |
| **files, `umask()`, exit functions** | a state of its own, begun as a copy |
| **memory** | *the program's:* it asks in the name of the program |
| **after `exec()`** | another program, with everything of its own |

With that, F, T and `realloc()` are whole without any rule about custody, and no transfer has to be said: **nothing changes hands.** *Price:* what a child forgets stays until the program ends (200 children, 30000 bytes each: 6800 KB). So it is on unchanged AROS, and by the BSD manuals it can not be otherwise.

**It contradicts a promise in our own tree:** the text of 2013 says that the child's memory goes at `_exit()`. Unchanged AROS has not kept it since the split of that year. *Which of the two is the contract stays the owner's.* We now find the evidence on the side of the shared memory, by three independent grounds: what `vfork()` means elsewhere, what AROS does, and a real program.

*Caution:* the new reading was found after the crash, and it fits because it was made to. What speaks for it is that it is the older contract, and not our invention.

## 6. F113: what DOS knows, and what follows from it for the CRT

**What DOS has for the validity and the end of a handle** (read; and run where [V1 to V4](#2-predictions) say so):

| Fact | Where | Good for |
| --- | --- | --- |
| **a handle has one owner, who closes it** | `Close()` gives back the structure itself | there is no count, and no way to ask afterwards |
| **who closes a standard stream is said when a process is created** | `NP_CloseInput` and its like, kept in `pr_Flags` | custody is *stated*, once, by the giver |
| **a mark in a closed handle** (`fh_Func3 == -1`) | private to AROS, written just before the memory is freed | finding faults. *Not a sign of validity:* to read it, one reads memory that has gone. `streamSane()` in `createnewproc.c` does so, and says itself that it is a safeguard against damaged handles |
| **how many use a file or a console** | the handler, by `ACTION_END` | keeps the *object* alive, not the handle |
| **a reference of one's own** | `DupLockFromFH()` and `OpenFromLock()`; `Open("*")` | *the way to outlive a loan* |
| **a program begins and ends** | `RunCommand()`, and in the slices the end of a run | *the way to know that a loan is over* |

**A reference of one's own, by kind of handle:**

| | AmigaOS 2.0, 3.1 | AROS |
| --- | --- | --- |
| file by `>` (`MODE_NEWFILE`, exclusive) | **refused** | refused; *the hosted file system grants it, against the classic rule* |
| file by `>>` (`MODE_READWRITE`) | yes, with a position of its own | `RAM:` yes; **`SYS:` of the native PC and AArch64 guests: the file system does not know the packet (209)** |
| console | by `Open("*")` | yes |
| `NIL:` | refused; nothing is lost | yes |

**What follows:**

1. **No new notification is needed.** What is missing is not a message about a handle. The handle was lent *to a program, for its run*, and DOS says already when that is over. `Close()` would be the wrong place: it does not know to whom anybody has lent anything, and would have to learn it for the CRT alone.
2. **The consequence is the CRT's:** it alone knows that a number of a library still rests on a handle that was lent to another program.
3. **What the CRT may then do** is where a decision is due. In section 10.4 of slice 3 we refuted *ending the loan with the run*, because the Shell's output may live on. The refutation stands for one form only:

| At the end of the run, a copy that is left | Living console | Script with `>` | Next program's output hit? |
| --- | --- | --- | --- |
| nothing (today) | works | works | **yes** |
| always `EBADF` | *lost* | *lost* | no |
| **takes a reference of its own where DOS grants one, else `EBADF`** | works | *lost* | no |

The third uses only what DOS offers since 2.0, puts nothing into DOS, and is no rule about one case: *whoever wants to outlive a loan takes a reference of its own, and who can not has none.* It is still **not chosen**; *built since as [an experiment](rights-before-mechanisms.md#5-the-end-of-a-loan-is-not-the-end-of-the-resource-f113)*. Against it: a line that a library writes into the output of a living script with `>` would end, which works today, and depends on the file system. *That is a behaviour to be weighed under principle 12, by the owner.* Until then the present state stays: the copy is good as long as the lender keeps the handle open, and the CRT can not see when that ends.

**`updatestdio()`** has the pattern of F113 b in upstream, run (W1): it writes the new handle into the object that a copy shares. *Not touched.* The same correction would do: another object for the place.

## 7. The reduced matrix

Slice 3 with value 10: *asked for*, and the child in its program's memory.

| | x86_64 hosted | m68k | AArch64, SMP | native PC, SMP |
| --- | --- | --- | --- | --- |
| transfer said, not said (`keepx h o t s r`) | as predicted | the same | the same | the same |
| child: `realloc()`, F, T | whole | whole | whole | whole |
| child: `exec()`, number of a file, `umask()` | right | right | right | *no statement:* hangs, unchanged AROS and slice 2 too |
| thread after `main()` | whole | whole | whole | *no statement, no `RAM:` in that guest* |
| place and object (`musedos`) | right | right | right | the copy works; *`SelectOutput()` not run* |
| library's output and `umask()` (`muse`) | - | right | right | right |
| missing memory (`scant`) | 0 wrong of 16 | 0 of 2, *says little* | 0 wrong of 16 | - |
| **transfer, end of a holder, unloading at one moment** (`crace`) | one CPU | - | 280 rounds: 0 wrong, more than one CPU at the barrier in 63 of them, all four used | 120 rounds: 0 wrong, four CPUs in every round, 0 bytes stay |
| histories (`play`), chains (`chain`) | nothing of G1, G2, G3 lost; 0 kept for nobody | - | - | - |
| real `find` | right | - | - | - |

**Suite 2.7** on x86_64, one run: *no verdict differs from slice 2,* 134 pass, 25 fail, the same ones. *It does not tell these rules apart: it did not see the fault that `find` found.*

**Not explained, or not shown:**

- In the first of six runs of `crace` on AArch64 1.2 MB were missing at the end; in the others, one in the same guest, 0. *Origin not known.*
- One PC guest stopped while it started, in the task of the disk driver, before anything of ours ran. The next one ran.
- **The PC guest has no `fd.library`,** and there the library got number 3 for its copy, not 63. *So slice 2's rule that a library's numbers and a client's never meet rests on `fd.library`.* Without it the same number can mean two files, and which is meant depends on who calls. New: F115.
- 3 KB for each round of `crace` stay on hosted x86_64, on unchanged AROS and *without touching any library* too: not ours.

## 8. Limits

Few runs; SMP in emulation; our own test libraries but for `find`. `find` was changed in one place (`save_cwd()`: AROS of our base does not open `"."`). The `realloc()` of a transfer was tried between programs and one library, not in a real one. `realloc_nocopy()` was not changed. The third way for F113 is not run.

