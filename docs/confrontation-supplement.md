# Supplement of the first phase: results

Date: 2026-12-25. The [modified compositions](compositions-modified.md) AC1′ to AC6′, 74 verdicts by each of two evaluators, only where something was open. Documents and source; **nothing was executed**. No architecture is chosen or ranked. [Protocol](evidence/confrontation-1s/protocol.md), [scenarios](evidence/confrontation-1s/package/SCENARIOS.md), [Codex](evidence/confrontation-1s/results/codex/report.md), [Claude](evidence/confrontation-1s/results/claude/report.md). The [first results](confrontation-results.md) on the originals stand unchanged beside these. Verdicts are frozen; statements about them are the author's reading.

> **Afterwards:** N1b is [corrected](compositions-modified.md#n1b-how-inherited-state-reaches-the-new-program-o-the-need-a-the-answers) in its text, the claim on old libraries withdrawn, AC6′ kept on the terms of AC2′. Section 4 was examined in the [second phase](confrontation-second-phase.md). The text below stays as it was.

## Result

1. **Same verdict in 67 of 74 cases:** 57 *meets*, 10 *violates*. The ten are three findings, not ten.
2. **Most open points are closed:** detaching, marks between programs, threads with a base of their own. That is what additions made to order must do; it shows that they fit, not that they are right.
3. **One modification of mine did damage.** With N1b, AC2′, AC5′ and AC6′ can keep descriptors open that `exec()` has to close. The present system closes them in time after `vfork()`.
4. **AC6′ now stands beside AC2′:** both evaluators find a contradiction with a mandatory guarantee at CS5, for functions that use the client's descriptor and keep something.
5. **Old libraries:** all six claim to work with libraries that are not linked again, and in all six one can disturb another program when it is unloaded.
6. **Files and locks at the end,** hidden by my faulty CS2: founded for all six.

## 1. Verdicts

Codex, then Claude: **m** meets, **V** violates, **i** insufficient. **Bold**: they differ. Dash: not asked.

| | Guarantee | AC1′ | AC2′ | AC3′ | AC4′ | AC5′ | AC6′ | Rests on |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| CS1a.1, .2; CS1b.1, .2; CS3.1 | marks between programs | - | - | - | - | - | mm | N4 |
| CS2F.1, .2 | files complete, lock free | mm | mm | mm | mm | mm | mm | original |
| CS2U.R | unloading, linked again | mm | mm | mm | mm | mm | mm | original |
| CS2U.N | unloading, *not* linked again | VV | VV | VV | VV | VV | VV | original |
| CS4T.1, .2 | threads with a base of their own | - | mm | - | - | mm | - | N3 |
| CS5.1, .2 | client's descriptor in a library | **Vm** | VV | - | - | **Vm** | VV | original |
| CS7.1, .2, .4 | `exec()`, `_exit()` | mm | mm | mm | mm | mm | mm | N1, N1b |
| CS7.3 | parent undisturbed, pipe ends | mm | **iV** | mm | mm | **iV** | **iV** | N1, N1b |
| CS8.1 to .3 | detached program | mm | - | mm | mm | - | - | N2, N5 |

AC1′, AC3′ and AC4′ share the record; AC5′ and AC6′ share the slot. Their equal results count once.

## 2. Findings by their nature

### Founded violation

**A library that uses the client's descriptor and keeps something (CS5).** AC2′: always, if it has one base. AC6′: in every function that does both, since the mark covers the whole function. *Both evaluators.*

**A library that is not linked again, at unloading (CS2U.N).** Both say *violates*, but by **different ways**, so this is less firm than the letters look:

| | Way | For |
| --- | --- | --- |
| Codex | the old module keeps its `stdout` in a field; its cleanup writes through a handle that is closed | all six |
| Claude | a file opened while loading ends with the first client, its number is given out again, and the library's `close()` hits another program | AC1′, AC4′, AC5′, AC6′ |
| Claude | the door still has the first program's output handle | AC2′ |
| Claude | a kept `FILE` pointer, *low confidence* | AC3′ |

No composition is excluded by this: they need not support such libraries. But **as long as the text says that they do, isolation is owed**, and it is not given. The claim in section 4 of the compositions is thus too strong. Whether to withdraw it or to protect old modules is open.

### Insufficient evidence

**Descriptors that `exec()` must close (CS7.3), AC2′, AC5′, AC6′.** If the new program opens no C library, nobody takes over, and the old party with its descriptors lasts until that program ends. A pipe may then never end, and both sides wait. Claude: *violates*. Codex: *insufficient*, since the common table says that these descriptors end at `exec()`, and the text does not say whether that is a step of its own. **The text contradicts itself, by my fault:** the original says "before the new program runs", N1b "when it has begun".

*Fact:* today `__exec_do_pretend_child()` closes them before the hand-over. An addition that loses a legitimate property is a regression in the sense of rule R5, whichever reading is right.

**Smaller ones, all recorded, none worked in:**

| | For |
| --- | --- |
| which party the child's own process carries | AC1′, AC3′, AC5′, AC6′ |
| when the note or slot of N1b is cleared if the start fails, or if the new program starts another | AC2′, AC5′, AC6′ |
| copies of 0 to 2 made before `Detach()`; buffered output at that moment | AC1′, AC3′, AC4′ |
| the second opening that `relbases.c` makes on a thread | AC2′, AC5′ |
| a pthread that calls `vfork()`; programs without the changed first code | AC6′ |
| calls through the program's door after `exec()` without `vfork()` | AC2′ |

### Scope undetermined

- **Private mode for a client's object (AC1′, AC5′).** The four different cells. Codex: legitimate, so a violation. Claude: inside "for myself" a library does not act for its client, so the guarantee does not speak of it. The clarified rule did not remove the difference but shows where it lies: **does code in private mode act for the client?** That is a question about the contract (condition 2), not about the evaluators.
- A thread that a library makes to do a program's work: whose is it (N3)?
- A program that opens no C library: must it get all that POSIX hands on?
- A library linked again that keeps a file from a client's call without saying so.
- C++ destructors of the old program after `exec()`: are they exit functions?

## 3. What the modifications did to the compositions

| | Effect on the idea |
| --- | --- |
| **AC2′** | "the task plays no part" no longer holds in two places (N1, N1b), and a thread's opening is no party (N3). It becomes a mixture of doors and knowledge bound to task and process |
| **AC4′** | is told about detaching instead of observing it (N2); otherwise unchanged |
| **AC5′, AC6′** | one slot that breaks the rule of the others; the source of the trouble at CS7.3 |
| **AC1′, AC3′, AC4′** | N1b fits, since the starter sees both records; dos.library calls the C library once more |
| **AC6′** | N4 keeps the idea |

## 4. An inference that the evaluators did not draw

**Author's inference, not judged by anybody.** CS5 and CS2U.N look like two sides of one difficulty. A descriptor is a bare number, and *nothing in it says whose table it belongs to*. Every composition therefore chooses a table by a rule, and each rule has a failing side:

- **The library's table** (AC2′; AC6′ in "keeps"; private mode of AC1′, AC5′): the client's number is not found.
- **The client's table** (the others, and those in ordinary functions): the library's *own* number, kept from an earlier client, is looked up among the next client's numbers. If the number was given out again, the library works on **another program's file**, without any error.

The second side would be the worse one, since it breaks isolation silently. This phase did not test it for calls, only at unloading, so the five that look better at CS5 look so partly **because of what was asked**. The second phase has a scenario near it (CS12: a library creates a file of its own); it would have to ask what a later use of the number does.

For memory there is no such difficulty, because a block can carry its account.

## 5. Who goes on

The criterion fixed before the first phase, applied to the modified compositions:

| | |
| --- | --- |
| **AC1′, AC3′, AC4′** | not in question |
| **AC5′** | not in question; CS7.3 needs an answer |
| **AC2′** | in question at CS5, as before; kept by the owner's decision, with violation and cost on record |
| **AC6′** | **in question at CS5, new.** Its text calls the case unsolved; the clarified rule makes this a violation. *Extension that would remove it:* a mark for single objects or stretches of code instead of whole functions, which brings it close to AC1. The original AC6 has the same text, but its verdicts stay as they were given |

CS2U.N is common to all and distinguishes none. Not in question is no approval.

**I suggest keeping AC6′ on the same terms as AC2′.** Equal treatment demands it, and by section 4 the others may have the opposite failing side.

## 6. About the method

- **Expectations fixed before:** 65 of 74 agree with Codex, 69 with Claude. Foreseen: CS2U.N, AC2′ at CS5, new gaps in N1b. *Not* foreseen: AC6′ at CS5 and the damage by N1b.
- **The additions were not read by anybody first.** One reading would probably have found the contradiction in N1b. It is recorded, not repaired: there is no second supplement.
- **Independence was weaker this time.** The Claude evaluator's environment showed it commit titles, one of them with a result of the first phase, and two messages of the owner, one of which calls the CS7 verdicts fragile. It says that it did not use them. *For another round, commit titles should carry no results while evaluators are at work.* The Codex evaluator saw only its folder.
- The 74 cells are no fair sample; they were chosen because something was open.

## 7. State after the first phase

**Founded on paper, for all six:** separation of successive and nested programs; files and locks at the end; own memory; errno; a wrong `close()` that harms nobody else; exchange between threads; unloading of libraries linked again. *With the modifications, and with what is noted under CS7.3:* `vfork()`, `exec()`, detaching.

**Priority candidates for the executable qualification,** by the owner's decision, when experiments are allowed again. Neither waits for an architecture:

1. a program that ends while a thread is blocked in `read()` or on a mutex (QA-036);
2. a descriptor closed between look-up and use (QA-081).

**For later consideration, without a new cycle:** the points of section 2; the contradiction in N1b; the claim about old libraries; section 4.

**The second phase has not begun and waits for the owner.**
