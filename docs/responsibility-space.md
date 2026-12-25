# The space of alternatives, by responsibility

Date: 2026-12-25. Second delivery, steps 1 and 2, on paper only; [protocol](evidence/alternatives-2/protocol.md). **No architecture is chosen, preferred or ranked.** Contract, catalogue and roadmap are unchanged. Marks: **S** follows from source, interface or logic; **I** our interpretation; **P** predicted.

It was built three times: a [draft of the author](evidence/alternatives-2/results/part-a-author.md), fixed first, and two evaluators of two model families ([Codex](evidence/alternatives-2/results/part-a-codex.md), [Claude](evidence/alternatives-2/results/part-a-claude.md)) who were not given our designs.

## Result

1. **A list of whole designs is the wrong structure.** RUN, DECLARED, OPENER and PROCESS each give one answer to questions that can be answered separately. They are corners of the space, not its content (section 2).
2. **All three descriptions separate the same core:** whose a new object is; for whom a call acts; how an existing object is reached; what ends a party and who notices; when state is withdrawn, when its effects outside end, when its memory goes; who does the work; what a beginning contains.
3. **The way to an existing object is independent of who owns it,** if the object leads to its place. Part of the distance that we had seen between OPENER, DECLARED and RUN was a distance between *ways*, not between *owners* (section 4).
4. **What stays hard is small and precise:** a library that *creates* something, or *speaks*, and does not say for whom. No rule is right for both cases. But the errors are not equal: some rules are safe in both cases and late in one (section 5).
5. **"The end" is at least four things,** and a program that ended can still have parts that live. When a run ends in that case is a decision that our list did not name (section 6 and [the questions](confrontation-questions.md)).

## 1. The questions

| | Question | What goes wrong without an answer | Found by |
| --- | --- | --- | --- |
| **1 Attribution** | whose is a new object? | a library's cache dies with its first client | all |
| **2 Deviation** | how is a different answer stated, or responsibility passed on? | a driver's memory dies with its installer | all |
| **3 Beneficiary** | for whom does a call act when nothing is passed (umask, locale, `stderr`)? | a message goes into another client's stream | all; as a question of its own by Codex |
| **4 Way** | how does a passed block, stream or number lead to its object? | `free()` takes the wrong pool | all |
| **5 Identity** | what makes two parties different, also nested ones? | a nested program shares its caller's memory | all |
| **6 Extent** | what begins and ends a party, and who notices? | after `Exit()` nobody ends anything | all |
| **7 Withdrawal** | from when can state no longer be found? | a slot names a base that is gone | evaluators; in the author's draft part of "doing the end" |
| **8 Effects outside** | when are locks, directory, unwritten output settled? | a file stays locked until an unrelated library closes | the same |
| **9 Reclamation** | when may memory and code go? | a thread writes into a freed pool | the same |
| **10 Executor** | who does the work, in which context? | an exit function runs in a stranger's process | all |
| **11 Content at the start** | fresh, copied, shared; from whom? | a command changes its caller's umask | all |
| **12 Access** | who else may use it, how protected? | two threads extend one table | all |
| **13 Readiness and failure** | what if state is not complete, or no answer can be had? | without a storage slot, ownership silently changes | **evaluators only** |

**Across all of them:** *what is promised to binaries that are not linked again?* (Claude as a question, Codex as a decision). It is no mechanism. **By the owner's later decision it is not a requirement either:** what existing binaries need is [recorded for each composition](contract-variants.md#5-existing-software), and excludes none.

This division is not proved to be minimal, nor complete. 5 and 6 could be one; 7 to 9 were one in the author's draft, and the evaluators are right to separate them: a file must be unlocked while its memory still waits.

## 2. The earlier designs are bundles

| Question | RUN | DECLARED | OPENER | PROCESS |
| --- | --- | --- | --- | --- |
| **attribution** | the program running | whoever was named; else the program | the calling module | the process |
| **beneficiary** | the program running | the door | the module | the process |
| **way** | not said; assumed through the program | the door | the module's base | the process |
| **end noticed by** | whoever started it | announcement; last user | the opener's close | end of the process |
| **deviation** | needed as an addition | part of it | none | a process for the library |

Nothing in a row forces the next row (S; witnesses in section 3). **Positions that no design contained:**

- *joint:* what a library creates during a call belongs to client **and** library, and goes when both have ended (author and Claude, separately);
- *the object leads to its place:* origin noted in the block, or numbers known to the whole system;
- *by kind of state,* and *by the time of creation* (during a library's initialization: the library's);
- *several notices for one end;* the end noticed by *the next beginning*; the end as *that of the last process*;
- *safe, never automatic:* what nobody claims stays;
- attribution *decided later*. Principle 1 ("never nobody") seems to exclude it. That is a remark on the contract, not a reason against it.

RUN, DECLARED, OPENER and PROCESS remain useful as names of corners. They are no longer the units of comparison.

## 3. What is independent of what

| Pair | | Witness or reason |
| --- | --- | --- |
| attribution and way | **independent, if the object leads to its place** | A: a worker has its own base and uses its creator's descriptors |
| attribution and beneficiary | **independent** | errno is the thread's, the descriptor the client's, the table the library's, in one call |
| party and *who notices* its end | **independent**; the party only decides which event counts | the end of a run can be noticed by start code, dos.library, or both |
| clean start and noticed end | **independent** | B: each opening starts fresh, whether or not the last program was ended |
| withdrawal, effects outside, reclamation | **independent, in this order:** withdrawal never after reclamation; effects at the event | base unfindable, file unlocked, pool waits for a thread |
| party and content at the start | **independent** | a umask that belongs here and was copied from there |
| identity and where it is kept | **independent** | a run's number can travel in a slot, an argument or a register |
| *who notices* and *who works* | independent, **except** when the ending task no longer exists (`RemTask()`) | |
| attribution and identity, extent | **dependent:** nothing can belong to a party that cannot be told apart or has not begun | constructors before the announcement |
| attribution and deviation | **dependent in need:** no default is right for every silent call, so every default needs a way to say otherwise | |
| "who is running" for attribution *and* for beneficiary | **one binding serves both,** and must be put back after nesting *and* suspended during callbacks | QA-101 |

**One coupling is easily missed** (I). Mechanisms may differ for each kind of state, but where two kinds belong to the *same party*, they must recognize it in the same way. A uses the return address for bases, task and return address for memory, the slot's content for errno, and a comparison of locales for the thread's locale. The faults found by reading in the [rules check](rules-check.md#7-new-observations-about-the-sources) lie where these disagree. Whether *one* record for each party is needed, or only agreement, is open.

**Correction of the draft:** it asked for one identity for everything. That is too strong. Within one call several parties are rightly present.

## 4. What the separation changes in the first confrontation

Its text and marks stay as published.

| There | Seen from here |
| --- | --- |
| "two families: who is running, or the door" (result 1) | holds for *attribution* and *beneficiary*. For passed objects it is not a property of the family |
| OPENER "cannot share by itself", since a number does not cross (result 5; QA-042, 043) | holds for OPENER **as defined**. With numbers that lead to their object, this is an addition of its own, to be named, and it is available to every composition. Whether it leaves the principle is of no interest here |
| DECLARED contradicts for modules with one base (QA-046, 047) | divides: *passed* objects depend on the way; what is *not passed* (`stderr`, umask) keeps the weakness |
| no rule serves a silent library in both roles (result 2) | holds for full service. For *safety* alone it does not (section 5) |

**The price of the way must be named too.** Origin in the block costs memory for each block and can point to something that is gone. Numbers for the whole system cost a lock and must not be given out again too early; duplicated descriptors share a file but not a table. **Numbers 0 to 2 exist in every program**, so no register can tell whose they are; for these the running program or a base still has to be known (found by an evaluator; A registers only numbers above 2). A has such a register for some numbers; that shows that it is possible, not that it suffices.

## 5. The silent library

It makes the same call for its client's string and for its own table (S). What each rule does when it is wrong:

| New object belongs to | Wrong when the library | Error | Who pays |
| --- | --- | --- | --- |
| the running program | keeps it | **use after it is gone** | later clients, far from the cause |
| the library | returns it | stays until unloading; **gone too early** if the client keeps it longer than the library stays loaded | system; seldom the client |
| the module's kind (one base: the library's) | does both | one of the two above | as above |
| both together | returns it, and the client forgets it | late: stays while the library stays | system |
| nobody, until released | the same | stays for ever | system |
| only what is declared | is old | no service, or no promise | user of old software |

- **Two properties were mixed until now:** *safety* (nothing goes while a legitimate user has it) and *timeliness* (it comes back at the end). Only for both at once is there no rule.
- **"Both together" is not a solution found.** It needs to know both parties at creation. For `posixc` in A the module is not visible today, since program and library have the same base, so the rule would not even apply there. It needs records for pairs, delays, and does not cover memory passed on to a third party (QA-066). For a library that calls the C library on its own thread there is no client. Its price has not been estimated.
- **Speaking has no safe rule.** Umask, `stderr` or variables must be somebody's at the moment of the call. An error is momentary, but it can be visible or, with permissions, matter for security.
- **Effects outside reverse the asymmetry:** for a lock or a file, *late* is the damage. A rule that is good for memory need not be good for files.

- **"The module" and "the opening" are two parties.** A library that opens the C library once for each client loses its data with that client, though the module stays.

## 6. Compositions

Sketches, to show the breadth. **Not judged; the order means nothing.** "Adds" lists what goes beyond present mechanisms (rule R8).

| | Attribution of a silent library's object | Beneficiary | Way | End of a run noticed by | Adds | Known pressure point |
| --- | --- | --- | --- | --- | --- | --- |
| **a** | running program | running program | through the program | starter | run known outside C; act for a library's own things | silent caches; survivors |
| **b** | the library | running program | object leads | starter and announcement | the same; origin; register of numbers | forgotten results; results kept longer than the library |
| **c** | both together | running program | object leads | starter | as b; records for pairs | waste while libraries stay; own threads |
| **d** | whoever was named; else the program | the door | object leads | announcement; next beginning as a net | naming; origin; register | nested programs that end by `Exit()`; one base for all clients |
| **e** | the module | the module | object leads | opener's close | register; a clean start after `Exit()` comes from fresh bases | messages and settings of the client in a library; in conflict with the project's direction |
| **f** | by kind: memory with the library, files with the client | running program | object leads | starter | a list of kinds | a library's own log closes with a client |
| **g** | running program | running program | through the program | end of the last process | processes attributed to runs | permanent threads; a run without end |
| **h** | as today | as today | as today | last close | corrections only | effects outside wait for a library |

**Combinations that cannot hold** (S), 1 to 7 agreed between at least two of the three descriptions, 8 found during the judgements:

1. a run as owner, and the last close as its only end;
2. announcement as the only notice, and a promise that covers `Exit()` or `RemTask()`;
3. calls that do not say for whom, libraries that do both, and always the right attribution (first worded for "unchanged binaries"; linking again does not change it);
4. the task alone as identity, and several programs on one task;
5. the command's return as unconditional end, and silent survivors that keep working;
6. immediate reclamation, unknown remaining users, and safety;
7. separate tables for each party, and bare foreign numbers, without mapping or register.

8. "whoever started it notices the end", for a program in a process of its own: there the starter's call returns at once. Somebody else has to notice.

Only these, and dependences of section 3, limit the combining. **How many compositions remain, and which are worth judging, depends on the [decisions](confrontation-questions.md).**

## 7. Agreement, and what it is worth

- *Joint* attribution, separate way and owner, and the four meanings of an end appear in more than one description. The evaluators got the same contract and the same facts, chosen by us. Agreement can come from there.
- The Claude evaluator **was shown the names of our four designs** by its environment, in a message of the project owner, and says that it cannot exclude an influence on vocabulary. Codex saw none of it.
- Both evaluators find that our contract leans: the notion of a run contains an undecided question ("in whatever processes it uses", yet with *an* end); "never two" and "never nobody" speak against joint and deferred attribution by wording; condition 2 assumes that "for a client" is known at the call, which the facts deny. **Recorded, not changed.**

## 8. First judgements

Four compositions, [defined in six lines each](evidence/alternatives-2/package/PART-B.md), in four scenarios, by both evaluators: [comparison](evidence/alternatives-2/results/comparison.md). 6 of 16 verdicts agree. Half of the differences arise because the definitions leave questions of section 1 unanswered. The practical use of this text is therefore first of all that of a **form**: a composition can be judged when it answers all thirteen questions, or says that it leaves one open.

**The sketches in section 6 do not meet that demand.** They must not be judged as they stand. They are replaced by the [complete compositions](compositions.md).
