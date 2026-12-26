# Third test set: a nested program, and exec()

2026-12-25. Authorized by the owner after the [third comparison](qualification-3.md). **Expectations, grounds, controls and predictions are fixed here before any of this code is written or run.** General rules: [first test set](first-test-set.md); meaning of a pass: [decisions](contract-decisions.md#2026-12-25-after-the-third-comparison). 5 runs for each case, 60 s.

## Systems

| Name | What it is |
| --- | --- |
| **upstream** | new common base: older image, dos, stdc, stdcio of `5e0716c030`, posixc of `a6367f8b2c` (*next* in the third comparison) |
| **r1** | the same with the experimental restoration in dos.library. **New configuration.** One run of every earlier test on it is a check of consistency only |
| **dw2** | release ABIv11_2026.09, unchanged |
| **dw2n** | dw2 with only `crt.library` of `90b917a214`, **if it can be built with little effort**; a mixed system, for T09 alone. Programs are linked again if its startup code requires it. Otherwise the gap is recorded |

## T10. A caller finds its own state after a nested program (QA-010)

**Situation.** A sets its state, runs B in its own process with `RunCommand()`, as a Shell does, and goes on. B sets every part differently, opens and closes a library that stays in memory (`freetype2.library`), and ends.

| Property | Expected in A afterwards | Ground |
| --- | --- | --- |
| **mask** | its own umask | POSIX: a mask belongs to a process image; B is another program (E1) |
| **locale** | its own; *not judged where the system has only one* | C 7.11: startup of a program sets *its* locale |
| **errno** | the value that A put there | the state of B is not A's (E1). `RunCommand()` is no C function and does not report by errno |
| **signal** | its own handler | C: `signal()` acts for the program |
| **file** | descriptor and stream, opened before, go on: *before, after*, in order | POSIX: a descriptor stays open until its owner closes it |
| **exit** | its function runs once, at its own end; B's once, at B's end | C: `atexit()`: "at normal program termination" |
| **library** (case b) | L, with a base for each client, opened by A only now, writes to A's file | QA-043: first or later client |

**Cases.** *a:* all but the last. *b:* the last alone.
**Must pass:** A runs nothing; for *b*, L without a program before it. **Wrong case:** B's acts as a function of A; for *b*, L writes to its log.

**Predictions**

| | upstream | r1 | dw2 |
| --- | --- | --- | --- |
| **a** | pass | pass | pass |
| **b** | **fail**: the slot names B's base when A opens L, so L gets a new, empty table | pass | **inconclusive**: L with a base for each client never reaches A's file there, also without B |

*Not blind:* R0 and R1 saw that the caller's slot names another base, or its own. That this is visible in *b* is new, and read from the generated `OpenLib`.

## T09. What exec() hands on, and what not (QA-019, QA-020)

**Situation.** A program sets its state and calls `execv()`, which succeeds. The new program reports.

*a:* after `vfork()`; everything is set before `vfork()`, for a child may do almost nothing else (POSIX). *b:* without it.

### Judged

| Property | Expected | Ground: POSIX.1-2024, `exec`, unless named |
| --- | --- | --- |
| **mask** | the new program finds the umask | list of inherited attributes: "File mode creation mask" |
| **directory** | and the directory | "Current working directory" |
| **variable** | and a variable set by `setenv()` | `environ` is taken for the new image by `execv()` |
| **open** | an open descriptor works, at the same position; what both write is in order | "shall remain open"; "all attributes of the open file description shall remain unchanged" |
| **closed** | a marked descriptor is closed: `EBADF` | "except for those whose close-on-exec flag FD_CLOEXEC is set" |
| **ignored** | an ignored signal stays ignored | "signals set to be ignored ... shall be set to be ignored by the new process image" |
| **caught** | a caught signal has its default again | "Signals set to be caught ... shall be set to the default action" |
| **exit functions** | the old program's do not run in the new image | "any functions previously registered by the atexit() ... are no longer registered" |
| **flushed data** | written out before `exec()`: once, before the new program's text | 2.5.1: after `fflush()` "no data shall be lost or duplicated when writing, and all data shall be written in order" |
| **result** | the caller reads the new program's 7 | *a:* `waitpid()`. *b:* the program continues as the new image, so its result is the result |
| **parent** (only a) | mask, directory, marked descriptor still its own; its exit function runs once, at *its* end | the child is another process |

### Reported, no verdict

- **Data that was not written out.** 2.5.1 obliges the program to `fflush()` first; otherwise "the state of the open file description becomes undefined". Present systems lose such data, but that is their way, and no guarantee.
- **An `exec()` that cannot start the new program:** open, not run.
- **Memory of the old image** until the end of the process: E3 is open, not run.

### Pipes: the resource ends with its last holder

POSIX `read()`: end of data when no process has the pipe open for writing. Seen from outside, by the reader.

| Case | Situation | Expected |
| --- | --- | --- |
| **c** | the writing end is marked and not named to the new program, which runs until the reader says that it saw the end | the end comes while the new program runs |
| **d** | the new program has the pipe as output, uses `freetype2.library`, writes a line and ends | line, then the end, before the library is unloaded |

*d* is a **real case**: deadwood2's `90b917a214` describes a compiler that hangs because a library opened by the new program also kept the pipe. A watchdog unloads the library after 15 s, so that a fault ends as a late end of data, not as a hang.

**Wrong cases:** *a, b:* `exec()` with other values, without the mark, exit function called, text written twice: every property has to be reported. *c:* without the mark. *d:* a third process holds the pipe past the watchdog. **Must pass:** the program makes the report itself, without `exec()`, after closing and resetting by hand; *c, d:* the parent closes the writing end, no child.

### Predictions, from the source

| Property | upstream, r1 | dw2 |
| --- | --- | --- |
| mask | pass | **fail**: the passage that hands it on is disabled in `umask.c` |
| directory, variable, open, caught, exit functions, flushed, result | pass | pass |
| **closed** | a pass, **b fail**: only the way after `vfork()` closes them | the same |
| **ignored** | **fail**: handlers are in the new state, nothing is handed on | **fail** |
| parent | pass | pass |
| c | pass | pass |
| **d** | **fail**: the state that stays with the library holds the pipe (R0) | **fail**: the library's own state took a copy of the descriptors |
| *dw2n* | | as dw2, **d passes** |

R1 changes nothing here in my reading; it does not take the base back from the library. Less sure: *b* in all systems, for no test of `exec()` without `vfork()` has been run by us.

## Changes to the controls before the first run of a subject

One run of the controls alone, on all three systems, came first. No subject had been run. Expectations and predictions are unchanged.

- **Wrong case of *caught*:** it relied on `exec()` handing on an ignored signal. The new program now sets the wrong state itself.
- **Must pass of *a*:** it contained a `vfork()`, which belongs to what is tested. Removed. *This control had shown, on dw2, that the exit function of a parent did not run after `vfork()`*; so the property **parent** is no blind prediction there.
- ***exit functions*** counts only calls before the end of the parent; whether the parent's own runs belongs to **parent**.
- **T10 b:** the nested program no longer sets a umask, only to shorten the command. The judged property is the library.

## Case e of T09, added after the first runs of d

**Origin: experimental.** In dw2, *d* came out right, against the prediction. By its source, the library's copy of the descriptors is made only while the new program *starts*; in *d* the library is opened later, from `main()`. In the real case of `90b917a214` the program is linked with the library, which is opened before `main()`. This is the ordinary way to use a library.

- ***e*:** as *d*, but the library is opened at the start of the new program. Situation, expectation, ground and controls are those of *d*.
- **Predicted:** upstream and r1 **fail** (as *d* already did in the first runs); dw2 **fails**; dw2n **passes**.
- **dw2n exists:** `crt.library` 5.4 of `90b917a214`, built from its tree and linked with the static libraries of the published SDK, because our gcc does not keep the register that this line reserves. The rest is dw2. Programs are the same: only the library differs.
