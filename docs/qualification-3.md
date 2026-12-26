# Third comparison: the reference models

2026-12-25. [Configurations and predictions](reference-models.md), published before any test ran on the two new systems. [Evidence](evidence/qualification-3/README.md). Tests, expectations and judge are those of the [first](qualification-1.md) and [second comparison](qualification-2.md), unchanged. **[Accepted](contract-decisions.md#2026-12-25-after-the-third-comparison) by the owner as a concluded step; three classes of failure are kept apart there.** No score, no ranking, no choice.

## In short

- **Current posixc.library on our older image (*next*) behaves as *upstream* did.** This says nothing about the rest of current upstream.
- **deadwood2's release (*dw2*) keeps what upstream loses, and loses what upstream keeps.** Programs are separated from each other and from libraries. In return an ordinary library cannot work on its client's file, not even for its first client, and its client does not see its errno.
- **Its experimental way to share exchanges the two again.** An adapted library with an adapted program works on the client's file and passes errno on. The same library then loses its own file and writes into the client's.
- **No form of our library passes T07 and T08 together, in any of the four systems.** That describes these configurations. It is no proof that sharing and isolation cannot be combined.
- **One new finding, not about libraries:** in dw2 all threads of a program share one errno.
- 790 runs, no crash, all controls worked. The sporadic crash of T01b came back only when that case was repeated. One prediction failed: T03b, by 32 bytes, which is a limit of the measurement (below).

## The four systems

**Default behaviour**: nothing in the library or the program is adapted.

| | Guarantee | upstream | next | R1 | dw2 |
| --- | --- | --- | --- | --- | --- |
| **T01a** | output of the next program | **fail** | **fail** | pass | pass |
| **T01b** | the same, first file closed | inconclusive | pass, by accident (below) | pass | pass |
| **T01c** | the same, a third party's file | **fail** | **fail** | pass | pass |
| **T02** | rights of a new file | **fail** | **fail** | pass | pass |
| **T03a** | no growth with each program | **fail** | **fail** | pass | pass |
| **T03b** | the first program's memory | **fail** | **fail** | **fail** | *fail by the rule, 32 bytes: not decided, see below* |
| **T04** | a foreign file at unloading | **fail** | **fail** | **fail** | pass |
| **T07** | a library's own file, *one* base: A runs | pass | pass | pass | pass |
| | A has ended, other process | pass | pass | pass | pass |
| | A has ended, same process | **fail** | **fail** | pass | pass |
| **T08** | the client's file, *one* base: first client | pass | pass | pass | **fail** |
| | other process, its file or its output | **fail** | **fail** | **fail** | **fail** |
| | later program, same process | pass | pass | **fail** | **fail** |
| | with z1 as each system has it | pass | pass | pass | **fail** |
| **T11** | errno of threads | pass | pass | pass | **fail** |
| **T12** | what a command leaves to its Shell | pass | pass | pass | pass |
| **T14** | `vfork()` and descriptors | pass | pass | pass | pass |
| **T17** | errno of a library, *one* base | pass | pass | pass | **fail** |
| **T18** | memory of somebody else | pass | pass | **fail** | pass |
| *T15* | *measured: bytes lost by each thread or program* | *0* | *0* | *528* | *0* |
| *T16* | *measured: bytes lost at `Exit()`* | *12 757* | *12 757* | *124 952* | *98 805* |

z1 is not the same kind of library everywhere: a base for each client upstream, one base in dw2.

**With an adaptation**

| Form of L | System | T07 own file | T08 client's file | T17 errno |
| --- | --- | --- | --- | --- |
| *each* | upstream, next, R1 | **fail**: isolation violated | pass | pass |
| *each* | dw2 | isolation kept in all cases. While A runs, the entry for B is lost: **fail** by continuity. After A's end: pass, continuity not judged | **fail**, except when the file is the program's output | **fail** |
| *share*, program adapted too | dw2 | **fail** in all cases: isolation violated | pass | pass |
| *half*: the same library, ordinary program | dw2 | not tested | **fail** | **fail** |

## dw2: guarantees kept, and defects

### Kept

- **Every program starts with a fresh state and takes it along.** T01, T02, T03a, T04 follow from this, with T18.
- **An ordinary library keeps its own file for as long as it is loaded**, whoever calls, also after its first client has ended.
- Legitimate behaviour outside the C library stays: Shell (T12), `vfork()` (T14).

### Defects observed

| | Seen | Mechanism, and how it is shown |
| --- | --- | --- |
| **T08, *one* and z1** | the write fails; the client's file lacks L's text. With L, if the file is the client's output, the text goes to **A's output** | the library has its own table of descriptors. `where`: another opening has another base. In its table, number 1 is the output of the process that loaded L |
| **T17** | the caller reads 0 after a failure | errno is in the base; `where`: another address in another opening |
| **T11** | 399 of 400 values wrong | one errno for each base; `where`: the same address in the program and in both threads |
| ***share*, T07** | L's entry stands in B's file | the number is looked up in the table of the present client, as upstream with *each* |

These four are therefore assigned to **crt.library**, not only to the system. For the passes, the source fits, but the rest of the system also differs; they are results of the *system*.

### A documented restriction

Its `SPECIFICATION` says that a library which works in the state of its client is "currently not supported", and that the future way needs a base for each client and "special initialization" in the program. So T08 and T17 fail **within what that line promises**.

- *Observed:* the guarantee is not met.
- *Contract:* here a restriction is written down, which upstream lacks. It could be a ground for an explicit revision of QA-043 and QA-045. None is made here.
- *Against it:* z1 there exports `gzdopen()`, whose purpose is to work on the caller's descriptor. It cannot do that for any client.

For T11 we found no such statement in that document.

## What adaptation costs

| | *each* in dw2 | *share* in dw2 |
| --- | --- | --- |
| **Library** | two options, a relative C library | own base structure, open and close hooks: 34 lines for our L, comments included |
| **Every program that uses it** | nothing | two calls around *each* opening of such a library |
| **Interface** | documented options of genmodule | private; "experimental" and "subject to change" in the message of commit `7e33c68df6` |
| **Material** | the relative stubs are **not in the published SDK**; we made them from `crt.conf` | the same |
| **Unadapted program** | - | silently gets the behaviour of *each*: T08 and T17 fail |
| **Gained** | T08 only for the program's output | T08, T17 |
| **Lost against *one*** | continuity in T07 | T07 completely, isolation too |

**The adaptation is a choice for the whole library.** L, which needs both, cannot state it for each file. That is where upstream stands too, reached from the other side.

## Predictions and what happened

- **next:** every verdict is that of *upstream*, except T01b: five correct runs here, two crashes in five there. Repeated 20 times on each system, not added to the results: **1 crash upstream, 2 with next**. So both have the sporadic crash, and the *pass* is accident. T01a and T01c show the same fault every time.
- **dw2:** all verdicts as predicted, also the unusual ones (T08 c with *each* passes; c with *one* writes into A's output), **except T03b**.
- That much agreement is weak confirmation: predictions and tests come from the same reading of the source.

**T03b in dw2, class: test.** The rule says *fail*, 5 of 5: 32 bytes stay beside what the library needs, with a margin of 16. It is recorded as such, and the rule is not changed.

- After the unloading nothing is missing, and later programs add nothing.
- Seven [variants](evidence/qualification-3/dw2-diagnostics.log.gz) differ by the same 16 bytes when a *harmless* argument is added; variants with a leak of 1 or 2 MiB keep no more than those without.
- So the measurement does not resolve such amounts. **Whether 32 bytes of a program stay is not decided.** The program's megabyte does not stay, unlike upstream (1088 KiB).

## Against earlier statements

- The [second comparison](qualification-2.md#2-deadwood2s-line-the-comparison-that-matters) said that T14 needs the newer revision. *Wrong, too cautious:* the later change concerns `exec()`, and T14 has a `vfork()` without it. Tests of `exec()` (T09) would need it.
- **Release and revision read before:** in the C library only the copying of descriptors at `exec()` differs. By reading, all results here hold for `90b917a214` too. It was not run.
- The idea that a library with a base for each client is the general form for sharing holds upstream only. **What a form of library means depends on the C library below it.**

## Limits

- *next* is one new library on an older image. Changes in `collect-aros` and in configure are not in it.
- dw2 is a whole other system, compiled with other flags. Its programs are ours, built with our gcc; the first attempts misbehaved until the flags of that line were used. S0 and all controls work.
- *share* follows the pattern of `bz2.library`; neither it nor Regina was tested itself.
- One CPU, hosted x86_64. Not covered: T05, T06, T09, T10, T13; a program that allows sharing for one library and not for another; the order in which client and library close a shared state.
- One guest of the dw2 campaign, and one of the repetitions of T01b, was not started by the host and was started again.

## What this adds for the later discussion

*Interpretation, no proposal.*

1. **The three ways to find state fail at one place.** *Upstream*: state follows the process that loaded; *R1*: the run; *dw2*: the opening. In each, one library works for its own file *or* for its client's, because a descriptor number does not say to whom it belongs.
2. **Being separated by default and being able to share by consent are both present in dw2, but not at the same time in one library.** Whether consent can be given for a *resource* instead of a whole state is not answered by any system tested.
3. **T11 is independent of all this.** Whatever is chosen for libraries, errno of threads needs its own answer.

## For the owner

1. Is this comparison accepted as a step?
2. T08 and T17 in dw2 fail within a restriction written down by that line. Do both stay *fail*, as T07 did? **I recommend yes**, with the restriction on record.
3. Is the next group T10 (a caller's state after a nested program) and T09 (`exec()`)? T09 needs a build of the newer revision for dw2.

Suspended as before: solutions, the roadmap, upstream.
