# Two blocks that change hands: whose contract is it?

2026-12-28, asked by the owner before step 5. The two cases that step 4 leaves open:

- ***c2*:** a library's block goes from A to B, B never opened the library, A ends, the library is unloaded, B uses the block.
- **F85:** a library keeps a client's block, and the client ends.

**Contracts first. No code and no interface changes here, and no alternative is taken as decided.** What a ROM does is evidence about Exec, *not* about `malloc()`.

## What is written

| Layer | Source | Says |
| --- | --- | --- |
| **Exec** | RKRM *Libraries*, 3rd ed., ch. on memory | the system "has no idea what memory has been allocated by any task"; a block not returned "will be lost until the Amiga is reset" |
| | the same, on `tc_MemEntry` | "The RemTask() function automatically frees all memory found on tc_MemEntry": by *statement* only |
| | the same, `EXPUNGE` | a library gives back "memory resources that were reserved during initialization" when it is removed |
| | the same, general | "check your development language manual and startup code; some items may be closed or deallocated automatically for you": **it sends us to the C library** |
| **DOS** | the same, general | "When your program exits, you must give everything back ... the system will not do it for you automatically" |
| **ISO C** | 7.22.3 | an allocated object lives from the allocation until the deallocation. It speaks of *one program*; of libraries that are loaded, and of other programs, nothing |
| **AROS** | autodoc of `malloc()`, `calloc()`, `realloc()` | if you do not free it, "the memory will be freed for you **when the application exits**". *Nothing about a library that allocates* |
| | `fdb65cc756`, 2001, message of the author | another process may free a block, "with the limitation that the other process must be still alive when its memory get freed" |

## What C libraries do (*read*, not run)

| | Whose memory | Goes when |
| --- | --- | --- |
| libnix (`e7bfc56`) | a list in the data of *each program and each library* | the exit function: end of the program, expunge of the library |
| clib2 (`c026659`) | the same, a pool | the same |
| ixemul (`0d45445`) | a list for each process | end of the process |
| clib4 (`103c95f`) | for each process; before that one for the system, "accumulating ... until the last clib4 process terminated", which was given up | end of the process |
| AROS, 2013-09-08 to 2026-10-25 | a pool for each opening of `stdc.library` | that opening is closed: end of the program, expunge of the library |
| **AROS since `5e23fd2970`, 2026-10-25** (#1809) | a pool for each "program", found by the *task* | the last base on that pool is closed |

#1809 names its aim: the bases *of one program* shall share. What a library gets that is set up in the task of a client, or in that of `lddemon`, is not mentioned. **Hypothesis: that m68k keeps the block of c2, and that x86_64 sometimes keeps the one of F85, are side effects of #1809, two months old, and no contract.** To be tested, not assumed.

## Runs and predictions, before running

1. **`hand` on the same base with only the pool of before #1809**, x86_64 and m68k, and on an old published m68k system if one runs.
   *k* (c2): whole while loaded, **lost at unloading, on both**. *m* (F85): **lost, on both**, whoever loaded the library. *u*: 0.
2. **Exec on AmigaOS 2.0 and 3.1, and AROS m68k, the same binary**, no C library. The library's `AllocMem()` block after A's end and the unloading: whole. The client's: whole. A block on A's `tc_MemEntry`: gone with A.
3. **A classic C library, the same places:** the source of libnix's `malloc()` in library and client. Library's block: whole while loaded, lost at unloading, *also if B had opened the library and closed it*. Client's block: lost at its end.
   *This shows what one implementation does, and nothing about a contract.*
4. **The hypothesis on missing memory** (`hand q`). A library closes its `stdc` itself after its set-up and stays loaded; a client opens it, the record of the holder can not be allocated; the library gives him a block it has; it is unloaded while he lives.
   With the record: whole. **Without: lost, while the client is alive.** *If so, a defect of step 4.* Unchanged and before #1809: lost earlier, when the library closes `stdc`.
5. **On several CPUs, in AROS** (AArch64, four): the last block is freed, the last holder ends and the library is unloaded, at the same moment, several hundred rounds, with times taken so that the overlap is *shown*. Nothing lost, nothing crashes, 0 bytes stay.

If a prediction fails, it stays here and the result is set beside it.
