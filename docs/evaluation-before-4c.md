# Can the definitive implementation begin?

2026-12-27. Asked for by the owner with the [confirmation of M](contract-decisions.md#2026-12-27-m-confirmed-as-the-direction). **An evaluation; it begins nothing and promotes no experimental code.**

**In short: yes, with the design of the first two parts, and not with code taken over from the prototype.** Nothing found in the three verifications speaks against M. One limit, M6, is not met and was set with a wrong measurement; it belongs to the design of the memory and does not hold up its beginning.

## The three verifications

| | Result | Condition met? |
| --- | --- | --- |
| **Several processors, on paper** | [16 places](smp-design.md) of the prototype named, a rule for each; none asks for another architecture. *By reading only* | **yes** for beginning; nothing is qualified |
| **Processes that are not threads** | [nobody found](processes-without-a-cli.md) who lives from the present rule; `thread.library` promises the opposite of it. Tried as `n`: suite the same as before; *that it removes the crash is not shown yet* | **yes**, for what was searched |
| **Limits of memory** | [M4 met](memory-within-limits.md) (2.0 KB, limit 5). M5: M adds nothing, the base has 13 bytes a round itself. **M6 not met:** 35.5 and 29.1 KB, limit 8 | **in part** |

## M6

- The unchanged base costs 13.1 and 20.5 KB, and 117.5 KB for each further client in form *each*, where the prototype costs 6.3.
- **8 KB cannot be reached by better housekeeping.** One set of bases is 15.2 KB, and 11.4 KB of that is tables of functions copied into each base. The data alone are 3.8 KB.
- *So:* one base of `stdc` for each owner instead of several ([E2](structural-efficiency.md#memory)) brings it near 20 KB, *an estimate*. **Under 8 KB needs that the tables are not copied (E1).** Whether that can be had with the present public interface is *not known*, and is a question for the design, not for a run.
- **Recommendation:** 8 KB stays as the aim. The design of the memory part says whether E1 is possible. Until then neither met nor given up; afterwards it comes to the owner with that answer.

## What has to be there

| | Before | State |
| --- | --- | --- |
| guarantees, expectations, tests as *Red* | the first code | there; the suite, T31 to T34, `tests/libpthread`. **To be added:** tests with a stop built in for S1, S6, S10, S12 |
| rules for locks and ends | the first code | [on paper](smp-design.md#rules) |
| **the interface** between `dos`, `lddemon`, genmodule and the C libraries: hooks found by name (C-7) | the first code | **open; the first thing to be designed** |
| how a block knows its owner: speed, waiting, memory (E2, E8, E9, E11, [P6](pending-matters.md#p6-what-may-get-worse-without-pools)) | the memory part | open, with criteria; numbers for "significant" have to be set |
| slots that are used again (F25) repaired and qualified | the part with identity is called ready | repair exists, *not qualified* |
| `libpthread` in libraries (F54, F55), keys (ISSUE-0006) | the part with threads is called ready | [prepared and tested](libpthread-in-libraries.md#results), four consequences of F55 instead of one, zstd right with them; *candidate*. Keys: rework, not qualified; **belong together with these** |
| C++, m68k, QA-107, a platform with several processors | each at its moment | [on record](pending-matters.md) |

## Order proposed

Each part: design with predictions; Red; code written anew; Green with all guarantees; efficiency looked at; then the next.

| | Part | Decides also |
| --- | --- | --- |
| **0** | independent corrections, each by itself | which of them go into a new base, *by the owner* |
| **1** | **who runs, whose is it:** identity, start and end of a program, the interface | S1, S6, S8; C-7 |
| **2** | **memory** | E1, E2, E8, E9, E11; M4 to M6; P6. **Must resolve F72:** [bases left behind](design-part-1.md#bases-left-behind-a-regression-in-between-to-be-resolved-in-part-2), 0 bytes for each program, on x86_64 and m68k, no orphans, and the life cycle of the bases of `stdc` and `stdcio` shown. **E14:** [root bases and `norootrellibs`](norootrellibs.md#for-part-2) |
| **3** | files, directory, the rule for processes | F52, F56, S9 to S11; waiting under `Forbid()`. **Must resolve F76:** [a client's file used by a library](design-part-1.md#a-librarys-clients-file-a-second-regression-in-between-t08-to-be-resolved-in-part-3), T08 in all forms |
| **4** | threads, and ends that others hold up | F54, F55, S12, S16; QA-107 |
| **5** | loading and unloading, C++ | S13, S14; P1 |

**What the prototype is for from now on:** a source of cases and of numbers to compare with. **Three faults that only reading found** ([S1, S4, S6](smp-design.md#the-places); S6 is F59) *show why its code does not go in.*

## What can still go wrong

- **E1 is impossible:** then M costs a library more than the base in form *one*, and the owner has to weigh that against what form *each* and correctness win.
- **The interface needs something in `dos.library` that upstream does not want** (K2). It is to be known in part 1, before anything rests on it.
- **Several processors:** no run at all. A fault in the order of ends would show late. That is why S12 gets a test on one processor first.
- **m68k:** damaged memory of unknown origin (F53).

## For the owner

**Answered 2026-12-27:** [accepted](contract-decisions.md#2026-12-27-the-evaluation-is-accepted), all three.

1. Does the definitive implementation begin, with the *design* of part 1, and then 2, each brought to you before its code?
2. Does M6 stay as an aim of 8 KB, to be decided with the answer to E1?
3. May the qualification of the independent corrections (slots, keys, `libpthread`) go on in parallel, so that a new base can be proposed to you?
