# Sharing an opening is not sharing the clients' state: `z1`, `png`, and what the C library keeps for each opening

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-z1-and-png-as-builds-of-our-own-what-is-forgotten-stays-a-guarantee-to-recover). *Experiment, with builds of our own that go nowhere. No contract, no official library and nothing of the system is changed.* **Sections 1 to 4 were written and pushed before any run.**

## 1. The question

[One C library for a module](one-crt-for-a-module.md) lets every copy of a library use the opening of its root base. The files and the memory are found by *name*, so sharing the opening does not mix them. **But the C library keeps other things in the opening itself.** Those are shared from then on. Which, and does a client notice?

*A client may expect:* what a library does for one program does not change what it said to another. In C all of this belongs to a program, and two clients are two programs.

## 2. What lies in an opening, by reading `slice-4`

| What | Where | With one opening for all copies |
| --- | --- | --- |
| files, `umask()`, signal mask, directory, streams | by name | apart |
| memory | by name | apart, *but what a client forgets stays* |
| `errno` | by task | apart |
| **results that stay with the library:** `gmtime()`, `localtime()`, `asctime()`, `strerror()`, `localeconv()`, `getenv()`, `tmpnam()` | **opening** | **common** |
| **places kept between two calls:** `strtok()`, `rand()`, `random()`, `mbrtowc()` with no state given | **opening** | **common** |
| **handlers of signals** | **opening** | **common** |
| **functions of `atexit()`** | **opening** | **common** |
| **locale** | the opening's *memory*: of the client on `slice-4`, for a copy is opened in the client's call | **the library's** |
| start of `clock()` | opening | common: the loading |
| ways of `exit()` | opening; used only by programs | none in a library |

*A library with one base has shared all of this always.* The question is only for those that asked for a base for each client.

**What the two use of it, by their symbols:** `z1`: `strerror()` only. `png`: `strerror()`, **`gmtime()`** in `png_convert_from_time_t()`, which reads the result after the call, and `atof()`, which follows the locale. Neither registers a function for the end, a handler or a locale.

## 3. The forms

*original:* the start code as generated, linked again by us (control). *own:* each copy opens its C library, declared as the library's own. *shared:* the root base opens, no copy does. For `z1` *shared* also undoes `norootrellibs`.

`png` opens `z1`. **By reading:** today each copy of `png` opens `z1` and gets a copy of it. *Shared,* `png` has one copy of `z1` for all its clients.

## 4. Predictions

### State, in a library of our own with a function for each item. A begins, B does the same with other values and ends, A goes on

| | | one base | original | own | shared |
| --- | --- | --- | --- | --- | --- |
| **S1** | `rand()`, `strtok()`, result of `gmtime()`, `getenv()` | mixed | apart | apart | **mixed** |
| **S2** | handler of a signal set for A, raised in B's call | A's runs | apart | apart | **A's runs** |
| **S3** | library sets a locale in A's call, B asks | A's | apart, *but A's own program has it changed too* | **A's** (one memory) | **A's** |
| **S4** | A's program sets a locale, the library asks | not seen | **seen** | not seen | **not seen** |
| **S5** | `atexit()` in A's call | runs at the unloading | **never runs** | never runs | runs at the unloading |
| **S6** | `errno` | apart | apart | apart | apart |

### `png` and `z1`

| | | |
| --- | --- | --- |
| **P1** | a picture written, read back, a damaged one refused, a file packed and unpacked | the same in all forms, also mixed: one library *shared*, the other original |
| **P2** | A reads half a picture; B reads another and ends; A goes on | right in all forms |
| **P3** | two programs call `png_convert_from_time_t()` at the same time | original and own: right. **Shared: wrong times now and then** |
| **P4** | A opens a file with `gzopen()` and ends without closing | original: closed with A. **Shared: stays open, nobody can replace it until `z1` goes** |
| **P5** | A has `umask(077)` and lets `z1` make a file | original: A's. **Shared: the library's** |
| **P6** | A hands `z1` a number of his own (`gzdopen()`) | right in all forms |
| **P7** | **A calls a library, which hands `z1` a number of *its own*** (`mlib`, *g*) | original: right. **Shared: refused with `EBADF`.** The system knows who began (A) and whose C library it is (`z1`), *not who stands between* |
| **P8** | A ends in the middle of a picture, giving nothing back | original: comes back. **Shared: stays** |
| **P9** | cost of each further client | `z1` and `png` below 2 KB *shared*; today 117 KB and more without a C library |
| **P10** | everything closed | both can be unloaded, everything back |

**P4 and P8 are the guarantee to recover, not a price to accept** (owner). They are run to know its size.

**The form is refuted for a library** where something a client can see becomes worse and nothing that exists can mend it.
