# The scope of each kind of state, and who has to be known in an indirect call

2026-12-29, [asked by the owner](contract-decisions.md#2026-12-29-access-to-the-c-library-and-the-organization-of-its-states-are-two-things) after [`z1` and `png`](shared-opening-client-state.md). **A study on paper. No contract, no code of the system and no library is changed.** Two observations were run with our own test library ([output](evidence/part-2/scopes-of-state.txt)). It continues the [rules of state](rules-of-state.md); H1 to H9 and W1 to W5 stay as they are.

## In short

1. **Four scopes are not enough, and one of the missing ones is where we failed.** Results and places of the C library belong neither to the module nor to the program: they belong to *this module's work for this program*. That is no new owner, but **two facts we already have, asked together.**
2. **Few kinds need that.** Handlers, locale, exit functions and the random sequence are the module's. To keep them for each client as well would be the next wrong generalization.
3. **In an indirect call one thing only can get lost: whose a *number of a file* is.** A `FILE`, a block and a `gzFile` say it themselves. *But our slices do not ask the `FILE`,* though it is written there.
4. **Simpler or moved?** *Access gets simpler. The end of the results is moved, not removed. What a client forgets is neither: it still lacks one word.*
5. **`z1` and `png` should not be given the shared form before that word exists.** Their present form gives all guarantees that they need; it is only dear.

## 1. The scopes

| | Scope | Known by | Ends with |
| --- | --- | --- | --- |
| **O** | the object itself | the object | its own closing or freeing |
| **T** | thread (task, in this run) | exec, name | the thread |
| **P** | the program's run | name | the run |
| **M** | the module | its opening of the C library | its unloading |
| **M×P** | **the module's work for one program** | *both facts of the call* | whichever ends first |
| *D* | *the DOS process* | *`dos`* | *not ours* |
| *C* | *the C library itself* | *itself* | *its unloading* |

*M×P is no invention.* For a program that calls for itself both are the same, and it is P. For a thread of a library that serves nobody it is M.

**Observed, on both systems and in all forms, 3 of 3:** a library's `strtok()`, `rand()`, result of `gmtime()` and handlers are never those of the program that calls it ([`place`](../tests/part-2/place.c)). **So P alone would break what works:** a program in the middle of its `strtok()` calls a library that uses `strtok()`. *M alone mixes two clients, as run. T alone would lose what one thread of a program begins and another goes on with.*

## 2. Each kind of state

| Kind | Scope | Ground | Kept in, today | A shared opening |
| --- | --- | --- | --- | --- |
| `errno` | T | C11, POSIX; N1 to N5 | thread | right |
| locale of a thread, signal mask | T | POSIX. *The mask is kept for the program today* | thread; name | right; as today |
| block: `free()`, `realloc()` | O | [rules](rules-of-state.md#1-three-facts-three-ways) | its header | right |
| block: how long it lives | **H1, not a scope** | [H1](h1-on-paper.md) | maker's memory, note of who asked | as with one base |
| `FILE` | O | the same rules | says whose it is, **and is not asked** ([4](#4-indirect-calls)) | **refused when handed on** |
| number of a file | the table of its holder: M or P | QA-043 | M, else P | **refused when handed on** |
| 0, 1, 2 | P, *at the moment of the call* | they are places ([slice 2](slice-2.md#4-the-hypothesis)) | name | right |
| **a new file: number, `umask()`, end** | **M or P: the author's word** | W5 for a library's own; C and POSIX for a client's | *by the opening* | **always M: wrong for `z1`** |
| user ids, exit point, `exit()` | P | POSIX, C | program | not concerned |
| **handlers of signals** | **M** | W5; a library sets one for itself | opening | right |
| **`atexit()`** | **M** | [slice 4](slice-4-libraries.md) | opening | **right; the only form with a copy for each client in which it runs** |
| **global locale** | **M** | one library does not change another's program | opening's memory | right; *see section 6* |
| **`rand()`, `random()`** | **M** | below | opening | right; *see section 6* |
| **results:** `gmtime()`, `localtime()`, `asctime()`, `strerror()`, `localeconv()`, `getenv()`, `getpwnam()` | **M×P** | C: whole until the next such call *of this program* | opening | **mixed** |
| **places:** `strtok()`, conversions with no state given | **M×P** | the same | opening | **mixed** |
| variables, current directory | D | AQ-01, 02: *open, not touched* | process | as today |
| path mode | *open* (row 20 of [whose is it](state-ownership.md#1-the-kinds-of-state)) | - | opening | as today |
| start of `clock()` | *no ground for a library;* only differences have a meaning | - | opening | harmless |
| tables of characters, `timer.device`, optional libraries | C | - | library, opening | right |

**Why `rand()` is not M×P.** A library that seeds its sequence in its set-up works then in its own name. Its later calls work in its clients' names. *With M×P they would find an unseeded sequence.* The same holds for a locale and a handler that a library sets in its set-up. *Results and places do not have this:* nobody makes one in the set-up to go on with it in a client's call.

**This corrects us.** In the [last results](shared-opening-client-state.md#5-results) we counted handlers, locale and `rand()` as *mixed* and so as faults. For a library with one base that is what W5 asks for.

## 3. What M had, and what each piece protects

| M's means | Fact it carries | In the slices | To take over? |
| --- | --- | --- | --- |
| one base and one heap for all copies, a list of modules | M | module's name; the copy has the opening by being a copy | **the duty, not the list** ([run](one-crt-for-a-module.md#5-what-it-says-about-m)) |
| `__calling_module()`: the base through which the call came | M | `PosixCBase->state` | is there |
| the program's base, by task, beside it | P | the name | is there |
| **numbers from 16384, each once in the system** | **O: a number alone says whose it is,** *whoever uses it* | module, then client | **no,** section 4 |
| `fn->owner` in each `FILE`, **and used** for its list and memory | O | `fn->state`, noted | **the using** |
| hooks around each opening | M, for the time of it | `lddemon` says it once | no |
| results and places | *nothing: one base for all copies* | opening | **M had P3 too** (*derived, not run*) |

**M solved the indirect call for numbers and had the mixed results. The slices have it the other way round,** with the original form.

## 4. Indirect calls

Program A calls X, X calls Y, Y calls the C library. *Known without help:* A (name) and Y (opening). **X is not known.**

| What Y needs | Asks | X needed? |
| --- | --- | --- |
| `errno`, 0 to 2, results, places, its own state | T, P, M | **no** |
| a block, a `gzFile`, a `FILE` that X gave | O | **no.** *The slices refuse the `FILE` all the same* |
| memory through X's functions (`png` gives them to `z1`) | X's own opening, by X's code | **no.** *Shown by run* |
| **a number that X gave, X's own** | whose table? | **yes** |
| new things made for X and not for A | M or P of the maker | **yes,** *a part of the word that is missing anyway* |

**Run, slice-4, 3 of 3:** X with one base or *shared* gives Y its own `FILE`: `EBADF`, as with the number. *Unchanged AROS: right for the program that loaded X, refused for the next.* `fwrite()` looks the number up again, though the stream says whose it is.

### Ways for the number

| | Way | Gives | Costs, or breaks |
| --- | --- | --- | --- |
| **I1** | search all modules for the number, as M in effect; *the search is there* (`__posixc_fdofmodule()`) | works without a word, also for old sources | **anybody may use any library's file.** A number that is over and given out again leads *silently into another holder's file* ([decided against](contract-decisions.md)) |
| **I2** | ask who opened Y: the copy of Y knows (`dupbase->run`) | right for `mlib` and `z1` today | only if X opened Y in its own set-up and Y has a copy for each. *With one base Y has many openers* |
| **I3** | **X says its name around the call** (`BeginTaskRun()`, as a library does for a job, W3) | exact; blocks and files that Y makes then are X's too; nothing new | X's author has to do it. 0 to 2 are X's meanwhile, and `errno` has to be read before the name is put back |
| **I4** | hand on a `FILE` instead of a number | exact, once the `FILE` is asked | not for functions that want a number, such as `gzdopen()` |

**Recommended: I4's repair and I3's rule, and no search.** Without a word the call stays refused, with an error. *How much is it needed?* In the tree only the text of `z1` itself offers it (`gzdopen()`); no library was found that hands a number or a `FILE` of its own to another. *By the names of the calls, and not outside the tree. So it is a legitimate use that nobody is known to have.*

## 5. Where M×P could live

| | Way | For | Against |
| --- | --- | --- | --- |
| **a** | a whole opening for each client, as today | ends by itself with the closing; nothing to look up | **27 KB, for a few hundred bytes.** Jump tables of `stdc`, `stdcio`, `posixc` alone are 11.4 KB. And it takes memory, files, locale and `atexit()` along: *that is the fault we came from* |
| **b** | **a small piece in `stdc`,** found by module and name, made at first use | only who uses it pays; also right for libraries with one base (F21, `gmtime()`) | a search; a second end; memory that may be missing |
| **c** | with the thread, as `errno` | known mechanism | a wrong scope (section 1) |
| **d** | in the copy of the library's base | *it is exactly M×P,* and ends with it | `stdc` does not see the copy, only its own opening. Would need a new word between them. *Nothing for one base* |
| **e** | libraries use `gmtime_r()` and the like | no change of the C library | each consumer compensates. *Good practice, no answer* |

**b is the only one that fits all forms.** Its conditions:

- **End:** `stdc` is told the end of runs of modules and programs already. A piece goes with the first of the two. *Later than today, where closing the library is enough.*
- **No memory:** the call can not fail for that, `gmtime()` has no such error by contract. *Falling back to the module's place would mix silently, in the rarest case.* **Open.**
- **Cost for a program:** none. Its opening is its own; module and program are the same.
- **Not for** `rand()`, locale, handlers, `atexit()`.

## 6. Simpler, or only moved?

| Complexity | Today | After | |
| --- | --- | --- | --- |
| form decides whose files, memory, `umask()` and exit functions are | in every category | gone | **disappears** |
| opening and closing in each copy; `norootrellibs`; the note with three exceptions in `evolution` | genmodule, seven `.conf`, 21 KB | gone | **disappears** |
| 117 KB for a client without a C library | each client | 1 to 3 KB | **disappears** |
| who owns results and places | the opening, by accident right | `stdc`: a piece, a search | *moves* |
| when they end | `CloseLibrary()` | two notices, both there | ***moves,*** *and is a little harder* |
| whose is a stream | noted, then guessed again | asked | **disappears** |
| X's own number | refused or by accident | X says it | *moves to X, where it is known* |
| **for whom a thing was made** | read out of the form | **unknown** | ***comes to light;*** it was never solved, only answered by the form |

**Judgement.** *For access it is simpler:* three questions that had one pointer for an answer get their own, and all of them are there. *For results the complexity goes where the knowledge is,* and that is `stdc`, which gives these results. It is **one** mechanism for 2 of 20 kinds, not one for each. *For what is made, nothing is gained yet.*

**It becomes a layer of compensation if** a third kind needs the piece for another reason; if a library needs a special case; if I1 comes in by the back door; or if the word is replaced by a guess. *Then the division is wrong, and we go back.*

## 7. The guarantees to recover

| Lost by the shared form | Comes back through |
| --- | --- |
| **P3** wrong times between two programs | the piece (5 b) |
| **P7** file handed on | `FILE` asked; X's name for a number |
| **P4, P5, P8** file left open, `umask()`, 46 and 312 KB | **the word, and only the word** |

**One word answers three things.** *For whom a file is made* decides its number, its `umask()` and what happens at that one's end. For memory it decides whether a block that was forgotten comes back. *It does not decide when a block that was handed on may go: H1* (owner).

**What speaks for `z1` and `png` today.** They open the C library *in the client's call*, and so in his name. All three are right by that. *It is a statement by the author in effect, not in words, and we do not read it out of the form.* But whoever changes their form has to give that statement another place first.

## 8. Against us

- **One of our main sentences was too simple:** a base for each client is "only a copy of data". It holds M×P, and who opened it.
- **What can be seen to differ** (principle 12). A library with a copy for each client sees its program's locale today, and would not then: `png` reads numbers by it. *With another decimal sign in the program's locale that is wrong today; other programs may count on it.* A client who gives a library a seed for `rand()` through a copy would share the sequence. No library of the seven has `rand()`. **For the owner.**
- **b is not shown.** The search costs time on each `strtok()` of a library; not measured.
- The scopes are for one CPU as for several, by reading. *With several, two clients in one opening meet in earnest.* The places in M are then shared by real simultaneous calls: `rand()` and handlers have no lock.
- `getenv()` in `posixc`, `random()`, user names: by reading only.

## 9. A next step, if wanted

Two small trials, in our own build, apart from each other:

| | | Prediction | Refuted if |
| --- | --- | --- | --- |
| **1** | a stream is asked whose it is | F135 right for `FILE` in all forms; numbers stay refused; no verdict changes; *less code in the look-up of a stream, none added elsewhere* | a second place has to know about it |
| **2** | the piece M×P for `gmtime()`, `strtok()` and `getenv()` | no wrong time in P3, with *shared* and with one base; F21 gone; below 1 KB for a client who uses it, 0 for others; programs as fast as before | `rand()` or locale need it too; an end is missed; a third way of finding state is needed |

**Trial 1 first:** it uses what is there and adds nothing. *The word "for whom" comes after both, alone.*
