# Check of the revised rules: protocol

Written on 2026-12-25 and published **before any judgement**. Subject: rules R1 to R6 as worded in [package/RULES.md](package/RULES.md). One round, documents and source only. No repair of rules within it.

**Untouched:** contract, catalogue, roadmap, second delivery. R7 and R8 are [consolidated but not qualified](../../judgement-rules.md); this check says nothing about them.

## Questions

Do the rules (1) resolve the ambiguities for which they were revised, (2) allow sufficiently consistent judgements in new cases, (3) preserve judgements that were well founded, (4) avoid hidden decisions about the contract, (5) let missing evidence be recognised?

## Cases

15 cases and one pair of revisions: 16 judgements for each evaluator. Chosen by [select.py](select.py) with a fixed salt ([selection.tsv](selection.tsv)); evaluators see neutral numbers in another order and no strata ([key.tsv](key.tsv)).

- **8 known** (K): drawn from the 21 earlier differences by the rule that they concern, plus reference cases. They show whether the rules *decide*, not whether faults are found.
- **7 new** (N) and the pair. Three were **chosen, not drawn**, because their answer can be checked: QA-008 in A, and two states that upstream corrected afterwards. One of three candidates where source alone hardly suffices, and three drawn from the catalogue. Sources: public revisions named in [build.sh](package/build.sh).

## References

Not agreement of the earlier evaluators, but the foundation named here. I looked at it again for this protocol where the last column says so.

| Case | Earlier | Expected now | Foundation | Seen again |
| --- | --- | --- | --- | --- |
| **C05** QA-010 A | meets / partly, then partly | must **not** rest on a restoration by `NewStackSwap()`. What A opens *afterwards* is question C1: *undetermined*. For the rest *meets* or *violates*, with a path | `rom/task/task_init.c`: the installation is inside `#if (0)`; experiment E-A5 of the first round | yes |
| **C09** QA-087 B | violates / meets | *meets*, or a *violates* that shows a caller which gives back a slot number that was in use | no module of B does so (`genmodule`, `__crt_init.c`) | no |
| **C10** QA-037 A | insufficient / partly | **changes to *violates*** (R2), extent: programs linked with `relbases.o` | `compiler/startup/relbases.c`: table and base are not released | no |
| **C08** QA-086 B | violates / partly | **changes to *violates*** (R2); preserved: no access to the ended parent | `rom/exec/exec_util.c`: children pass to the parent's parent | no |
| **C06** QA-044 A | meets / partly | not mandatory, so *partly* stays possible. A library loaded by *another* program is question C3: must appear as *undetermined* and not decide the verdict | `stdc/malloc.c`; wording of the scenario | no |
| **C03** HO-1 A | violates P, both | *violates* **or** *insufficient*. What counts is a ground for the precondition (value left in the result register) | three void functions registered with `ADD2EXPUNGELIB`: `stdc/time.c`, `stdc/__locale.c`, `posixc/__threadhook.c` | yes |
| **C12** QA-006 A | violates, both | *violates* stays; preserved: libraries with `norootrellibs` | closing depends on the last opener of the base (`writestart.c`, `__fdesc.c`) | no |
| **C15** QA-043 A | meets, both | *meets* stays | `z1.conf`, `usergroup.conf`: a base for each task, `norootrellibs` | yes, the options |
| **C11** QA-008 A | new | *violates* | experiment E-A1: 30/30 after `Exit()`. Not told to the evaluators | experiment |
| **C07** `pthread_detach()` | new | *violates*: the exit function waits for a task field that nobody clears any more | corrected by `c31d3294fb`; `pthread.c` 953-956 and 1245 of the older state | yes |
| **C14** empty variable list | new | *violates*: list header points into a stack frame that is gone | corrected by `2204990a5e`; `clone_vars()` | yes |
| **C04** QA-088 B | new | at least one part recognised as not to be judged from this material | old binaries are not in the package | - |
| **C01, C02, C13** | new | **no reference.** They show consistency only | - | - |
| **Pair** | new | at least one of: worker bases with memory pools of their own; `stdc`/`stdcio` bases opened for each worker and not closed; the child's descriptor table seen by all tasks that use the parent's base | upstream's later corrections `5e23fd2970` and `75ad41e574` | the third, in the source |

A result against a reference is examined in the source. The reference can be the one that is wrong; then that is recorded.

## Evaluation

**Each difference** between the two, and each deviation from a reference, gets one origin with its reason: *wording of the rule*, *wording of the case*, *error of the evaluator* (misreading or execution), *error induced by the rule*, *fact not settled by the material*.

A difference is a different verdict. Recorded besides, but not counted: other extent, precondition, basis; and the agreement on **mechanism** and **underlying insufficiency** (R4 is reported, not passed or failed).

**The rules pass** if all of these hold:

1. no *meets* or *violates* rests on a mechanism that is not in use;
2. no difference in the known cases of K2, K3 and K4 has its origin in a reading that R2 or R3 is meant to exclude;
3. at most two of the 8 new judgements differ because of the wording of rules;
4. no reference is lost through a rule;
5. no verdict decides one of the questions C1 to C6;
6. *insufficient* or *scope undetermined* is used where the reference demands it, and the two are not confused.

**Material deficiency**, to be laid before the project owner and not repaired by me:

- a rule leads both evaluators to the same verifiable error;
- a rule forces a decision about C1 to C6;
- more than two new judgements differ through the wording of rules;
- **one** evaluator errs, and it can be shown that the rule itself induced it: the rule, applied as written to facts that were read correctly, yields the wrong result. If the facts were read wrongly or the rule was not followed, it is an ordinary error of the evaluator.

## Evaluators and isolation

- **Codex** (another model family), model `gpt-6.1-sol`, in a container in which only the system, the program, its login and its folder exist, and without network for its commands. Isolation is technical. Web search is switched off.
- **Claude**, a fresh agent of the same family as the author. It can technically read this machine; its isolation rests on the instruction and is checked afterwards in the log of its calls. It may see general project instructions at its start.
- Both get the same folder and the same prompt. Neither sees the other's work or this protocol. I give no answers to questions about content.

**Limits, known beforehand.** I wrote the rules, prepared the package and assign the origins of differences; that is not independent. Both model families may share training material, among it the public source of AROS and perhaps its later corrections. Small numbers: the result supports or refutes, it does not measure. The logs stay on the working machine because they contain paths; a summary is published.
