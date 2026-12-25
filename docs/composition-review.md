# Review of the compositions: results, and changes for deliberation

Date: 2026-12-25. On paper only. **No verdicts, no ranking.** Two reviewers, separately: [Codex](evidence/composition-review/results/codex/review.md) (48 findings) and [Claude](evidence/composition-review/results/claude/review.md) (47), by one [protocol](evidence/composition-review/protocol.md). [Answer to every finding](evidence/composition-review/answers.md). Reviewed text: [as it was](evidence/composition-review/package/COMPOSITIONS.md); [now](compositions.md).

> **Afterwards:** the owner decided S1 to S10, S4 and S10 with changes ([record](evidence/composition-review/changes.md)). A short [second reading](evidence/composition-review/answers-2.md) followed, then the [first phase of the confrontation](confrontation-results.md). The text below is as it was laid before the owner.

## Result

1. **The definitions were not fit to be judged.** Both reviewers say so independently. The rows were filled, but *events* were not: who notices, who acts, what happens on ways out that skip the end.
2. **The common base was a premature convergence, for the most part.** Neither addition is a necessary consequence of founded guarantees. One is justified but replaceable, the other is not founded for most compositions, **and as written it was harmful** (section 1).
3. **Wording and presuppositions are corrected.** Ten **substantive** changes are not applied and wait for the owner (section 2). Until then the places concerned are marked *open* in the definitions.
4. **Six columns are not six directions.** AC4 and AC6 are near AC1 (section 3).

## 1. The common base

| | Necessary? | Justified, replaceable? | Not sufficiently founded? |
| --- | --- | --- | --- |
| **W1**, block names its account | no (both) | **yes** (both), where blocks pass between accounts: the ordinary case in AC2, AC3, AC5; exceptions in AC1, AC4, AC6 | its cost, as we had stated it |
| **W2**, stream leads to its file | *some* direct way is needed for a stream that crosses tables (QA-028) | that it leads to the *table* | - |
| **W2**, beneficiary's table first | for a program's own numbers (QA-021, 026) | - | for a library that acts for itself |
| **W2**, otherwise the system's register | no (both) | for AC2, and for the private parts of AC5 and AC6 | **for AC1, AC3, AC4, and the ordinary calls of AC5 and AC6** |

**What is needed in truth**
- *Memory:* whoever releases a block must reach the right bookkeeping. Other ways: the address leads there; one common heap with lists by owner; one account for all who exchange. Each has its price (reports).
- *Descriptors:* a number that a client passes must mean the client's file (QA-043, mandatory). If the library works for the running client, the client's table is already the first one searched.

**W2 was harmful.** A program closes descriptor 5, another program gets 5, the first closes 5 again by mistake, as many Unix programs do. By our text the register then led to the *other program's* file and closed it. Today the call fails with `EBADF` (checked in `close.c`). The author had not seen this. It contradicts the isolation that is mandatory in every variant.

**Did it narrow the diversity? Yes, materially** (both reviewers, and the author's [earlier view](evidence/composition-review/results/author-view.md)): in way, content, access and failure; not in attribution, beneficiary, deviation and extent.
- **AC2 was changed most.** Its idea is that whoever acts for another uses that one's door. The base let passed objects work *without* the door and so hid its characteristic burden.
- **AC5** creates by its own idea the need that W1 then satisfies. This is a cost of AC5, not of all.
- **AC1, AC4 and AC6** paid for a register that they hardly need.
- The reason for leaving out a server ("W1 and W2 already contain its useful part") does not hold. The remaining reason, the price of a message for each call, was not examined. It stays left out, as *not examined*.

**How it happened:** the second delivery had shown that the way is *independent* of the owner. The author concluded that it may be *the same everywhere*. That does not follow.

**A correction of fact:** AC5 called "memory by opener" today's division. In the present upstream system all bases opened on a program's task share *one* pool (`malloc.c`). AC5's division would be a change.

## 2. Substantive changes, for deliberation

None is applied. "Recommended" is the author's opinion.

| | Problem | Possible answers | Recommended |
| --- | --- | --- | --- |
| **S1 Way** | the common base, above | keep; keep with a proof of passing; **each composition its own way** | **no common way.** AC1, AC3, AC4, AC6: the run's table. AC2: the client's door, explicitly. AC5: the run's table, or the private one. A number that is not there gives `EBADF`. *No register.* For memory only the *property* "release reaches the account" is demanded, where a composition has several accounts; the means stays open, with its price. Passing a number to a library that acts for itself needs an explicit act |
| **S2 Library as a party** | what is created at loading belonged to the first client (AC1, AC4); a library's initial streams were that client's handles, an answer that is already excluded; AC4 does not define the party at all | as reported; everything at loading and unloading is the library's; initial streams: none, `NIL:`, or a system console | in every composition that knows a library as party: it extends from loading to unloading, both included; it starts with fixed values and **without handles of any process**. Its user ids stay postponed |
| **S3 `vfork()`, `exec()`** | the child's code runs *on the parent's task*, so every rule "by task" takes the parent. The end of the old run at `exec()` was missing | the child is a party of its own from `vfork()`; or the parent with exchanged table | the child is a **party of its own**, set and taken back by the C library, with copies of descriptors and settings; memory stays the parent's. At a successful `exec()` the caller's run ends: what is not handed on closes, exit functions are *not* called |
| **S4 Calls still inside** (W7) | `exit()` out of a comparison function is never counted down, so memory would never come back. Nobody reclaims later | no counting, let users end first; keep the memory of such a run; count by task | entries belong to a *task*. Those of the ending task no longer count, those of a removed task go with it. The end does not wait. If another task is still inside, the last one leaving reclaims **memory only**. Files are ended at the event, a call that waits on them gets an error. *Limit:* an entry left by `longjmp()` stays until its task ends |
| **S5 AC4: members** | "kept code" never ends, so every *detached* program would keep its memory for ever. `vfork()` children count as members of posixc | code never counts; code counts only alone | code counts only if **no process of the program owns it**; otherwise it goes with that process. For processes that the C library creates, the C library names the party. Unknown entry: the creator's |
| **S6 AC5: identity and end** | all openers get the *same* `posixc` base, so "the program's own closing" cannot be told. Workers find the wrong or no number | thin bases as in AC3; the closing of the marked `stdc` base; notice by the slot service only | **closing of the program's marked `stdc` base**; without a mark the slot service. New tasks receive their creator's number *when they are created*. A library without running program: only through a base of its own, otherwise postponed |
| **S7 AC6: mark above mark** | unclear whose party counts in a chain of libraries; two rows contradict each other | nearest mark; outermost mark; passed on | each entry decides: *"keeps", loading, unloading:* the library itself. **Otherwise the party of its caller is passed on.** "Keeps" covers M, F, X; settings stay with the caller. "Speaks for itself" covers settings and streams 0 to 2 only. C libraries are not marked. *Limit:* several stacks |
| **S8 AC3: partner** | "loading to unloading" against "one library for each client"; a common cache would go with a client | the loaded module; the opening | **the loaded module**, in every case. A library that cannot be recognized as such counts by opening, and this is recorded as a weaker state |
| **S9 Streams in the base** | `stderr` is read by code *inside the calling module* from that module's base (checked). So "speaks as the client" has no effect, whatever the composition says | leave; the function asks for the current party | the function asks for the **current party**. It lies in each module, so modules must be **linked again** for this. Not linked again: as today |
| **S10 Small answers** | several | - | after `Exit()` exit functions are **dropped** in all; a library's function is called at the latest at unloading, once; streams of `stdcio` belong to F; a door has **one keeper**, whose closing ends it, and keeping open means naming another keeper; in AC2 a nested program's errno is separated by saving and restoring |

**Effect on what was accepted before:** S1 changes the shared basis, S4 and S5 the character of AC4 slightly. No idea of the six is replaced. If S1 is accepted, AC2 becomes purer and dearer, and the six differ more.

### Answers filled in, near the border

Applied as *presuppositions*, because only the intended reading was missing. They do add content, so the owner may want to treat them as substantive:

| Place | Filled in |
| --- | --- |
| W3 | errno 0 and the global locale at the start; who notices a thread's end |
| W5 | a lock for settings and exit functions, one for lists, and a complete order |
| Postponed D | whoever ends the run restores the lender's directory |
| AC1 | `detach.c` makes the statement "I go on"; who acts at the end of a process of its own |
| AC2 | a plain call uses the library's own door; after `Exit()` only a *program's* doors end with the process |
| AC3 | has AC1's statement for programs that go on |
| AC4 | between the two ends: an empty table, no streams 0 to 2, no new exit functions |
| AC5 | how long the memory of a program that stays is kept |

## 3. Other convergences

The reviewers found three that we had not named:

- **Five of six take the end of a run from `RunCommand()`** or its slots.
- **AC1, AC4 and AC6 share most answers.** AC4 is AC1 with a second end; AC6 is AC1 with another way to state exceptions. Agreement among them must not count three times.
- **A library's silent files follow the run in four of six,** although the variants leave this open.

As agreed, this is no new exploration. We propose to keep the six, to present AC1, AC4 and AC6 as **one family with three forms**, and to state the third point with every result.

## 4. About the review

- **No finding was rejected.** That may show the state of the text, or an author who gives in too easily. Four are accepted only in part, with the reason in the [record](evidence/composition-review/answers.md).
- Both reviewers found independently: W2, `vfork()`/`exec()`, calls that never leave, the library's handles, AC4's library party, AC5's end, AC6's contradiction. Only Claude: `stderr`, detached programs in AC4, the closed foreign file, the shared pool. Only Codex: publication during start, locks for settings and lists, code-bearing settings such as signal handlers.
- Claude's environment showed it the working agreement, commit titles and the owner's messages, among them the question about premature convergence, which the task asked too. Codex was isolated.
- The author's expectation about the base was fixed before and agrees with the reviewers. It had **not** foreseen the harm of W2.
