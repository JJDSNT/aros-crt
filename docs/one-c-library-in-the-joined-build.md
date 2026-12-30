# One C library for each module, and a place for each client's results

2026-12-30, third step of the [joined build](room-and-last-use.md#7-what-it-means-for-the-joined-build), [authorized by the owner](contract-decisions.md#2026-12-30-the-second-step-is-taken-as-a-base-the-third-is-opened). Branch `experiment/one-crt` on `experiment/openings`. **Not a proposal, no contract changed, nothing upstream.** **Sections 1 to 4 were written and pushed before any code.** The fourth step is not begun.

## 1. What is asked

A library can have a base for each client (`pertaskbase`, `peropenerbase`). Today each such copy opens a C library *in the client's call*, and so in his name. Then the library's own files and memory are the client's: its log ends with its first client, and a block it kept for itself is lost, in silence ([T07, Q3](one-crt-for-a-module.md#3-results)).

**A module is to be one owner, however many copies of its base there are.** What it does for one client must still not disturb another.

| Fact | Who knows it | When |
| --- | --- | --- |
| whose the C library is | the module; `lddemon` says its name while it is loaded | loading |
| that a client comes, and goes | the start code of the library, which makes his copy | his first opening, his last closing |
| who he is | `task.resource`: the name of the caller | the same moment |
| **which libraries are one for each module, and which one for each client** | **the library that is opened.** The C library knows that its state is a module's; `z1` knows that its state is a client's | when it is built |
| what a result is, and how much room it needs | the C library | - |

## 2. What earlier trials decide here

| | Used, rejected or open |
| --- | --- |
| [*shared*](one-crt-for-a-module.md): the root base opens, a copy has it by being a copy | **used.** Isolation and keeping in all six kinds, 0.7 KB for a client |
| the same trial with [`z1` and `png`](shared-opening-client-state.md#6-what-this-says) | **refuted as it stood.** An opening told three things: whose, *for whom*, *who stands between*. This step gives the second back **for results only** |
| [scopes](scopes-of-state.md#2-each-kind-of-state): results and places belong to *this module's work for this program*; handlers, exit functions, locale, `rand()` to the module | **used** |
| there: the piece made at the first use | **rejected:** it could fail where nothing fails today. It is made [at the client's opening](room-and-last-use.md#results-for-each-client-point-1) |
| there: the piece ends with two notices | **rejected:** it ends with the client's last closing, as his base does. No new notice |
| *shared* with other libraries as well: one `z1` for all of `png`'s clients | **rejected:** a client would lose a block of `z1` that is safe today ([R4](relations-on-paper.md#2-what-came-out)) |
| a list of modules, hooks around openings (M) | the duty is taken, not the means |
| F130, F131, F137 | not touched. F137 is of the fourth step |

## 3. The form

1. **The C library says of itself that it is one for each module:** an option in its own configuration, `modulebase`. Whoever is linked with it carries that note. `genmodule` knows no library by name.
2. **The root base opens these libraries,** always, also with `norootrellibs`: that option goes on deciding for all others.
3. **A copy opens all others** in the client's name, as today. *To the C library it says instead: a client comes. At his last closing: he goes.*
4. **`stdc` keeps the results,** also those of `stdcio` and `posixc`: for a program or a module in its opening, for a client in a piece found by *module and name*. That is the question already asked for files. No piece: the module's own place, as with one base.

**What it leaves as it is:** programs; libraries with one base; `z1`, `png` and the others of the system. *These are not linked again:* what a client forgets in them would no longer come back before the [fifth step](room-and-last-use.md#1-two-things-kept-apart). They go on working as today, and need no exception for it: they open the C library in the client's name, as a program does.

### Other ways

| | | Why not |
| --- | --- | --- |
| **a** | `genmodule` knows the names of the C library | the knowledge would be in the wrong place |
| **b** | `lddemon` tells "A has opened L", and `stdc` makes a piece | a message can not refuse an opening; and every opening of every library would pay |
| **c** | the piece lies in the copy of the library | its size would be fixed in every library ever linked, and `stdc` does not see the copy |
| **d** | each copy keeps a C library, declared as the module's (*own*) | 27 KB for each client, 11 of them jump tables, for a few hundred bytes |
| **e** | a piece for clients of libraries with one base as well | not today's behaviour, and an opening could fail that can not fail now. *The gap stays* |

## 4. Predictions

| | | Prediction |
| --- | --- | --- |
| **N1** | **isolation and keeping:** T07 *each*, *self*, *kept* | right in all kinds. *Before: wrong* |
| **N2** | `gmtime()`, `strtok()`, `getenv()`, two clients | apart. With one base mixed, as before |
| **N3** | two programs in `png_convert_from_time_t()`, `png` linked in the new form | never wrong. *Shared: 54 to 79 times* |
| **N4** | handlers, exit functions, locale, `rand()` | the module's. *A visible change:* exit functions run (never before); the program's locale is no longer changed by the library (F136), **and no longer seen by it** |
| **N5** | `png` in the new form opens `z1` for each client; A's block of `z1` after both have gone | kept while A lives |
| **N6** | cost of a further client | below 2 KB. *Before: 6, or 117 without a C library of his own* |
| **N7** | no memory, at each allocation of a client's opening | opened or refused; nothing lost. No function fails that did not |
| **N8** | 50 clients one after the other; a client with threads, each with a copy | nothing grows; the threads share one piece, and it goes with the last |
| **N9** | time | program: within 2 %. A library's `strtok()`: below 0.2 µs more |
| **N10** | **H7** | not made worse: a client's closing asks for fewer semaphores than today, and the piece for none. *So H7 is not repaired now* |
| **N11** | `openers`, `lastuse`, suite with the old libraries | no verdict changes. *With the libraries of the suite linked again: T07 better, none worse* |
| **N12** | a user's record (`getpwnam()`) for A, then for B after A's end | right |
| **N13** | size | `genmodule` and start code below 80 lines; `lddemon`, `task.resource` and steps 1 and 2 untouched |

**Expected to be lost, and named:** in a library linked in the new form, what a client forgets stays until the library goes (46 KB for a picture, 312 for a packed file, with its file); a file is made with the library's `umask()`; and a library with a base for each client that hands its *own* number or `FILE` to another is refused, `EBADF` ([F135](../AI_context/findings.md)). *Before, it was right by chance: the file was the client's.* **The last is a legitimate use that this step alone makes worse,** though no library is known that does it.

**Refuted, or to be stopped, if**

- a third way of finding state is needed, or the relation of step 2 has to be kept a second time;
- a library needs a rule of its own, or `rand()`, locale or handlers need the piece too;
- a library that is not linked again becomes worse;
- steps 1 or 2 have to be changed;
- a verdict of the suite is worse with a cause in this step;
- the piece needs a wait under `Forbid()`.
