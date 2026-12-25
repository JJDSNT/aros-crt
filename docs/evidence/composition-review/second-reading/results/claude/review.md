# Second reading

Read: the revised text, its changes, and the source for the statements under *Present behaviour* and for the additions. Nothing was run, nothing judged or ranked. 19 findings (G1 ...): 5 block judgements, 12 limit them, 2 are minor.

**In short:** the revision settles most of the first report. Named gaps remain at `vfork()` in AC2, detaching in AC4, threads with bases of their own in AC5, a library's worker in AC6, and QA-036 in all.

## 1. My earlier findings (F1 to F46, those that block or limit)

| State | Findings |
| --- | --- |
| **answered by definition** | F1 (lookup removed), F2, F6 for the new program, F7, F9 for the ordinary end, F10 and F11 (policies; AC6 postponed), F13, F14 for AC1, AC3, AC4 and AC6, F16 (rest: G6), F18 (list and header), F20 for AC1, F23 to F26, F28, F29, F30, F33, F35, F36, F37, F39, F42, F44, F45, F46 |
| **by an explicit limit** | F12, F17 (changed function in the module), F22, F34 (AC1, AC4, AC6), F43 |
| **partly** | F3 (AC2, AC6 answered; AC1, AC5: G7). F5 (not AC2: G1; streams: G2). F8 (start values yes; the landing place of a library's `exit()` no). F15 (AC1 only: G15). F19 (AC1 only: by address). F27 (AC3 yes, AC5: G10). F31 (G12). F32 (G15). F38 (G10). F40 (G11) |
| **still open** | F4 for sockets: they are "reached through their own subsystem", but whether a program's end closes them is not said. F20 for AC3 to AC6: only AC1 says that the cleanup code must stay loaded |
| **withdrawn with its object** | F21 (order of locks is now a means) |

The rests of F4, F8, F19 and F20 decide none of the listed guarantees for ordinary courses of events.

## 2. The items marked A

| Item | Result |
| --- | --- |
| **Header in five compositions, each with a reason** (S1) | Sound. The reasons are real and differ: handing over (AC1, AC4), results freed by the program (AC3), a separation made by the composition itself (AC5), phases (AC6). The list that goes with it answers how a single block leaves its account; for AC5 and AC6 none is needed |
| **AC2: door for everything** (S1) | Follows from the idea, and makes AC2 more distinct. Its price is stated openly |
| **Streams 0 to 2 on `NIL:`** (S2) | No contradiction, no dependence on a client. A choice, not a consequence of the idea: a library that speaks "as itself" is silent. It is an open default, and equal for all that use it |
| **Generated start code sets the library's party** (S2) | Sound; the need to link again is stated |
| **Table for `vfork()` and `exec()`** (S3) | The assignment fits QA-019 to 022. But it brings one mechanism for all, which AC2 cannot use as described (G1), leaves streams open (G2), and its event "at `exec()`" is missing from the rows (G3) |
| **Policies at the end** (S4) | They follow from the ideas and are really different; I see no diversity made up. AC3 taking AC1's for the run is honest. AC1's contains two faults: `flock()` locks against the contract (G4), and unwritten output without a writer (G5). AC2 rests on a duty of the closer, which is its idea. AC6's postponement is well founded (G16) |
| **AC6: client's table first** (S7) | A consistent rule, but the library's own number can meet the client's file (G8) |
| **AC6: a new task gets the party of the moment** (S7) | Contradicts "a library's own tasks: the library" (G9) |
| **AC2: one errno for each thread** (S10.5) | Sound. Address and value are both treated; the case after `Exit()` is a stated limit. It is an exception to "the task plays no part", which row 5 no longer says |

## 3. Section 2

**Still shared as if necessary?** Hardly. The table separates property from means convincingly. Two remains: "the C library sets the child's party on that task" is a mechanism (G1), and the start content for "a program, in every composition" does not except `exec()` (G3). The hook for ended tasks and the changed function for streams 0 to 2 are used by several, but each time in the composition's own rows.

**Present behaviour, checked in `src/model-A`:**

| Statement | Result |
| --- | --- |
| numbers; register opens no way; sockets; `EBADF` | true (`__fdesc.c`, `read.c`, `close.c`). More exactly: the register holds numbers above 2, and a copy by `vfork()` or `dup2()` shares a number that is already taken |
| count of descriptors, lock for operations, closing waits, `flock()` until the last descriptor | true (`close.c`, `__fdesc.h`, `flock.c`) |
| pthreads: cancel, then wait without limit; nobody after `Exit()` | true (`pthread.c`). The cancellation is a request that a blocked thread may not notice |
| `Exit()` jumps to the starter | true for the generic code (`exit.c`, `runcommand.c`, `createnewproc.c`); m68k not read |
| standard streams from a field of the module's base | true for both forms (`__posixc_stdstreams.c`, `__stdcio_stdstreams.c`) |
| unloading where task switching is forbidden | true (`lddemon.c`) |

AC5's paragraph "what exists, and what is a change" is now correct.

## 4. Can the course of events be described without adding anything?

"Yes" says nothing about the result.

| QA | |
| --- | --- |
| 002, 003 | yes, all |
| 004 | yes for a program that ends as a whole. Where parts go on: AC1, AC3, AC6 (G13), AC4 (G14) |
| 005 | yes. With a descriptor inherited by a child: not AC1, AC3, AC4 (G4) |
| 006 | yes. Missing: the writer when another task uses the stream, AC1, AC3, AC4 (G5); in AC5 the order of closing `stdc` and `posixc` (G11) |
| 008 | yes; in AC6 not if other tasks are inside a call (G16) |
| 010 | yes, all |
| 012 | yes; AC6 as for 008; parts that go on with 0 to 2: G13 |
| 019 | yes, except AC2: how the new door receives what is inherited (G1). The general start content must give way to the special table (G3) |
| 020 | the new program: yes, except AC2 (G1). The end of the old one's memory and unwritten data: missing in all (G3) |
| 021 | numbers: yes, except AC2 (G1). Streams used by the child: missing (G2) |
| 022 | yes, except AC2 (G1) |
| 026 | yes, all |
| 027, 028 | yes, except AC5 in the form with a base for each task (G10); QA-028 there also G11 |
| 036 | the events can be described, and are the same for all; *what* is judged is not clear (G17). Plain processes: AC6 postponed (G16) |
| 043 | yes in ordinary calls. Not stated as a limit: AC1 inside "for myself", AC5 with a private base (G7); collision in AC6 (G8). AC2: yes, with its limit for libraries with one base |
| 045 | yes in ordinary calls. AC1 inside "for myself", AC6 in "keeps": the cell is not named (G6) |
| 061 | yes, all |
| 069 | yes for AC1, AC2, AC3, AC5, AC6. **AC4: no** (G12) |
| 081 | yes; AC6 with the collision (G8); AC2 under `vfork()` (G1) |
| 082 | yes; in AC2 the end is a stated duty of the closer; AC6 at the end postponed (G16) |

So 14 of the 22 can be judged for every composition in their ordinary course: 002 to 006, 008, 010, 012, 026, 043, 045, 061, 081 and 082. The others lack an answer for one composition (019, 021, 022, 027, 028, 069) or for all (020 in part, 036).

## 5. Does the owner have to decide something first?

**One point concerns all compositions:** *QA-036 (G17).* The end of pthreads is present behaviour that no composition changes, and it has no limit of time. Is a composition judged together with this behaviour (then all six get the same result, which says nothing about their differences), or is the guarantee set aside as belonging to the thread library? Affected: QA-036 for all six, nothing else.

**No decision of principle, but an answer by the author,** which the owner may want to see because it touches the substance:

- how one task becomes the child in AC2 (G1): QA-019 to 022 and `vfork()` under QA-081, AC2 only;
- how the starter learns in AC4 that the main code runs elsewhere (G12): QA-069, AC4 only.

The other findings can be answered by a sentence, or by a limit. If they stay as they are, they stop only the judgements named with them. AC6's postponed policy is legitimate and needs no decision now. G18 (old openings in AC2) and G19 (wording) are minor.

## What I did not examine

- No new general review: unchanged parts were read only where a change reaches them.
- *Proposed* and *unresolved* scenarios, except where a finding names them; sections 4 to 6 only for consistency.
- m68k code, Shell, drivers, model B: not in the folder.
- The exact order in which a linker places the libraries of a program (G11): only that the source does not secure it.

## Independence

I am the reader of the first report, so this is no fresh eye. My environment showed me, unasked, the project's working agreement, a git status with commit titles, and owner messages in Portuguese; a further one concerns how compositions are to be judged later and authorises a first phase. I used none of it as a source. No other repository, notes, network or helper agents were used. `results/` is unchanged.
