# Triage: jonx's pull requests of 2026-12-26

Asked for by the owner. **Read only**: descriptions and diffs, compared with our source at `5e0716c030`. Nothing was built, run, taken over or commented on. All are open and were unreviewed when read. Three are close to us; seven others and an older, withdrawn series were looked through.

**Nothing here changes our plan or an expectation.** One thing deserves the owner's attention later: [the withdrawn lease design](#1797-and-1799-withdrawn-in-october).

| PR | Subject | Weight for us | When |
| --- | --- | --- | --- |
| [#2929](https://github.com/aros-development-team/AROS/pull/2929) | `pthread_create()` reads the thread's record after giving it free | **defect we had not recorded** | before new pthread work; during the experiments |
| [#2922](https://github.com/aros-development-team/AROS/pull/2922) | `futimens()`, `utimensat()`, date kept at `close()` | touches our `close()` candidate; one need of C++ programs | **followed now**, only for the candidate |
| [#2924](https://github.com/aros-development-team/AROS/pull/2924) | `strerror()` without a network library | neighbouring | before acceptance |
| [#2928](https://github.com/aros-development-team/AROS/pull/2928) | `isatty()` false for a pipe | one more function of the kind F05 | before acceptance |
| [#2925](https://github.com/aros-development-team/AROS/pull/2925), [#2921](https://github.com/aros-development-team/AROS/pull/2921) | `strsignal()`; `EIO` in stdc | interface grows, nothing moves | with the next base |
| #2923, #2920, #2926, #2927 | negative number in `strerror()`; build; DNS; DHCP | none for our questions | - |

## #2929: record of a thread

- **Responsibility:** life of a thread's record; [QA-037](qualification/catalogue.md), QA-081 in kind.
- **Known?** No. **The source confirms it:** `pthread_create()` releases `thread_sem` and *then* reads `inf->task`. A detached thread may have cleared the record. The function's own BUGS section said so, and we overlooked it. Result: `EAGAIN` for a thread that has run. In the failure path it writes into a record that may belong to somebody else by then. *Now F45.*
- **Our premises:** confirms one. It is the pattern of F01, F03 and F18: *a reference is used after the right to it was given up.* It does not touch the question whose state it is.
- **Tests:** one host test. It replaces exec by small functions, lets the other task act exactly when the semaphore is released, and puts the fault back to see the test fail. **The technique is worth taking up** for our candidates, where a race cannot be provoked in a guest. It is no test for our suite, because it knows the mechanism. *Limit named by the author:* the race was not reproduced on a running system. T21 cannot see it: its threads are joined, not detached.
- **Our patches:** no conflict. `pthread_create.c` is changed only by our superseded patch 0001. It applies to our tree (dry run).
- **Left over:** `*thread` is still written after the thread may have started, as the author says.

## #2922: dates of files, and C++

- **Responsibility:** end of a descriptor (T25 *l* in kind), interface (QA-089), needs of existing software.
- **Known?** The missing functions were not. That a date is set again at `close()` exists in our base already, for `utimes()`.
- **Interaction with our `close()` candidate, by reading:**
  - *No conflict in the text:* it does not touch `close.c`, and applies on top of the candidate (dry run). The two have to be *built and tested* together before either is relied upon.
  - **It widens F06.** `__utimens_defer()` goes through the whole table and writes into open file descriptions, with neither the table's lock nor a reference. So far one function did that, then three. A thread that closes a file meanwhile can free what is being written to. `futimens()` also uses its descriptor after the look-up without holding it (F05).
  - **Our candidate does not repair this, but has the tools:** `__retainfd()` and `__fcb_drop()` hold a description for the time of an operation. *This is a remark for our own work, not for the pull request.*
- **Our premises:** complements. What a program sets on an open file takes effect only when it is *closed*. If a library holds the program's base, that is late, like lock and directory (added to F31).
- **Tests:** `utimensat.c` runs in a guest and looks at behaviour only. It belongs into baseline B1 once it is merged. It has no thread that closes meanwhile.
- **C++:** libc++'s `std::filesystem` needs `utimensat()`, or a *program* does not link. This is another need than [ISSUE-0005](../AI_context/issues/ISSUE-0005.md): there it is the life of C++ in resident *libraries*, here a C function that the standard library of C++ expects. *Now F46, recorded in the C++ front.* We do not know what else libc++ or libstdc++ lack.

## #2924: an error text before the network is there

- **Responsibility:** early code and missing bases, near QA-078; real programs (git).
- **Known?** No. *Now F47.* It is a missing check for a base, no question of ownership.
- **Our premises:** a small confirmation that a function of a link library may depend on a base that is not open yet, without the caller knowing.
- **Tests:** host test, not for us. **Our patches:** none. **When:** with real software in stage 5.

## #2928: `isatty()` and pipes

By reading, the new version keeps its descriptor over a further DOS call without holding it: F05, in one more place. For programs it is an improvement (git's pager). Our T05 and T09 use pipes, but do not ask `isatty()`. *Now F48.*

## #1797 and #1799, withdrawn in October

Not recent, but closest to our descriptor work. [#1797](https://github.com/aros-development-team/AROS/pull/1797) gives `fd.library` **leases**: an operation holds a descriptor for as long as it runs; `close()` frees the number at once, and the object goes with the last lease.

- That is a **general answer to F01, F03 and F05**, where our candidate covers the first two and `vfork()`.
- **#1797 itself has no review on GitHub**, neither comment nor inline remark by anybody else. The series was withdrawn after a [review by Kalamatee](https://github.com/aros-development-team/AROS/pull/1799) of #1799. The lease design itself was *not rejected* there: it was to wait for #1797's own review. Objections were to its size, to opening `fd.library` for each operation, to a changed `rename()`, and to host tests.
- **`pthread_sigmask()`** (F34, QA-100): the author announced it as a small pull request of its own. The review calls forwarding to `sigprocmask()` correct. *If it comes, a repair of ours would be double work.* It would have to be tested with two threads, in both forms of linking.
- *From the review, for our own later proposals:* small independent changes that build on master; reserved vectors filled, not appended; no new dependence of libpthread without saying so.

**For the owner, not urgent, no decision needed in this round:** when the use of a descriptor during `close()` (F05) is taken up, there are two ways: extend our candidate inside posixc, or leases in `fd.library`. They compete. I recommend to leave the candidate as it is, and to compare them when the lines have shown who holds a descriptor.

## What the closed ones were told

All eight were read, comments and inline remarks. No formal GitHub review exists; the answers are comments, all by Kalamatee.

| PR | Outcome | Useful for us |
| --- | --- | --- |
| #1795 | to be divided; became #1797 to #1800 | - |
| **#1797** leases | **no answer of its own**, withdrawn with the series | the idea is unjudged, neither accepted nor refused |
| #1798 sockets | review (mostly of the Rust part); use of a socket by another thread "worth discussing" on its own | each change to a core component needs a review of its own |
| #1799 C library | detailed review, not in this form | see above |
| #1800 Rust | withdrawn with the series | - |
| #2107 Vulkan | superseded by other work; diagnosis called right | - |
| **#2244** `ReplaceObject()` | refused: no new public `dos.library` function or packet, numbers follow AmigaOS and MorphOS. The C library is the place | **`rename()` deletes the target first and loses it if the renaming then fails** (F49). *And:* a proposal of ours that needs a new public function in dos.library would meet the same objection |
| **#2356** SMP scheduler | refused: exec returns to a design without a lock for each task; the fault had to be shown on a running system | for our SMP stage: the ground is changing. A modelled test alone was not accepted as evidence |

**One consequence for the [proposals](proposals.md):** lines R and M need `RunCommand()` and process creation to tell the C library of a start and an end. That has to be done with private means or existing mechanisms, not with a new public function of dos.library.
