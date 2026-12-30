# Are the foundations enough? The organization as a whole, before A5 closes

2026-12-30, asked by the owner. **By reading and evidence on record. Nothing was run, no contract changed, no mechanism proposed for building.** It follows the [confrontation with the catalogue](a5-confrontation.md). *Derived* means: it follows from what was read and was not tried.

> **Continued, and corrected in two points, in [the seven cases on paper](relations-on-paper.md):** memory does not need to know who asked. *(That `norootrellibs` might be the missing word was withdrawn.)*

## 1. In short

1. **Most of what is left has one root.** When a client calls a library, three facts hold at once: *who made a thing, who asked for it, who else may hold it.* Each earlier line kept one of them. No line keeps all three, and we note them for some kinds of resource only.
2. **One relation is not represented: "this owner has opened this library".** It is told, and nobody keeps it. *That is no new thing in AROS:* a base for each client was this relation, tied to a form.
3. **No new abstraction is needed for the first,** only the same note for every kind of resource. **The second needs one keeper, and it is not the C library.** Beside them stays one missing bit, the author's word.
4. **An opening is a resource too.** One rule for it answers the group of modules and the chain `png`, `z1`. *New, derived.*
5. **H1, H6 and H8 have a place in the organization for programs, processes and libraries. Not shown: plain tasks, and a name that outlives its record.**
6. **The solutions are not to be added up.** Two of them replace each other, and one changes who is a holder by H1 without saying so (section 6).

## 2. One root

| Fact, in a call by A into library L | Known from | M | Slices | J |
| --- | --- | --- | --- | --- |
| **maker:** L | the base through which L calls | **every resource, every form** | blocks of a library with one base | - |
| **asker:** A | the name of the caller | which runs asked, for the heap as a whole | **each block** | - |
| **who else may hold:** all who opened L | `lddemon`, at each opening | noted, with memory asked for | told; kept by a setting only | **exactly,** in a model |
| **for whom:** maker or asker | the author only | - | - | - |

**The three lines are not three answers to one question. They hold different facts.** That is why taking one for another failed each time: a base for each client took the asker for the owner, *own* took the maker for him.

### What follows from the facts

| Gap | Needs | Falls to it? |
| --- | --- | --- |
| a library's own files, in every form (T07) | maker | **yes** |
| its number is not replaced by a client | maker | **yes** |
| a stream or number handed on (F135) | maker, noted at the object | **yes for a stream;** a bare number says nothing |
| results and places (`gmtime()`, `strtok()`) | maker and asker together | **yes** |
| a block that reaches a later client (H1) | who may hold | **yes** |
| what was forgotten | asker, who may hold, *and the word* | **yes, with the word** |
| `umask()` and end of a file | asker, *and the word* | the same |
| a worker's job (F129) | asker, *which nobody says there* | **only if somebody says it.** The place for it exists |
| what a plain process works for (F125, F128) | the same | contract |
| an old address taken for a new owner (F137) | names, not addresses | the same rule, kept strictly |
| **waiting under `Forbid()` (F56)** | nothing | **no.** Another question: who may wait |
| keys, `exec()`, signal masks | nothing | **no.** Repairs of their own |

*So the common cause is real, and it is not everything.*

### Is something fundamental missing?

- **The relation.** Our [organization](three-slices.md#2-the-organization-as-it-stands-after-three-slices) knows who acts, what is meant and for whom a thing was asked. It has no place for *who has this library*. A library has a count. We met it as "H1", as "holder", as "opened"; it is one relation.
- **It is not the C library's.** We [had found that before](who-is-responsible.md#2-what-does-the-crt-do-that-is-not-its-own): loading, opening and unloading are seen by `lddemon`; what follows for a block is `stdc`'s. Today `stdc` keeps the note. *That is the misplaced duty.*
- **The word** stays the one fact that no arrangement can supply.

## 3. Reorganize, or add?

| | Kind |
| --- | --- |
| maker and asker noted for files, streams and openings, as for blocks today | **reorganize:** one rule for all, in place of one for each kind |
| maker known in every form | **take over from M:** the root base opens the C library once |
| the relation kept in one place, asked in one way | **reorganize:** out of `stdc`; *how exactly it is kept is a second question* |
| results of a module's work for one program | **a small piece** in `stdc`, found by both names |
| the word | **the one addition** |

**What could go away (derived):** a second C library for each client; `norootrellibs` as a rule of ownership; the three exceptions of `evolution`; the settings *asked*, *opened* and *loader* for holders; the search through other clients' tables.

**What comes:** two names at each file and stream; one keeper; a piece; a bit; a walk at an end.

**Does it make things simpler?** *For ownership, by reading, yes:* a rule in place of a table by form. **It is not shown, and two things speak against us.** M's module as holder is what brought the 312 KB. And a common note must not become a common mechanism: a pointer can not answer with an error, a number can. *The notes are the same; what an end does stays different for each kind.*

**M and J in this light:** M gives the maker, the slices the asker, J the holders. *That is a convergence of facts and not of code.* M's lists, its range of numbers and its exchange of bases are not needed for it. J's places are one way to keep the relation, and can come later if the question is asked in one place.

## 4. An opening is a resource, too

*Derived. It was not in our lists.*

`png` opens `z1`. For itself, or for A who called? The generated code answers by the form: a base for each client opens *in A's name*, the shared form *in `png`'s*. **So the change of form also changes who holds `z1` by H1:**

| `png` opens `z1` | Holder of what `z1` hands out | What A forgot in `z1` |
| --- | --- | --- |
| in A's name (today) | A | can go with A |
| in its own (shared form) | `png`, as long as it is loaded | **stays until `png` goes** |

Part of what we measured as "forgotten stays" has this ground, by reading. *It would not come back by the word for blocks alone.* **The same question, "for me or for whom I serve?", has to be asked of an opening.**

## 5. The three questions

### H1, H6 and H8

**What is asked:** that exactness can come later *without anything else having to change*. It needs four things of the organization:

| | Condition | State |
| --- | --- | --- |
| **1** | *one* place that answers "who may still hold something of this library?" | the place is clear (`lddemon` and the names); **today it is in `stdc`, by three settings** |
| **2** | every owner has a name that is never used again; libraries are owners too | **shown** for the names |
| **3** | every birth and end is seen once | tasks, programs, libraries: **read**. *The last use of a name: not* |
| **4** | room from birth, in a record that is made anyway and lasts | below |

| Owner | Room | |
| --- | --- | --- |
| library | `lddemon`'s entry, if it stays | **by reading, yes** |
| program, plain process | the record of `dos` | **by reading, yes,** as long as it runs |
| **program whose threads go on** | the record goes, the name stays. *The threads have records of their own in `dos`* | **open.** Whether the relation can pass to them is a question for the model |
| **plain task** | only `exec`'s own record is certain. The entry of `task.resource` is made for each task, *but its failure is ignored* | **open.** It asks something of `exec` |

**So the accommodation is shown for two of four, on paper.** *Not sufficient yet, in our judgement.* What would make it so, without building J in AROS: the case of the threads tried in the model that exists; and for plain tasks a statement of what `exec` would have to offer, that [stands without the CRT](who-is-responsible.md). **Both before A5 closes; building it is no part of A5.**

**The cautious way stays a debt.** It keeps what might be held, so it meets H2 and *violates H8*. To keep it from becoming the final form:

- it answers through the same one question, so that it can be exchanged;
- it says "not known" where it does not know, and never "yes";
- what is kept only for that reason is counted, and shown as a violation of H8 in every result.

### Groups of modules

| Level | What it does | Source |
| --- | --- | --- |
| **convention** | a library that is open is not unloaded; a count, no names. Expunge is put off until it is 0. *On circles we found no text, neither in AROS nor in a short search of the classic manuals* | [Exec libraries](https://wiki.amigaos.net/wiki/Exec_Libraries), read in the results of a search only |
| **`lddemon`** | cares that *loading* in a circle does not hang. Nothing for the unloading. *That guarantee has [faults of its own](lddemon-deadlock.md)* | read |
| **upstream** | had the case, `posixc` and `usergroup`, and repaired it **in `posixc`:** the library is released at the program's end, *through its list of exit functions* | read, `__optionallibs.c` |

**In the tree there is one such circle among libraries that can be unloaded,** `posixc` and `usergroup`, by a search of openings and link lists; *names that are put together at run time are not seen.* Others are among modules of the kickstart, which never go.

**Whose is it?**

1. **A circle of two that each hold the other *for themselves* is the libraries'.** Exec's convention keeps an open library loaded, and nobody outside can know that the two are not needed. The loader could see the circle, *but has no right to break it:* [U1](task-life-contract.md#unloading). We do not propose it.
2. **`posixc` and `usergroup` are no such case.** `posixc` opens `usergroup` *for a program* that looks up a user. That is an opening made for whom it serves (section 4). If it ends with him, there is no circle. *Upstream's repair says just this, with an exit function as its means, and says itself that without a program's C library the circle stays.*
3. **What is ours:** not to make new circles. *If a module holds one C library for itself, and `posixc` held `usergroup` for itself, the circle would be permanent.* So this case belongs to the test of the joined build.

**So the group is no new foundation.** We called it an architectural question; *it is the word, asked of an opening, and for the rest the libraries' own duty.*

### QA-014

**Two things have to be kept apart, and we had not.**

| | | |
| --- | --- | --- |
| **expectation** | mandatory since 2026-12-26, by the [contract of the life of tasks](task-life-contract.md) (E1, E2, T3), **decided by the owner.** Before: unresolved, then for an hour conditional | *not changed today, and not because of a failure* |
| **state** | today we called it "not incorporated", for T24 *b* crashes | **that was wrong** |

- *Why it looked reclassified:* the [table of M.2](qualification/confrontation-m2.tsv) was made before the contract and still says *unresolved*.
- **What the crash shows.** The process that lives on calls `umask()` through the C library of the program that has ended. The system stops there, *so the expectation proper, that the next command's state is untouched, is never judged.*
- **Is the process owed that library?** T3 keeps memory for a *legitimate user*. This one runs its maker's code and has told nobody. By [L2](task-life-contract.md) such a user can not be kept in view: a limit, and no acceptance. Whether it is legitimate at all is the open question of the plain process.
- **So: expectation mandatory; its first part not verified; its second at the limit L2.** Corrected in the [table](qualification/confrontation-slices.tsv). *A test is missing in which the process has opened a C library of its own.*

## 6. Do the solutions fit together?

| Piece | Beside the others | |
| --- | --- | --- |
| `evolution`: note of the maker, three exceptions | does the same as one C library for a module, with more | **leave out** |
| one C library for a module | loses results between clients, the asker of files, *and moves the holder* (section 4) | **the core, but never alone** |
| a stream asked whose it is | fits: with the module as holder, the opener is the module. Notes an address | **keep, with a name** |
| results by both names | needed as soon as clients share an opening; *not before* | with the core |
| who opened | has to know openings made *for* somebody | **out of `stdc`, one question** |
| *the base leads, unless a name was said* | same look-up as the core. *One case gets worse, on paper* | with the core, not after it |
| the word | for blocks, files **and openings** | last, for it needs the others |
| unloading by a process that may wait | says whose name that process works in: the library's | independent |

**Three places where joining could make it worse:**

1. **Ways to find a state.** The slices have two (by name, by number), the stream adds a third, `evolution` a fourth. *In the joined form there should be two:* a **place** by who works, an **object** by itself. If a third stays, the joining has failed there.
2. **What ends when.** A client's end would let go blocks, files, results and openings. *One notice and one order, or four that depend on each other?* Openings have to go last, for they carry the code.
3. **The seven libraries and `usergroup`** are right today by their form. Each step that takes meaning out of the form has to put it somewhere *in the same step*. Otherwise there is a time in which they are wrong.

**A test on paper before the build,** each with one sentence for every kind of resource: *who made it, who asked, for whom, who may hold, what happens at each end.* The cases: `png` with `z1`; `posixc` with `usergroup`; `z1` alone; a library that keeps a log and gives a block; a worker; a child of `vfork()`; Mesa. **If a case needs a sentence of its own, the rule is wrong and not the case.**

## 7. Judgement

- **The foundations carry, and are one relation short.** They need to be made complete more than extended.
- **Several guarantees can come back together,** because they ask for the same facts. *That is derived. We have been wrong with "by reading" before.*
- **What would refute it:** ~~a resource that is for two clients and not for the library~~ (*the owner: that may only mean that a relation has several participants*); a case that needs the relation and is seen by nobody; or a joined build with more ways to find a state than the slices have.

**What this changes in the [criteria proposed for closing](a5-confrontation.md#7-criteria-for-closing-proposed):** three would be added. The accommodation of H8 is shown for all four kinds of owner; what the cautious way keeps is counted as a violation; the test on paper of section 6 comes before the joined build. *For the owner; the plan is not changed.*
