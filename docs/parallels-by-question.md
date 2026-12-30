# Parallels, by the question each one answers

Asked by the project owner on 2026-12-29: is our work a continuation of ABI V1, and what could refute that? Why were NetWare and COM named, and what can RISC OS, Plan 9, RTEMS, FreeBSD, NetBSD, MorphOS and Windows NT teach about identity, ownership, sharing, handing on and life? **Reading only. None is an oracle; none decides G2, G3 or H8.** What we had read before is in [other systems](other-systems.md).

## 1. ABI V1: how far the continuity goes

*Two sources, to be kept apart.* The [draft](https://github.com/aros-development-team/documentation/commit/753c815) names its authors, Staf Verhaegen and Marcus Weiss: a C library without fields of its own in the task, a part of it for ROM, external libraries "very easy" to port. **The passages on private and shared heaps are not in it.** They are in an unsigned [copy of a discussion](https://en.wikibooks.org/wiki/Aros/Developer/ABIv1) at Wikibooks.

**The loss of flexibility belongs to an alternative, not to what was built.** "Think the only feature we can't do is have two libbases of a shared library in the same Task ... I think we can live without it" is said of slots for each module in place of bases for each opener. In 2013 the bases for each opener came. So 2013 had *both* kinds:

| 2013 | Kind | A library that opens it in a program's task |
| --- | --- | --- |
| `stdc` | a base for each opener | has a state and a heap of its own |
| `posixc` | a base for each task | gets the program's: files, environment |

*This corrects [our page of the same day](precautions-of-2013.md), which said that the shared way was left aside.*

| | |
| --- | --- |
| **Intention** | the state belongs to who opened, or is shared where that is wanted; easy porting |
| **Circumstance** | *who chooses:* the C library, by kind of state, and not the library that uses it. *What identifies:* the task, not the run of a program. By hand until `rellib` |
| **Intrinsic** | one address space: a pointer that is handed on leaves no trace. Whoever wants to know for whom a block is has to be **told**, or to note it when it is asked for |

**Assessment.** Continuity is well supported for *identity and choice*. For *life after the library* it is not: nothing shows that it was wanted. There we extend. An extension is no rupture as long as what the design promised stays: a library's own state is its own.

**What would refute it, or has already in part:**

1. *Refuted in part:* "they wanted both and could have only one." They had both.
2. *Against us, unanswered:* nobody tried or missed a block that outlives its *library*, as far as we found. *Corrected:* a limit did stand in the way, the pool for each owner, [named in 2001 for processes](possible-then-possible-now.md#3-2001-we-had-read-it-and-not-understood-it). **An aim that nobody names is no unfinished aim.**
3. *Would refute:* a message of the time that says a library's memory shall go with its closing, as a rule and not as a consequence. The mailing list has not been found.
4. *Would refute:* ported libraries of 2013 that rely on it, so that keeping blocks harms them. Not looked for.
5. *Would weaken:* our solution needing the C library to guess for whom a library works. The design of then avoided guessing.

## 2. Why NetWare and COM

They were named from memory, without a gap that they would fill, and put off for that reason. **Since then there is one:** *who may free a block that a library gives* ([open](precautions-of-2013.md#6-what-follows-for-deliberation)). Now read:

- **COM** says it for each parameter. What the called one gives out is ["freed by the caller using the standard COM task memory allocator"](https://learn.microsoft.com/en-us/windows/win32/com/memory-management-rules); whenever ownership passes, [that allocator has to be used](https://learn.microsoft.com/en-us/windows/win32/com/the-ole-memory-allocator); *inside* a component anything goes. **Private and handed on differ by which allocator is asked,** so the giver states it. *Not transferable:* silent `malloc()` states nothing.
- **NetWare** is near to AROS: modules loaded once, used by many. A module asks with a [tag of its own](https://www.novell.com/documentation/developer/clib/ndev_enu/data/sdk440.html), and at unloading the tags serve to [check that all was returned](https://teaming.novell.com/documentation/nw65/mgmt_remotemgr_nw/data/bqqf32n.html). *Beside that,* a library keeps data **for each application** that calls it, with a function to dispose of them ([example in curl](https://fuchsia.googlesource.com/third_party/curl/+/refs/tags/curl-7_11_1/lib/nwlib.c)). **Two names, module and client, kept apart.** *Not transferable:* the library asks for the client's data by its own act. That the disposing comes at the application's end is our reading of the example.

## 3. The others, by question

| Question | Who teaches something | What it guarantees | What it costs, or does not say |
| --- | --- | --- | --- |
| **Identity:** in whose name does it work? | **RISC OS**, NetWare | the module names itself at each entry | a duty of the source; AROS libraries know of none (F99) |
| **Ownership:** who answers for a block? | NetWare, COM; classic AmigaOS (`tc_MemEntry`) | one name, stated | nobody infers it from a pointer |
| **Sharing** | **Plan 9**; COM's reference counts | stays until the last holder has gone, by kind of resource | each holder must attach, so the system knows. Our second-hand receiver does not |
| **Handing on** | **COM**; AmigaOS messages (*lent* until the reply) | the duty changes sides by contract | - |
| **Who may free** | COM, **RISC OS**; [Microsoft's C library](https://learn.microsoft.com/en-us/cpp/c-runtime-library/potential-errors-passing-crt-objects-across-dll-boundaries) as warning | see below | "each copy of the CRT library has its own heap manager": freeing across is corruption. **It is our F20** |
| **End: order, calls in flight** | RTEMS, NetBSD, FreeBSD, MorphOS, Windows NT | outside the lock; dependents first; no new users while running down | **nothing about who owns memory.** They serve the hooks, step 6 and several CPUs, not G2 or G3 |

### RISC OS, now in the source

The gap we had noted: *to whom belongs a block that a module asks for in a client's call?* Source: [`c/alloc`](https://gitlab.riscosopen.org/sswales/RISC_OSLib/-/raw/RISC_OSLib-5_02/c/alloc) and [`k_body`](https://gitlab.riscosopen.org/sswales/RISC_OSLib/-/raw/RISC_OSLib-5_05/kernel/s/k_body) of its C library.

- **To nobody.** In a processor mode other than the user's, `malloc()` asks the system's common area for modules, and we found no note of who asked.
- `free()` looks at the *address*: what lies in that area goes back there, whoever calls. **So freeing across works, without any owner.**
- *The price:* nothing in these files gives back what a module forgot. By our contract it fails H3.
- **State and memory are answered differently there:** the state has an identity, the memory has none. *We said that RISC OS supports "a library's C library is its own". That holds for the state only.*

## 4. For the synthesis

| Rule after unloading | Exists as | Even, whoever loaded first? | Forgotten blocks |
| --- | --- | --- | --- |
| nothing outlives the library | AROS 2013 | yes | come back at once |
| who had **loaded** keeps it | AROS since #1809, option *loader* | **no** | with the loader |
| for whom it was **asked** | nearest: NetWare's data for each application; option *asked for* | mostly; by loader too, as run | with that client |
| **every opener** keeps it | nearest: Plan 9; option *every opener* | mostly, [as run](loading-is-no-ownership.md) | with the last one |
| **nobody** owns it | RISC OS modules; `AllocMem()` | yes | *never* |

1. **"In whose name" and "who may free" are two questions.** RISC OS answers the second and leaves out the first. The synthesis notes the first in the block; that the second works there as well is so far a by-product, not a guarantee.
2. **Statement beats inference** wherever it exists. All the exact models have one: COM the allocator, NetWare the tag, Plan 9 the attachment, RISC OS the entry. *What `malloc()` alone can give is a good rule for silence.* A way to state it would be a new interface: **not proposed here.**
3. The two ends of the table, *nothing* and *nobody*, are proposed as controls. A judgement on the three between them should say what each gains over both.

## 5. Order from here

1. Classic AmigaOS: does giving back need the library open? *It is a contract we owe, not a parallel.*
2. F20 as a question of the contract: who may free.
3. RTEMS, NetBSD, NT again when several CPUs are on the table. Nothing more from FreeBSD or MorphOS is expected for ownership.

*Limits:* reading, in parts of the sources only. NetWare by its documentation and one example, not its C library. No claim about later versions of RISC OS.

## 6. Added by the owner: identity, rights, and the resource

2026-12-29. **References to enrich our understanding.** They change no contract, widen no plan and begin no comparison of their own. No mechanism is to be imported, no central infrastructure of ownership, no new interface. *The interest:* can these principles be given form more simply by structures and conventions that AROS has?

**Hypothesis to be kept in view (owner):** *the identity of the execution, the rights on resources, and the identity and duration of the resources themselves are dimensions of their own.*

| Reference | What it keeps apart | Read by us on that day |
| --- | --- | --- |
| **Zircon** (Fuchsia): [handles](https://fuchsia.dev/fuchsia-src/concepts/kernel/handles), [`handle.rs`](https://fuchsia.googlesource.com/fuchsia/+/refs/heads/main/zircon/kernel/object/handle.rs) | the process, the rights in a handle, the object and its life | a handle is a reference to an object, rights, and the process it is bound to. Its number means something in that process only. The object lives as long as there are references. **The number holds a generation,** raised when a place is used again; the text still says that values may come back, so it makes a mistake unlikely and not impossible |
| **Plan 9:** [`sysfile.c`](https://9p.io/sources/plan9/sys/src/9/port/sysfile.c), [`pgrp.c`](https://9p.io/sources/plan9/sys/src/9/port/pgrp.c) | the process, groups of resources, the objects referred to | table of files and open file have a count each. [`rfork`](https://9p.io/magic/man2html/2/fork) says for each kind: shared, copied or clean |
| **Linux:** [files](https://docs.kernel.org/filesystems/files.html) | the table of descriptors and the open file | a count each; tasks share a table if that was said at their making; a reference can be kept without the table |
| **COM, NetWare** | who frees what was handed over; module and application | [section 2](#2-why-netware-and-com). To be taken up again where it helps |

**The difference that has to be respected:** the use of a file goes through the system, the use of memory by a pointer does not. So what these systems do with handles speaks for files, *and says nothing about how long memory has to stay*.

First used in [the plain process on paper](plain-process-on-paper.md#6-the-references-of-the-owner-for-this-question).
