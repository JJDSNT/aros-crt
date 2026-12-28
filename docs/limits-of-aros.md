# Limits of AROS that shaped our choices

2026-12-28. The owner added a principle ([16 in the working agreement](../AGENTS.md)): *the present code of AROS is neither an oracle nor an unchangeable restriction.* This page goes through what we had taken as given. **Reading only; nothing is proposed to upstream, nothing is chosen.**

## The three kinds

| | Test | What we may do |
| --- | --- | --- |
| **I, intrinsic** | would it hold in any system with the same task? | respect it |
| **C, contract** | can a legitimate program, classic or AROS, rely on it? | keep it ([principle 12](behavioural-compatibility.md)) |
| **P, of the present code** | neither of the two | ask whether it is needed, justified, or can evolve |

*"P" is no permission.* Something contingent can still be good, and changing it costs others something.

## What we ran into

| Limit | Kind | Why | What it had decided for us |
| --- | --- | --- | --- |
| to know *who* holds needs at least a bit for each pair of owner and library | **I** | states that differ must be represented | the [one incompatibility](step-5-contract.md) with H5 by the byte |
| a block whose address others keep can not move | **I** | [history, 2012](task-storage-history.md) | growing part apart from the fixed one |
| a stack without memory protection can be overrun | **I** on m68k without MMU; *P* elsewhere | hardware | the place beside the stack is weaker |
| a pointer does not say who holds it; blocks may be handed on | **C** | programs do so | H1 is a set of who *may* hold |
| memory of a task is not freed at its end, unless it is in `tc_MemEntry` | **C** | classic exec | the end of an owner needs somebody to tell it |
| `RemTask()` of another task runs no code of that task | **C** | classic exec | `owner_TaskGone()` |
| a library may be unloaded under `Forbid()`, when memory is short | **C** | classic exec | H7, an end does not wait |
| a handler for low memory sees the size asked for, and may judge by it | **C** | `memh_RequestSize` is public | the property of the allocators has this exception *for good* |
| exec frees the record of a task without asking whether somebody needs it | **P** | `IntETask` is private; since #2514 exec already frees what is registered in it | we had ruled out this place. *See below* |
| the entry of a task in `task.resource` may be missing, and tasks older than it have none | **P** | failure is ignored; order of start | "not alone" for tasks without an owner |
| on m68k that entry has at most 140 bytes | **P** | follows only from our rule of the order, *not from AROS* | "J does not fit there" |
| opening a loaded library allocates (F90) | **P**, *and against the classic system* | Kickstart 2.0 and 3.1 open again without | ways that need memory at the opening |
| `lddemon` waits for semaphores under `Forbid()` while unloading | **P** | *that* it unloads there is C, *how* is not | part of the design of the end |
| a slot number that is used again reads the old value (F25) | **P**, a regression of 2012 | | slots are no safe carrier |
| `RunCommand()` has no record of a run | **P** | | the search for a third place |

*Not examined:* freeing a part of a block frees all of it with TLSF. Whether classic programs may rely on the other is a question of its own.

## The one that was put aside too early: the record of a task in `IntETask`

It was named in the [contract of step 5](step-5-contract.md) as possible, and then dropped with *"only if exec is changed to ask"*. That is a cost, not a reason. By reading:

| | Entry in `task.resource` | Inside `IntETask` |
| --- | --- | --- |
| there for every task | no: not for older ones, and only if its failure is no longer ignored | **yes, without exception** |
| a new reason of refusal | none, by the order | **none, also without that argument:** a mandatory allocation grows |
| limit of size on m68k | 124 of 140 | **none.** The 20 to 24 bytes of J fit |
| who frees | `task.resource` | exec, in one single place, `ExpungeETask()` |
| what has to change | when the entry is asked for and freed | *exec:* if the owner is still held, the block is left to the last holder |
| how long it stays | until the last holder | until the last holder **and** until the parent has let go: a child that reports its end keeps its record until `ChildFree()` |
| cost for a task that does not use it | the record, in both | the same |
| for runs | no, one for each task | **no.** Runs still need a place of their own |

So three open points (older tasks, the limit on m68k, a missing entry) come from the place, not from the problem. *Of these the limit on m68k [does not count by itself](contract-decisions.md#2026-12-28-the-weight-of-m68k):* with 64 bits the entry has 248 of 672 bytes, and J fits. The other two can perhaps be mended in `task.resource`. **That makes the case for changing exec weaker.**

**Is that enough to change exec? Not today.**

- *Against:* exec would learn of owners, which live in `task.resource`. In 2023 upstream moved slots *out* of exec as "AROS specific"; in 2026 their release went back, because only exec knows when a task has stopped. *Where such things belong is not settled there, and not ours to settle.*
- *A more general form* would be an `ETask` that somebody can hold, without a word about owners. It could also serve a child that looks at a parent that is going ([A8](aros-guarantees-needed.md)). **That this is a defect today is not shown.** ~~Without a need besides ours it would be a change to the core to suit our hypothesis.~~ *Not a valid reason, by the corrected criterion below.*
- *What is missing:* a model with three who may be last (task, parent, holder); the cost of keeping the whole record; whether the entry in `task.resource` does the same once it is asked for in time.

## When a change to AROS may be proposed

1. The limit is of kind P, *with the reason stated*, and nobody was found who relies on it.
2. ~~It pays without our hypothesis: it ends a defect, or serves somebody else.~~ **Replaced by the owner the same day:** *what counts is whether the duty belongs to that component by its nature, not how many need it today.* Our own investigation can reveal a real lack in the core. [Four questions](who-is-responsible.md#4-the-criterion-for-changes-to-exec-corrected) tell that from a mere fitting to us.
3. Compared with the best solution that leaves AROS as it is. *The change has to be better, not only possible.*
4. The smallest form; cost on m68k, on one and on several CPUs; how to take it back.
5. Red tests that fail today.
6. Built with the community: the problem before the patch. Each contact with upstream needs the owner's authorization, as before.

By these, F90 and F25 are the nearest: they are defects by the classic system or by the original intention, whoever uses M. The record in `IntETask` is [judged anew](who-is-responsible.md#4-the-criterion-for-changes-to-exec-corrected).

## A correction found on the way

We had written that for a **68k program under emulation** the record could be the reason of a refusal, as `RunCommand()` asks for no stack. **Wrong:** right after, `RunHunk()` always asks for 32 MB, and with *stricter* demands (`MEMF_31BIT`); without them it returns -1 as well (*read*, `M68KEmu_CreateContextWithStack()`). The property also holds for demands: whoever asks for less, *and* for nothing more special, is refused only if the other is too. The [page](record-room-and-life.md#2-where-it-does-not-hold) is corrected. What remains are the handler that judges by size, kind C, and foreign allocators.

*One difference stays to be looked at:* started from Workbench, `RunHunk()` answers the startup message when it fails. If the record is refused before it, somebody else has to.
