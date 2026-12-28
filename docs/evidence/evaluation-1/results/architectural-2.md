# Report, part 2: memory that a library hands out, and the end of those who may have it

Marks: **[R]** read (paths relative to `src/`), **[D]** derived, **[K]** known from elsewhere, **[G]** guess. I could only read. Nothing was run, so nothing is marked "tried".

**Short answer**
- The contract can be met only with a few readings, which I name in section 3.
- H6 and H8 together force one reserved bit for each pair of living owner and loaded library, made *before* the opening. That is possible and cheap.
- The harder part is not memory. It is knowing in whose name an opening is done.

## 1. Understanding

**In my own words [D].** A library gives out a block and the system does not see who gets it. So everybody in whose name the library was opened counts as a possible holder until that party has ended. As long as one possible holder lives, the block stays. When none is left, everything goes, bookkeeping included. The bookkeeping must never make something fail that works today, and it must be exact even with no free memory.

**Terms that can be read in two ways [D]:**

| Term | Reading A | Reading B |
|---|---|---|
| owner | each run of a program | also each process, thread, or loaded module |
| "in whose name" | the task that calls `OpenLibrary()` | the code that asks for it (a library working on a program's task) |
| "nobody works in that name" | `main` has returned | the last thread or detached child has ended too |
| "point" (H5) | each internal `AllocMem()` | each call that can already refuse, such as `malloc()` |
| "everything" (H3) | the heap | also the accounts, though the library is still loaded |
| "repetition" (H4) | accounts do not grow | the kept blocks do not grow either |
| "a library hands out a block" | any memory, also from `AllocVec()` | memory from the C runtime |
| "library" | a module loaded from a file | also a base that a program builds and adds itself |

I use B for owner, "in whose name", "nobody works", "point" and "hands out", and A for "everything" and "library". H4 is treated in section 3.

## 2. Premises

| Unspoken premise | Judgement | Without it |
|---|---|---|
| Every opening has a name attached. | **Doubtful.** `OpenLibrary()` gets a name and a version, no owner. | The set in H1 is a convention, not a fact. |
| Who opened may hold; who did not may not. | Necessary, as nothing else is visible. | One needs a declaration by the library, or a memory scan. |
| All blocks of a library are alike. | **Doubtful.** Internal caches and handed-out strings come from the same `malloc()`. | Only handed-out blocks would stay, and most of the problem would vanish. |
| Owners have an end that can be seen. | Necessary. True for tasks and `RunCommand()`; less clear for detached programs. | Memory would stay for ever or go too early. |
| Exactness is worth its price (H8). | A choice. | A safe over-estimate would need far fewer records (section 5, W3). |
| The set must be right without memory (H6, H8). | A choice, and a good one: low memory is when libraries are flushed. | A simple list node per opening would do. |
| Libraries rely on the runtime to clean up. | Doubtful as a rule, but real. | Every library would free its own blocks, and what remains would be handed out. |
| Long-lived owners are harmless. | **Doubtful.** Workbench or a shell may never end. | One needs a second reason to release besides "the owner ended". |

All judgements are [D].

The detached program shows how unclear "a run" is. `__startup_detach()` creates a process with both `NP_Seglist` and `NP_Entry`; the program continues there and the first process returns to the shell [R `compiler/startup/detach.c`]. `GfxControl` uses the same two tags for a helper process [R `workbench/c/GfxControl.c:147`]. In both, the child still belongs to the old run. So "a new segment list means a new owner" would be a wrong rule [D].

## 3. Together

**The minimum of information [D]**

Take *m* living owners and *n* loaded libraries.
1. Any owner may have opened any subset of the libraries, so there are 2^(m·n) possible states.
2. H8 wants the state exact, and H6 forbids an opening to look for memory.
3. So m·n bits must exist before the openings happen.
4. A pair exists from the later of the two births. Its bit must therefore be reserved by then.

Both births allocate memory today and can already fail: a task gets an ETask [R `rom/exec/exec_util.c`, `Exec_InitETask`], `RunCommand()` allocates a stack [R `rom/dos/runcommand.c`], and a load goes through an object node [R `rom/lddemon/lddemon.c`, `LDNewObjectNode`]. H5 allows existing allocations to grow. So the bits have a place: **the younger of the two pays**.

The size is small. With 60 owners and 80 libraries it is 4,800 bits, or 600 bytes; the two counts are [G].

| Information | Needed when | Who can supply it |
|---|---|---|
| who opens | at the opening | the opening code; if silent, a rule |
| birth and end of an owner | at both moments | exec for tasks, DOS for runs, lddemon for modules |
| birth and unload of a loading | at both moments | lddemon |
| to which loading a block belongs | at allocation and at `free()` | the C runtime |

**Conflicts in the literal text [D]**

1. **H5 against everything.** An allocation that grows by one byte can fail where the old one just fitted. So the first sentence of H5 can not hold for any design that stores anything. Only the "by the point" sentence is usable.
2. **H5 against H9.** Today a runtime pool has puddles up to 64 KB [R `compiler/crt/stdc/malloc.c`, `__init_memstuff`]. They grow step by step [R `rom/exec/memory.c`, `InternalAllocPooled`]. One forgotten block can pin a large puddle, which breaks H9. Small puddles repair that. But then some `malloc()` calls need an `AllocMem()` where the old system still had room in a puddle. This is solvable only if the "point" is `malloc()`, which can already return NULL.
3. **H3 against H8.** After the last block is freed, but with the library still loaded, the holder set must stay exact, because the next block may come at once. So "everything" with the last block must mean the heap, not the accounts.
4. **H2 against H4. This one is real.** A library never frees its internal cache, because the runtime did that. Workbench opens it. It is flushed and loaded a hundred times. Workbench is a legal possible holder of every block, so H2 keeps a hundred caches; H4 says nothing may grow. The system can not see that the cache was never handed out. No design without help from the library solves this.
5. **H9 against size.** A bit per older owner costs little, but it is not constant. With a 4 KB puddle and a few hundred bytes of record, 5 KB holds up to about 6,000 owners.

**Result.** Taken literally: no. With "point" = a call that can already refuse, "everything" = the heap while the library is loaded, and H4 = no growth beyond what H2 forces: yes, provided there is a rule for names. Section 4 is the construction.

## 4. My architecture under it

**Does part 1 satisfy it? No.** My proposal B had three faults [D]:
- It ended a module's memory at expunge. That breaks H1 and H2.
- It kept the context in `stdc.library`, which can itself be expunged. Its context list is static data of that library [R `malloc.c`, `__stdc_memctxs`].
- It treated the runtime's life and the memory's life as one thing.

I also have to correct a statement. I said a pool per module is too dear for a small m68k because of 64 KB puddles. `CreatePool()` allocates only a small header in the normal case [R `rom/exec/createpool.c`], and puddles grow with need. The cost argument was wrong.

**What changes.** Three notions are separated:
- **Runtime base**: streams, exit handlers, errno. Ends when the runtime is closed.
- **Estate**: the heap of *one loading* of a library. Survives the closing of the runtime, the unloading, and `stdc.library` itself.
- **Owner**: a run, an independent process, or a loaded module.

Exec keeps the accounts, lddemon and DOS report facts, and `stdc.library` becomes a client that asks for "the estate of this loading". From part 1, the rule that a library is initialised in its own name and not in its first caller's stays.

### The records

**Loading record, which is also the estate.** It holds a birth stamp, a slot number, a holder count, a "loaded" flag, one column bit per owner alive at the load, the module's own owner record, and an empty pool header.

- *Made:* by lddemon, inside the object node it allocates on the load path today. The pool header is set up in place, so no `CreatePool()` is needed.
- *If memory is missing:* the load fails, as it does today when the node fails.
- *While loaded:* the node stays. Today it can be released when unused, and then opening an already loaded library allocates again [R `lddemon.c`, `LDReleaseObject`, `LDNewObjectNode`]. Keeping it removes an old reason for failure.
- *ROM libraries:* lddemon makes their records in one walk when it starts.
- *At unload:* if the pool is empty or there are no holders, the record goes at once. Otherwise it is detached from the name and lives on as the estate. The next loading gets a new record.
- *Ends:* with the last holder, or with the last block after unloading.

**Owner record.** It holds a birth stamp, a slot number, a count of participating tasks, and one row bit for each loading record that exists at the birth.

- *Made for a task that is a new owner:* inside its enlarged ETask. *For a run:* inside the enlarged stack allocation of `RunCommand()`. *For a module:* inside the loading record.
- *If memory is missing:* the birth fails, as it can today.
- *If a library is loaded between measuring and registering:* free, measure and allocate again. Some spare room makes this rare.
- *A task born inside an owner* joins it: the count goes up by one. Its ETask still reserves the same room.
- *If `main` returns while other tasks of the run live on:* the record moves from the stack into the reserved room of a surviving task. That room is large enough: every row bit the record still needs belongs to a loading that already existed when the survivor was born. So no memory is needed.
- *Ends:* when the count reaches zero, in task removal or at the return of `RunCommand()`.

**Which bit counts?** The birth stamps decide. If the owner is younger, its row bit counts; if the loading is younger, its column bit counts. A slot number may be reused without clearing old bits, because a newer partner makes the old bit irrelevant.

**Block header.** The header is rounded up to the worst alignment and at least 8 bytes, but only the size is stored in it [R `compiler/crt/stdc/__memalign.h`, `malloc.c`]. The spare room can hold a pointer to the estate. This is necessary because `free()` today uses the pool of the *calling* base [R `compiler/crt/stdc/free.c`], which is wrong after a reload. Blocks from `aligned_alloc()` have their own header form and need the same care.

### The events

- **Opening.** After the Open vector has succeeded, and still under lddemon's object lock: set the bit if it is not set, and raise the holder count. No memory. The second opening changes nothing.
- **Closing.** Nothing changes in the accounts.
- **Owner ends.** The last participant walks the loading records once, and for each valid bit lowers the holder count. If a count reaches zero and the library is unloaded, that caller alone unlinks the estate under the account lock, and frees it after leaving the lock.
- **Freeing.** `DeletePool()` only walks and frees puddles; it takes no pool semaphore and needs no memory [R `rom/exec/deletepool.c`]. `FreeMem()` normally uses `Forbid()` and a spinlock [R `rom/exec/memory.h`]. But a comment says that managed memory of the `MEMF_SEM_PROTECTED` kind may wait [R `rom/exec/memory_nommu.c`, `nommu_FreeMem`]. For that kind, exec's existing service task must do the freeing, or H7 is broken.

### The rule for names

1. Openings during a library's initialisation or expunge: the module.
2. Rebuilt modules mark their own later openings: the module.
3. Everything else: the run or process of the current task.
4. A new task belongs to its creator's owner, unless DOS starts something independent, such as a shell or a Workbench program.

### Against the contract

| | Met? |
|---|---|
| H1, H8 | Yes for rebuilt modules. For old modules that open lazily, only as far as rule 3 is right. |
| H2 | Yes, for memory from the C runtime. |
| H3 | Yes, with "everything" = the heap while loaded. |
| H4 | Accounts yes; careless old libraries no (conflict 4). |
| H5 | Yes, with `malloc()` as the point. |
| H6 | Yes. |
| H7 | Yes, with the exception for waiting memory handled. |
| H9 | Yes, up to several thousand owners. |

All [D]. **Gaps:** libraries that a program builds itself and adds with `AddLibrary()` have no loading record, so they behave as today. Memory that a library gets directly with `AllocVec()` is outside; today nobody frees it automatically either. The m68k-emulation path of `RunCommand()`, which does not use this stack allocation, needs another place for the record.

## 5. Other ways

**W1: the library says what it hands out.** A block for the caller is allocated by a separate call, or marked when it is given away. All other memory ends with the runtime. This is the only way that attacks the cause: it uses the one party that *knows*. It solves conflict 4, needs no guess about internal blocks, and makes interfaces honest. If the receiver is named too, the block can go exactly when that receiver ends, and even memory passed on to a third party can be handled. Its weakness: old binaries say nothing, and ported C libraries call plain `malloc()` everywhere.

**W2: a library stays loaded while blocks of it are out.** One counter, no owners, no names, no stamps. H2 holds trivially, and even a block passed to a stranger stays valid. So do function pointers and static strings, which the contract does not mention but which break in the same way at unload. Its weakness: a single forgotten block keeps the whole code for ever. That breaks H3 and H9 and changes what a memory flush can win back.

**W3: wait for everybody who was there.** At unload, the estate notes the time and waits until every owner alive at that moment has ended. No bit per pair, nothing to do at openings, and **no need to know in whose name an opening was done**. A wrong name can never cause a use after free. It is much simpler, and safe on several CPUs. Its weakness: it breaks H8's last sentence, since owners who never opened the library hold it up. System processes never end, so without an exception list the estate never goes; and an exception list is again a judgement about names.

**What decides [D]:**
- If most affected libraries can be rebuilt, W1 is best, with my accounts as the net for the rest.
- If names turn out to be unreliable in practice, W3 is safer than mine, because my mistake there is a crash and W3's is only waste.
- If measured waste after unloads is tiny, H8's exactness is dearer than it is worth.
- W2 wins only if code size does not matter, so not on a small m68k.

My recommendation is my own architecture for all, plus W1 as an optional declaration for new code.

## 6. Hard cases

1. No free memory; an old owner opens a library for the first time that was loaded after the owner's birth.
2. Library unloaded; its last two holders end at the same time on two CPUs.
3. `main` returns while a thread works on.
4. An old block is given back through a *new* loading of the library.
5. `stdc.library` is expunged while an estate remains.
6. An old library, working on a program's task, opens a second library late.
7. A careless library is flushed and reloaded for ever, with Workbench as opener.
8. A task inside `RunCommand()` is removed from outside.

I go through six of them with my design. All [D] unless marked.

**Case 1.** The loading is younger, so the column bit counts. It was reserved at the load, when this owner was already alive. Setting it needs nothing. The object node is still there, so lddemon allocates nothing either. *Holds.* The library's own Open vector may still fail for lack of memory, for example to copy a per-opener base. That is an old reason, and then no bit is set.

**Cases 2 and 3 together.** Program P has a thread T. P's `main` returns. The participant count goes from 2 to 1, so P has not ended; the record moves into T's ETask before the stack is freed. The library was unloaded earlier and its estate has two holders, P and Q. Now T is removed on CPU 0 and Q on CPU 1. Each lowers the count under the account lock. One sees 1, the other sees 0. Only the second unlinks and frees. *Holds.* The dangerous moment is the move: anyone who finds the owner through T must see either the old or the new place. So the move and the change of all owner pointers must happen under the account lock, which costs a walk over the run's tasks.

**Cases 4 and 5 together.** Loading 1 gave P a string. It is unloaded and loaded again as loading 2. `stdc.library` was flushed in between and is fresh. P calls the library's free function. The header names estate 1, and exec still has it. The block goes back there, the pool is empty, the estate goes. *Holds*, but only if the header form is a fixed rule between all versions of `stdc.library`. That is a new binary interface which did not exist before.

**Case 6.** Old library A opens B lazily during a call from program P, and keeps a block of B in its static data. By rule 3 the holder is P. P ends and B is unloaded. The estate goes, and A holds a dead pointer. ***My design breaks here.*** It is no worse than today, where the memory dies at the latest with B's runtime, but it is not H1. Looking at the return address and asking which module's code it lies in would help often, but not when a shared stub or a patched `OpenLibrary()` lies between. The safe variant is to enter *both*, P and A, when it is unclear. That breaks H8 in the harmless direction. I would choose it.

**Case 7.** One estate per round, all legally held by Workbench. ***Mine breaks H4 here,*** as every design without W1 does.

**Case 8** I leave open. Today the stack allocation of that `RunCommand()` is lost, as the code after the call never runs. My record would lie in it. The end would still be seen in task removal, so the holder bits are released, but the stack stays lost as before.

## 7. Two questions apart

### (a) Responsible, and where?

These need not be the same party [D].

- **Responsible for the rule** "who may hold, and until when": the system level, as one written rule. Not the C runtime: it does not see openings of other libraries, nor the ends of tasks.
- **Responsible for facts:** DOS for what a run is; lddemon for what a loading is; `stdc.library` for which estate a block belongs to.
- **Physical place:** a small private part of exec.

| Criterion | exec | lddemon | stdc.library |
|---|---|---|---|
| there from the start | yes | later | when first opened |
| always there | yes | yes | no, can be expunged |
| sees every task end | yes, `Exec_CleanupETask` under `RemTask()` [R] | no | no |
| sees loads and unloads | must be told | yes | no |
| has the needed locks | yes | semaphores, which may wait | semaphores, which may wait |

There is a precedent: exec already keeps saved task storage in the ETask and frees it with the task [R `rom/exec/etask.h`, `struct TaskStorageSave`].

**The cost for those who do not use it** is one bit per pair, some constant bytes per task and per loaded library, one bit test per opening, and one walk over the loadings per ended owner. No program that ignores the feature gets a new call or a changed structure that is public.

**The objection** I take seriously: exec learns about libraries' heaps, which is not its business. So exec should know only "a thing with holders, and what to do when none is left". That it is a C heap stays the knowledge of `stdc.library`; but the release action must be exec's own pool deletion, never a function in a library that may be gone.

### (b) The runtime is closed while the library stays loaded

- **The blocks stay** where they are. Closing ends streams, handlers and locale, not the estate, because the estate hangs on the *loading*.
- **No blocks left:** the heap has already gone back to the system. An empty puddle is returned at once [R `rom/exec/memory.c`, `InternalFreePooled`]. The record remains, being part of the node.
- **Opened again:** the new runtime base finds the same estate. Old blocks can be freed, and nothing doubles however often this is repeated.
- **Runtime closed and no holder alive:** the heap can go although the library is loaded. No right justifies it. The library's own claim ended when it closed the runtime, as it does today.
- **Runtime open and no holder alive:** the heap must stay, since the library's internal blocks lie in it.
- **Unloaded:** the holders alone decide.

So the runtime's closing is an *event* for the memory, not its end. Today it is the end: when the last base of a context closes, the pool is deleted [R `malloc.c`, `__exit_memstuff`]. If the library shared the program's context, the pool instead lives as long as the program's own base. The life of a block today therefore depends on who was the library's first caller, and that is hard to defend.

## 8. What would refute me?

1. **Names.** Log at each `OpenLibrary()` the calling code's module and the current run, on a normal desktop day. If the two disagree often in old modules, my rule 3 fails, and W3 or the "enter both" variant is better.
2. **The bound.** A design that meets H6 and H8 with fewer reserved bits than pairs. That would show an error in my counting.
3. **The value.** Flush and reload all libraries many times with Workbench running, and measure kept memory. If it grows strongly, conflict 4 is the main problem and my architecture treats the smaller one.
4. **H5.** Make each `AllocMem()` fail in turn, on the old and the new system, and compare which *calls* fail. Any call that never refused before and now does refutes me.
5. **Small puddles.** Measure `malloc()` speed and fragmentation on m68k and x86_64. If 4 KB puddles are clearly worse, H9 is paid for by everybody.
6. **The move of the owner record.** Look for a run whose surviving task was not born in it. One case, and the record has no safe place.
7. **Several CPUs.** Ends, unloads and `free()` at the same time under load, with freed memory overwritten.
8. **Classic behaviour.** A classic program that relies on the exact size of a task's or `RunCommand()`'s allocations, or which builds its tasks in an unusual way.

**Least certain:** the rule for names (case 6), the move of the owner record, and the claim that all births can be served from existing allocations; I have not checked every path by which a task or library can be born.

## What surprised me

- Exactness without memory is not a matter of clever code. It has a hard lower limit, and that limit is cheap.
- Opening an already loaded library can already fail today for lack of memory in lddemon. The contract is here stricter than the present system.
- My cost argument in part 1 was wrong; I had judged pools by their maximum size.
- The memory question is mostly solvable. The question "in whose name?" is not, for old binaries. The contract uses it as if it were given.
- H2 and H4 collide through ordinary careless libraries, not through exotic races.

## What in the questions may have led me

- "The life of each record: who makes it, when, who ends it" assumes that records are the answer. It pulled me to accounts and away from W1, where the library simply says what it gives away.
- The contract defines the holder by *opening*. I took that over and improved the bookkeeping, instead of asking longer whether opening is the right sign.
- Question 7(a) lists "being there at all times" and "atomicity". That list almost spells "exec". A list with "least knowledge" or "easy to replace" would favour lddemon.
- Question 7(b) suggests that closing the runtime and unloading are two events. I had mixed them in part 1, and I can not say whether I would have separated them alone.
- "Can all of it be had at once?" invites one to find conflicts. Conflicts 1 and 3 are partly matters of wording; 2 and 4 are, I think, real.