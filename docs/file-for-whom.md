# "This file is for whom I am working": the trial

2026-12-30, [authorized by the owner](contract-decisions.md#2026-12-30-a-trial-for-the-purpose-of-one-file). An experiment on the joined build after [the trial for K6](opened-or-asked.md), with our test library and our own copy of `z1`. **The new constant is experimental. No interface is approved, no contract is changed.** *Sections 1 to 4 were written and pushed before any code.* X, Y are libraries; A, B, C clients.

It rests on [where is a declaration needed at all?](purpose-of-a-resource.md)

## 1. The questions

1. Does a file that a client forgot end with him, *without* touching what is rightly held?
2. Is a number that has become invalid never somebody else's file?
3. Does the same statement give a file made for a client **his** `umask()`, and one that the library makes for itself **its own**, without a second rule?

## 2. The distinctions, and what stands for them

| Owner | In the trial |
| --- | --- |
| the original client's right of access ends with him | the descriptor said to be for A is ended when A's program is over |
| a reference that was only **lent** answers with an error | whoever still has that number, or a `gzFile` that holds it, gets `EBADF` |
| an **independent** reference, rightly acquired, is not touched | a descriptor made by `dup()` is one of its own and does not carry the note. The file closes with the last of them |
| an invalid number never leads to another file | the number stays taken until the library itself closes it |

**So the note belongs to the descriptor and not to the open file.** `FD_CLOEXEC` is just so: `dup()` does not copy it, and closing one descriptor leaves the others.

## 3. The form

| | |
| --- | --- |
| **said by** | `O_FORCALLER` at `open()`, or `FD_FORCALLER` with `fcntl(F_SETFD)`. *Working names* |
| **noted** | on the descriptor: the name in which the task works now |
| **no effect** | if that name is the maker's own: a program, a library at its setup or in its own thread |
| **when it ends** | `TNA_RUNENDS`: `dos` says that a program or process is over, in its own context, where one may wait. *There the loans of 0, 1 and 2 end already* |
| **what happens** | the descriptor lets go of its file; its place in the table stays, and says `EBADF`. `close()` by the library frees it |
| **a new file's permissions** | with the mask of whom it is for, if he has one; else with the library's |
| **child of `vfork()`** | it [stands for its parent](relations-on-paper.md#4-the-seven-cases): the *parent* is noted. The mask is the child's own |

**What each dimension gets:**

| | |
| --- | --- |
| identity, context of work | read, never changed |
| ownership | the number stays in the library's table |
| right of access | the finder of numbers is not touched. *A does not get the number* |
| permissions | the mask is asked for at the making, and not kept with the purpose |
| duration | follows from purpose and from the end that `dos` tells; dup'd descriptors have their own |

**Not built:** anything for memory, for a whole library, for `z1` by name, in `lddemon`, `task.resource` or `dos`.

## 4. Predictions

Hosted x86_64, one CPU. *Before* is the joined build with K6.

| | Case | Prediction |
| --- | --- | --- |
| **U1** | A forgets a file said to be his; X stays loaded | closed at A's end, can be deleted. *Before: stays* |
| **U2** | the same, nothing said | stays, as before |
| **U3** | X's own log, written in A's and B's calls | whole. The same if the word is said while X is set up |
| **U4** | A's number handed to B; A ends; C has a file opened; B uses it | B: `EBADF`. C's file untouched |
| **U5** | X closes the number after that | an error, and the number is free again |
| **U6** | `dup()` in B's call before A ends | B's goes on after A's end, reads and writes the same file |
| **U7** | A ends while another task is waiting in a read on the file | no crash. *What the read answers: not predicted* |
| **U8** | A has `umask(077)`, X has 022 | file for A: 600. X's own, in the same call: 644 |
| **U9** | X has a stricter mask than A | file for A: with A's |
| **U10** | A has no C library, so no mask | with the library's |
| **U11** | a child of `vfork()` lets X open a file, and ends | it goes with the parent's program |
| **U12** | `z1`: `gzopen()` forgotten; `umask(077)`; a `gzFile` handed on | as U1, U8, U4 |
| **U13** | **X keeps a log of its own by `z1`, in A's call** | **lost for X at A's end,** heard as an error. *`z1` can only say "for whom this task works", and that is A, not X* |
| **U14** | a thousand programs forget one file each | no file stays open; **a thousand numbers stay taken** until X goes. *Before: the same, with their files* |
| **U15** | old `z1`, old libraries, programs that say nothing; suite | no verdict differs |
| **U16** | size | below 60 new lines in `posixc`; nothing outside it |

**U13 is expected to fail the owner's third distinction:** X acquired that file rightly. It is written here so that it can not be found by surprise. *If it comes so, the note is right for who is called by a program, and not yet for libraries that call each other.*

**The trial is refuted if:**

- a library that says nothing sees any difference by itself;
- an ended number leads once to another file, or a descriptor from `dup()` ends with A;
- the finder of numbers, `lddemon`, `task.resource` or `dos` has to be changed;
- the mask needs a statement or a rule of its own;
- something has to know that it is `z1`.

## 5. Results

[Output](evidence/part-2/file-for-whom.txt), [patch](../patches/part-2/experiments/forwhom.diff), [test library](../tests/part-2/forwhomlib.c), [clients](../tests/part-2/forwhom.c). Hosted x86_64, one CPU. The same programs ran on all systems; the system before does not know the constant and ignores it. *Unchanged AROS is the central pair of 2026-12-22, a later revision than our base.* The three rounds were right alike, but for the test of the logs, which expects a fresh library and is judged by its first round.

### The owner's distinctions, called by a program directly

| | Unchanged AROS | Before | **Trial** |
| --- | --- | --- | --- |
| a file said to be A's, forgotten | stays open | stays open | **closed at his end** |
| B uses the old number, while C has a file opened | goes on in A's file | the same | **`EBADF`; C's file untouched** |
| a stream (`FILE`) of A's, used after his end | works | works | **an error;** what A wrote is in the file |
| a descriptor from `dup()` | goes on | goes on | **goes on,** and the file closes with it |
| the library closes the ended number | - | - | `EBADF`, and the number is free again |
| nothing said; the library's own logs | whole | whole | **whole** |
| opened in a child of `vfork()` | *the test crashes* | stays open | goes with the parent's program |

### `z1`, with the word in `gzopen()` and nothing else

| | Unchanged | Before | **Trial** |
| --- | --- | --- | --- |
| `gzopen()` forgotten | closed | **stays open** | **closed** |
| `umask(077)` of the program | *700, whatever the mask* | **644** | **600** |
| `gzFile` lent to B, A over | an error | goes on | an error, never C's file |
| **another library's own log by `z1`** | **whole** | **whole** | **lost at A's end, `EBADF`** |

### `umask()`

**Yes, it follows from the statement by itself,** in both directions, also where the library's mask is the stricter one:

| | File for A | The library's own, same call |
| --- | --- | --- |
| A 077, library 022 | 600 | 644 |
| A 022, library 077 | 644 | 600 |
| A without a C library, library 027 | 640 | - |
| child of `vfork()` with 077 | 600 | - |

*No second word and no second rule:* who it is for is looked up once, his mask is asked then, and neither mask is changed. The purpose does not *contain* a permission. It says whose is asked for.

**Its limit:** only if it is said **at the making.** By `fcntl()` afterwards the file is there already, with the library's mask. So `fopen()` has no way to it. *Unchanged AROS of that revision gave every new file 700 in this test; there the mask did nothing.*

## 6. What did not come out right

### Libraries that call each other (U13, foreseen)

X keeps a log of its own and writes it by `z1`. `z1` says "for whom I work", and the system answers A, for A's program is running. At A's end X's log is closed. **X acquired that file rightly, so the third distinction is broken.** The error is heard, no other file is touched, *but on unchanged AROS and before the trial it was right.*

**The mistake is not in the note but in the question.** `z1`'s client here is X, not A. *The fact exists:* each copy of `z1`'s base notes who opened it (`dupbase->run`, **read**), and X's copy says X. `posixc` does not see it; it knows only the name in which the task works.

| Way, on paper | |
| --- | --- |
| the statement takes the client from the copy of the base through which the call came | exact in this case, and what the old form did. **Needs a way from the copy to the C library,** and a library with one base has no copies |
| use the name only if that program has opened `z1` himself | `posixc` hears of clients already (step 3). *Only half:* wrong again if A uses `z1` too |
| X says "I am asking now" | [withdrawn](h1-h8-proposed.md#2-does-the-act-respect-the-separation) |

**None was built.** It is [F135](who-asked-and-m.md) from the other side: *who stands between is not known.*

### A's end waits for somebody else's `read()` (U7)

If another task is waiting in a read on the file, **A's program does not end before that read does.** 3 of 3; not so before, nor on unchanged AROS. No crash. `close()` in AROS waits for running input and output on the last reference; that rule now acts at a place where A can not know of it. **It is against [T1](task-life-contract.md), a program ends in bounded time.**

*The cause is older than the trial:* `read()` holds no reference of its own to the file, so whoever closes has to wait. With one, the last user would close and nobody would wait. *That changes every read and write, and was not touched.*

### Numbers stay taken (U14, foreseen)

After 201 programs that forgot one file each: no file open, *but a program's next number was above 200, and 3 before.* The same before the trial, and on unchanged AROS with this library. **For `z1` it is worse than unchanged AROS,** where the number goes too. A set for `select()` ends at 64. *It is the price of "never another file", as long as nobody says that no one holds the number any more.*

### Size (U16)

**Not met:** 90 lines more, 8 less, *81 of them code*; I had said below 60. All in `posixc`; the finder of numbers, `lddemon`, `task.resource`, `dos` are untouched.

## 7. The predictions

| | |
| --- | --- |
| U1 to U6, U8 to U12 | **met** |
| U7 | no crash, *but the end waits:* a fault that I had not foreseen |
| **U13** | **failed as foreseen** |
| U14 | met; the harm to a program's own numbers was not foreseen |
| **U15** | short set as before; suite *running* |
| **U16** | **not met** |

**Against the reasons for refutation:** an ended number never led to another file, `dup()` was never ended, the finder is untouched, the mask needed no rule, nothing knows `z1`. **But a library that says nothing, X, does see a difference, because `z1` speaks for it.** *So the trial is refuted for a library that other libraries use, and `z1` is one: `png`, `tiff`, `freetype2` and Mesa open it.*

## 8. Judgement

- **The form is right:** a note on the descriptor keeps all the dimensions apart, and gives the end and the mask from one word.
- **The answer to "for whom" is not good enough yet.** "Whoever is running" is the program, and the client can be a library.
- **`z1` should not say it in this form.** It would mend one guarantee and break another.
- *What the two open points have in common:* somebody uses or stands between, and the C library does not know him.

## 9. For the owner

> **Continued:** [who is the client, an end that waits, numbers that pile up](after-the-file-trial.md), three observations of the owner, evaluated on paper.

1. Is the note on a descriptor **taken as an experimental result, not as a base,** and the constant left out of the joined build?
2. Shall the question **"who is the library's client in this call?"** be studied on paper, from the copy of the base? It is common to U13 and F135.
3. The end that waits for somebody else's read: with the consolidation, together with a reference for running input and output?
4. Until then: **a file forgotten in `z1`, and a program's mask for it, stay guarantees lost by the new form,** on the list for the audit of A5.

## 10. Limits

- One CPU, x86_64. A read that runs while the file is ended has [no reference of its own](#as-end-waits-for-somebody-elses-read-u7): with several CPUs *derived* as a possible fault, as with any `close()` today.
- Threads that go on after `Exit()`: the file ends when the program returns, as the loans of 0, 1 and 2 do.
- If the name is another library's (at its setup), the note is not made and the file stays; its mask is that library's.
- The memory for each forgotten file was measured with too much noise to be used.
