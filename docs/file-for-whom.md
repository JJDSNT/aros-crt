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
