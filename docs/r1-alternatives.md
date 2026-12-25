# R1: which architecture? Alternatives compared

Date: 2026-12-25. Evidence: [R1 results](r1-results.md), [R0](r0-results.md), [contracts by layer](crt-contracts.md). **An assessment, not a decision:** the choice is the project owner's, and later upstream's.

> **Later:** the question is taken up more widely, with the library side included, in [architectural alternatives](alternatives.md); section 4 there says where each option of this text went.

> **Correction, 2026-12-25** ([foundation](ownership-lifetime-foundation.md), P5): option B is marked below as satisfying requirement 5. That does not follow from the source for bases that a library may hold as well: the open count does not say whose the opens are. Requirement 4 also has to cover references in fields, not only in slots.

## Did we choose, or follow?

- The idea to restore the task storage in `RunCommand()` came from our own reading of the history on 2026-12-22 ([document](task-storage-restoration.md)). jonx recommended the same on 2026-12-24 after reading that text. So the two opinions are **not fully independent**.
- We had listed other approaches but never compared them. In that sense restoration was a premise: we tested the first idea, not the best of several. This text makes up for it.
- That AROS once had the mechanism shows that it is compatible with the system. It does not show that it is sufficient, and the experiments show that it is not.

## Requirements

From the [contracts](crt-contracts.md) and the experiments, not from any solution:

1. A program run gets no state of an ended run, and none of a nested one.
2. A caller finds its own state after a nested run.
3. A close or an expunge, whenever it happens, changes only the binding of the run it belongs to.
4. No slot names something that no longer exists.
5. What a run leaves behind and nobody else uses is released at its end.
6. What a library needs beyond the run belongs to the library.
7. `vfork()`, exec and pthread workers can still find their parent's state. Existing binaries work.

1 to 5 are about the **run**, 6 is about the **library**. One case separates them: a program that leaves by dos `Exit()`, or does not close a library, contaminates the next one **with no resident library at all**. So correcting ownership (6) alone cannot satisfy 1.

Only **A** and **H** were built and tested ([results](r1-results.md)). All other rows are derived from the source. A test that passes shows that a symptom is gone; the requirements above are what an alternative has to restore.

## The alternatives

| | Idea | Satisfies | Does not satisfy | Cost and risk |
| --- | --- | --- | --- | --- |
| **A. Restoration** | `RunCommand()` saves a copy of the slots and puts it back (tested) | 1, 2, 7 for **every** user of slots | 3; **violates 4** (the copy can go stale) **and 5** (the last reference is dropped) | smallest change: one function, no ABI |
| **B. Slots per run** | A, and task.resource knows which slots belong to which run: closing a base also clears it in saved copies; a slot can have a cleanup that runs when the run ends | 1, 2, 4, 5, 7; 3 with the close check | 6 | task.resource (private interface) and its users that own memory; not built |
| **C. Run identifier** | `RunCommand()` gives each run a number; users compare it in place of `pr_ReturnAddr`, and find their base in a list, not in the slot | 1, 2, 3 for the bases | everything else in slots (errno, locale, pthread, malloc context) needs its own change; 5 | a public or semi-public identifier; every user changes and must stay right |
| **D. Empty slots per run** | as A, but the program starts with no slots | 1, 2 | 7: `vfork()`/exec and the CRT start code read the caller's base through the slot | breaks existing contracts; 4 and 5 as A |
| **E. A process per command** | the Shell starts each command as a process | 1 to 5 mostly; R0's other-process control never failed | - | breaks AmigaDOS: a command shares its Shell's process, CLI, local variables, signals. Does not help other callers of `RunCommand()` |
| **F. Better heuristics** | compare the standard handles too (PomAROS) | reduces 1 | 1 remains when handles repeat; 2 to 5 | its author calls it partial |
| **G. Correct ownership only** | a resident library opens its CRT as its own, not as its client's; as an explicit context or in a process of its own (candidates B and C in [architecture](architecture.md)) | 6, and 1 to 3 for bases kept by libraries | 1 for `Exit()` and unclosed bases | the largest change: streams, memory and errno shared between library and client need rules |
| **I. A base for each opener** (**not pursued**, owner's decision 2026-12-25) | each program and library opens its own CRT base and passes it on explicitly; no base is found through a slot. In use in [deadwood2/AROS](task-storage-restoration.md#why-it-was-disabled-in-2023) since 2021 | from the source: 1 to 4 for CRT bases; 6 for memory and errno | **6 for the standard streams**: a resident library keeps its first opener's ([confirmed by that line's own workaround](community/issue-2100-discussion.md)); whatever else is in slots; 5 after `Exit()` | sharing between a program and its libraries (errno, streams, `malloc()` in one and `free()` in the other) has to be arranged explicitly; large change for upstream's three libraries and their existing binaries |
| **J. Detach at the program's end** | the CRT's exit code takes the program's bases out of the slots, whatever their open count | from the source: 1 for programs that end normally | 1 after `Exit()`, 2, 3, 5 | small; leaves other slot users out |
| **H. Correct genmodule only** | #2904 and a check in `CloseLib` | 3 and 4 for bases | 1, 2, 5; and 4 for errno | small, in review upstream |

## The side effects: independent faults or limits of the approach?

| Side effect of A | Origin | Consequence |
| --- | --- | --- |
| 528 bytes lost per command in a resident library with its own libpthread | **Both.** That a slot can own memory without anyone to free it is an old fault: each foreign task already leaks the same ([ISSUE-0006](../AI_context/issues/ISSUE-0006.md)). A turns "once per task" into "once per command" | the pthread rework ends it, and is therefore a **dependency** of A, no longer an independent front |
| About 125 KB lost for each program that leaves by `Exit()`, against 12.8 KB without A | **Both.** The base is left open today as well, but the next program takes it over. A drops the only reference to it | needs a rule for the end of a run (B) |
| Slots name closed bases after an expunge | **Inherent to a copy.** Without A, closing clears the slot. #2904 makes it harmless for bases | needs #2904, or invalidation (B) |
| errno written into foreign memory | **Inherent to a copy.** Without A the slot was cleared by the close. #2904 does not cover it | needs invalidation (B), or a check in stdc |
| Late close, foreign flush | independent, present without A | front 2 and front 3 |

The first two have one cause, "the slot was the last reference", and the next two have another, "the copy outlived its object". **Neither is an accident of our patch.** They follow from treating slots as plain values, while several users store ownership in them.

## Assessment

1. **`RunCommand()` is a natural boundary.** It is where a run begins and ends, for all callers and for m68k programs under emulation. Only A, B and D cover all users of slots at once; C and H leave most of them out.
2. **The mechanism is not sufficient as it was.** Restoration alone ends the faults we started from and creates two new ones. As a final solution, **we do not recommend A alone**.
3. **No alternative is preferred at present** (owner's decision, 2026-12-25: first the discussion on #2100). By reading, B would cover requirements 1, 2, 4 and 5 for all slot users, and A is a part of it. It is **not built**: that it satisfies 4 and 5 is derived from the source, not shown.
4. C is better at requirement 3 and does not depend on copies. It speaks for C if upstream wants a run identifier anyway, or if invalidation in B needs locks that cost too much. B and C can also be combined.
5. G is needed **as well**, whatever is chosen for the run. It is not an alternative to it.
6. Our conclusion agrees with jonx on the order and the place. It adds one point: restoration as a first stage has side effects that need an answer.
7. **I was missing from the first version of this comparison** and was added on 2026-12-25. It removes the implicit lookup instead of repairing its consequences, and it is in use. It does not settle what a resident library owns: the streams stay with the first opener. **Rejected for this project on 2026-12-25:** the maintainer, Kalamatee, prefers to keep the current model and define ownership and lifetime; the conversion would be large and exchange lifetime problems for sharing problems ([discussion](community/issue-2100-discussion.md)). It has been read only, and its costs for upstream are not studied.

What would change this assessment: a program that relies on slot changes surviving a command; an invalidation that cannot be made safe on SMP; or upstream preferring an identifier.

B also rests on an answer that we do not have. It treats every slot value as belonging to the run, while pthread treats its values as the task's. Slots may need **different contracts for different users**, which each user would have to be able to state; B, C and a second kind of slot are all possible forms of that. None of them is a validated solution.

## Smallest next experiment, not started and not authorized

B's two rules on top of the tested patch, against the same cases: `expunge`, `expungecrt`, `orphan` (no stale slot, errno in the program's memory), `exitmany` (not worse than without A), `keys` with the unchanged pthread library. It is refuted if one of them still fails, or if a scenario that A passes fails.
