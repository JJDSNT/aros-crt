# Declaring what a resource is for: where is it needed at all?

2026-12-30, [asked by the owner](contract-decisions.md#2026-12-30-the-trial-for-k6-is-taken-as-a-base-the-purpose-of-a-resource-on-paper). **Reading and reasoning. Nothing was built or run, no contract is changed, no interface is decided.** H1 and H8 as [proposed](h1-h8-proposed.md#4-the-proposals) stay hypotheses. Marks: **run** (earlier), **read** in the code, **derived**, *open*. X, Y are libraries; A, B, C clients.

It follows [the first study](what-a-resource-is-for.md#6-saying-what-it-is-for) and [its corrections](h1-h8-proposed.md#2-does-the-act-respect-the-separation), and **corrects both in two places** (section 6).

## In short

1. **We had taken memory and files together. They need different things.**
2. **Memory: the declaration gives very little, and nothing where growth hurts.** While somebody lives who opened the library, H1 keeps every block, whatever the author says. When nobody does, the system can unload the library if memory is short, and then everything comes back *without a word*.
3. **Files: here it is needed.** A forgotten file is a lock that others feel, and lack of memory does not free it. A contract in force already says when it should end: [E2](task-life-contract.md). What is missing is only *that it was A's*.
4. **So the promise for a whole library is withdrawn.** What is left is small: a statement about **one file**, made by who opens it. POSIX has something of this kind, and AROS has it too: `FD_CLOEXEC`.
5. **One library is known to need it:** `z1`, for `gzopen()`. *That is an argument for restraint.*
6. **It has a trap:** the number of a file ended in this way must not be given out again too early. Otherwise an old `gzFile` leads in silence to somebody else's file.

## 1. When would the word give memory back?

The author can say "this is for A". He can not say "A has not passed it on": only A knows that. So [purpose never shortens custody](what-a-resource-is-for.md#1-four-questions-kept-apart), and the word can act only when no holder is left.

| State of the library | Holders | What the word gives | Without it |
| --- | --- | --- | --- |
| loaded, **an opener lives** | all openers | **nothing** (H1) | stays |
| loaded, nobody has it open | none | the forgotten blocks, *at once* | **they come back when memory gets short:** `lddemon` then unloads what nobody has open (`LDFlush`, **read**), and with it they go (step 4, **run**) |
| loaded, an opener ended **without closing** | none, but the open count stays | **the forgotten blocks** | stay for good, *as the code does* |
| unloaded | who opened, who asked | nothing | goes with the last holder |

**The second row** is a difference of time, not of whether. **The third** is a real gain, for a client that has already broken a rule of AmigaOS.

**The first row is the common one, and the one that grows.** `png`, `tiff`, `freetype2` and Mesa open `z1` (**read**, `.conf`). A loaded library that opened `z1` is an opener that lives. *While one of them stays loaded, no word brings back anything that a client forgot in `z1`.*

**What stays lost, plainly.** In the form with a base for each client, a block that A forgot came back at A's end, also with B still there: 46 KB for a picture, 312 KB for a packed file (**run**). In the new form it stays. **No declaration by a library recovers this without breaking H1,** for the same rule takes the block that A gave to B ([lost 6 of 6](for-whom-a-resource-is-made.md#7-where-it-meets-h1), **run**).

- [H4 (b) allows this growth](what-is-forgotten-and-h1.md#5-what-it-means-for-memory). *It is still less than was given before, and belongs on the list for the audit of A5.*
- **A way that exists:** a client who brings his own allocator (`zalloc`, `bzalloc`, `lzma_allocator`, `png_create_*_struct_2()`) has the memory himself, and it ends with him.

**A silent library's cache is never at risk,** since nothing is given back while it is loaded. *With a promise it would be, if the author forgets one exception. That is a danger taken on for the second and third row only.*

## 2. Files

| | A block | A file |
| --- | --- | --- |
| kept too long | costs room | **a lock: nobody can delete or replace it** (P4, **run**) |
| does lack of memory help? | yes, second row above | **no** |
| gone too early | silent damage | an error, *if the number is not given out again* (section 4) |
| contract on its end | H1 to H4 | **E2, in force:** what acts outside ends with the logical end of the run, unless it was handed on, lent or shared |

**In the new form a file that X opens in A's call is X's** (step 3), and stays until X goes. For a log of X's own that is right, and was wrong before (T07). For `gzopen()` it is short of E2. *From outside the two look alike,* so this has to be said.

**Who needs it?** Of the [seven libraries and `usergroup`](seven-libraries.md#1-library-by-library) one keeps a file for a client between two calls: `z1`. `freetype2` opens its files with `dos.library` and not with the C library (**read**, `builds/aros`). *Other libraries, outside the tree above all, were not examined.*

## 3. The form of the statement

**It has to be of the thing,** for one library can do both: a log for itself, a file for A.

> *Working wording:* **"this file is for whom I am working now."** Said by who opens it. Silence: it is the library's.

| Dimension the owner wants kept apart | What the statement does to it |
| --- | --- |
| **identity of the execution** | nothing |
| **context of work** | nothing: `CurrentTaskRun()` stays A's, and is only *noted* |
| **ownership** | nothing: number and file stay in X's table |
| **right of access** | nothing: X uses its number as before, in anybody's call. *A does not get it* |
| **custody** | nothing said: B may be given it as long as it is open |
| **end** | **follows by E2:** closed where A's own files are closed |

*In [the relations](relations-on-paper.md) I had the number go into A's table. That would tie purpose to access again; withdrawn.*

### A parallel in what exists

`FD_CLOEXEC` is a note on **one descriptor**, by who opens it, that says when it ends. It changes nobody's identity, table or rights; silence means "stays"; `fcntl()` sets it, or `O_CLOEXEC` at the opening. AROS has both (**read**), and `z1`'s source already passes such a flag through (`gzopen(…, "e")`, **read**).

| Way | For | Against |
| --- | --- | --- |
| **a note on the descriptor, as `FD_CLOEXEC`** | exact; no new function; follows a known custom; an old library has none and nothing changes for it | a new constant, *so it is an addition to an interface*; one place in a ported library has to be changed |
| a promise for the whole library | one line | all or nothing; the first forgotten exception loses a log; for memory hardly any use (section 1) |
| a variable in the source, or a line in `.conf` | customs of AROS | the same, only said elsewhere; the second beside the form |
| the library's own name around the call | no new interface | changes context and access. [Withdrawn](h1-h8-proposed.md#2-does-the-act-respect-the-separation) |
| the client opens the file himself, then `gzdopen()` | **exists and needs nothing:** the number is A's and ends with him | the program has to be written so; `gzopen()` is what programs use |

**I lean to the first,** if anything is built.

### Not answered by it: `umask()`

With `umask(077)` A lets `z1` make a file, and it gets 644 (P5, **run**): *others may read it.* It is tempting to let the statement decide that too. **It should not:** a mask is about rights, and the owner wants purpose apart from them. *A thought, not proposed:* the stricter of both masks, A's and X's, needs no statement and errs on the safe side; but it would make X's own log narrower too. **An open point of its own.**

## 4. The trap: an old number

Decided: [a descriptor that is no longer valid must never lead in silence to another holder's file](contract-decisions.md#2026-12-29-realloc-confirmed-a-librarys-worker-a-descriptor-that-is-no-longer-valid).

1. A calls `gzopen()`; X's number 5, said to be for A. A gives the `gzFile` to B and ends. 5 is closed, by E2.
2. C calls `gzopen()`. X's table gives 5 again.
3. B calls `gzread()`. The block of the `gzFile` is whole, by H1, and says 5. **B reads C's file.**

*When X itself closes a number, it knows that it is gone. Here somebody else has closed it.* So the C library has to answer for the consequence:

> **The file ends with A; its number does not become free.** It answers `EBADF` until X closes it, or nobody is left who may have it.

*"Who may have it" is the question of H1,* already answered by steps 2 and 4; no new relation is needed (**derived**). **The price:** a place in the table for each forgotten file while X has an opener. With `z1` that can be long, and the numbers are shared by the whole system through `fd.library`. *Not measured.* If this needs a list or a keeper of its own, the whole idea is to be judged again.

**A difference for B:** today, in the new form, his `gzread()` goes on after A's end. With the statement he gets an error. *With the form of before he did not have A's file either* (derived). E2 spares what was "legitimately handed on", *but a `gzFile` handed on by its pointer is seen by nobody.* **So a file said to be A's ends with A, also if B still wanted it.** For the owner to weigh.

## 5. If a trial is wanted: predictions

*Not authorized; written first.* Hosted x86_64, one CPU, our test library and a `z1` of our own.

| | Case | Prediction |
| --- | --- | --- |
| **U1** | A forgets a file said to be his; X stays loaded, B has it open | closed at A's end; can be deleted. *Today: stays* |
| **U2** | the same, nothing said | as today, stays |
| **U3** | X's own log beside it | whole, in every order (T07) |
| **U4** | the case of section 4 | B: `EBADF`, **never C's file** |
| **U5** | X closes the number after A's end | no harm; the number is free again |
| **U6** | A ends while another thread is reading the file | *the read ends rightly or with an error; no crash.* Weakest prediction |
| **U7** | said in a thread of X's own, or while X is set up | no effect: X works for itself |
| **U8** | a thousand programs that forget one file each | no file stays; the places held are counted |
| **U9** | a child of `vfork()` says it | *no prediction: when the child ends for this purpose has to be chosen first* |
| **U10** | suite, `openers`, streams | no verdict differs |

**Refuted if** a silent library sees any difference; if U4 fails once; if finding a number has to change; if a second relation beside "who opened" and "who asked" is needed; or if memory needs the statement after all.

## 6. Corrected here

| Said | Right |
| --- | --- |
| [when a forgotten file ends "is not said by any contract"](what-a-resource-is-for.md#files-stay-partly-open); [the same](what-is-forgotten-and-h1.md#5-what-it-means-for-memory) | **E2 says it,** in force since 2026-12-26. [One of our pages](relations-on-paper.md#3-what-each-relation-brings-about) had used it so |
| the promise "once for a library" is what is missing | for memory nearly without use, for files too coarse. **Withdrawn** |
| return while the library is loaded waits for the promise (E3) | [E3](h1-h8-proposed.md#e3-return-while-the-library-is-loaded) falls with it, *and with it the need for a question and a message from `lddemon`* |

*Why seen only now:* we asked how the purpose could be said before asking what it would give back.

## 7. What it means for step 5

| Part of step 5 | State |
| --- | --- |
| K6 | done for programs |
| F135, numbers | known limit, `EBADF` |
| missing message, period, promise | **not needed** |
| memory a client forgot, library still open | stays, by H1; *named for the audit* |
| **files a client forgot** | the note on a file; *trial or limit, the owner's choice* |
| `umask()` of a file made for a client | open |

**It gets smaller, not larger.** No new keeper, nothing in `lddemon`, nothing for memory.

## 8. For the owner

> **Decided, 2026-12-30:** [1 yes; 2 a trial, with `umask()`; 3 with a distinction](contract-decisions.md#2026-12-30-a-trial-for-the-purpose-of-one-file) between a lent and an independent reference. [The trial](file-for-whom.md).

1. May the promise for a whole library, and the return of memory while it is loaded, **be dropped from step 5**, with the loss of section 1 named for the audit?
2. **The file:** a trial of the note, or a known limit until the consolidation? *Only `z1` is known to need it. But what it loses, a file that nobody can delete, is a guarantee of today, and to be recovered.*
3. In the trial: **does a file said to be A's end with A, even if B was given it?**

*My recommendation:* yes to 1; a small trial for 2; yes to 3, since it is E2 by its words where nobody can see the handing on.

## 9. Limits

- By reading, but for what is marked. That lack of memory brings back what was forgotten in `z1` was not run as one case.
- How often `z1` has an opener that never ends was not counted; only who opens it was read.
- Several CPUs and m68k: nothing said.
