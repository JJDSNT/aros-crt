# The independent evaluations, compared

2026-12-28. Four evaluators, [twelve reports](evidence/evaluation-1/results), all published word for word before this page was written ([protocol](evidence/evaluation-1/protocol.md)). *What several say is not right for that reason, and what one says alone is not wrong.* Each claim that would change something was checked in sources or models. **No contract and no implementation was changed.**

## In short

1. **The strongest result is an objection.** *Closing a library does not end its user's rights* (H1) carries nearly the whole construction of step 5, and is not sufficiently grounded. [Examined on a page of its own](ground-of-h1.md).
2. **H4 was worded wrongly** and contradicted H2. *[Corrected](h4-corrected.md) by the owner on the same day.*
3. **Three claims of ours were too strong.** The evaluators' predictions were run, and they were right.
4. **Three alternatives had not been studied:** a library that says which blocks are its own; an account that moves to a survivor; a ledger for memory beside the core, without an artificial owner.
5. **The deductions were repeated, the premises were not confirmed.** Much agreement follows from the contract that we gave them.

## 1. How independent it was

- **Two model families, two evaluators each.** Architectural and systemic: Claude, *the family of the author*. Historical and experimental: Codex. **The objection to H1 in its sharp form comes from the two of the author's own family.** They did not see each other's reports, but two of one family weigh less than two strangers. *It counts because its reasons could be checked, not because it was said twice.*
- **All four say that our questions led them:** the word "records", the list of criteria for the place of the mechanism ("almost spells exec"), and the pair closing/unloading.
- **The architectural report was given twice.** The first time only a usage limit was reported, and the author published that as a report. [What was done and checked](evidence/evaluation-1/results/README.md#the-architectural-report-of-the-confronted-stage). The evaluator had our pages as they were before the evaluations, and nothing of the others.

## 2. Where they arrived without knowing us

| Conclusion | Who | What the agreement is worth |
| --- | --- | --- |
| each pair of owner and library needs its own information, with room before the opening | all | **little:** H2, H5, H6 and H8 nearly say so |
| "the younger of the two pays" (J) | architectural, systemic. *The two others describe a reservation, and say that by itself it does not meet the contract* | little to some |
| closing the *C library* does not end the holders' rights | all | little: the question was put, and the contract says it |
| an exact account under a wrong name is exactly wrong (F99) | all, by different ways | **much.** The contract only says "in whose name" |
| duty and physical place are different questions; policy of the C library does not belong into the shared part | all | some |
| private and handed-out blocks look the same to the system | architectural, systemic | **much:** *we had not drawn the consequence* |

**Against [what the author expected](evidence/evaluation-1/author-expectations.md):** E1 to E4, E7 and E8 came broadly as expected. E5, *who asks is known only from the code that asks*, came from more than expected and in a better form: **even whose code it is does not settle it,** as a shared allocator or a callback works for somebody else. **E6, lending as part of the account, came from nobody.** Both Codex reports propose the opposite. *So our synthesis has no independent support beyond being possible.* And one thing happened that the author had written down as counting against us: a shared premise shown to be weak from our own sources.

## 3. Claims of ours that fall or shrink

| Claim | Objection | Checked |
| --- | --- | --- |
| [common core](common-core.md): *"The synthesis meets the referee everywhere. Part 2 does not: F91, F98, F99"* | S was *given* the right name and the room; part 2 was not (architectural, systemic) | **They are right.** *Model:* part 2 with both gifts fails only when the C library is opened again (F98). S without either of them uses freed memory. **Only F98 is a difference of structure** |
| the same: *"the form of the relation stays last"* | the core touches the loan after the lender's record is freed. With the room inside that record, it fails (architectural); lists of loans are already a form (systemic) | **Right.** *Model:* use after free. Probably cured by another order of two steps; *the claim that the form can wait is not* |
| the same: coupling *"none between the two"* | they must still agree whose account it is (systemic, experimental) | right, by reading |
| [H9](four-questions.md): *"No system in our scope meets this limit"* | modules have no stack, m68k's is 16 KB, and a cost is no bound (architectural, historical, experimental) | **Right** (`AROS_STACKSIZE` is `0x4000` there). Three among 1000 also need 28 bits, not 27. *The difference between what is stored somewhere and what one library keeps stands; two evaluators accept it* |
| [1996/97](resource-tracking-evolved.md): all four changes are needed | the "who runs" rows are decided by the rule as we wrote it, not found (architectural) | right. **And three of the four depend on H1:** [run](ground-of-h1.md#6-the-initiative-of-199697-in-this-light) |
| the same: noting *for* the code that asks is a trait of 1997 | then the code wrote the note and the *task* was charged (systemic) | right. *The step from one to the other is ours* |
| [exec](who-is-responsible.md) knows of the end "and tells nobody" | it tells a parent that asked, `NP_NotifyOnDeath`, and keeps the record (architectural) | right (`exec_util.c`, 352-390). For a task that ends itself this comes too early |
| [removal of 2021](what-iet-rt-was.md): "not a decision against the idea" | the commit does not show the motive (historical) | right. *No decision against it was found; that is all* |
| the referee compares "all" after each step | it counts selected records, loads a library once in a life, and judges lateness with threads only at the end (experimental, historical, architectural) | right, by reading |

## 4. Where they differ, and it stays so

| Question | Positions |
| --- | --- |
| **Is H1 needed?** | *Architectural, systemic:* doubtful; ask first. *Historical, experimental:* a deliberate choice, and without it one would study transfers and recipients; they do not ask for its removal |
| **Does lending belong into the shared core?** | *Historical:* now prefers it as a candidate, and still wants it compared with a service for the C library alone. *Experimental:* a ledger outside, the core stays ignorant of possession. *Architectural:* finds it clearer, not shown. *Systemic:* shown possible, not better |
| **Is exec the place?** | *Architectural, systemic:* both weakened it: exec owns the two moments, the place of the account is open. *Experimental:* early and permanent, yes; "never refuses" is not shown |
| **Can old binaries be served?** | *Architectural:* the unclear cases may be few. *Historical, experimental:* not by the return address alone; perhaps a declared exception |
| **What next?** | *Architectural, systemic:* is there a user after closing? *Historical:* the limits of the referee. *Experimental:* names under callbacks and stubs |

## 5. Alternatives we had not considered

1. **The library says which blocks are its own** (architectural; the reverse, "this one is given", from the systemic one too). We knew three statements, and each lets a block live *longer*. This one shortens a life. Only this tells private from given. [Among the contracts](ground-of-h1.md#5-between-the-two).
2. **The account moves** (systemic). When a member of a name ends, a survivor takes over what it holds, so no record has to outlive its task. *Specified, not run.* It has an object only if H1 stays.
3. **A ledger for memory beside the core** (historical and experimental, almost the same design). No artificial owner, no loans in the core. *Specified, not run.* The same condition.
4. **Leave the library loaded while blocks are out** (architectural, systemic), as a rival contract. We had it only as a remark.

*2 and 3 are not tried now. They would perfect the means for a guarantee that is under examination.*

## 6. Premises that we shared without asking

| Premise | State |
| --- | --- |
| a right goes on after closing | **examined, not sufficiently grounded** |
| whoever opened may hold *everything* that was allocated | a default at best; that is why private leftovers grow |
| the contract is the judge in each model | a model shows that a mechanism fits the contract, *never that the contract is needed.* We knew this and still wrote "needed" |
| there is a right answer to "in whose name" for old binaries | open; F99 |
| the solution must do without a word from the library | sensible for old code, not a law for new code |

## 7. Not checked yet

- *From the sources, by one evaluator each:* an opening that fails for one task may leave its base in the slot; `vfork()` may leave a flag of the parent; order of locks in `LDFlush`; a module's setup that borrows the runtime of the first program. *Kept in the reports, no findings of ours before they are looked at.*
- *Confirmed by reading:* `ObtainSemaphore()` returns **without the lock** in a task that is being removed ([F100](../AI_context/findings.md)).
- A library brought in by `AddLibrary()` from memory of the caller has no allocation of the system in which room could be made (historical). *An obstacle for J, if H1 stays.*
