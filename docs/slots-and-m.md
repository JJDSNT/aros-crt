# Does line M depend on slot numbers that are used again?

2026-12-26. Protocol and predictions, **written before the runs**. An investigation; no repair is authorized. Basis: [task storage slots](task-storage-slots.md), [T22 *c*](qualification-6.md), the code of [M.2](prototype-m2.md).

## The rule of this investigation

**A failure that does not appear shows nothing about safety.** Three answers are kept apart:

| Answer | Needs |
| --- | --- |
| **affected** | a run in which a value left by somebody else changes what M does |
| **not reproduced** | such a value was *shown to be in the slot that M read*, and nothing visible happened. The dependence stays open |
| **safe** | an argument that holds for every value: M never reads a number that was given back, or the value is checked against something of M's own *before it is used*. A run can support the argument, not replace it |

Decision set in advance: *affected* makes the repair a prerequisite of stage 4. *Not reproduced* does not make it independent; it stays a dependence to be removed or argued. Only *safe*, slot by slot, makes it independent.

## Who reads what (by reading)

| Slot | Given back | Checked before use? | New in R and M? |
| --- | --- | --- | --- |
| base of the task (`__pertaskslot`), in every library with a base for each task | when it is unloaded | no: `dupbase->task` is read through it first | the use is **wider**: every call into `posixc` asks it first, before only opening did |
| in a run (`__GM_runslot`), the same libraries | when it is unloaded | **no** | **new** |
| base of the call (`__GM_BaseSlot`) | never | set by each call before it is read; but `OpenLib` keeps what it finds | read in one more place |
| memory of the run (`stdc`) | when `stdc` is unloaded | yes, against the list of contexts. *An address used again for another context passes* | wider |
| errno of the run (`stdc`) | when `stdc` is unloaded | **no** | wider: kept and put back around a run |
| thread's base (`posixc`) | when `posixc` is unloaded | no; set by the thread itself first | no |

## Runs and predictions

Hosted x86_64, one processor; `5e07+close1`, M.2-b. The library is the own test library in its form *each*, written by the genmodule of the system. A task keeps a value in **one** chosen slot, the number is given back, the library is loaded and gets it; that the number is the intended one follows from the order in which numbers are handed out and is checked by the crash in P1. Then the task opens the library and calls it.

| | Case | Base | M.2 |
| --- | --- | --- | --- |
| P1 | a small integer in the slot of the task's base | crash | crash |
| P2 | the address of readable zeroed memory there | survives | survives |
| P3 | integer in the slot *in a run* | no such slot: survives | survives, **not reproduced**: the wrong branch leaves out the parent's base, and only `posixc` uses that |
| P4 | integer in the slot of the call's base | survives | survives |
| P5 | slots cleared first (control) | survives | survives |
| P6 | T22 *c*: the value is `libpthread`'s own, only the number is arranged | crash | crash (seen in M.1) |
| P7 | **nothing arranged:** a program uses a library with `libpthread`, that is unloaded, another library with a base for each task is loaded and used in the same process | survives, by the order of the numbers | the same |
| P8 | numbers used up by 20 loads | 20 | 20 |
| P9 | a library with `libpthread` stays loaded, 20 commands: bytes lost (R1 lost 528 for each) | 0 | 0: only slots of the C libraries are put aside |
| P10 | how often `posixc` and `stdc` are open in an idle system: can they be unloaded at all? | never 0 | never 0. *True for this guest, no argument for others* |
