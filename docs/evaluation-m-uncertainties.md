# What is still uncertain about M

2026-12-27, after the two experiments that the owner authorized: [unloading without waiting](unloading-without-waiting.md) and [two real libraries](real-libraries-2.md). It continues the [evaluation of 4B](evaluation-4b.md). **For deliberation. M is not confirmed by this text; 4C is not begun; nothing goes upstream.**

## In short

- **The condition under which M would have fallen is cleared:** files can be closed without waiting under `Forbid()`, with all unwritten data kept.
- **M mattered in two real libraries.** One of them loses another client's object and crashes on the unchanged system, and works on M.
- **Two new defects were found, in `libpthread`, not in M.** Without correcting them, a library with a base for each client can have no workers at all.
- **I know of no result that speaks against M.** What can still overturn or reshape it lies where nothing has been run: several processors, m68k's damaged memory, processes that are not threads, and C++.
- **Recommendation: confirm M as the direction, and begin with parts that have to be right whatever becomes of the rest.** Three points stay as conditions, below.

## 1. Resolved

| Doubt (letter as in 4B) | Answer | Made true by | How far shown |
| --- | --- | --- | --- |
| **A.** Can closing be put off to somebody who may wait? | **Yes.** `lddemon` takes the library out of the list and a process of its own does the rest. 0 waits where base and M have 2 to 4 | system | our test library, all kinds of buffer, low memory, a living thread; 2 to 4 runs each; whole suite once, unchanged |
| Are the legitimate flushes kept? | **Yes**, for a library's own files: every byte arrived, a destructor's last line too | system | the same |
| Can a file system still wait for itself? | **Not in the case tested.** The base and M without this change hang there | system | 5 runs, both forms, two of them before the last change of the patch |
| **E.** Is M of use to a real library? | **Yes.** `egl.library`: a client's memory comes back and the display stays. `zstd.library`: a dictionary made by A for B is destroyed on the base (3 of 3) and right on M (8 of 8, both versions) | system | EGL one run, without a driver; zstd 3 to 8 |
| Does it need changes in the libraries? | **None in the source.** EGL was the stock file; zstd was linked again | - | the same |

**Partly resolved: B, a client's plain block used after the client's end.** Neither library does it, and the one interface known to hand memory over, `libpng`'s, asks for memory of the library's own. So the rule of the contract holds for all interfaces read so far, and none has to be declared unsupported. *It is a search that found nothing, not a proof.*

## 2. What can still compromise M

| | Uncertain | What it would do to M | What settles it |
| --- | --- | --- | --- |
| **1** | **Several processors.** `Forbid()` does not protect there as here; owners, segments and libraries are searched without locks. **D**, the order between a client's end and a thread that works for it, was never hit | could ask for another construction of identity and ends, *the heart of M* | a design for it **before** the definitive code of these parts, then a test on SMP |
| **2** | **C. A process that was not made by `pthread_create()`** has no known responsible | the rule is agreed (*a thread is only what was created as one*). *Which programs live from the present guess is not known* | a search in the sources, then a test |
| **3** | **m68k: damaged memory** (F53), with the control too | probably not M; **not known** | finding the origin |
| **4** | **A library that keeps a client's block or function** | M frees earlier than the base, so such a library shows its fault sooner. A client's function: nobody tells EGL that the client has gone | more libraries read; for functions no answer within M |
| **5** | **C++, and libraries with a driver** (OpenAL, Mesa at work) | nothing seen; *nothing run* | the first C++ library on the prototype |
| **6** | **QA-107**, a thread that computes for ever | the same with and without M. *Not accepted* | no means known |

**1 is the one I take most seriously.** The others can cost a part or a rule; 1 can cost the way it is built.

## 3. Can be passed on to the definitive implementation

*The question of architecture is answered; what is missing is construction and qualification.*

- **Unloading by a process.** Still to be done there: ask `stdcio` as well as `posixc`; what happens when a library's thread never ends, for it then blocks all later unloading of busy libraries; whether the process is made only when needed (25 KB now).
- **The base of a thread, and no "main thread" in a library** (`libpthread`, F54, F55). Small, and *right without M too*.
- **Numbers and `select()`** (S3); **what a library hands to a later client** (S2); **end by signal or CTRL-C**; **who created a thread** (*w*): as in 4B.
- **Memory:** M4 (16.7 KB, limit 5) and M6 (30 KB, limit 8) are **not met**, and the limits stay. A way is described, *not run*. If it fails, it comes back to you.
- **Late failure of an opening** (12 KB lost), and the time of `malloc()` in a library (1.75 times).

Outside M, needed beforehand: qualification of the **slot repair** (F25).

## What the system enforces, and what it only asks for

| New on the side of the **system** | Still only the **contract** |
| --- | --- |
| a library's data reach the disk when it is unloaded, and nobody is held up under `Forbid()` | lent memory lives as long as it is used (zstd says so itself) |
| an object of the library's lives as long as the library | a library forgets a client's functions |
| a library's worker has the library's C library, not a client's | **a library that keeps a client's data in the client's base hands it to its worker itself** (new, from the choice of r) |

## Corrections to what was said before

- *"M in form each: threads were tested."* They were not; it said *no result*, and this was the reason. The two defects lay behind it.
- **Single runs were not enough.** Unloading passed three times and then hung in about half the runs, when another program had loaded the library. The table of 4B has cases with one to three runs; *a rare failure would not have shown there either.*
- Four predictions about zstd were wrong. They stand uncorrected in the document.

## Recommendation

**Confirm M as the direction**, with these conditions:

1. **Several processors are designed for before the code of identity, ends and threads is written**, on paper first, with the places of the prototype that are unsafe named one by one.
2. **Processes that are not threads:** the search is made before the rule goes into code.
3. **The memory limits are shown on the prototype** before the memory part is made definitive.

If you agree, I would begin with 1 to 3, which are no definitive code. In parallel the independent parts can be prepared: the two corrections in `libpthread` and the slot repair, *each qualified by itself, and none sent upstream without your word*.

## Questions for the deliberation

1. **M:** confirm it with the three conditions, or keep it provisional until they are met?
2. **`libpthread`:** may F54 and F55 be prepared as independent corrections, for a definitive form and qualification, in our repository only?
3. **The worker's base:** is the library's own base (r) the rule you want? The alternative, the client's, crashed when the client left.
