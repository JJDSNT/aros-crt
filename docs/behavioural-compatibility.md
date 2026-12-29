# Compatibility of behaviour

**An invariant across the whole project, set by the project owner on 2026-12-27.** It holds for the definitive C library, for the architecture M and for every independent correction. It does not stand beside the other guarantees: it limits how any of them may be reached.

> No change may remove, restrict or alter a legitimate behaviour of classic AmigaOS, or a valid extension of AROS, as a consequence of correcting a defect.

- Semantics and behaviour count, not only the binary interface. *Binary compatibility itself is owed to 68k programs of classic AmigaOS only ([decision](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only)); behaviour, on every target.*
- Behaviour that is written nowhere counts, if it is shown by experiment.
- Valid extensions of AROS, and what is its own, are kept.
- Historic defects may be corrected, if no legitimate behaviour suffers.
- Side effects of each change are assessed explicitly.
- Where it cannot be shown that compatibility is kept, the uncertainty is recorded and the owner decides.

*The aim is to develop AROS and keep its identity and its history, not to replace what exists by what we think technically better.*

## Assessment of the wording

It is right, and it was missing. [Rule *preserve*](qualification-suite.md#32-a-solution) asked for less: "present behaviour with *known* users". And we needed it: F64 refuses a circle that AmigaOS satisfies, and F66 was first corrected too widely; both passed all our tests. Five points need to be settled for it to be checkable. *They are our reading, open to the owner's correction.*

1. **"Legitimate"** is what a correct program could rely on: written down, or seen on a classic system or on AROS, and not itself the defect (use of freed memory, a hang, a leak). *That a program exists is not required; that one could is enough to ask.* Not covered: addresses, exact times, amounts of memory. Order, the process something runs in, what a refusal returns, and flags that can be read **are** covered.
2. **Which reference.** First what this target of AROS does today, then AmigaOS. If they differ, as with set-up in the daemon (m68k) or in the caller (others), neither is made to follow the other in passing: *both* are recorded.
3. **"As a consequence of correcting a defect" should also cover** new structure and optimisations. We apply it that way, since the owner names the architecture M.
4. **It cannot be proved, only tested against.** Nobody can list all behaviours. So what is asked is a procedure and a list of what is unknown. *A suite without regressions shows only what somebody thought of.*
5. **Two guarantees may collide**, e.g. isolation and a habit of old programs. The invariant does not decide that by itself, and neither do we: the owner does.

## What each change has to bring

Added to the [rules for a solution](qualification-suite.md#32-a-solution) and to [4D](stage-4-proposal.md#4d-accepted-when).

| | |
|---|---|
| **1. What differs** | everything that can be observed and is different afterwards, *also in cases that worked*: result, order, process and stack, locks held, flags, moment of removal, what is refused |
| **2. Where it was compared** | the same test on the unchanged base and, where the function exists there, on AmigaOS. The same binary if possible |
| **3. The smallest change** | no wider than the defect. Each refusal, delay or exception that the change adds has a case of its own, and a reason why no legitimate use meets it |
| **4. What is not known** | by name, with what would settle it |
| **5. The decision** | nothing unknown: goes on. Something unknown: before the owner. *"No regression in the suite" is no answer to 1 or 4* |

Without a way that can be shown to be compatible, the historic behaviour stays and its limits are documented, as with [F69](f69-classic-contract.md).

**It widens nothing:** the sheet is short, is made with the change, and starts no search through old software.

## Applied to what we have

| Change | Differs from before | Known | For the owner |
|---|---|---|---|
| **F66**, `RemLibrary()` in part 1 | a module that *another* task is setting up is not asked to go; `LIBF_DELEXP` is set by us. exec always asks | narrowed on 2026-12-27 from "everything in its segments" to the module itself; its devices go at once, as ever | **[accepted](contract-decisions.md#2026-12-27-f66-the-difference-is-accepted), under three conditions, all shown:** a set-up that starts a process which removes that very module is refused. *Without* the exception, a module that agrees is freed while its set-up runs |
| **Part 1**, `InternalUnLoadSeg()` | refuses the segments of a module that is in the system's list; before, they were freed | who removes the module from the list first is not refused (S5 b) | **open:** whoever unloads the code of a listed module on purpose, e.g. a node that needs no code |
| **Part 1**, ends of a module | run when it is unloaded, in the caller's task; under `Forbid()`, if one may wait, later and by the daemon | nothing changes for a module without such ends | - |
| **Part 1**, refusal without the infrastructure; old libraries | a new C library does not load on an old system | [accepted by the owner](contract-decisions.md#2026-12-27-part-1-approved-implementation-begins), the second provisionally | to be read again under this invariant at the evaluation of part 1 |
| **F64** | every circle is refused; a second process while the first waits; two set-ups may run side by side | on m68k all these cases hang today; order as on AmigaOS | **open:** a circle that ends by itself works on AmigaOS, and probably on x86_64 AROS today. [Assessment, alternative **f**](f69-classic-contract.md#f64-seen-from-the-same-side). *Not ready* |
| **F69** | nothing: kept | the same on AmigaOS 2.0 and 3.1 | decided: stays |
| **#2632** (not ours) | exec's private `Dispatch()` takes 6 bytes from the supervisor stack | callers in the source of AROS: [see there](../patches/m68k-supervisor-stack/README.md) | **open:** foreign code that enters it in another way than through `Supervisor()` |
| **Slots, keys, `libpthread`, `close()`** | qualified before this rule | - | the sheet is still to be made, before any of them enters a new base |
| **The slice**, `lddemon` (*test build*) | on m68k a library has 348 bytes less stack in its set-up for each level of loading, of 8192; *by reading:* what a set-up writes into words of the task (an extension of AROS) is put back after it | process, priority, directory and "no CLI" as before, [run](slice.md#85-class-d-who-loads) with unchanged AROS beside it; not compared on AmigaOS | the stack is to be given back before this becomes a proposal |

Parts 2 to 5 of 4C make the sheet with their design.
