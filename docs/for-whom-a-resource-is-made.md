# For whom is a resource made? The distinction at the resource itself

2026-12-29, [asked by the owner](contract-decisions.md#2026-12-29-for-me-or-for-whom-i-serve-is-asked-of-the-resource). **Reading and reasoning. Nothing was built or run, no contract is changed, no interface is proposed.** Marks: **run** (earlier), **read** in the code, **derived**, *open*.

## In short

1. **One rule gives all the guarantees, in any form of library:** *a resource has a maker and one for whom it was made. It ends with the second, and its place stays the first's until he lets go.* What is the library's own is made for the library. No exception is needed (section 2).
2. **Most of it exists.** The slices note the name with each block of a library with one base, and have a state "the right is over" for files. M had what the slices lack: one C library for a module, *whatever its form* (section 3).
3. **What exists is not enough, and this can be shown.** Our test library calls `malloc()` twice in the same client's call, once for itself and once for him. The system sees the same, and the opposite is owed. **One bit is missing, and only the author has it** (section 4).
4. **For himself, an author has ways to say it already. For the client, only where the interface takes the client's allocator** (section 5).
5. **What silence may mean is not free.** For memory the only safe meaning is *mine*. Then what a client forgets stays until the library goes. *Nobody loses anything silently, and one of the five demands is not met* (section 6).
6. **This rule and H1 disagree** in one case. That is the owner's (section 7).

> **Corrected by the owner on the same day:** *for whom* a resource was made is one question, *how long it lives* another. The rule below lets it end with the one for whom it was made, and so answers both at once. That holds only where nobody else rightly holds it ([H1](#7-where-it-meets-h1)). And that silence means *mine* (section 6) is a hypothesis for experiments, not a contract.

## 1. Two facts were taken for one

| Fact | Known by | Certain? |
| --- | --- | --- |
| **maker:** which module made it | the base of the call, *if the library's C library was opened in the library's name* | yes |
| **asker:** in whose name was it working | the caller's name | yes |
| **for whom** it was made | *nobody* | - |

*For whom* is the library itself or the asker. Until now each form fills it in for everything: one base says *maker*, a base for each client says *asker*. **That is how the form got its meaning of ownership.**

## 2. The rule

> **A resource ends with the one for whom it was made. Its place stays with its maker until the maker gives it back.**

| | Made for the library | Made for client A |
| --- | --- | --- |
| **who may use it** | the library, in anybody's call | the library, in anybody's call |
| **ends** | when the library gives it back, or goes | when the library gives it back, or A ends |
| **after A's end** | nothing changes | a **file** is closed and its lock is gone; *its number stays taken in the library's table and answers `EBADF`* until the library closes it. **Memory** is given back |

- **Isolation** does not depend on the missing bit: the number of a library's file is never free while the library holds it, whether the file still lives or not. *That closes the hole of [T07 bn](form-and-responsibility.md#5-results) for both columns.*
- **The place is no reserve for its own sake.** The library has not closed the number, so it has not given it back. This is the owner's distinction between a number closed by its holder and a right that somebody else ended.
- **Memory has no such place.** A pointer can not answer with an error ([H1 on paper](h1-on-paper.md#1-three-questions-for-memory-and-for-files)). So for memory a wrong *for whom* is silent, and for files it is not. *The rule is one; what a mistake costs is not.*

## 3. What exists already

| The rule needs | Slices (**read**) | M (**read**) | Missing |
| --- | --- | --- | --- |
| **maker known in every form** | with one base. *With a base for each client: only in our trial, at 27 KB for each client* | **yes: one base and one heap for all copies of a module** | taking this over |
| **asker noted** | each block of a library's heap (`lb_Who`) | which runs allocated, for the whole heap | the same for a file |
| **an end is told** | yes, by `dos`, once | yes | - |
| **going through what was asked for** | blocks: after each end, *but only when the library is gone*. Files: all states, for loans | - | the same while the library stays, *for what was made for the client only* |
| **a file whose right is over, with its number still taken** | **yes, for a lent output:** `read()` and `write()` say `EBADF` | - | the same for a file of our own, *closed instead of let go* |
| **another program can not take the number** | **yes,** `dup2()` is refused | yes, by a range of numbers | - |
| **for whom** | - | - | **the bit** |

**M's piece is the better one here, and fits.** Its reason is legitimate: *a library is one module, however many copies of its base there are.* M needed a list of modules with an allocation for each. **In the slices it may need none (derived):** a copy is made by copying the root base, and the places where the C libraries are noted lie in it. If the root base has opened them, the copy has them already. Then nothing would have to be opened again, *and the 27 KB would go*. **To be tried, not to be believed:** `stdc` is made for each opening, and what else hangs on that was not gone through.

*Not taken from M:* the range of numbers from 16384 (`select()` ends at 64). Its duty, that nobody takes the number, is met otherwise.

## 4. The information is not enough

Test library `qlib`, both in a call by client A:

| | What the library does | What the system sees | After A's end is owed |
| --- | --- | --- | --- |
| `QAlloc()` | `malloc()`, gives the block to A | this module, in A's name | A forgot it: **it comes back** (T30 *e*) |
| `QKeep()` | `malloc()`, keeps the block | this module, in A's name | **it stays** (T27 *m*) |

**Until A ends, both histories are the same for the system. So no rule made of the facts at hand can do both,** in the slices, in M or elsewhere. The same holds for `open()` and a log. *We had said it before of [the silent library](responsibility-space.md#5-the-silent-library), and in [M's design](prototype-m2.md#a-memory-that-a-library-allocates): *purpose cannot be seen*. What is new is that everything else is there.*

**Signs that do not help:**

| Sign | Why not |
| --- | --- |
| another client's call uses it | known too late: A can have ended before (T07 *bn*) |
| the library's function returned the pointer | the C library does not see it; `z1` hides its blocks behind a structure |
| when, how large, by which function | guesses |
| the form | what we want to leave |

## 5. Who can say it already, resource by resource

| Way | Says | Where |
| --- | --- | --- |
| **made while the library is set up** | *for me* | `lddemon` declares it, slices and M |
| **made by the library's own thread** | *for me* | the thread has the library's name |
| **the act is done in the library's own name** | *for me* | `BeginTaskRun()` in the slices: *a function of ours, not of AROS. No library uses it so* |
| **the client's own allocator** | *for the client* | `zalloc` of `z1`, `bzalloc`, `lzma_allocator`, `png_create_*_struct_2()` |
| **the client's own file** | *the client's* | a number or `FILE` that he hands over |
| nothing | - | everything else, *and that is most* |

**The two sides are not alike.** *For me* can be said of any single resource. *For him* can be said only where the interface foresees it. So if silence means *mine*, `z1` can not say that a `gzFile` is the client's. If silence means *his*, everything can be said, **but every silent library with a cache would lose it.**

## 6. What may silence mean?

| | Silence means *mine* | Silence means *the client's* |
| --- | --- | --- |
| **memory, when wrong** | forgotten blocks stay until the library goes | **used after it was given back. Silent** |
| **file, when wrong** | file and lock stay until the library goes | the library's log answers `EBADF`. *Heard, but lost* |
| today | libraries with one base; all of them in M | libraries with a base for each client |

**So only *mine* is safe, and M chose rightly.** With that, against the five demands:

| Demand | Silence is *mine*, nothing said | With the bit said |
| --- | --- | --- |
| isolation, no silent fault | **yes** | yes, *if the author says it rightly* |
| what the client forgot comes back | **no,** only with the library | **yes** |
| the library's own is kept | **yes** | **yes** |
| independent of the two options | **yes** | **yes** |
| simple | the least of all: one rule, no search, no exception | one note more, and one walk at an end |

*And `z1`?* The system itself keeps it loaded. What its clients forget would then stay for good, and today it comes back. **By [principle 12](behavioural-compatibility.md) that is not acceptable.** So the seven can not simply be silent under this rule. They need the bit, or stay as they are.

### Tried on real libraries

| | What is made in a client's call | Silence *mine* | Needs the bit for |
| --- | --- | --- | --- |
| `z1`, `bz2`, `lzma`, `png`, `jfif`, `zstd` | all for the client | safe; forgotten things stay | everything it makes: *one word for all* |
| `tiff` | `TIFF`: for him. **A registered codec goes into a list for all** | the entry stays whole. *Today it lies in the client's heap (F132).* The client's function that it points to is gone all the same: **not a question of ownership** | `TIFF` |
| `tiff`, its files | a handle of `dos` | not touched by any of this: the C library never knows of it | - |
| `freetype2`, `egl` | things that outlive the client, and things he gives back | right, *as today* | nothing, unless what is forgotten should come back |
| **a library that does both,** as T07 with a base for each client | a log for all, a block for one | log and isolation right | the block |

**No library was found that needs the word for a *single* resource,** other than our own. One statement for a library, with *for me* for the exception, would serve all of these. *But it has to be about resources, not about copies of a base.* Today's option says it only together with the copy.

## 7. Where it meets H1

[H1 and H2](step-5-contract.md) keep a block whole for *everybody who opened the library*, until he ends. By the rule here, a block made for A ends with A, *although B has the library open too*.

- **They differ in one case:** A hands such a block to B, and ends. H1 keeps it, the rule does not. And in what is forgotten: by H1 it has to stay as long as any other opener lives.
- ~~**So demand 2 and H1, taken by their words, exclude each other** while others have the library open.~~ *(2026-12-30: only our rule does. [The contracts agree](what-is-forgotten-and-h1.md).)* *Today both exist, sorted by form:* one base follows H1, a base for each client does not (lost 6 of 6, **run**).
- The bit would sort them by resource instead: what is said to be for A would not be a block "of the library" in the sense of H1. **That is a change in what H1 covers. It is not made here. H1 stays in force.**

## 8. Simplicity, counted

| | `evolution` | *own*, as run | **the rule, on paper** |
| --- | --- | --- | --- |
| exceptions | 3 | 0 | 0 |
| ways to find a library's file | 2, by form | 1 | 1 |
| C library opened again for each client | yes | yes | *no, if the derivation of section 3 holds* |
| lists of modules or clients | search through all tables | none new | none new |
| notes | maker in base and number | none new | asker on a file; the bit |
| work at a program's end | none | none | **a walk through the blocks and files of the libraries that said it.** *Not measured* |

**This is not M again:** M's list, range of numbers and hooks do not come back. *One idea of M's comes back, because its reason holds.*

## 9. What is open, and what would refute this

- **The word itself.** Who says it, where, and whether it is worth an interface. *Not proposed.*
- **Unwritten data** of a stream that ends with its client: written out, or dropped? Today a program's end writes it.
- **What the C library makes for itself** in a library's call (a directory that is being read, buffers). M left it with the program.
- **Libraries linked before** declare nothing. They stay as they are, *with the silent writing* in the form with a base for each client.
- **Time.** Going through a library's blocks at each program's end takes a lock. A library with 100,000 blocks would show it.
- *Refuted by:* a library whose resource is for two clients and not for itself; a way to get the bit from facts that AROS has and we did not see; or something in `stdc` that must be different for each copy.

## 10. What I would do next

**Try the part that needs no word,** with silence *mine* and the copies sharing the root base's C library, on our test library only, as before. It tests four of the five demands and the one derivation on which simplicity rests. *Expected:* T07 *each* passes, memory for each further client near nothing, no verdict worse, and T30 *e* fails to give back, openly. *[Run on the same day](one-crt-for-a-module.md#3-results): all as expected.* **Then the word is the only thing left,** and can be judged by itself.
