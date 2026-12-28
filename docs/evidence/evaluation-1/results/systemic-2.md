# Part 2: the contract, and my architecture under it

A mark at the end of a paragraph or list item covers all of it. I ran nothing, so nothing is marked **tried**. My part 1 proposal is called "B" here.

## 1. Understanding

**In my own words.** A library may give memory to those who opened it. The system never learns which opener has which block, so every opener counts as a possible holder. An opener remains one until the last activity in its name is over, even after it closed the library, and even after the library was unloaded. Until then the memory must stay. After that it must go, with its bookkeeping. The bookkeeping must never cause a failure, a wait, a leak or a wrong answer, least of all when memory is short. (derived)

**Terms that are unclear or can be read in two ways** (all derived):

1. **"In whose name".** A task calls library A, and A calls `OpenLibrary("B")`. Is the opener the program, A, or both? The whole contract rests on this term, and it is not defined.
2. **"Nobody works in that name any more".** Do child processes count? pthread workers clearly do. A process made with `CreateNewProc()` may be a helper or an independent program.
3. **H3, "unloaded".** If the library is loaded, its C runtime closed and all holders gone, H3 does not require release. The owner's later sentence does ("nor may memory be kept without limit").
4. **H3, "with the last block".** Must the account go while the library is still open and may allocate again? I read: no, only once the runtime is closed.
5. **H4, "nothing grows".** Does this mean the accounts, or also the forgotten blocks? See point 3.
6. **H5.** The first sentence speaks of outcomes, "by the point" speaks of places where an allocation can fail. These are different promises.
7. **H7, "does not wait".** Is a short spinlock a wait? Is freeing 10,000 blocks under `Forbid()` a wait? I read: no sleeping, and no dependence on another task's progress except short lock sections.
8. **H9.** 5 KB per block, or per library with forgotten blocks? I aim at per block.

## 2. Premises

| Assumption not stated | Status | Without it |
|---|---|---|
| Every opening has exactly one owner, and it can be known | **Doubtful** | H8 has no defined meaning for some openings |
| Opener = possible holder | Choice, a good one | One would need per-block information, which existing code does not give |
| Every owner ends, and the end can be noticed | Necessary | Memory held for a loader task or a ROM module stays until reset |
| All memory from a library's `malloc()` may have been handed out | **Choice, with a price** | A library could say "this is private", which could go at close |
| A holder uses the block only as data | Doubtful | If the block contains pointers into the library's code, keeping it whole does not help after unload |
| Unloading must stay possible while blocks are out | Choice | One could simply keep the library loaded |
| The system may stay silent about forgotten blocks | Choice | A debug report would find the real defects |
| The unchanged system is a good yardstick for H5 | Doubtful | It "succeeds" in some cases by freeing memory that is still in use |

(all derived)

## 3. Together

### 3.1 Two conflicts that no design can remove

**Conflict 1: handed-out against private memory.** Program P stays alive. It loads library A, calls it, and unloads it, 1000 times. Each time A leaves one block behind.

- In history X, A gave the block to P. H2 says all 1000 blocks stay.
- In history Y, the block was private and forgotten. The unchanged system frees it at close when A has a memory context of its own, because the pool is deleted with its last base (read: `malloc.c`, `__exit_memstuff`).
- To the system X and Y look the same: the same `malloc()`, the same open and close.

So a design either breaks H2 in X, or keeps memory in Y that is freed today. In Y, H4 read as "also blocks" fails, and so does H5's first sentence, since a loop that ran forever now runs out of memory. In X, H2 and that wide reading of H4 contradict each other directly. (derived)

The way out is to read H4 as "accounts, and nothing without a block", and H5 "by the point". H9 supports this, because it accepts that a forgotten block "rightly stays". The other way out is one more piece of information from the library. (derived)

**Conflict 2: exact names against silent code.** A calls `OpenLibrary("B")` in P's task. In one history A keeps the base for itself. In the other it does so for P. Task, call address and arguments are the same. Counting only P may break H2, because A outlives P. Counting only A may break H2 the other way. Counting both breaks H8. The same holds for a child process whose creator does not say whether it belongs to them. (derived)

So H8 can not be met as a truth about intentions. It can be met as a **rule**: *the name is what has been declared; without a declaration it is the current run of the task, and during a module's own Init, Open, Close and Expunge vectors it is the module.* The contract needs such a sentence.

### 3.2 With those readings, all of it can be had

The hard part is H5, H6 and H8 together: an exact relation "who opened what", with no new allocation and no memory needed at opening time. This is possible. (derived, whole construction)

- Call every run, task, loaded module and account a **party**. Each gets a small number, reused only after its end, and a birth serial.
- For each pair of parties, two bits are enough: "a opened b" and "b opened a".
- **The younger party of a pair stores the bits.** At its birth it already makes an allocation. That allocation grows by two bits for every number then in use.
- When any opening happens, both parties exist, so the younger one exists, so the bits exist. Opening is setting a bit. It can not fail, and repeating it changes nothing.
- **Race of two births:** a party announces its number under a lock *before* it allocates, with a temporary node on the creator's stack. Whoever announces second sees the first. No retry is needed. If the allocation fails, the number is given back.
- **End:** clear all bits of that number, then release the number. This needs only a walk.

The allocations to grow exist: `Exec_InitETask` allocates an `IntETask` for each task, and `NewAddTask` already fails if that fails; `RunCommand` allocates a stack for each native command; `MakeLibrary` allocates each base; `__init_memstuff` allocates the memory context (read: `exec_util.c`, `newaddtask.c`, `runcommand.c`, `makelibrary.c`, `malloc.c`).

With 500 parties this is about 125 bytes for the youngest. With 40 on a small m68k it is 10 bytes, plus a node of perhaps 40 to 80 bytes. (derived; node size guess)

### 3.3 Minimum information

| Information | Needed when | Who can supply it |
|---|---|---|
| Current name of the calling task | At or before the opening | `RunCommand`, `CreateNewProc`, exec around a module's vectors |
| A new task belongs to an existing name | Before the creator can end | Only the creator: pthread, vfork code, or a rule |
| End of a task or run | At that moment | exec, `RunCommand` |
| End of a loading | Before its base is freed | The module's expunge code (genmodule) |
| Which account a block belongs to | At `malloc()` | stdc, from the current name when the runtime was opened |

Nothing smaller will do: without the first line H8 is empty, and without the second H2 breaks for threads. (derived)

## 4. My architecture under the contract

### 4.1 B as delivered does not satisfy it

- **H1, H2:** B's owner is the program or library that *allocates*. The openers of a library are recorded nowhere, and the pool dies when the library closes.
- **H6, H8:** B keeps inference by `pr_ReturnAddr` as fallback. That is a guess, not an exact set.
- **H7:** B builds on the existing context, which uses a semaphore at close (read: `malloc.c`, `__exit_memstuff`).
- **H9:** B keeps pools. An ordinary puddle can grow to about 64 KB and is returned only when completely empty. An oversized puddle's tail serves small blocks, so a 16-byte block can hold a puddle made for a megabyte (read: `memory.c`, `InternalAllocPooled`, `InternalFreePooled`).
- **Placement:** B stores everything in `stdc.library`. That library may be gone when the last holder ends. Keeping it loaded for one forgotten block would cost more than 5 KB if it came from disk.

(derived, except where marked)

### 4.2 What changes

1. **Openers become part of the model.** B had owners of memory. Now there is also the relation "opened".
2. **The mechanism moves from `stdc.library` to exec.** Part 1 said that exec only reports deaths and the ROM should not know the C runtime. The second half stays true: exec keeps parties, bits and lists of blocks, and knows nothing about C. The first half I take back.
3. **Blocks of a library are no longer in a pool.** Each is its own allocation with a header: account, links, size. Programs keep their pool, because their memory ends with them.
4. **`free()` looks at the block header, not at the caller's base.** Today it uses the caller's pool, and exec raises an alert if the pools differ (read: `free.c`; `memory.c`, `InternalFreePooled`). The admitted cost of B, those alerts, disappears. The header layout must belong to exec, because a newer stdc may be loaded while old blocks live.
5. **One spinlock, no semaphore.** It is held with interrupts disabled, as `Exec_CleanupETask` already does for the slot table (read: `exec_util.c`). Memory is freed after the lock is released.
6. **Optional declaration "private"** for a library or a block. Such memory goes at close, as today. The default is "may be handed out".

### 4.3 Life of each record

| Record | Made by, when | Memory missing | Ended by |
|---|---|---|---|
| **Task party**, inside `IntETask` | exec, at task creation | Task creation fails, as today | exec, in `CleanupETask` |
| **Run party**, inside the command's stack allocation | `RunCommand` | Command fails, as today | `RunCommand` after return; or exec if the task is removed inside |
| **Module party**, inside the library base | genmodule init | Loading fails, as today | Generated expunge code, before the base is freed |
| **Account**, in place of today's context and pool | stdc, when a module first opens its runtime | Runtime open fails, as today; one allocation instead of two | See below |
| **Bits** | With the younger party | Can not be missing | Cleared at either party's end |
| **Block header** | `malloc()`, as part of the block | `malloc()` returns NULL, as today | `free()`, or the account's end |

(derived)

**Opening:** exec sets "current name opened module" before calling the Open vector. If the open fails and the bit was new, it is cleared.

**Unloading:** for each holder the bit "opened the module" is copied to "holds the account". The account is a party, so those bits exist. Then the module party ends. No memory is needed.

**Threads:** tasks that work in one name are linked in a ring. When one ends and others remain, its bits are set for a remaining member before they are cleared. The bits exist for every pair, so this can not fail either.

**End of an account:** the runtime is closed, and either no holder is left or no block is left. Whoever finds this true under the lock unlinks the account. Only that party frees it.

### 4.4 Check

| | Result |
|---|---|
| H1 | Yes, under the naming rule of 3.1 |
| H2 | Yes, blocks never move and never depend on a later allocation |
| H3 | Yes, also for a library that stays loaded |
| H4 | Yes for accounts; no for forgotten blocks, which conflict 1 makes unavoidable |
| H5 | Yes "by the point"; not for the first sentence in the strict sense |
| H6 | Yes |
| H7 | Yes with my reading; the time grows with the number of blocks |
| H8 | Yes under the rule, **not for modules without a record** |
| H9 | Yes: header, account and bits stay far below 5 KB |

(derived)

**Where it does not hold.** Hand-written libraries, and modules built with an older genmodule, free their base themselves. A linked record inside would dangle, so they get none. What they open counts for the running task. On m68k a library's init runs in the loader's task (read: `lddemon.c`, `INIT_IN_LDDEMON_CONTEXT`), so an opening made there would count for the loader, which never ends. The memory would stay until reset. That is safe under H2, but breaks H8. I have no clean answer. (derived)

**Other weak spots.**

- One allocation per block is slower and has more overhead for libraries that allocate many small blocks. (derived)
- For 68k programs under emulation, `RunCommand` allocates no stack (read: `runcommand.c`). The record would have to live in the emulator's context, which I did not examine.
- One build variant protects the memory list with a semaphore (read: `memory.h`, `__AROSEXEC_BROKENMEMLOCK__`). There, freeing itself may wait, so H7 can not hold.

## 5. Other ways

**W1: Keep the library until its last opener has ended.** Unload is refused while an opener lives. This is the strongest rival. Memory, code and function pointers all stay valid, which is more than the contract asks. No block needs a header, no memory outlives its library, and the behaviour is easy to explain. But it needs *the same relation* "who opened, who still lives", so it saves only the account. It fails H9, because one block keeps a whole library. It also takes away what low-memory expunge gives back, which may break H5. (derived)

**W2: Declared hand-over.** The library says for each block, or once for itself, that memory leaves it. Everything else dies at close. This is the only way that resolves conflict 1. It costs nothing for libraries that hand out nothing, and it puts the knowledge where it exists. Its weakness is existing code: undeclared hand-outs stay broken, and nobody notices. (derived)

**W3: Charge the caller.** A block belongs to the run in whose task `malloc()` was called. It ends with that run. There is no relation, no account per library and no growth beyond the caller's life. For a library that returns fresh results to its caller, this is exactly right. It breaks when the block is a cache shared by several openers: the first caller ends and the second reads freed memory. That violates H2. (derived)

**What would decide.** Three numbers: how many libraries hand out `malloc()` memory at all; in how many of those a holder outlives the close; and how many use shared blocks. If the first number is very small, W2 is best and my mechanism is too large. If unloading hardly matters outside m68k, W1 is best there. My way is right only if existing code must be safe *without* being touched, and unloading must remain. The contract demands both. (derived)

## 6. Hard cases

These would break most designs (derived):

1. Last holder ends, last `free()` and unload happen at the same time on three CPUs.
2. The main run ends while its thread still uses a block, and memory is exhausted.
3. `RemTask()` on a task inside nested `RunCommand()` calls.
4. The library is reloaded while a holder of the old loading lives.
5. `stdc.library` itself is unloaded before the last holder ends.
6. Low-memory expunge runs in a task that has nothing to do with the library.
7. A number or address is reused by a new owner.
8. A library opens another one lazily, during a program's call.
9. A long-living program loads a leaking library again and again.

**Case 1.** Each of the three changes its own fact under the lock: bit cleared, block unlinked, module ended. The last one to do so sees "closed, and no holder or no block" and unlinks the account. The others no longer find it. If a holder's end comes before the `free()`, the block goes with the account, and the late `free()` is a double free. Under H1 this needs a caller who holds no right, so it is outside the contract. **Holds.**

**Case 2, joined with case 4.** P's main run opened A. A was unloaded, so the account holds P's bit.

- The main run ends. Its ring has a thread, so the bit is set for the thread and cleared for the run. No allocation happens.
- Another program loads A again. This is a new module party with a new account. The old account is not touched, so the new opener does not hold old blocks, and the thread does not hold new ones.
- The thread ends and the old account goes.

**Holds**, if the thread was joined to the ring at creation. For an undeclared child process, it does not.

**Case 3.** The task's current name points to the inner run, which points to the outer run, then to the task party. `CleanupETask` ends all of them from the inside out. The records lie in the command stacks. Those stacks are not in the task's memory list, so they leak today as well (read: `runcommand.c`; `remtask.c` frees `tc_MemEntry` only). The records are unlinked first, so nothing points into them. **Holds**, with the old leak unchanged.

**Case 5.** The account and its release code are in exec. A holder that calls `free()` has a stdc open, perhaps a new loading, and the block header leads to the account. **Holds.**

**Case 8.** The opening counts for the program. If the library keeps using B's memory after the program ended, the memory is gone. **Breaks**, unless the library declares its name. No design can know better.

**Case 9.** The blocks stay until the program ends. **Correct under H2, painful in practice.**

## 7. Two questions apart

### (a) Responsible, and physically where

**Responsible.** Three parties, each for what only it can know:

- **Those who start something** (dos, pthread, vfork code, the loader) are responsible for *names*.
- **The C runtime** is responsible for the *meaning*: which memory belongs to an account, and what closing means.
- **exec** is responsible for *exactness*: bits, ends and release.

**Physically: in exec, in the ROM.** (derived)

- **Start of the system:** the first tasks and modules exist before any disk library. Parties must exist from the first task on, or older ones have no number.
- **There at all times:** an end may come when no C runtime is loaded. Code that must run then can not be in something that can be unloaded.
- **Atomicity:** ends happen inside exec's own removal path, under `Forbid()`. A hook into a library there would be fragile.
- **Several CPUs:** `Forbid()` stops only the local CPU (read: comment in `semaphores.c`, `InternalObtainSemaphore`). A spinlock is needed.
- **Life cycles:** the account must outlive the library, its runtime and stdc.

`task.resource` would be the other candidate, but it hooks into exec from outside and later in the start. (read: `task_init.c`; judgement derived)

**Who pays without using it.** Every task pays a node and some bits, every `OpenLibrary()` one short lock, and every end a walk over the parties. The open path already takes semaphores and usually allocates a node (read: `lddemon.c`, `LDRequestObject`), so I expect the lock not to be noticeable (guess). The single global lock could matter with many CPUs and very many short tasks (guess). On m68k the ROM space is the real price, perhaps 1 to 2 KB (guess).

### (b) Close, and perhaps open again, while loaded

- **Close ends the library's own use, not the holders' rights.** The base goes. The account stays if blocks are out and a holder lives.
- **Private memory** can go at once, but only if it was declared private.
- **Open again:** the same loading gets the *same* account back. Accounts can therefore not multiply with repeated openings. `free()` and `realloc()` work on old blocks as before.
- **Still closed, last holder ends:** the account and its blocks go, although the library is loaded. This follows from the owner's later sentence, not from H3.
- **No holder at the moment of closing:** everything goes at once, as today.
- **One danger remains.** A library may keep a pointer to an old block in its own static data across close and reopen. Its own right ended with the close. That is as strict as today, and I would document it.

(derived)

The account must belong to the *loading*. If it belonged to the stdc base, it would end too early. If it belonged to the library's name, it would mix the holders of different loadings.

## 8. What would refute me

1. **A pair without a cell.** Any order of births in which both parties exist and neither has the bits. A small model checker over births, ends and openings would find it. This is the first thing I would do.
2. **Birth without an allocation that can grow.** Any way to start a run or load a genmodule module with no existing allocation. Emulated 68k programs are the first suspect.
3. **Libraries that rely on their base size.** If a module frees its base with a constant size instead of the stored one, growing the base corrupts memory.
4. **A design that separates histories X and Y** without help from the library. That would refute conflict 1.
5. **Counting real use.** If no library in the tree hands out `malloc()` memory that outlives a close, the mechanism solves a problem that does not occur, and W2 or documentation is better.
6. **Fault injection:** fail the n-th allocation, for every n, on the old and the new system, in the same program. A new point of failure refutes H5 for my design.
7. **Repetition:** 100,000 loads, openings and commands with free memory measured. Any slope without forgotten blocks refutes H4.
8. **Measured cost:** if task creation or `OpenLibrary()` gets clearly slower on m68k or on many CPUs, my judgement on "who pays" is wrong.

## What surprised me

- That H5, H6 and H8 can be had together at all. I expected a conflict. "The younger one stores the bits" removes it. (derived)
- That the real conflict is elsewhere: between private and handed-out memory, which the contract does not mention. (derived)
- That H9 decides the architecture. It rules out the pool, and it rules out keeping stdc or the library loaded. (derived)
- That I had to take back a firm sentence of part 1, that exec should only report. (derived)
- That `ObtainSemaphore()` simply returns without the lock in a task that is being removed. The comment says the system is single-threaded by `Forbid()` there. With several CPUs that is not so. Any end that relies on a semaphore is therefore unprotected today. (read: `semaphores.c`, `InternalObtainSemaphore`; conclusion derived)

## What in the questions may have led me

- "Can all of it be had at once, by any design?" invites a clever proof. I may value the bit construction more than its use deserves.
- "Does your proposal satisfy it? Change it" assumes the contract is right. A smaller contract, with one declaration by the library, could give a much smaller system.
- "The life of each record" assumes records. W3 needs almost none.
- 7(a) lists start of the system, constant presence and atomicity. That list points towards exec. I believe the answer for independent reasons, above all case 5, but I was pushed in that direction.
- The contract speaks only of memory. Open files, locale data and callbacks of a closed runtime have the same problem, and I have not treated them here.