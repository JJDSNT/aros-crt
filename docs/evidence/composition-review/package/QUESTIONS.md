# The thirteen questions, and M1 and M2

## The questions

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

**Across all of them:** *what is promised to binaries that are not linked again?* (Claude as a question, Codex as a decision). It is no mechanism. **By the owner's later decision it is not a requirement either:** what existing binaries need is recorded for each composition, and excludes none.

This division is not proved to be minimal, nor complete. 5 and 6 could be one; 7 to 9 were one in the author's draft, and the evaluators are right to separate them: a file must be unlocked while its memory still waits.

## M1 and M2

Accepted by the owner on 2026-12-25 after the second delivery, M1 with a precision. Consolidated. M1 is used in the compositions, by their author only; M2 **not yet used**. Earlier judgements keep their words.

**M1. Complete definitions.** A composition answers each of the thirteen questions explicitly, for each kind of state where the answers differ. Every answer is one of:

| | Meaning | States |
| --- | --- | --- |
| **defined** | the composition says what holds | the answer |
| **postponed** | open on purpose | the possible answers known so far |
| **not applicable** | the responsibility does not arise here | why not |
| **dependent** | follows from another decision | which one, and what follows from each answer |

- An open question does **not** prevent a judgement on properties that do not depend on it. It **does** prevent a conclusive judgement on those that do: *insufficient*, naming the question. If all possible answers give the same result, the property does not depend on it.
- **Evaluators do not complete a definition, not even with what is obviously meant.** A question without any answer is a fault of the definition: it goes back to its author, and is not judged.

**M2. A word for what is not mandatory.** ***Not fulfilled:*** an expectation that is not mandatory is not satisfied. *Violates* stays reserved for mandatory guarantees. *Partly* is used only when a part is fulfilled that can be **identified in the expectation itself**. Evaluators do not introduce subdivisions of their own, such as the inputs for which a fault happens not to show. (Second sentence decided later the same day.)

