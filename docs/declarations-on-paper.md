# Who has said for whom he works? The declarations that exist, on paper

2026-12-29, [asked by the owner](contract-decisions.md#2026-12-29-the-declarations-that-exist-lost-or-unknown-the-options-of-genmodule). **Reading and reasoning. Nothing was built or run, no contract is changed, no mechanism is proposed.** Marks: **run** (earlier), **read** in the code, **derived**, *open*.

## In short

1. **Yesterday's word "can not be told apart" was too strong.** The two trials differ in something that the system knows: in one the caller *was given a number because somebody asked*, in the other `dos` *had begun a program*. **We merge the two into one number.** That is information of ours that we do not keep, not a gap of AROS.
2. **One rule covers the cases that were said:** *a name counts for access only if somebody said it, and only if it is a client's; else the base leads.* It needs no new declaration (section 4).
3. **Two things are really unknown:** for whom a worker does *this* job, and that a base opened by hand is a library's.
4. **M kept two of the facts that the slices lost,** but not all that we had credited it with. It would have F130 as well.
5. **Seven libraries have a base for each client without having any data for a client.** For them `pertaskbase` is a compensation as a whole. With one base the slices already pass T07 and T08 completely.
6. **The exceptions of `evolution` serve that form.** If the form goes, they go. *That speaks for looking there before anything is added.*

## 1. Five things, and what says them

| | Question | Said today by |
| --- | --- | --- |
| **identity of execution** | which one is running? | a number, never used twice. *Everybody has one* |
| **context of work** | for whom? | whoever begins it: the list in section 2. *Not everybody has one* |
| **right of access** | what may be used? | the base of the call; an entry in a table |
| **ownership** | who gives it back? | the holder of the entry or of the heap |
| **duration** | until when? | the end of that holder |

**The slices use one number for the first two.** This is the misplacement behind F130 and F129 *f*: that somebody *is* somebody was taken for his having *said* something.

## 2. The declarations

| Who | What he says (**read**) | Kind |
| --- | --- | --- |
| **`dos`,** `RunCommand()` | "a program begins", "it is over": `BeginTaskRun(0)`, `EndTaskRun()` | context, said |
| **`dos`,** `CreateNewProc()` | asks for the present number, `CurrentTaskRun()`, and tells its end | **identity only.** Nothing is said about for whom |
| **`lddemon`** | "this module is being set up" | context: the library itself, *nobody is served* |
| **`libpthread`** | "this thread works for the program"; in a library: "for the library" | context, said |
| **`vfork()`** | "a child begins, with copies"; and back again | context, said |
| **genmodule,** for generated openings | "this library opens this for its client" (`evolution`) | *which module*; it stands beside the client |
| `AddTask()`, `OpenLibrary()` by hand | nothing | - |

**Where the difference is lost:** `CurrentTaskRun()` gives a number to a task that has none. From then on the number of a plain process looks like that of a program which `dos` has begun.

*The declaration belongs to the name, not to the act.* `vfork()` puts the parent's name back, and `libpthread` hands its maker's on. If the maker was never declared, neither is the thread.

## 3. What M kept: lost, or unknown?

| Fact | M (**read**) | Slices | Verdict |
| --- | --- | --- | --- |
| **which module calls,** with a base for each client | kept: bases of the module | dropped; back on `evolution` | **we lost it** |
| **a thread's own base is no reason to turn its calls away** from the program's base | kept, `threadbase` | dropped | **we lost it.** F129 *f* |
| **`dos` has begun a program here** | kept, a word of its own; *used for inheriting a base, not for access* | merged into the number | **we lost it.** F130 |
| **who opened the library** | noted by a later experiment | told, not used by default | not considered: H1 |
| in whose call a library's thread was made | used | **given up on purpose:** W2a and W3 say that it is no sign of whom the thread serves later | *a decision* |
| for whom a worker does this job | not known; a copy made in the client's call | not known | **unknown to the system** |
| that a base opened by hand is a library's | not known | not known | **unknown** |
| that a number is stale because its holder closed it | not known | not known | **unknown,** and nobody's duty |

**M was not right everywhere.** It takes the caller's own base first whenever there is one that is not a thread's. So a process with a library of its own is turned away there too: F130 (*derived*). *M had the fact and did not ask it.*

## 4. One rule, tried on all known cases

> **The base leads. A client's name goes before it only if that name was said.** A library's name serves nobody, so it does not go before the base either.

| Case | Name of the caller | So | |
| --- | --- | --- | --- |
| a program, and its threads | said | its own | as today |
| child of `vfork()` on its parent's base | said | its own | as today |
| plain process without a library of its own | not said | the base | as today |
| **the same with one of its own, through the program's base** (F130) | not said | **the base: the program** | *put right* |
| the same through its own base (F128) | not said | its own; the maker's number is an error | the [direction](contract-decisions.md#2026-12-29-a-process-that-nobody-spoke-for-and-the-right-to-what-it-was-handed) |
| **the program's function, called by a library's thread** (F129 *f*) | the library's | **the base: the program** | *put right* |
| the program's function, called by a task of the system | not said | the base | as today |
| base opened by hand; client B is a program | said | B | as today |
| the library's own log through that base (F131) | said, B | B: an error | **stays wrong,** nobody said that a library calls |
| base opened by hand; client B is a plain process | not said | the base: A | **worse than today,** as unchanged AROS |
| a worker with a plain number | the library's | an error | stays: not said |

**What it costs in kind:** one fact kept (*was this name said?*) and one question asked in one place. No exception for a case. **What it does not give:** F131, F129's bare number.

*For the client's number in a library with one base* the base is the library's, and the client has to be found by his identity, said or not. That is as today: there the question is *whose number is it*, not *where does the call lead*.

**Correction to [the trials](base-and-name.md#5-the-hypothesis-is-refuted-as-it-stood):** what they refuted is "the base goes first, always". That the two calls can not be told apart is right only for the last rows here.

## 5. The options of genmodule

| Option | Its legitimate purpose | What it compensates for today |
| --- | --- | --- |
| **`peropenerbase`** | data for each opening. `stdc`, `stdcio`: heap, exit functions, locale belong to *the module that calls* | nothing found |
| **`pertaskbase`** | data of the library's own for each client. **`usergroup`** has such data | **in seven libraries, everything:** see below |
| **`pertaskbase` on `posixc`** | one state for all openings of a program | the slices keep that state *by name*. What is left: finding the parent's base in `exec()`, and buffers |
| **`norootrellibs`** | "my root base calls nothing": loading opens and holds nothing | holding the first client's base: [no longer needed](form-is-not-ownership.md#3-what-each-option-may-rightly-say) |

### The seven

`z1`, `bz2`, `lzma`, `png`, `jfif`, `tiff`, `zstd` have `pertaskbase`, and **none declares a base type of its own** (*read*, their `.conf`). So the copy for each client holds nothing but the way to the client's C library. This is the need that the slices meet otherwise: a library with one base finds the client's numbers, his 0, 1, 2 and his `errno`.

**[Run](evidence/part-2/a5-t07.txt), slices:**

| | One base | A base for each client, `evolution` |
| --- | --- | --- |
| the client's files (T08) | all pass | all pass |
| the library's file while its first client lives (T07 *a*) | pass | pass, *with the note, a search and a refusal in `dup2()`* |
| after that client's end (T07 *b, c*) | **pass, and the log goes on** | **fails** |
| memory | *corrected: not measured for each client.* The 21 KB are what the note adds; with one client, one base holds 42 KB more ([numbers](seven-libraries.md#5-memory-a-number-of-ours-was-misread)) | |

**So for these seven the simpler form is also right for access and isolation.** *Corrected: "the better one in all that was run" overlooked T30 e.* What still speaks for the other:

- **A file that the library made for a client and that is forgotten** (`gzopen()`) comes back with the client. With one base it stays open, with its lock, until the library goes. *Corrected: it is the same for* **memory** *that a client forgets, in all seven ([measured](seven-libraries.md#3-the-form-carries-one-statement)).*
- The library holds `posixc` while it is loaded, if a root base opens it. `norootrellibs` avoids that; it is only allowed with a base for each client.
- `jfif` uses streams of `stdcio`; that was not run in this form.
- Static data of the seven are shared by all clients *already today*; the form never protected them.

**Can the options be kept to their purposes?** `norootrellibs` and `peropenerbase`: yes, by what is shown. `pertaskbase`: yes for `usergroup`; for the seven *as soon as it is settled how long a file lives that a library made for a client*. For `posixc`: a **hypothesis,** next.

### `posixc` itself

`evolution` has a line in genmodule that applies to `posixc` only, so that an opening of a module gets a base of its own. It stands there because `pertaskbase` and "the base says who calls" pull in opposite ways. If state is found by name, `posixc` could give a base to **each opening, as `stdc` does since 2013,** and the exception would have no reason. *Then a base opened by hand would no longer be the program's own either.*

*Open:* the slot by which `exec()` finds its parent; buffers and arguments that lie in the base; some 6.5 KB for each opening. **Not proposed.**

## 6. Simplicity as a test of the distribution

| Exception on `evolution` | Serves | Would have no reason if |
| --- | --- | --- |
| search through the tables of other clients | a base for each client | the library has one base |
| refusal of its own in `dup2()` | the same | the same |
| line for `posixc` in genmodule | `pertaskbase` against "the base says who calls" | `posixc` has a base for each opening, *or no library needs the note* |

**All three come from keeping a form whose reason has gone.** We had set out to repair T07 *each*, and repaired around it. *By the owner's measure this is the point to stop adding and to ask first whose duty it is.*

| Duty | Whose, as it looks now |
| --- | --- |
| identity | `task.resource` gives a number |
| context | who begins it: `dos`, `libpthread`, `vfork()`, `lddemon` |
| which module calls | the base |
| access | `posixc`: the rule of section 4, in one place |
| duration of what was made for a client | ***nobody yet.*** The form of the base stands in for it |

**Is it more natural than M?** *For the context:* yes, one rule in place of marks on bases. *For the library's file:* yes with one base, by what was run; **no** with a base for each client, where we rebuilt in pieces what M had whole. *For H1:* [not answered](h1-on-paper.md).

## 7. Limits, and what would refute this

- Everything new here is read or derived. The rule of section 4 was not built.
- **It is refuted by** a name that was said and must *not* go before the program's base, other than a library's; or by one of the seven that keeps something for a client in its base after all.
- Existing binaries: a library linked before keeps its form. Both forms have to stay right, or refuse openly. *So the form with a base for each client does not become harmless by our not using it.*
- Not looked at: MorphOS and other targets, C++ libraries, SMP.

## 8. For the owner

One question holds up the simplification of the seven: **how long does a file live that a library made in a client's call, when nobody said?** Until now it stood as a question of T07. *It is also what keeps `pertaskbase` from its purpose.*

**What I would look at next, still without code of the system:** the seven libraries one by one, by reading: what do they make for a client, does the interface say who gives it back, and is there one that would lose something with one base?
