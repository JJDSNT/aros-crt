# A block of its own: refusals and lifetime

2026-12-28. Two questions of the owner on [where the record lives](where-the-record-lives.md). *Is "no new refusal" a property of the allocators, or luck of the experiment? How does this way keep the life of the record apart from that of the task?* **Models and reading. No choice is made here.** [Output](evidence/part-1/record-room.txt), [program](../tests/part-1/lean/monotone.c).

## In short

1. **It is a property, and it can be proved, but for less than we had said.** Proved: *the record is never the reason of a refusal*. Not true, and never claimed by the numbers: *nothing is refused that was granted before*. The larger thing can fail for the bytes that the record took.
2. The property belongs to **each allocator**, not to `AllocMem()`. No document promises it. AROS's two have it. An allocator with cells for small sizes does not.
3. **We found situations in which it does not hold:** a handler that judges by size, and foreign allocators. *A third, 68k programs under emulation, [was a mistake of ours](limits-of-aros.md#a-correction-found-on-the-way).* So our sentence *"those lines never run, except in a test"* was wrong, and is corrected.
4. The life of the **memory** is independent of the task by construction, under five conditions. The **logical end** of the owner is not, and must not be.

## 1. The property

> **If `n` bytes are refused, more than `n` bytes are refused as well,** at the same moment and with the same flags.

From it follows: if the record is refused, the larger thing would have been refused in its place.

| | Why | Checked |
| --- | --- | --- |
| **TLSF**, all targets but m68k | the search begins at a class that never falls when more is asked for, and takes any block from there upwards | all 8 388 607 sizes up to 128 MB, 0 wrong; every size in 6000 states, 1573 million questions to `tlsf.c` itself, 0 wrong |
| **first fit**, `stdAlloc()`, m68k | it walks the whole list. A chunk that is large enough for more is large enough for less. Its index is only a hint: without success it is emptied and the walk repeated | *read*; model of first fit earlier |
| **several regions of memory** | each is asked in turn, each has the property | two regions, 0 of 12 687 |
| *control:* cells for small sizes | the cells can be used up while large blocks are free | **found out,** 3008 times |

**Fragmentation** can not break it: the proof makes no assumption about the state of memory. *That is the difference to the 60 000 states we had shown.*

**Alignment** can not, as long as both ask for the same one. Both allocators round up, and rounding keeps the order. A record that asked for *stricter* alignment than the stack would lose the property: `tlsf_malloc_aligned()` looks for size *plus* alignment.

**Concurrency** does not break it. Compare with the unchanged system *at the same moments*: each region that refuses the record when it is visited would have refused the larger request then. No common lock is needed. *Model:* other tasks act before, between and after, 0 of 12 687. It can not say what would be granted a moment *later*; that is so for every request today.

*Not run:* TLSF with 32-bit pointers (the build machine has no libraries for it), and several CPUs in AROS.

## 2. Where it does not hold

| | What happens | How likely |
| --- | --- | --- |
| **a handler for low memory that judges by size** | the handler gets the size asked for. If it helps only who asks for much, the record is refused and the stack would have been granted: **801 of 9947** in a model built for that | none of the handlers in the tree reads the size (*read*). *Third-party ones may* |
| **another allocator** put in place of `AllocMem()`, or a region with its own `mhe_Alloc` | depends on it. Cells for small sizes are usual | not on AROS as it is |
| ~~no larger request follows, for a 68k program on another CPU~~ | *Corrected the same day:* `RunCommand()` asks for no stack there, but `RunHunk()` always asks for 32 MB, with stricter demands, and fails the same way. **The property holds** | - |

The first can not be repaired from our side: the size is public, so it is a contract.

## 3. The refusal that remains

The record is granted, and what is left is too little for the stack. This is no accident either; it has an exact rule (TLSF):

> **One single free block in the whole memory serves for both, and what the record leaves of it falls below the class of the larger request.**

*Checked:* 164 of 35 598 states near the limit, all 164 foretold, none in another state. At most some 2 KB lay between what was free and what was asked for. *This is no share for everyday use:* the states are chosen near the limit.

Between the two requests other tasks can take memory. In the model with many of them the larger thing was refused in 2536 of 12 687 cases and granted *only* with the new order in 1008. **That is a shift in time, not a loss of memory:** a start a moment later meets the same today. But it does lengthen the time between beginning and having the stack, by one allocation.

*No way of keeping 92 more bytes avoids this kind.* At the end of the stack block it comes more often, [2591 against 1](where-the-record-lives.md#3-the-order). H5 allows it by its wording, *allocations may grow*, with the cost shown.

## 4. Two lives

| | Ends when | Decided by |
| --- | --- | --- |
| the **run** as an owner | the program returns, or its task is gone | the task. *Intended:* that is what the owner stands for |
| the **memory** of its record | nobody holds the owner any more | the count of holders |

"Independent of the task" is said of the second line only. Case by case (*model*, 72 000 random lives, 0 differences from the present core, 0 blocks left):

| The task | Who frees the record |
| --- | --- |
| returns, nobody else holds | `RunCommand()`: *Leave* says TRUE to it |
| returns, a library still holds | *Leave* says FALSE. `RunCommand()` forgets it, the last holder frees it |
| removes itself inside the program | `RemTask()` ends its contexts first, in the task; then as above |
| is removed by another | after exec has stopped it, whoever removes it does so |
| is gone, its address is used by a new one | the context is looked for by address *and* number of the task |

**It holds because of five things, and falls with any of them:**

1. The memory is known to nobody who frees by the task: not on its stack, not in `tc_MemEntry`.
2. It can be found *without the task*: it stands in a list of `task.resource`.
3. Only the one who is told TRUE, or the last holder, frees.
4. The function that frees it is in code that does not go away: `dos.library`.
5. Every end of a task passes `RemTask()`.

*Control:* memory that goes with the task is noticed (planted fault of the kind of F95). At the end of the stack block 1677 blocks stayed behind in 6000 lives in which tasks removed themselves; in a block of its own none.

**What it does not give:**

- **Two short gaps.** Removed by another between getting the block and entering it in the list, or between TRUE and `FreeMem()`, the block is lost: 92 bytes. The stack of that run is lost at such a removal today too. *This is what the review of [#2514](https://github.com/aros-development-team/AROS/pull/2514) said about saved slots:* nobody owns the outstanding handle. Smaller than there, as the gap does not last for the whole run.
- **A library that never lets go keeps the record.** Bounded: 92 bytes for each such run.
- **A task that crashed and is only suspended has not ended.** Then nothing comes back, today as with any of the ways.
- Nothing here has run on several CPUs in AROS.

## 5. Does history support or contradict it?

[In full](task-storage-history.md#4-against-our-present-hypotheses). *For* a record apart from the task: the saved slots were lost with the task for eleven years in `RunCommand()`, until they were made findable. *Against taking it for the only sound way:* putting a record into a block that exists anyway was **not** refuted by 2012; what failed was a block that moves and grows. And exec has had, since #2514, a place where it frees what is registered with it.

## 6. What is open before a choice

| | |
| --- | --- |
| for the owner | H5 says *no allocation is added that can fail*. This way adds one. It is not the reason of a refusal **where section 1 holds**, and section 2 names where it does not |
| to be clarified by us | a startup message from Workbench, when the record is refused before `RunHunk()` |
| ways that remain | own block; own block with the end of the stack as a way out, *which is reachable after all, by section 2*, and gives nothing where there is no stack; end of the stack block. For tasks, not for runs: [inside exec's own record](limits-of-aros.md#the-one-that-was-put-aside-too-early-the-record-of-a-task-in-intetask) |
