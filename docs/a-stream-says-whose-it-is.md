# A stream says whose it is

2026-12-29/30, [authorized by the owner](contract-decisions.md#2026-12-30-a-stream-is-asked-whose-it-is-nothing-else-at-the-same-time). Trial 1 of the [scopes of state](scopes-of-state.md#9-a-next-step-if-wanted). *Experiment on `slice-4`, `posixc` only. H1, the other contracts and AROS as published stay as they are.* **Sections 1 to 4 were written and pushed before any code.**

**Not part of it:** numbers of files, results and places of clients, and for whom a thing was made. *Each has its own time.*

## 1. The question

`fopen()` notes in each stream who opened it (`fn->state`). `fputs()` and the others do not ask it. They take the number out of the stream and [look for its holder](scopes-of-state.md#4-indirect-calls) again, in two tables: of the library whose C library is called, and of the client. A stream that somebody else has handed on is in neither.

**Can what the stream has kept already preserve its identity in indirect calls, and only as long as it is valid?**

## 2. What the note says, and what it does not

By reading, before any code. *The plan "ask the stream" was too simple in three points.*

| | | So |
| --- | --- | --- |
| **1** | **It says who opened the *stream*, not whose the *number* is.** A library may call `fdopen()` with a client's number (`bz2` does call `fdopen()`) | ask the opener first; *if he does not have the number, look as today* |
| **2** | **It points to the opener's state, and that may be over.** Memory that was given back would be read | a third party's stream counts only if that state is alive **and has this stream in its list.** Both are there |
| **3** | **0, 1 and 2 are places.** A library's `stdout` leads to the client of the moment ([slice 2](slice-2.md#4-the-hypothesis)). And a child of `vfork()` has the stream of its parent, but numbers of its own | both as today |

*Point 2 is the validity that a number can not give:* a closed stream is in no list, whoever has its number by now.

**What it does not do:** it holds nothing. A stream ends when its opener closes it or ends. *Whether somebody who was given one may count on it for longer is H1's question for blocks, and is not asked here.*

## 3. The change

- One function, *whose is this stream*, with the rule above. The operations on streams use it instead of the number.
- `fclose()` closes in that holder's table.
- **Nothing new is stored;** no interface, no new list, no change for numbers. *`freopen()` is left out:* it opens a new file on a number.

## 4. Predictions

| | X, Y libraries; A a client | `slice-4` | After |
| --- | --- | --- | --- |
| **F1** | X hands its own `FILE` to Y, all pairs of forms | refused if X has one base or *shared* | **written, all** |
| **F2** | X hands its *number* | refused | **refused, unchanged** |
| **F3** | X returns its `FILE` to A, who writes himself | refused | **written** |
| **F4** | Y closes X's stream, X looks | refused, X's is open | **closed for X too,** the number is free |
| **F5** | X closes it, and opens another file, which gets the same number; Y uses the old stream | refused | **refused.** *The other file gets nothing* |
| **F6** | X is unloaded; A uses the stream he was given | refused | **refused, no crash** |
| **F7** | A gives Y a stream of his own | right | right |
| **F8** | X makes a stream from A's number (`fdopen()`), writes; hands it to Y | right; *(handed on)* right | **right, both** |
| **F9** | X's `stdout`, for two clients in turn | each his own | each his own |
| **F10** | A hands his stream to another program | refused | written while A lives, **refused when he has ended.** *A widening, to be looked at* |
| **F11** | tests of the suite about files, children and threads | - | no verdict changes |
| **F12** | time of `fputc()` for a program | - | within 5 % |

**Refuted if** a new note is needed; if a second place outside the operations on streams has to know; if F5 or F6 reach a wrong file or crash; if anything right today becomes wrong.

**Weakest:** if a new stream is made at the very address of a closed one, the old pointer names the new stream. *Neither C nor this can tell.* And between the look-up and the use the holder can end, as with every number today.

## 5. Results

2026-12-30. Hosted x86_64, one CPU; the cases three times, the suite once. [Evidence](evidence/part-2/a-stream-says-whose-it-is.txt), [patch](../patches/part-2/experiments/stream-asks.diff), [test](../tests/part-2/streams.c). A control ran T07 and T20 with the same programs on both systems, three times each.

| | Outcome |
| --- | --- |
| **F1, F3, F4** | **held,** 7 pairs of forms, 3 of 3 |
| **F2** | **held:** a number stays refused |
| **F5** | **held, and more than predicted.** Where X has a base for each client, `slice-4` wrote the old stream's text *into the other file and reported success*. Now it is refused |
| **F6** | **held.** *Where X has a base for each client the stream is A's, and goes on* |
| **F7, F8** | **held** |
| **F9** | held for one client; *two in turn were not run in this test* |
| **F10** | **held.** While A lives, the other program writes into A's file. After A's end it is refused, 3 of 3; `slice-4` read memory that had been given back, and mostly reported success |
| **F11** | 97 verdicts that could be compared with our earlier campaign on `slice-4`: none differs |
| **F12** | **held.** A program: 12 ticks for a million `fputc()`, before and after. A library, its own stream: 16 and 15 to 16. Its client's stream: 22 to 25, before 22 to 24 |
| *added* **F13,** a child of `vfork()` whose stream a library uses | child and parent each in their own file, as before |

**The question is answered with yes, as long as the opener is another one than who calls.** Nothing is stored that was not there, and only the operations on streams know of it: 116 lines more, 33 less, in 21 files; most of these are one word. *It is not "less code", as the [scopes](scopes-of-state.md#9-a-next-step-if-wanted) had predicted.*

### Control: T07 and T20, the same programs on both systems

| T07, a base for each client, with a stream | `slice-4` | With the stream asked |
| --- | --- | --- |
| *as*, A lives: isolation, and the log goes on | fails, 3 of 3 | **both pass, 3 of 3** |
| *bs*, A has ended, B in another process: isolation | fails, 3 of 3 | **passes 2 of 3, fails 1 of 3** |
| *cs*, A has ended, B after it in the same Shell: isolation | fails, 3 of 3 | **passes, 3 of 3** |

- In *bs* and *cs* the library's print is refused where the test passes. *The log itself ends with A, as before:* how long it lives is not this trial's question.
- With a plain number (*an, bn, cn*) nothing changed: fails, as F2 expects.
- **T20: no verdict differs.** The differences against the release's stored suite came from other builds of the test programs.
- **Nothing that was right on `slice-4` is wrong now.**

### An error of our first version

It asked for 0, 1 and 2 *before* it asked whether the stream was alive, and so read the number out of memory that had been given back. F10 found it. Now nothing in a stream counts before it was found with its opener. *All results are from the second version; the suite was begun again.*

### Where it does not hold

- **An address is not an identity.** The stream notes the *address* of its opener's state. When A has ended, B's state can be made at the same address. Then the old stream looks like B's own, and is not checked. **T07 *bs each* fails in 1 of 3 in this way, before in 3 of 3: the library's line stands in B's file, in silence.** *The cause is derived by reading and not shown.* It fits that this verdict [comes and goes](slice-4-libraries.md#9-other-targets) on `slice-4` too.
- Two ways out, *neither built:* check one's own streams as well, which would cost every program time; or note the opener's *name*, which is never used again, in place of the address. The second is the same field with another content.
- A stream made at the very address of a closed one, and an end between look-up and use: as said in section 4.

### For the owner

**F10 is a widening.** A program can use a stream that another program gave it, while that one lives. It harms nobody who did not give it, but nobody had asked for it. *It follows from the rule, and to forbid it would need an exception.*
