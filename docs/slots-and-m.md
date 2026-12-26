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

## Results

One run of each case and system, 2026-12-26 ([base](evidence/slots-and-m/base.txt), [M.2](evidence/slots-and-m/m2.txt)). All as predicted. *The first attempt was thrown away:* every case crashed, the control P5 too, because the test had not opened `task.resource`.

| | Seen | Answer |
| --- | --- | --- |
| P1 | M.2 crashes, as the base, **but in another place**: `__aros_getoffsettable()`, which the prototype changed, and not in `OpenLib` | **affected**, by a reading of the slot that is M's own |
| P2 | survives. **The foreign address is put back into the slot when the library is closed**, so it stays for good | affected, harmless here |
| P3 | the value was in the slot, both before and after; nothing visible | **not reproduced, not safe:** `OpenLib` takes the branch *in a run* because of a foreign value. Only `posixc` makes something of it, and `posixc` cannot be unloaded in this guest |
| P4 | the same, nothing visible | not reproduced |
| P5 | survives; on the base the address of the closed base stays in the slot, on M.2 it does not | control right |
| P6 | crash ([M.1](evidence/prototype-m/m1-final/complement.txt); M.2 with the whole suite) | **affected**, by a value that `libpthread` really leaves |
| P7 | 5 of 5 rounds survive | **not reproduced.** By the order in which numbers come back, the integer falls on the slot of P4 and an old address on that of P1. Another order gives P6. *It works by luck* |
| P8 | see the files: the same for both | M does not make it better or worse |
| P9 | `libpthread`: 0 bytes in 20 commands | what R1 suffered from does not happen in M: a different way of putting slots aside |
| P10 | `posixc` and `stdc` are open in both | *true for this guest only* |

**Answer: line M is affected.** By the rule set in advance the repair is a **prerequisite of stage 4**. It is not a new fault of M: the base has it too. But M rests more on it, for each call into `posixc` asks the slot first, and it adds a slot that is read without a check.

**What a repair would have to give**, so that *safe* can be argued and not only observed: a number that is handed out reads NULL in every task, also in values put aside during a nested run (options A and B in [task storage slots](task-storage-slots.md#where-to-correct-it)). Checking in each user (option C) helps for bases, and *cannot* help for a plain value such as *in a run* or an errno address. *That is an argument for A or B, not yet a choice.* **P1 adds to it:** the check in `OpenLib` that upstream's #2904 brings would come too late for M, whose code reads the value before.

**What stays open:** more than one processor; systems where `posixc` or `stdc` are unloaded; an address that is used again for a context of `stdc`; whether A can be done without a race.
