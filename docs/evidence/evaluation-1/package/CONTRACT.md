# The approved contract

*Situation.* A library hands out a block of memory. The system does not see to whom; it knows only who *opened* the library.

*Owner*, here: a party in whose name something is done, such as a run of a program or a loaded module.

| | Guarantee |
| --- | --- |
| **H1** | **Who may hold.** Every owner in whose name the library was opened, from that opening until nobody works in that name any more. Closing the library does not end it. Who never opened it does not count |
| **H2** | **Safety.** A block stays whole and in place as long as one of H1 lives and it has not been freed, whatever could not be allocated |
| **H3** | **Everything comes back** when the library is unloaded and the last of H1 has ended, or with the last block, whichever is first. Also what the keeping of accounts took |
| **H4** | **Nothing grows by repetition,** neither with loadings nor with openings, with memory or without |
| **H5** | **No new reason for a refusal.** What succeeds on the unchanged system succeeds with the new one under equal conditions. *By the point:* no allocation can fail that the unchanged system does not have. Allocations it has may grow |
| **H6** | **Neither an opening of a loaded library nor any end depends on memory that has yet to be found** for these accounts |
| **H7** | **An end comes once,** does not wait, may come under `Forbid()` and on any CPU, also when several end at the same time |
| **H8** | **Possession does not depend on memory.** The set of H1 is exact at all times. Missing memory may change the mechanism, never who holds or for how long. No block stays because of an owner who did not open that library, not even for a time |
| **H9** | **What a forgotten block costs** while it rightly stays is bounded: at most 5 KB beyond it |

*Not promised:* which of its holders really has a block; that a forgotten block goes before its possible holder ends; blocks passed on to somebody who never opened the library.

**An invariant over all of it:** *no change may remove, restrict or alter a legitimate behaviour of classic AmigaOS, or a valid extension of AROS, as a consequence of correcting a defect.*

**Said by the owner since:** closing the C runtime must not by itself end legitimate rights to memory handed out before. Nor may memory be kept without limit where no right justifies it.
