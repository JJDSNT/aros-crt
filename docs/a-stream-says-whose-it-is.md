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
