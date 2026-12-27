# Who has to close a base? Question C, looked at anew

2026-12-27. The owner's concern: *a child process need not use the base, and without a child a base can still have been handed to somebody else. An inexact link to the task must not be replaced by an equally inexact one to the tree of processes.*

**The concern is right. The fourth condition of [step 0](step-0-part-2.md#2-who-is-responsible-for-an-opening) is withdrawn**, and with it the idea behind it.

## Why the tree cannot answer

| | Child there | No child there |
| --- | --- | --- |
| **base in use by another** | right, *by chance* | **crash:** base given by message to a process that is not a child |
| **base not in use** | kept for as long as any child lives, for nothing | right |

It is also impossible by any other observation. A base is an address. It can lie in a message, a variable or a register. **Use can be shown; that nobody will use it can not.** So "nobody uses it" must not be a condition of the rule at all.

## Another question can be answered: who took on the duty to close?

| Opening | Who closes it when the program ends normally | So a base handed on is |
| --- | --- | --- |
| **by the startup code**, for a library the program was linked with | the startup code, *always* | invalid after every normal end. **No program can rely on more**, only `Exit()` and removal skip it |
| **by a call in the program** | whoever the author decided: the program, a child, a third party | possibly right. *AmigaOS leaves such a library open, and that is legitimate* |

The first duty belongs to one run, by the contract of the startup code. It needs no guess about anybody else.

**Can the two be told apart, in old programs too? Yes, on three targets** ([`origins`](../tests/part-2/origins.c), prediction written before the run). An ordinary C program, linked as usual without any change, that also opens `stdc` and `posixc` itself, and leaves by `Exit()`:

| Opened | Call came from | Given to `__stdc_program_startup()` |
| --- | --- | --- |
| `posixc`, `stdcio`, `stdc` by the startup code | **one and the same place** | **that `stdc`, yes** |
| `stdc` by the program | another place | no |
| `posixc` by the program | another place | - |

Only the startup code calls `__stdc_program_startup()`. So the `stdc` given to it shows which place is the startup code's, and that place shows its other openings. *Shown for one program and the present linker library. Not shown: C++ programs, programs linked with* `relbases.c` *(by reading, they open only `posixc`, and pass its `stdc` to that function), programs linked years ago.*

## Proposed rule

| Opening | At the end of the run |
| --- | --- |
| by the startup code, *and* the program's code goes too | **closed**, exactly as the normal end does |
| by the startup code, but the code stays (`cli_Module` cleared) | kept |
| by a call in the program | **kept.** Counted, and shown |
| by a library for itself or for a base | with that library or base |

Openings are counted one by one. If the program opened `posixc` a second time itself, only the startup code's share is closed.

**What can still be observed to differ:** a program that was linked with the library, hands *that* base to somebody else, and leaves by `Exit()` with its code unloaded. Today the base stays. It would no longer. *For it: the same program breaks as soon as it ends in the normal way.*

## A conflict that was the owner's to decide

> **Decided the same day:** way 1. The criterion is not narrowed, but [split in three](contract-decisions.md#2026-12-27-c-decided-f72-in-three-categories-f78-on-its-own): startup code 0 and 0, handovers kept whole, abandoned explicit openings counted apart. *What follows is the question as it was put.*

**With this rule the measurement of F72 does not reach zero as it is written.** `ouse grow` and `mshare` have no startup code. They open libraries *by their own call* and leave by `Exit()`. That is the second row, the one that must be kept.

| | F72 for programs as they are linked | F72 in `ouse grow` | Keeps every legitimate transfer |
| --- | --- | --- | --- |
| **1. Rule above** | 0 | *not 0:* what the program opened itself stays | **yes**, but for the case above |
| **2. Close everything opened by the program's code** | 0 | 0 | **no.** `keep heir` crashes |
| **3. Rule above, and explicit statement:** a function by which a program says that it hands a base on; all others are closed | 0 | 0 | only for programs written or changed for it. *A new restriction on clients* |

**I recommend 1.** Zero then holds for what the *system* opened in the program's name. What the author opened and did not close is the author's, as on AmigaOS. **But this changes what the criterion measures. I have not changed it,** and F72 stays open and mandatory until the owner has decided.

*Before part 1 such leftovers did not grow* with programs that had the same stack address, because the next one took them over. That was the fault itself (F77), so it is no way back. The growth is therefore the price of 1, and only for programs that open such a library by hand and leave by `Exit()`. How many there are is not known.
