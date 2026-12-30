# The right to use a file, on paper

2026-12-29. Continues [what is pending of T07](closing-the-evolution.md#7-pending-of-t07) in the light of the [owner's direction](contract-decisions.md#2026-12-29-a-process-that-nobody-spoke-for-and-the-right-to-what-it-was-handed). **Reading and reasoning. Nothing was built or run, no contract is changed, no interface is proposed.** Marks: **run** (earlier), **read** in the code of the slices, **derived**, *open*.

## In short

1. **The three dimensions exist already in `posixc`, for files:** a name, an entry in a table, an open file with a count. *What is wrong is how the table is chosen: by the name of who runs.*
2. **A right can already be given in four ways, without a new interface** (section 2).
3. **One of the four is not honoured.** Who calls through the program's base should reach the program's files. It does so only as long as the caller has no state of its own. *This corrects step 4, and it splits F129:* for a function of the program that a library's thread calls, the right **was said, and we ignore it**.
4. What remains of F128 and F129 is a **bare number** given to another context. There the system sees no right. An error is the honest answer, *and the ways of section 2 are the remedy*.
5. **How long a file lives does not have to be decided for isolation.** The number can stay taken longer than the file. That has a price (section 5).

## 1. The three dimensions, where they are today (read)

| Dimension | In `posixc` | In Zircon, Plan 9, Linux |
| --- | --- | --- |
| **identity** of who runs | the name, `CurrentTaskRun()` | process |
| **right** to use | an entry in a table of numbers | handle; entry in the table |
| **the file and its life** | `fcb` with `opencount`: open as long as an entry refers to it | object with a count |

So the structure is there. Two things blur it:

- the table is found by the **name**, so that who runs decides what may be used;
- an entry lies in **one** table, and its end is the end of that table's holder.

## 2. How a right can be given today

| Way | What is given | State |
| --- | --- | --- |
| **the program's base** | all of its files, shared | works for a plain process and a plain task without state of their own ([**run**](slice-4-libraries.md#8-tasks-without-a-program-blocked-threads), `bare` *p, t*). *Not otherwise: section 3* |
| **`pthread_create()`** | the same, with the program's name | **run** |
| **`dup()` in the giver's call,** by a library with one base | one file. The new entry lies in the *library's* table and counts for itself | [**run**](a5-first-steps.md#5-step-2-what-came-out), T31 *c2, e2* |
| **a handle of `dos` at the making,** `NP_Input` and the like, with `NP_CloseInput` | one file as input, output or error, lent or for good | the convention of `dos`; *not run for this question* |

A child of `vfork()` gets copies of all entries; that is the fifth, for programs only.

**They differ in what is given:** all, one, or one of three fixed places. *Plan 9 has the same steps:* the table shared, copied, or clean. A declared right does not need the identity of the giver; only the first and the last way were ever mixed up with it.

## 3. A right that was said and is ignored

`__posixc_stateof()` begins with the state to which the base leads. Then it asks whether the *name* of the caller has a state anywhere, and if so takes that one (*read*). So:

| Who calls through the program's base | Gets | Should get |
| --- | --- | --- |
| a plain process without state of its own | the program's | the program's |
| **a plain process that has also opened `posixc` itself** | **its own** (*derived*) | the program's: it chose that base |
| **a function of the program, called by a library's thread** (T31 *f*) | **the library's:** `write()` to the program's number fails (**run**) | the program's. [W2c](task-life-contract.md#whose-is-a-task) says so: "it works with the program's things" |
| a child of `vfork()`, on its parent's base | its own | its own: the child *said* a name of its own |

**[Step 4](plain-process-on-paper.md) said that a process uses the state to which the base of its call leads. For the second row that is not so today.** It is the rule we want, not what the code does.

**Why the name goes first.** Two cases need it: the child of `vfork()`, and *a library that opened `posixc` by hand in the first client's call and then serves others through that one base*. There the base says A, and the work is for B.

**Could the two be told apart?** The branch `evolution` notes with each opening which module made it, and nothing for the program itself. A base that the *program* opened could then lead to the program, except for its child of `vfork()`.

- *For it:* it would answer T31 *f* and the process with two bases by a fact that we keep already, and takes an exception out.
- **Against it:** the note is made by genmodule. An opening *by hand* in a library, or in one linked before, looks like the program's. B's work would then go to A's files. *Today it is right.* That is a regression in sight, and the reason why this is **a hypothesis and no candidate**.

> **Run on the same day: [refuted as it stood](base-and-name.md#5-the-hypothesis-is-refuted-as-it-stood).** The second row of the table is confirmed. But a library that opens by hand has the *program's own* base, and from outside the two calls can not be told apart.

## 4. A bare number in another context

What is left: a library's worker that gets a plain number (T31 *c, d, e, g*), and a process that opens `posixc` itself and uses a number of its maker's (F128).

| Idea | Verdict |
| --- | --- |
| look the number up in the whole system | **rejected** in [step 4](plain-process-on-paper.md#4-what-the-rule-does-not-settle) |
| let the worker look in the tables of all who have the library open | **rejected.** The relation is real, but A closes the number, B gets it, and the worker writes to B's file without a word |
| the worker says for whom it works, for each job (W2a) | **sound,** `BeginTaskRun()` would do. *No library says it today, and the owner asked for no new interface* |
| **an error, and the ways of section 2** | **sound.** A legitimate use of today needs a change in the library: `dup()` in the client's call |

**So the direction holds, with its price named:** the right exists in the eyes of both sides, and the system does not know of it. *Not to be settled here:* whether a library that says nothing may lose what works today for the first client. That is why F129 stays open.

**Two kinds of old number,** kept apart by the [owner](contract-decisions.md#2026-12-29-two-trials-that-observe-what-a-stale-number-is-and-is-not):

| The number | Whose matter |
| --- | --- |
| **was closed by its holder,** who uses it all the same | the holder's. He gave the right up, and said so. If the client has got the same number since, a library in the client's call reaches the client's file. *Nothing observable tells this from a number that the client handed over, and the system is not asked to guess it* |
| **was ended by somebody else,** without its holder's doing: the library's file at the client's end (section 5) | **the system's.** The holder's right was never given up. Here the principle is owed: an error, never a foreign file |

*Corrected: the first version called the first kind a gap in the principle. It is a limit of what can be known.*

## 5. A file that a library made in a client's call

Three questions, for the form with a base for each client:

| | On `evolution` | |
| --- | --- | --- |
| who may use it | the client, and the library in any call | right while the client lives (**run**) |
| who gives it back | the client's end | |
| when it ends | then | **afterwards the library's number may stand for a foreign file** |

*Keeping the number is a **hypothesis**, not a solution chosen (owner).*

**The last row is the only fault, and it is one of the number, not of the file.** The library can hold a stale number only as long as it is loaded. So it would be enough that such a number stays taken until the library closes it or goes. The file could end with its client all the same.

- *Price:* a number, not a file, for each file that a library leaves open at a client's end; they add up while the library stays.
- *Price:* a program that asks for just that number by `dup2()`, as a Shell does with `exec 5>file`, would be refused. For a library with one base the slices do so already, but there the library takes its numbers from the top. Here they are low ones. **That narrows a legitimate use (principle 12), so it is no free answer.**

**The owner's open question becomes smaller:** not "whose is the file, or isolation fails", but only *which presumption is better where the author said nothing*.

| | Ends with the client | Ends with the library |
| --- | --- | --- |
| a file for the client, forgotten | given back | stays open, with its lock |
| a log for all calls | later lines get an error | goes on |
| on a mistake, one sees | an error | nothing, only a file that stays locked |

*We lean to the first:* it is what the slices do, and its mistake can be seen.

## 6. What this leaves of the list

| [Pending](closing-the-evolution.md#7-pending-of-t07) | Now |
| --- | --- |
| 1 new blocks | **not touched.** Memory has no table and no check; it stays with H1 |
| 2 the file after its client; the client that replaces a number | the first: section 5. The second: *open*, the same price |
| 3 one table, three answers | the structure can keep them apart; the choice of the table by the name is what mixes them |
| 4 a lighter carrier than a base | *open.* Section 3 would give the note a second use |
| 5 one client's file, or for all | needed for the lifetime only, not for isolation |
| 6 a number under another name | split: said by the base and ignored (section 3); not said at all (section 4) |

## 7. In the light of the purpose

Section 3 would replace a guess by a fact already kept: a sign in favour. Section 5 would add something that has to be explained: a sign against. **Neither is ripe for code.**

**Smallest next step** ([authorized and run](base-and-name.md)): a test that only *observes*: the process with two bases (section 3, second row), and a library that opens `posixc` by hand and serves two clients. The first would confirm what is only derived. The second is the case that can refute the hypothesis, and it is legitimate behaviour that has to stay.

**What would refute this page:** a right that is legitimately given today and fits none of the ways in section 2; or a caller, other than the two named, for whom the name has to go before the program's base.
