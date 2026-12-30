# The relations written out: seven cases on paper

2026-12-30, agreed by the owner. **Reading, reasoning, and a small model on the build machine. No code of AROS and no contract is changed; H1 to H9 are in force.** It follows [are the foundations enough?](foundations-before-closing.md) and corrects two points of it (section 7).

Two distinctions of the owner are kept throughout:

- **A resource for several clients does not refute anything.** It can mean that a relation taken for singular has several participants.
- **Different mechanisms are no exceptions,** as long as they follow from the same principles and the duties are well placed.

> **Continued in [room, last use, and openings by hand](room-and-last-use.md):** points 1, 2 and 5 of section 6 have an answer on paper; Mesa is judged anew; `norootrellibs` is withdrawn as the word.

## In short

1. **All seven cases can be written down with the relations,** *with one we had not named:* a child of `vfork()` **stands for** its parent. Two cases are written down but not solved: an opening made by hand, and a worker that does not say for whom it works.
2. **Memory gets simpler than we thought.** By the words of H1 the holders belong to the library and not to the block. So no block has to note who asked for it, and a library's memory comes back as a whole.
3. **Files and memory end differently for one reason:** a block kept too long costs room, a file kept too long acts on others. *One set of relations, two consequences. No exception.*
4. **Several participants are the normal case** for openings, blocks and files. What has to stay singular is little: who made a thing, and for whom a task works at this moment.
5. ~~The word needs no new interface for most libraries, by a hypothesis: `norootrellibs`.~~ *Withdrawn:* it would tie ownership to the form of opening again.
6. **`png` must go on opening `z1` for each client,** also when it has one C library. *Otherwise a client's block is lost that is safe today.*
7. **Enough to plan a joined build, not to close A5.** Five things are open (section 6).

## 1. What is to be shown, written before the model was run

*The reading was done before; the model was not yet written.*

**Four relations are stored, each once, by whoever sees it happen:**

| | Relation | Participants | Written by, when | Ends |
| --- | --- | --- | --- | --- |
| **works for** | task → owner | one at a time | who changes it: `dos`, `libpthread`, `lddemon`, `vfork()` | is put back |
| **opened** | owner → library | **many** | `lddemon`, at an opening | with the owner's *name*, not with `CloseLibrary()` |
| **made by** | resource → module or program | one | the C library, when it is made | never changes |
| **is for** | resource → its maker, or whom he serves | one word; *who is served can be many* | the author. Silence: the maker | never changes |

An *owner* is a run of a program, a loaded module, a child of `vfork()`, a plain process.

**Everything else follows and is not stored.** Who may hold a block of L = who opened L and lives, and L itself while it is loaded, unless L said that the block is not for itself.

| Prediction | |
| --- | --- |
| **R1** | *who asked* is not needed to decide how long memory lives. By the words of H1 the holders belong to the **library**, not to the block |
| **R2** | the rule gives back nothing that a holder of H1 may have, and keeps nothing without one, in every order of opening, closing, ending, unloading and loading again |
| **R3** | "back with who asked" and "back with the library" both fail in the same model |
| **R4** | if `png` opens `z1` for itself only, A loses a block that is safe today; if it opens it for each client, not |
| **R5** | an opening made by hand in a client's call hides the library that made it. *The rule needs something more there* |

**What refutes it:** a case that needs a fifth relation; the same fact kept in two places that can disagree; a consequence that needs a rule for one case only; a room that has to be found at an opening or an end (H6).

## 2. What came out

*[Model](../tests/part-2/model/relations.py), [output](evidence/part-2/relations-on-paper.txt): two programs, two libraries, every order of events. It checks rules and no code.*

| | Outcome |
| --- | --- |
| **R1** | **holds,** by the words of H1 and in the model |
| **R2** | **holds where each opening is made in the name of who uses it:** 8,942 states, and 15,618 if clients may leave without closing. Nothing lost, nothing kept without a holder |
| **R3** | **holds.** "With who asked" takes the library's own block, or one that was handed on. "With the library" keeps what nobody holds |
| **R4** | **holds.** `png` opens `z1` for itself; A gets a block of `z1` through it; both libraries go; A's block goes too, and A lives |
| **R5** | **worse than predicted.** Two holders are hidden, not one: the library that opened by hand, *and every later client* |

**Refuted:** that four relations are enough. `vfork()` needs one more (section 4).

*Two faults of the model were found on the way:* with one block it could not show the second half of R5, and it once took a block of an earlier loading for one of the present. Both are corrected. **It shares our reading of H1:** if that is wrong, the model is wrong with it.

## 3. What each relation brings about

| Kind | Access | Kept as long as | Given back |
| --- | --- | --- | --- |
| **block** | by its address; nobody is asked | somebody *may* hold it (derived from *opened* and *is for*) | `free()` by anybody; else **all at once** with the last holder |
| **file** | a number by *works for*; a stream by what it notes, checked by name | somebody *has a reference:* a number in his table | the last reference; an owner's end drops his |
| **opening** | the base | code: **exec's count,** as ever | `CloseLibrary()` only. *What a program forgot to close stays open, as on AmigaOS* |
| **results** (`gmtime()`) | a place: *made by* and *works for* together | both live | with the first of the two |
| **`errno`** | a place: task and *works for* | the task in this run | with it |

**Why "may hold" for a block and "has a reference" for a file?**

- *What acts outside ends with the run* ([E2](task-life-contract.md)), unless it was handed on. A file has a lock that others feel. A block has none.
- A pointer can be passed without anybody seeing it. A file is handed on by a step that is seen: `dup()`, `vfork()`, `exec()`.
- A number can answer with an error, a pointer can not.

*So the difference comes from the kinds of thing and not from the libraries.* No table by the form of a library is needed.

**Two facts that look alike and are not:** "has it open" (exec's count, ends with the closing, keeps the *code*) and "has opened it" (ends with the name, keeps the *memory*). Neither can stand for the other. **They are no duplicate.**

### How simple is it, by reading?

| Goes | Comes |
| --- | --- |
| the name of who asked, in front of each block of a library, and the search through all blocks at each end | a library's memory in **two parts:** its own, and what is for others. Giving back is letting go of one part, *once, with the last holder* |
| four settings for who holds, and `stdc`'s own note of openers | one note of *opened*, kept by `lddemon`, with one question: *does anybody live who opened this?* |
| the three exceptions of `evolution` | - |
| a second C library for each client of a library | a small piece for results |

**That is a natural implementation for memory.** For files little changes: tables and counted references are there. *A part is a list and no pool of its own:* an empty pool costs [12 KB on x86_64](form-of-the-memory.md), a list 24 bytes. So each block keeps its place in a list, and loses only the name. *Not shown:* the work under a lock when a large part goes.

### Several participants

| | Several? | How |
| --- | --- | --- |
| opened | **yes** | one entry for each owner |
| holders of a block | **yes, by themselves:** all who opened | derived; no list at the block |
| a file | **yes** | one reference for each, one count |
| results | exactly two | the pair is the place |
| *is for:* "for A and C, not for B" | **can not be said with one word** | *for memory not needed:* H1 keeps it for all three. For a file each gets a reference. A thing that must *act* when the last of two goes is the library's to count |

**So a resource for several clients refutes nothing.** *I had listed it as a refutation; that was wrong.*

## 4. The seven cases

| Case | Made by, is for | Kept and given back | Judgement |
| --- | --- | --- | --- |
| **1. `png` with `z1`** | `z1`; for who calls | A and whoever else opened. *`png` has one C library and opens `z1` in each client's name, as today, without a second base* | **solved,** if the opening stays the client's |
| **2. `posixc` with `usergroup`** | an opening by `posixc`, for the program that asks | closed at that program's end. Then both can go; *held for itself, both stay for ever* (model) | **solved in this form.** Without a program's end to hang it on: open, as upstream |
| **3. `z1` alone,** `gzopen()` | `z1`; for who calls: the number goes into A's table | closed at A's end, as today | **solved with the word.** *Without it the file would stay open: worse than today.* A `gzFile` given to B still holds a bare number: a limit, as today |
| **4. a log of its own, and blocks for clients** | the library; log for itself, blocks for others | log with the library. Blocks, *if nothing is said,* also with the library: safe, but not early | **safe without a word,** complete only with a word for *some* of its blocks. That is an interface, *not proposed* |
| **5. a worker** | works for the library; for A only while it says so | its own files and memory stay with the library. A block made in a job has the right holders *whether the job is named or not* | **memory solved.** A's number in a job: refused unless the job is named (F129). *The relation can say it; no library does* |
| **6. a child of `vfork()`** | its code is its program's, so its blocks are too; its numbers are copies in a table of its own | references dropped at `exec()` or `_exit()` | **needs *stands for*,** below |
| **7. Mesa** | several modules, a block made in one and freed in another | freeing goes by the block: right. `gallium` opens its drivers **by hand in a client's call** | ~~not solved~~ **not touched:** the drivers' memory [comes from `exec`](room-and-last-use.md#4-openings-by-hand-and-mesa). The general case stays a limit |

**Case 6.** A stream says "my number is in the parent's table"; POSIX says the child uses its own copy. Neither *made by* nor *works for* gives that. *The child stands for its parent until `exec()`.* That fact is kept already, once (`state->of`), and it is the definition of `vfork()` and not a way around something. **But it is a fifth relation, for one case.** *It also has a consequence nobody has decided:* by *made by*, a child's block is its program's. That is form B of the [open question of the heap](rules-of-state.md#42-the-heap-of-the-vfork-child). It speaks for B and does not decide it.

**Case 7.** An opening by hand shows `lddemon` the client's name and nothing of the library that made it. *Read in `gallium`:* the driver is opened at the first call and closed when `gallium` goes.

- **What `gallium` itself holds** can be protected with a fact that is there: while exec's count says that somebody has the driver open, nothing is given back (*count* in the model).
- **A later client B** that got a driver's block through `gallium` is known to nobody. If `gallium` and the driver go and the first client has ended, the block goes while B lives. *By the letter of H1 B did not open the driver.* The setting used today, "with who asked", would keep it.
- *Whether real drivers hand out such blocks was not looked at.* Mesa's common allocator takes memory from exec and is not touched by any of this.

## 5. The word

> *Withdrawn the same day, on the objection of the owner. Kept as the record of what was thought.*

*Hypothesis.* `norootrellibs` opens a library's own libraries only for its clients and never for itself. That is what a library says that acts for its caller only, and [we had read it so](architectural-basis.md). `z1`, `bz2`, `lzma` and `usergroup` have it. `png`, `jfif`, `tiff` and `zstd` act the same way [by our reading](seven-libraries.md) and do not say it.

- **For it:** no new interface; it is said once for a library and not for each call; without it everything stays the library's, which for memory is safe.
- **Against it:** it was made for *openings*. To read it as a statement on blocks and files gives it a meaning that its text does not have. **That is a change of contract, for the owner and for upstream.**
- **It must not be taken from the form.** A library with a base for each client can have a log of its own (T07), and would lose it.

## 6. What is not natural yet

| | | |
| --- | --- | --- |
| **1** | **the piece for results needs room** | made at the first `gmtime()`, it can fail where nothing fails today: against H5. *It has to be made at the client's opening, where today's base is made* |
| **2** | **the note of *opened* needs room** | against H6, unless it is there from birth (J). Two kinds of owner are [open](foundations-before-closing.md#h1-h6-and-h8). A first build may note with memory and keep in doubt: *short of H8, and to be counted as such* |
| **3** | an opening by hand (case 7) | what `gallium` holds: solved by the count, *which keeps too much if a client forgets to close*. A later client: open |
| **4** | the job of a worker (case 5) | said by nobody: the author's duty, or a limit |
| **5** | the last use of a name | *opened* ends with it. For a program with threads that go on, `tp_Users` counts them; **that it covers every way out was not shown** |

**None of them asks for a rule of its own in the C library.** 1 and 2 are a question of where room comes from; 3 and 4 of a fact that nobody says.

### What each line gives

| | Knowledge taken | Mechanism left |
| --- | --- | --- |
| **M** | the module is a holder in every form; a stream is asked whose it is | lists, number ranges, hooks around openings |
| **slices** | names that are never used again; `lddemon` tells openings; one life for a file with several references | who asked, at each block; the settings |
| **J** | the relation *opened*, exact, with room from birth | its code; its *question* stays, so that it can come in later |

## 7. Two corrections to the page before

1. **"What was forgotten needs the asker."** For memory it does not: who opened is enough. The asker matters for *files, results and places*.
2. ~~"`norootrellibs` as a rule of ownership could go." It may be the word we were looking for.~~ *The first statement stands.*

And its table of openings was too simple: a client's block can also be *lost* by the change of form, not only kept too long.

## 8. What it grounds

### For the joined build

1. **One place** that keeps *opened* and answers one question. No setting.
2. **One C library for each module; the openings of other libraries stay the client's.** Results and places for each client *in the same step*.
3. **A library's memory in two parts;** nothing said means its own.
4. **A stream notes a name** and not an address.
5. **The word last.** How it is said is open; not by the form of the library.

**To be stopped and thought over again if:** a third way to find a state is needed; *opened* has to be kept in two places; a case of section 4 gets a rule of its own; any library that is right today is wrong between two steps.

### Criteria for closing A5, proposed

*In addition to [those proposed before](a5-confrontation.md#7-criteria-for-closing-proposed). For the owner.*

- The seven cases run in the joined build, each with the order of events in which the model found the other rules wrong.
- Nothing that is safe today is lost: the case of R4 above all.
- What stays only out of caution is counted, and shown as a violation of H8.
- Cost for each client and each block, measured against the slices, m68k included.
- For the five things of section 6: solved, or a limit that the owner has accepted by name.

**This is a proof on paper.** The rules hold together; *that AROS can carry them this simply is the claim the joined build has to test.*
