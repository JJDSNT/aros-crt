# Review of the expectations: record

2026-12-25, by reading only. [Protocol](protocol.md), committed beforehand (`751a42b`). `review.tsv` has one line for each of the 100 scenarios: what it was, kind, authority, reach and currency of its foundation, outcome and reason. "Before" is the catalogue at `68f22f7`. Reach and strength describe what *remains* after the review; what was removed is in the reason.

Strength follows from the rule of the protocol: one missing among binding, full reach, not contradicted gives *medium*, two give *weak*, and what only we say is *weak*.

## Outcome

| Before | Grounded | Narrowed | Assumption | Open | Withdrawn |
| --- | --- | --- | --- | --- | --- |
| given by a text: 40 | 29 | 6 | 5 | - | - |
| derived from our conditions: 33 | 9 | 6 | 14 | 4 | - |
| present behaviour: 6 | 2 | 1 | 2 | - | 1 |
| open: 21 | - | - | - | 21 | - |

So **53 stand** (grounded or narrowed), 21 are assumptions, 25 are open.

## What was wrong

| Scenario | Error |
| --- | --- |
| QA-003 | expected a result of `strtok(NULL)` as a first call. C leaves it undefined |
| QA-031 | relied on `signal()` in a program with threads. C leaves it undefined |
| QA-021, 023 | cited POSIX for a `vfork()` child that closes descriptors. POSIX forbids it. Only AROS promises it |
| QA-025, 082 | cited C11. The reference of `stdc.library` is C99, which has no threads |
| QA-080 | cited a text on `RemLibrary()` that does not say it |
| QA-084 | claimed that a console goes back. No text found, and in POSIX changed terminal settings stay |
| QA-090 | contradicted our own rule on tests of internals |
| QA-091 | was no scenario |
| QA-054, 057, 066 | presented as settled. The only texts there are say something else |

## Findings beyond single scenarios

1. **`malloc()` promises release "when the application exits", without an exception for libraries.** That speaks against a library's own memory, a group's memory and a driver's memory (QA-053, 066, 068). The need is real in all three; the text is against them. We had seen the need and not the conflict.
2. **Exit functions and C++ destructors are two questions.** The C++ ABI that GCC follows ties destructors to the unloading of a module. It registers `atexit()` functions without a module. We had treated both by one principle.
3. **What AROS claims to follow is narrower than we assumed:** C99 for `stdc.library`; POSIX.1-2008 "as guideline" for `posixc.library`, in part; "a subset" for pthread. Every foundation in a standard rests on taking these claims seriously.
4. **15 scenarios need our conditions no longer.** C describes the start of a program without asking what ran before. This is a stronger foundation than our own.
5. **Three texts of AROS are out of date** by its own source: `umask()` "not used", and the notes on libraries and on threaded applications for file functions.

## Predictions

| | Prediction | Result |
| --- | --- | --- |
| 1 | the five doubted ones lose the status "given by a text" | **yes**, and QA-044 and 084 too. QA-017 and 043 stand on an indicative foundation, the other three are assumptions |
| 2 | standards fail most often at the subject | **partly.** They do (QA-002, 025, 038, 058, 059), but as often the standard leaves the matter undefined |
| 3 | most derived expectations end as assumption | **no.** 14 of 33. 15 have support outside |
| 4 | at least one given by a text is wrong | **yes** |

## Present behaviours, classified

| Scenario | Class |
| --- | --- |
| QA-051 libraries that use each other | legitimate guarantee; upstream states the purpose |
| QA-089 public structures and vectors | legitimate guarantee |
| QA-034 processes made with `CreateNewProc()` | historical convention with many users |
| QA-088, 090, 091 old programs, suites, all targets | rules of this project, no behaviour of the CRT |
| QA-068 (part) a driver that keeps its bases | historical convention; one shipped consumer |

No scenario had to be classed as an incidental behaviour or a choice of implementation. **That is a consequence of the selection:** such items had been left out before ([trace](../../qualification/trace.tsv)), for instance that a library's `umask()` changes its client's. In QA-002 the default value was such a part, and was taken out.

## Texts used

C11 draft N1570 (the parts used are the same in substance in C99, except threads; C99 itself was not at hand); POSIX.1-2017 online edition, `vfork()` in the edition of 2004; Itanium C++ ABI, 3.3.6; GCC manual, "Standards"; autodocs and comments of AROS at `5e0716c030`.

## Limits

- **No independent review.** Author, reviewer and writer of the criteria are the same. The criteria forced several results that we would not have chosen, but which texts were looked for remains our choice.
- "No text" means: none found. Printed documentation of AmigaOS was not consulted; it could strengthen QA-013, 015, 075, 080 and 084.
- The interface documentation of bz2, png and zlib was not read again for QA-042, 043 and 046.
