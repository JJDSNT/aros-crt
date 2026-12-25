# Check of the revised rules: results

2026-12-25, by reading only, one round, [protocol](evidence/rules-check/protocol.md) published before (`25c7357`). Two fresh evaluators, Codex and Claude, 15 cases and one pair each. Contract, catalogue, roadmap and rules are unchanged.

> **Decided afterwards by the project owner:** results accepted, with the criterion that was not met. D1 and D2 are [accepted with changes](judgement-rules.md); the wording proposed in section 4 is *not* the one adopted. The origins of the differences in C03, C05 and C06 are not final. No further round.

## 1. Result

**The rules did not pass as a whole: five of six criteria hold, one does not.** They improve what they were made for. They leave one gap that matters for the second delivery: **what *meets* requires, and what belongs to the scope.** It is not repaired here.

| Criterion | | |
| --- | --- | --- |
| 1. No verdict rests on a mechanism that is not in use | **holds** | the error of the first round did not come back. One evaluator names the switched-off installation, late; the other does not mention it |
| 2. No difference in K2 to K4 from a reading that R2 or R3 excludes | **holds** | *violates* against *partly* is gone; on the disputed precondition of C03 both say the same |
| 3. At most two new judgements differ through the wording of rules | **holds, at the limit** | exactly two: C01, C02 |
| 4. No reference lost through a rule | **fails** | C15, and in part C09 |
| 5. No hidden decision about C1 to C6 | **holds, with a remark** | C15 decides a *scope*, though none of the six. C05: neither evaluator lists question C1 as open |
| 6. Missing evidence recognised, not confused with missing decision | **holds** | C04, C13; open scope listed apart in C06 |

## 2. The judgements

9 of 15 verdicts agree: 5 *violates*, 4 *insufficient*. All six differences have one form: **Codex says *insufficient* where Claude decides.** Codex never says *meets*. [Every case](evidence/rules-check/results/comparison.tsv).

| Origin | Cases |
| --- | --- |
| wording of the rule | C01, C02, C15 |
| evaluator ended the search early | C03, C05, C06 |

I looked up the central steps of the paths by which Claude decided C03, C05 and C06, and of C07 and C14. They are there. In C03 the order in which slot numbers are given out again remains unverified.

**Two references were weak, one of them wrong.** C14: I had taken a correction by the maintainers as proof of a failure. Both evaluators followed the statements and saw that the list head repairs itself by accident; only the tail pointer is wrong, and the first insertion repairs that. They are right. C09: true for the whole source of B, but not to be shown from the material given.

## 3. Rule by rule

| | Observed | State |
| --- | --- | --- |
| **R1** in use | places of installation are named; no error of the old kind. But "*meets* needs the absence of a path that breaks it" has no measure: how far must one search? | works for *violates*; **gap for *meets*** |
| **R2** extent | all five common violations carry lists of what is violated and preserved; no softening | works |
| **R3** four statements | condition, confidence and frequency were kept apart; nobody guessed a frequency | works, with **a gap**: *admissible* (a way of building is allowed) was taken for *in scope* (the expectation covers it) |
| **R4** cause | architectural or local: same answer in 5 of 5 common violations. Mechanism: the same in 2, overlapping in 1, different but both valid in 2. The five questions: 9 of 25 answers differ | underlying insufficiency comparable; the single answers are a help for searching, not a measure |
| **R5** change | both found insufficiencies that the change **brought**, among them library openings that nobody closes, which upstream corrected later (`5e23fd2970`), and memory pools multiplied | works |
| **R6** basis | evidence for another revision or question was refused as such, by both | works for refusal; *tried* was never due, so not tested |
| **R7, R8** | not part of this check | consolidated, **not qualified** |

**In the pair neither found the third known point:** all tasks that use the parent's *own* base see the child's descriptor table. Codex says that this route is not proved; Claude calls the newer side better without this exception. Claude further finds that a worker can close its creator's base; Codex calls the same path incomplete. That is not settled here.

## 4. Deficiencies laid before the project owner

By the protocol only a deficiency of certain kinds is *material*. Counted strictly, none of the four conditions is met beyond doubt. I lay two before the owner all the same, because they concern what the second delivery will do most: say that an alternative *meets* something.

**D1. No measure for *meets*, and none for ending with *insufficient*.** One evaluator can always answer that not every route was examined, the other can stop at the routes he knows. Both follow the rule. Effect: a careful evaluator refuses every alternative its merits; a quick one gives them too early.
*Possible wording, not applied:* "*Meets* holds for the entry points that you list; what lies outside is named under *unverified*. *Insufficient* names the concrete step that is open and what is missing for it. That not everything was examined is no such step."

**D2. *Admissible* is not *in scope*.** C15 is the closest to an error of one evaluator induced by the rule: facts read correctly, rule followed, and a verdict that rests on a kind of library of which the material has no example. It is not proved to be *wrong*, since the scenario does not say which libraries it means; so it stays between wording of rule and wording of case. The same reading was harmless in C12, where the scenario names a library that stays.
*Possible wording, not applied:* "A configuration counts for the verdict only if the text of the expectation covers it. That it can be built is not enough. If the text does not say, list it under *undetermined*."

**A cost to know, not a deficiency:** *insufficient* can hide a real defect. The precondition of C03 (a void function whose value is tested) was called not established by both. In the sister source, maintainers report exactly this failure. The paths are described, so it is not lost; but an *insufficient* must be read, not only counted.

## 5. Is the method sufficient for the second delivery?

**Sufficient to find and describe insufficiencies; not yet to grant merits.**

- *Violates* is reliable here: five common ones, all with a complete path, and the same answer on what lies beneath.
- *Meets* is not: no case in which both said it.
- This matters more for alternatives than for sources. A design on paper has no entry points to search; *meets* could then follow from its definition alone, or never.

**My recommendation:** decide on D1 and D2 first. If they are accepted, no second round of this check: their effect shows in the second delivery, where the first few judgements of both evaluators are compared before the others are made, and differences of these two kinds are laid before the owner. R7 and R8 are tried there for the first time.

## 6. Limits

- **Isolation.** Codex: technical, a container with only its folder, no network for its commands; 42 commands, none outside. Claude: by instruction; 110 commands checked by script, no working path outside its folder, no network. It was shown project instructions, commit titles and a **message about this check**, and says that it cannot exclude an influence. This check relies on the paths written in the commands.
- Its work was interrupted by a compression of its context after seven judgements; those were not read again in full.
- I wrote rules, package and references, belong to the same model family as one evaluator, and assigned the origins. Three of six differences were decided in favour of Claude's facts, three have no winner; a reader should check C03, C05 and C06 in particular.
- Three of seven new cases were chosen. Small numbers. Different families are no guarantee of independence: both may know the public source.
- One pair of evaluators: whether Codex's caution belongs to the model or to the rule cannot be told apart.

## 7. New observations about the sources

Read, not run; from A (`5e0716c030`). For the [register](../AI_context/register.md), not for upstream.

1. A program's **thread locale is lost** after it ran another program in its process, if that one uses posixc and sets no thread locale itself: `posixc/__posixc_locale.c`, open and close hook.
2. After a nested program the slot of the **memory context is empty**; a library loaded then gets a pool of its own, and memory passed between it and the program is freed into the wrong one: `stdc/malloc.c`.
3. A task can keep a **stale errno pointer** when another task closed the base and `stdc.library` was unloaded and loaded again: `stdc/__stdc_threaderrno.c`. Related to ISSUE-0007.
4. In B, the notice of a child's death is sent to a **null parent** if the child was made an orphan with `ChildOrphan()`: `rom/dos/createnewproc.c` 891-893.
