# Seven libraries: what do they need a base for each client for?

2026-12-29, [asked by the owner](contract-decisions.md#2026-12-29-the-seven-libraries-form-ownership-and-lifetime-are-independent), with a possible simplification in view. **By reading** the sources that are built at `5e07`, the `.conf` files, their history, and the symbols of the built libraries. Nothing was run, converted or changed. Results named **run** are earlier ones, with our test libraries.

## In short

1. **None of the seven has data of its own for each client.** What the form gives them is the way to the client's C library, and *one statement: what I make in a call, I make for who calls.*
2. **The interfaces already say who gives back: the client, by a call,** for everything that is made for him. None promises that the end of a program does it.
3. **The three exceptions of `evolution` serve none of them.** No library here keeps a file of its own between calls. They serve our test library T07 *each*.
4. **One base is enough for access and isolation. Not for one thing: what a client forgets.** Today it comes back at his end; with one base it stays until the library goes. *Yesterday we named files only. It is memory above all, and it had been measured.*
5. **So the owner's hypothesis is confirmed as a finding about today:** whether something forgotten comes back depends on the form of the library. *It should not, and nothing in the form is needed for it but the statement of point 1.*
6. **That one base saves memory is not shown.** We had read a number wrongly (section 5).

## 1. Library by library

| | Lasting state common to all clients | Made for a client, kept between calls | Files | Client's own allocator in the interface |
| --- | --- | --- | --- | --- |
| **`z1`** | processor features, tables | `z_stream` state, `gzFile` | **`gzopen()`: a number, open until `gzclose()`**; `gzdopen()`: the client's number | yes, `zalloc`; *not for `gzFile`* |
| **`bz2`** | tables | `bz_stream` state | none; `BZ2_bzopen()` is not exported | yes, `bzalloc` |
| **`lzma`** | tables, chosen CRC function | `lzma_stream` state, indexes, strings | none | yes, `lzma_allocator` |
| **`png`** | none found | `png_struct`, `png_info` | the client's `FILE`; by name only within one call | yes, `png_create_*_struct_2()` |
| **`jfif`** | none found | `jpeg_compress_struct` pools; the buffer of `jpeg_mem_dest()` | the client's `FILE`, of `stdcio` | no |
| **`tiff`** | **handlers for errors and warnings, tag extender, list of codecs:** *set by clients* | `TIFF` | **handles of `dos`,** not of the C library | no |
| **`zstd`** | none that matters found | contexts, dictionaries | none | *not exported* |

*None declares a base type; none has a function that runs at each opening.* `usergroup`, the eighth library with the option, has both: there it is right.

**Why were they given the form?** `z`, `jpeg` and `png` got it in May and June 2012, when they first became libraries. The commits give no reason. *Inference:* the C library of the time had its state in the task, and [the texts of 2008](precautions-of-2013.md#3-the-precautions-one-by-one) say that a library which uses such a one has to be like it. So it is inherited from the C library, not from their own needs.

## 2. Whose, and until when: what the interfaces say

- **Everything made for a client has a call that gives it back:** `deflateEnd()`, `gzclose()`, `BZ2_bzCompressEnd()`, `lzma_end()`, `png_destroy_*()`, `jpeg_destroy()`, `TIFFClose()`, `ZSTD_free*()`. The *client* calls it.
- **Some blocks are the client's to free with `free()`:** the buffer of `jpeg_mem_dest()`, the strings of `lzma_str_from_filters()`. Unchanged AROS gives them to the wrong pool ([F20](../AI_context/findings.md)); on the slices the block says where it belongs. *Neither depends on the form of the library.*
- **For four of them a client can bring his allocator.** Then the memory is his from the beginning, and ends with him. *This is an existing word for "made for me".* `png.datatype` uses it.
- **About what a client forgets, none says anything.** On a system with processes, their end takes it. These libraries were written for such systems and rely on it without a word.

So **ownership is expressed, and duration as well, as long as the client does his part.** What is missing is only the net under it.

## 3. The form carries one statement

| Dimension | Does it need a base for each client? |
| --- | --- |
| **access** to the client's numbers, 0, 1, 2, `errno` | no: T08 passes with one base (**run**) |
| **isolation** between clients | no: T07 and T08 pass with one base, also after a client's end (**run**) |
| **the client gives back** | no: the call names the object |
| **the client forgets** | **today yes.** T30 *e*, a program that forgets a block of 20,000 bytes, bytes left for each program while the library stays: **27,900 with one base, 2,600 with a base for each** (**run**) |
| **data of the library's own for each client** | would need it; none of the seven has any |

**The statement is legitimate, and only the library's author knows it.** `freetype2` or Mesa make things in a client's call that must outlive him; `z1` does not. From outside both look alike ([known since the first review](responsibility-space.md#result)). *What is not legitimate is that it can only be said by copying the base.*

**So "one base for all seven" would today exchange one compensation for one loss,** no more. *For a client that brings his allocator there is no loss.*

## 4. The three exceptions

| | Exists for | A library that needs it |
| --- | --- | --- |
| search through the tables of other clients | a file that the library keeps for itself, with a base for each client | **none of the eight** |
| refusal of its own in `dup2()` | the same | none |
| line for `posixc` in genmodule, *with the note of the opening that it carries* | so that the note exists | none |

**They can go together, and nothing in the tree would notice.** They do not have to be perfected, and no library has to be converted for it.

*Corrected by the owner: what follows, up to the table's end, reads ownership out of the form; such a library is legitimate ([correction](form-and-responsibility.md#1-a-correction-first)).*

**Why they came to be:** T07 *each* is a library that says two things at once. By its form: *what I make is my client's.* By its code: *this file is mine, for all.* We tried to satisfy both. **The fitting form for a library with a life of its own is one base,** and there T07 passes without any of the three.

*What would be given up, plainly:* the four verdicts that step 1 had won for T07 *each* with a living client. Such a library would again write into a foreign file **without a word**, as in unchanged AROS. That is against the [principle on old descriptors](contract-decisions.md#2026-12-29-realloc-confirmed-a-librarys-worker-a-descriptor-that-is-no-longer-valid), and here the number was *not* closed by its holder. **So it is the owner's to weigh:** a guarantee for a library that nobody has, against three exceptions that everybody carries.

*Not affected:* F130 and F129 *f*. They need the [rule on names](declarations-on-paper.md#4-one-rule-tried-on-all-known-cases), not the note.

## 5. Memory: a number of ours was misread

[Yesterday's table](declarations-on-paper.md#the-seven) said "for each client: 0 with one base, 21 KB with a base for each". **Wrong.** What was measured, with *one* client:

| Held while one client has the library open | Release | `evolution` |
| --- | --- | --- |
| a base for each client | 228,320 | 249,216 |
| one base | 270,624 | 270,672 |

- **The 21 KB are what the note *adds*,** not the cost of a client. They go with the exceptions.
- **With one client, one base holds 42 KB *more*:** the library then has its own C library from loading on. Whether and from how many clients it is less, nobody had measured; *[now it is](form-and-responsibility.md#memory-what-the-library-adds-kb): from 8 clients on if they are C programs, from the first if they have no C library.*
- For `z1`, `bz2` and `lzma` there is another price: `norootrellibs` is only allowed with a base for each client. With one base they would hold `posixc` while loaded.

## 6. Can one base keep every legitimate guarantee?

| Library | Access, isolation | What is lost with one base today |
| --- | --- | --- |
| `bz2`, `lzma`, `zstd` | yes, by reading: only memory and messages | forgotten memory |
| `z1` | yes: T08 *z1* passes in its present form, *one* in the test library | forgotten memory; a forgotten `gzFile` with its lock |
| `png` | yes, by reading: a `FILE` says whose it is | forgotten memory |
| `jfif` | *open:* `stdcio` was not run in this form | forgotten memory |
| `tiff` | as today, *which is not right* (below) | forgotten memory. **Not files:** a forgotten handle of `dos` is lost already today, in every form |

**Not looked at for any:** `exit()` and `abort()` in a library (`bz2`, `png` and `jfif` can call them), many clients on one heap, SMP.

## 7. The simplification that shows itself

The statement exists already: seven `.conf` files make it. The facts exist too:

| Fact | Known by |
| --- | --- |
| who is the client of this call | the name |
| that he has ended | `dos` tells it |
| which module calls | the base |
| **that this library works for its clients** | its `.conf`, *said today by the option that copies the base* |

**So the option mixes two things:** *I work for who calls* (a statement about ownership) and *make a copy of my base* (a form). If the two came apart, form, ownership and duration would be independent, as the owner's hypothesis has it. The seven would keep the first and drop the second.

*This is a direction to think in, not a proposal.* It is not shown that a heap for a client can be found without a copy and without a new exception. **If it takes a table of clients in each library, we have built M's list again,** and the copy may be the simpler carrier after all.

**Compared with M:** M gave such a library one base of ours for all its clients. What they forgot stayed until it was unloaded. The slices give it back. *That much is better already.*

## 8. Found beside it, inherited, by reading

| | |
| --- | --- |
| **F132** | `tiff.library`: handlers, tag extender and codecs that a client sets are *common to all*, with a base for each client too. After the client's end the library may call code that is gone; the entry of a codec lies in the client's heap. **This would be the real use for data for each client,** and it does not have it |
| **F133** | `tiff.library`: the function that writes does nothing, its code is switched off, and it returns a value that was never set |

*Neither was run, neither is a matter of the CRT. Nothing is sent upstream.*

## 9. What would refute this

- A library of the tree, or a known one outside, with a base for each client *and* a file of its own. The three exceptions would then have a duty.
- A real program that relies on what it forgot coming back while the library stays. *Then the net is no convenience but a need.* Not searched.
- A measurement in which one base saves nothing with the usual number of clients. *Then only simplicity speaks for it, and it would have to be shown elsewhere.*

**The smallest next step:** measure memory for 1, 2, 4 and 8 clients in both forms, with the test libraries as they are.
