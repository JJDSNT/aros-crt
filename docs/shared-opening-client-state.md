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

## 5. Results

[Evidence](evidence/part-2/shared-opening-client-state.txt). Hosted x86_64, one CPU; three runs, but one for P8 and for the mixed forms. *A first series is void: the system's own `z1` and `png` had been copied over ours, and all forms looked alike. Each run is now compared with our build.*

### What an opening holds

| | one base | original | own | **shared** | Prediction |
| --- | --- | --- | --- | --- | --- |
| `rand()`, `strtok()`, result of `gmtime()` | mixed | apart | apart | **mixed** | held |
| `getenv()`, two names | apart | apart | apart | apart | **wrong:** each name has a place of its own |
| `getenv()`, one name, a local value in each program | mixed (F21) | apart | apart | **mixed** | *added* |
| handler of a signal | mixed | apart | apart | **mixed** | held |
| locale of two clients | mixed | apart | mixed | **mixed** | held |
| library sets a locale: does its *program's* change? | no | **yes** | no | **no** | held |
| library sees the program's locale | no | yes | no | **no** | held |
| `atexit()` of the library | runs | **never** | **never** | **runs** | held |
| `errno` | apart | apart | apart | apart | held |

*Unchanged AROS:* the same for *original*; with one base `atexit()` never runs, and the library loaded by a program sees that program's locale.

*Corrected the same day: for handlers, locale and `rand()` "mixed" is no fault in a library with one base; they are the module's ([scopes](scopes-of-state.md#2-each-kind-of-state)).*

### `png` and `z1`

| | original | own | **shared** | Prediction |
| --- | --- | --- | --- | --- |
| **P1, P2** pictures, damaged one, packing; a second program in the middle | right | right | right, also mixed forms | held |
| **P3** two programs, `png_convert_from_time_t()` | right | right | **wrong 54 to 79 times in 30 to 40 million, in each of 3 runs, for both programs** | held |
| **P4** file left open by A | goes with A | stays | **stays:** can not be deleted. *Opening it anew to write does work* | half |
| **P5** A's `umask(077)`, file made by `z1` | 600 | 644 | **644: others may read it** | held |
| **P6** A's own number to `z1` | right | right | right | held |
| **P7** a library between them hands `z1` its number | right | **refused** | **refused** | held, *and for* own *too* |
| **P8** half a picture, nothing given back, for each program | 0 | 47 KB | **46 KB** | held |
| the same, a packed file | 0 | 313 KB | **312 KB** | *added* |
| **P10** unloaded | all back | all back | all back | held |

| **P9**, KB | First | Each further, without a C library | Each further, C program | Stays without clients |
| --- | --- | --- | --- | --- |
| `z1` original | 247 / 137 | 117 | 6.8 | 130 |
| `z1` own | 171 | 27 | 27 | 131 |
| **`z1` shared** | **171** | **1.3** | **1.2** | 170 |
| `png` original | 592 / 482 | 125 | 14.7 | 467 |
| `png` own | 557 | 56 | 56 | 501 |
| **`png` shared** | **504** | **2.6** (*said: below 2*) | **2.5** | 501 |

## 6. What this says

**An opening carries three facts, and sharing it keeps one.**

| | Fact | Who needs it | Original | Shared |
| --- | --- | --- | --- | --- |
| 1 | **whose it is:** the module | what the library keeps for itself | lost | **kept** |
| 2 | **for whom it was opened** | results, places, handlers; files made for a client and his `umask()` | kept | **lost** |
| 3 | **who stands between:** the library that opened this one | its numbers | kept, *if it opened while it was loaded* | **lost** |

*The first trial saw only the first, for our test library keeps something for itself and has nobody between.* `z1` and `png` keep nothing for themselves, by reading. **For them the shared form gains memory and loses in P3, P5, P7 and what is forgotten. As it stands it is refuted for these two.** The principle that a module is *one owner* is not refuted: it is one fact of three.

**Exit functions: sharing is right.** A library's function belongs to the library, not to a client. *Original* and *own* never run it: it is registered in the copy's opening, and the end of the library asks the root's.

**Locale: no form is right.** *Original:* a library that sets one for itself changes its client's program. *Shared:* it changes it for all clients. `z1` and `png` set none. `png` reads numbers by it (`atof()`).

**Results and places: a contract of C that is given by the opening alone.** For a library with one base this has never been right. Of the seven, by their symbols, `png` (`gmtime()`) and `tiff` (`getenv()`) use one; `bz2`, `lzma`, `jfif` and `zstd` none (`zstd` has `clock()`).

### Composition

**`png` and `z1` themselves stay coherent.** `z1` takes its memory through `png`'s functions, handles no files for it, and the caller's name is the client's all along. *Shared,* one copy of `z1` serves `png` for all clients, and none of them is lost when another ends.

**The gap is a library that hands on something of its own.** With libraries of ours:

| X hands a file of its own to Y, opened in the client's call | slice-4 | unchanged AROS |
| --- | --- | --- |
| X one base, Y a base for each client | **`EBADF`, always** | **the first program right, every later one `EBADF`** |
| X a base for each client, Y one base | right | `EBADF` |
| X *shared*, Y any | **`EBADF`** | *not run* |

**This is a limit of our slices, not of the shared form** ([F135](../AI_context/findings.md)). The first line worked for *one* program on unchanged AROS, because X lived in the C library of whoever loaded it. We took that chance away, rightly, and put nothing in its place. *Not silent, and no other file is hit; but legitimate use is refused.* `slice-2.md` had named the case as our weakest and not shown.

*For `mlib` and the original `z1` it works, and shows why:* `z1` was opened while `mlib` was loaded, in `mlib`'s name, and the copy keeps that name (`dupbase->run`). **So a base for each client does hold a fact that is needed:** who opened it. That contradicts what we wrote, that it is only a copy of data.

## 7. The guarantee to recover

What a client forgets is 46 KB for a picture and **312 KB for a packed file, with its file open**. *It is no price of this form that could be accepted.* What is there already: each block knows in whose call it was made. What is missing is still the one bit: made *for* him, or in his call.

**But the original form holds a hint that the shared one throws away:** `z1` and `png` ask for a base for each client and `norootrellibs`; everything they make goes with the client, and that is right for them. *It must not be read out of the form* (owner). It shows only that their authors had something to say, and had no other way to say it.

## 8. Limits

- One CPU, hosted. P3 with several CPUs would be more frequent (*expected, not run*).
- `usergroup`, `tiff` and the others were not built in this form. `stdcio` was not looked at beyond `getenv()`.
- Not run: `localtime()`, `strerror()`, `localeconv()`, `random()`, `mbrtowc()`: same place, by reading.
- P7's error in `z1` was seen as a refusal; the code `EBADF` was read in our own chain.
- The chain on unchanged AROS with X held by a living program: tried, not valid, that program did not start.

## 9. What is left

Three facts, and each has a place where it is known: the module (`lddemon`), the client (the caller's name), *who stands between* (the copy, at opening). **The next question is whether the C library can be given all three by what exists,** instead of choosing with the form which one to lose: one opening for the module's own, and results and places by the client's name, as files already are. *On paper first; it touches the C library, not only generated code.* [Done](scopes-of-state.md).
