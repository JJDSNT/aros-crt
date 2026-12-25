# The author's own view of the common base, fixed before the reviews

2026-12-25, written before any reviewer was asked. W1: each block names its account. W2: a register for the whole system leads from a number to its table.

**What is really demanded** is a result, not a mechanism: a passed object is treated as what it is (QA-027, 043 mandatory; 042, 044 preserve; 066 unresolved).

| | W1 | W2 |
| --- | --- | --- |
| **Needed by a guarantee?** | not by the mandatory ones. QA-027 stays inside one run; one account for each run suffices. As soon as a composition has *several accounts between which blocks pass* (AC2, AC3, AC5, AC6), it needs *some* way to the account, and QA-044 then depends on it. A header is one way | no. QA-043 is a library that works on its caller's descriptor. Where the beneficiary is the running program, its table is enough. Only AC2 needs more, and numbers held by a library itself |
| **Others that would do** | one allocator for all, with lists by owner; a search by address; one account for each run; the caller's base says it, with a rule for exchange | the running program's table alone; one table for the whole system instead of a register; a door passed with the number; numbers that contain their table |
| **My class** | justified, replaceable; for AC1 and AC4 a convenience | not sufficiently founded for five of six; for AC2 justified, replaceable |

**Did it narrow the space? I expect: yes, in one direction.** I made the way common because the second delivery had shown that it is independent of the owner. From "independent" I went to "may be the same everywhere". That does not follow. The effect: weaknesses that differ (a foreign number in AC2, a foreign block in AC5) disappeared from the comparison, all six became more alike, and no composition is left that manages without a new way. The other shared answers (W5, W7) may hide the same.

**Where I expect further faults:** W7 with a call that waits for ever, against "effects end at the event"; AC4's second end without a context for DOS; AC3's thin bases; AC5's beginning when a library opens first; settings of members after the first end in AC4; the order of start code and constructors in AC6; W2 against QA-021.
