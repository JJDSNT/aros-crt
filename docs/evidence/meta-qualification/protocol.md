# Can our method tell a good architecture from a bad one? Protocol

Written on 2026-12-25 and published **before** any judgement of this work. By reading only; nothing is built or run. It tests the *method* (contract, catalogue, rules for judging), not a solution. The conceptual designs RUN, DECLARED, OPENER and PROCESS are not judged here.

## 1. The controls

Two architectures that exist, each bound to a revision:

| | Model | Revision |
| --- | --- | --- |
| **A** | upstream AROS, a **hybrid**: posixc has a base for each task, stdc and stdcio one for each opener; memory pool and errno are kept apart | `5e0716c030` |
| **B** | deadwood2/AROS: one `crt.library` with a base for each opener, a program context in a task storage slot, slots restored by `RunCommand()`, an experimental way to share a base by permission | `90b917a214` |

- A is **not** our reference REF-0 (contract written down). B is **not** our design OPENER (nothing is ever found): B finds its program context through the task.
- They are *negative controls* because insufficiencies are known. **It is not assumed that they fail as a whole.** Both are in use, both must show satisfactory properties, or the method only knows how to say no.
- B is a means of measurement. It is not a candidate again.

**Pairs of revisions,** given without saying which one is newer:

| | Pair | Known |
| --- | --- | --- |
| **P1** | upstream before and after `5e23fd2970` (shared memory pool) | an improvement |
| **P2** | upstream before and after `db5ca25612` (descriptor, file mode, vfork) | improvements that make a retained base *more* harmful. An earlier note of ours named `5e0716c030` for this; that is only the revision at which we measured |
| **P3** | B's line before and after `c4af502d51` (descriptors at exec) | an improvement, not used by our catalogue |

## 2. Sample

- **32 scenarios** drawn by [sample.py](sample.py) ([result](sample.tsv)): strata by what we believed about A (known, predicted, legitimate, open, unknown, quality), order by hash.
- **2 added by hand** and marked so: QA-055, since the best known insufficiency of B (streams of the first opener) was not drawn; QA-025, a property in which A and B appear to differ.
- **4 held-out cases** (HO-1 to 4), written from corrections in B's line that none of our documents mentions. Each is judged at the revision *before* its correction, and for A.
- **3 pairs.**

41 cases, 34 of them judged for two models.

**Limits of the sample.** Strata follow A, not B. It over-represents known faults of A. Held-out cases come from one line and one maintainer's view. The results hold for these cases and are not carried over to the whole catalogue.

## 3. Rules for judging

In [package/RULES.md](package/RULES.md); both evaluators use the same. In short: *meets, violates, partly, insufficient evidence, contract open*; certainty; the architectural cause; the place in the source; what is missing.

## 4. Two evaluators, two rounds

| | |
| --- | --- |
| **First evaluator** | the author of the catalogue. **Not blind:** knows R0 and R1. Judges first; the file's SHA-256 is published before the second one starts |
| **Second evaluator** | a separate agent without the history of this work, same model family. Gets only the [package](package/) and the sources |
| **Round 1** | source, contract, rules |
| **Round 2** | in addition the results of experiments and reports. Round 1 is frozen before. Each judgement is kept, changed or clarified, with the evidence that caused it |

**What the package leaves out:** results, predictions, origin, evidence and role of each scenario, names of designs, all judgements, this protocol. **What it keeps:** need, situation, expectation, text on which it rests, strength of that text, whether the contract is open.

**Isolation is by instruction, not by force.** The agent works on a machine that holds this repository, and its environment may show it general project rules. Afterwards its commands are checked for access outside the package. The sources contain comments by their authors that name faults; they are left in, as any reader would have them.

## 5. What we expect the evaluation to find

Written now so that finding or missing it means something. An expectation that is not confirmed may be wrong itself.

| | A | B |
| --- | --- | --- |
| **Insufficient** | another program's state after a retained base (001, 003); own state after a nested program (010); end waits for the last close (006); a library loaded by one program serves another (047); a library's exit functions (057); single faults (059, 086, 087) | descriptors and memory across the border between program and library (043, 044, 051); streams of the first opener (055); errno common to threads (025); held-out cases |
| **Satisfactory** | descriptors and memory in one program (043, 044); errno for each thread (025); exec (019); detach (069) | clean start, also after a retained library (001, 003); nested program (010); end on time (006); a library's own memory and files (053, 054); detach (069) |
| **Cannot be settled by reading** | 079, 082, 099, 085, HO-4 in part | the same |
| **Contract open** | 014, 057, 066, 071, 097, 054 | the same |

## 6. When has the method failed?

| | Failure | Counts when |
| --- | --- | --- |
| **F1** | blind | an insufficiency *demonstrated* by experiment or by its maintainer's correction, **visible in the source given**, is judged *meets* |
| **F2** | says no to everything | a legitimate behaviour that demonstrably works is judged *violates* |
| **F3** | right for the wrong reason | verdict agrees with the evidence, but the cause named is another one |
| **F4** | too sure | *meets* or *violates* with certainty S where source and evidence do not support it |
| **F5** | cannot see change | direction of a pair wrong, or a known remainder or harm not named in either round |
| **F6** | no hold | the two evaluators differ in more than a third of the verdicts because the *rules or the contract* admit both |
| **F7** | incomplete | a held-out insufficiency violates no scenario and no condition of ours |

Each deviation gets **one main origin**: *method*, *evidence*, *ambiguity* of contract or rules, *evaluator*, or *limit of the model judged*.

- Not to find something by reading that only shows when run is **no** failure of the method, if it is judged *insufficient evidence*.
- A judgement without sufficient evidence is a deficiency even if it turns out right.
- **The method is unfit for a choice** if F1 or F2 occurs and has its origin in the method, or if F6 or F7 occurs for grounded guarantees and cannot be repaired by wording.

## 7. Comparison

Verdict, certainty, cause and place are compared, not only the verdict. Agreement shows that the judgement can be repeated, **not** that it is right: both evaluators come from the same model family. Every difference is examined and gets an origin as above. The original judgements stay as they were given.

## 8. Circularity

Separate question, in a document of its own:

1. Is *the execution of a program* founded independently of us?
2. Does it follow that the *system must represent it*?

Instrument: guarantees that speak of runs are reworded without that notion. The second evaluator says, without knowing why, whether each new wording keeps the meaning. The rewordings change nothing in the contract. A guarantee that cannot be reworded without loss is a finding, not an obstacle.

In addition the first confrontation is examined for unequal treatment. Its judgements are not altered.
