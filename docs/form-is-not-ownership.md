# T07 again: the form of an opening does not say whose a file is

2026-12-29, asked by the owner: *have we given the way in which a library is opened a meaning of ownership that it does not have?* **Yes. It is not coherent with our own rules, and the reading of [slice 2](slice-2.md#5-whose-is-a-file-that-a-library-makes-in-a-clients-call) is withdrawn.** No code is changed; M's mechanisms are not brought back.

## 1. The case

A library with a base for each client opens a log and keeps its number for all its calls (T07 *each*). On unchanged AROS and on the slices the library's next line can land **in a client's file, and success is reported**. M passed all kinds of it.

## 2. What we had agreed, and what the slices do

| | |
| --- | --- |
| **[Rules of state](rules-of-state.md#1-three-facts-three-ways), accepted** | three facts, never one for another: *for whom* the task works, *which module calls*, *what the object says*. The number of a library's own file is told by the object |
| **Slices, in the code** | an opening notes **one** name, `CurrentTaskRun()` at that moment. With one base for all that is the library's. With a base for each client it is the client's, *and that a library made the opening is forgotten* |
| **Slice 2's reason** | "the author has already said it, by the form". It also said that no source states this |

So one fact stands in for another again, only at a new place. *That is the fault that we set out to end.*

**The fact is not unknown, it is thrown away.** Slice 2 wrote that the opening "does not know which module's code made it". That is true of our implementation, not of the system: genmodule writes the opening of the library, and knows whose it is. M used just that (its M2), without return addresses.

## 3. What each option may rightly say

| Option | Its own duty | What was laid on it besides |
| --- | --- | --- |
| **a base for each client** (`pertaskbase`, `peropenerbase`) | the library's *own data* are separate for each client | *compensation:* a way to reach the client's numbers and streams, as nobody could say for whom one works. **By us, in slice 2:** that files made there are the client's |
| **`rellib`** | access: by which opening the library calls the C library | the sign of who calls, and of whose state |
| **`norootrellibs`** | "my root base calls nothing": loading opens nothing, and holds nothing ([assessment](norootrellibs.md)) | *compensation:* keeps the first client's base from being held. **Not needed for that on the slices:** what is opened at loading is in the library's name |

**`norootrellibs` has no part in T07.** The test library has it. Linked without it, the same result: the library's line in the client's file (cases *an* and *cn*, one run each; T08 *a* right as before).

*None of the three has to go. Each says something about access, data or cost. None says whose a file is.*

## 4. M passed. Was M right?

In the isolation, yes. In whose the file is, it presumed as well, only the other way round:

| In a client's call the library makes | Slices: the client's | M: the library's |
| --- | --- | --- |
| **a log of its own** | **wrong:** gone with the client, or written into a foreign file | right |
| **a file for the client** (`gzopen()`), which the client forgets | goes with the client | **stays, with its lock, until the library goes** |

From silent source the two look the same. **Two facts do not answer it either:** they say *made by this library, while working for this client*, not whose it was meant to be.

## 5. What does follow from keeping both facts

The two duties come apart:

- **Isolation** needs no answer to "whose". If it is known that a library made the number, its next use through *any* of its openings finds that file, or, when the file is gone, an **error**. *Never somebody else's file in silence.* This much is owed (QA-105).
- **How long the file lives** after the client is a matter of contract, *open since E4*. A presumption is allowed there if it is called one, and does not keep things without end.

**So T07 is a gap of slice 2's rule and of its implementation, not of the three facts.** It counts against us in the judgement all the same: we had the fact and dropped it.

**To be looked at with it:** new blocks follow the same rule in slice 1. The rules of state give them to *the module that calls*.

## 6. If it is tried

*Not built. A prediction, so that it can be refuted.* genmodule states the library beside the client at the opening; `posixc` notes both with a file.

- T07 *each*, *a* (client alive): isolation and continuation pass. *b*, *c* (client gone): isolation passes, continuation as the contract says.
- T08, `z1`, and what a client forgets in `gzopen()`: as now.
- **It speaks against the idea** if the library's number can not be told from a client's that gets the same one later, or if keeping numbers back for that costs more than it saves; or if a library linked before works worse than today.
