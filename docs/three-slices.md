# What the three slices say together

2026-12-29. By the owner's [decision](contract-decisions.md#2026-12-29-how-a-transfer-is-said-the-border-of-dos-the-three-slices-as-one-whole): before the fourth slice, *the coherence of the organization as a whole, not only the success of its parts.* The single results are in [slice 1](slice.md), [slice 2](slice-2.md), [slice 3](slice-3.md) and [transfer and loans](transfer-and-loans.md). **Viability, not qualification. Nothing here is a contract until the owner says so.**

> **Continued and corrected in [rights before mechanisms](rights-before-mechanisms.md):** the words for a transfer (`realloc()` is none), G3, H1 and H8 in section 7, `fd.library` and the loan in section 5.

## 1. In short

1. **One organization carried all three slices.** No slice needed the undoing of the one before. Each found that we had again joined two things that are separate, and *separating them was the correction every time*.
2. **What we thought to be one question, "whose is it?", is four:** who acts, what is meant, who asked, who answers for the end.
3. **The system can see the first and the third. It can not see a handing over.** So it owes a good default and has to listen where a party speaks. The words exist.
4. **Weak are three places** ([5](#5-where-it-does-not-hold-together-yet)): numbers of files without `fd.library`, the loan, and our own habit of taking a fact that mostly coincides with a right for the right itself.

## 2. The organization, as it stands after three slices

> *A base gives access. Who acts is said, not guessed. A place is found by who acts; an object stays what it was when it was acquired. What is made stays with the one for whom it was asked, until that one ends.* **"Asked for" is a sign of a right, not the right.**

| Question | Answered by | Slice | Rule |
| --- | --- | --- | --- |
| How do I call? | the base | 1 | unchanged, `OpenLibrary()` |
| **Who acts?** | who knows it: `dos` for a program, `libpthread` for its threads, `lddemon` for who asks for a library, `vfork()` for the child | 1 | said at the beginning and taken back at the end |
| **What is meant?** place | the client of the moment | 2, 3 | 0, 1, 2, the `umask()` of who opens |
| object | the object itself | 2, 3 | a number, a block, a stream: it knows where it belongs |
| **For whom was it asked?** | noted when it is made | 1, 3 | the default for how long it stays |
| **Who answers for its end?** | the parties, by what was agreed. The system sees only signs | 3 | [rights](rights-before-mechanisms.md#3-the-rights-we-want-to-keep) |

**One and the same for all kinds of resource are these questions, not the answers.** Memory, files and standard streams answer them differently, and need no exception for it:

| | Program | Library | Thread of a program | Child of `vfork()` until `exec()` |
| --- | --- | --- | --- | --- |
| acts as | itself | itself in its set-up; its client in a call | the program | itself, for files |
| memory | its own | its own; blocks asked for by a client stay for him | the program's | **the program's** |
| files, `umask()` | its own | its own for what it opens; the client's for what he gives | the program's | its own, begun as a copy |
| 0, 1, 2 | its own | the client's of the moment | the program's | its own copy |

The last column was wrong until today: we had made it the same all the way down.

## 3. Who knows what

| Component | States | Must not have to know |
| --- | --- | --- |
| **exec** | tasks, memory, that a task has gone | programs, C |
| **dos** | a program begins, ends, its code is unused; who closes a handle, *said when it is handed over*; how to get a reference of one's own | who has copies of a handle in a C library |
| **lddemon** | who asked for a library; that it has gone | its blocks |
| **`task.resource`** | the name a task works in; that a name has ended | heaps, files |
| **`stdc`** | whose block; until when | files, loading |
| **`posixc`** | what a number means; *that it rests on a loan* | who loaded what |
| **libraries, programs** | their form; a transfer that only they know of | the C library of others |

**The check on the border:** nothing that was found in slice 3 asks `dos` for something that is of the C library. For F113 we had looked for a message from `Close()`. The fact that was needed, *the program is over*, `dos` states already.

## 4. The same mistake, seven times

| Slice | What coincides mostly | What it is not | Found by |
| --- | --- | --- | --- |
| 1 | the task that sets a library up | who asked for it | m68k |
| 1 | how a CPU enters a program | that a program has begun | m68k |
| 2 | who opened the library | who the client of the moment is | reading Mesa's workarounds |
| 3 | who opened, *and* who asked | who was given it | the owner, `keepx` |
| 3 | the output of the moment | the object that was copied | the owner, `musedos` |
| 3 | having an end of its own | having a memory of its own | `find` |
| 3 | who calls `realloc()` | who the block belongs to | the owner |

**A fact that is easy to get stands in for the one that is meant.** That is how the CRT of AROS came to its compensations, and it is how we made ours. *It is the best measure we have for the next step:* of every rule, ask what it really observes, and when that differs from what it is to express.

It also says something against us. Most of the seven were pointed to from outside our tests of the time: by another CPU, by the owner's question, by consumers, by a real program. **The next ones will be there as well.**

## 5. Where it does not hold together yet

| | What | Kind |
| --- | --- | --- |
| **1** | **Numbers of files** are unique between a library and its clients only through `fd.library`. On a system without it, one number can mean two files (F115). *The rule "the object says whose it is" does not hold for a bare number* | **a requirement that was not stated:** `fd.library` [has to be there](rights-before-mechanisms.md#6-fdlibrary-a-legitimate-duty-and-a-fallback-that-is-none) |
| **2** | **The loan** (F113 a): the CRT does not end a copy when the program that lent it is over | of the design; [an experiment works](rights-before-mechanisms.md#5-the-end-of-a-loan-is-not-the-end-of-the-resource-f113), undecided |
| **3** | **`posixc` keeps a place for programs without a C library,** which `dos` knows better. F113 b grew exactly there | [examined](rights-before-mechanisms.md#7-state-doubled-between-posixc-and-dos): a cache, wrong only as long as it was believed |
| **4** | `EXEC_PARENT`, `PRETEND_CHILD` are still there | open whether fact or compensation |
| **5** | `stdcio.library` | left out, small |
| **6** | `abort()` in a library, threads that say nothing, tasks without a program, cancelled threads | not touched: slice 4 |

**Is there an intrinsic obstacle?** None found. *1 is the nearest to one:* a bare number carries no origin, as a bare pointer handed on leaves no trace. But the block has room in front of it to say it, and a number has a table.

## 6. What it cost and what it took away

| | |
| --- | --- |
| **Gone** | comparing return addresses; `fd_pretend`; handing state on by hand; one decision for a whole opening; the loader's handles; translating threads in `lddemon`; *the rule for the end of a child's memory, which is not needed any more* |
| **New** | a name for each run, and its end; states found by name; three words in front of a library's block; the CRT's one table of memories |
| **Dearer** | about 6 to 21 ns for a call that asks for the name, x86_64 hosted; 348 bytes of stack for each level of loading on m68k. *m68k's time is not measured* |
| **No worse than unchanged AROS** | suite 2.7: *no verdict lost between slices 2 and 3*; what is worse than unchanged AROS since slice 1 is [on record](slice.md#64-suite-27-one-run) |

## 7. The contracts, as the slices leave them

*For deliberation. H1 and H8 stand as approved.*

| | What the slices speak for |
| --- | --- |
| **G1** a library that is open keeps what it gave | holds everywhere; it is also a way to *say* custody |
| **G2** who had it loaded | follows from *asked for*, without a rule of its own |
| **G3** everybody who opened | its intention is met by *asked for* where the client asked, and by a word of the receiver elsewhere. **Not met: a stock whose library says nothing** |
| **H1, H8** | ~~"for whom it was asked" in place of "who opened"~~ *Withdrawn:* it loses blocks that somebody has a right to. H1 is a cautious assumption, and stands |
| **child of `vfork()`** | memory of the program; state of its own. *A direction well grounded (owner)* |

## 8. Before slice 4

1. **To be decided by the owner** (none blocks slice 4): on which side the system may err when it does not see a right (G3, H1, H8); the loan at the end of a run; `fd.library` as a requirement; the four questions of slice 2.
2. **Done:** `fd.library` and the state doubled with DOS, [examined](rights-before-mechanisms.md).
3. **What slice 4 asks:** how things begin and end when nobody says so: cancelled and blocked threads, tasks without a program, `abort()`, C++ in libraries. *It will test the one assumption that all three slices share:* **that whoever knows, says.** *The first case is known:* that `main()` has returned while a thread goes on is a fact of `dos` which the CRT is not told, and the loan ends there. **Corrected since:** `dos` does say it, by `TNA_RUNENDS`; it was the CRT that did not react ([slice 4](slice-4.md)).
