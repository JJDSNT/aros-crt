# Proposal for stage 4

2026-12-26. Third of three texts, after the [results](prototype-m2-results.md) and the [evaluation of maturity](prototype-m2-maturity.md). **4A and 4B authorized by the owner on 2026-12-26, with [decisions D1 to D8](contract-decisions.md#passage-to-stage-4-owner-2026-12-26), which go before the recommendations below. 4C is not authorized. Nothing goes upstream.**

## In short

1. **4A, ground:** decisions of the owner; repair of the slots; a new common base, one change at a time.
2. **4B, structure:** five questions answered by small tests with predictions, *before* definitive code. **A gate:** the owner confirms the direction or takes it back.
3. **4C, definitive implementation**, in parts, each qualified.
4. **4D, the whole**, with real libraries, and every finding gone through.

4B is no new comparison of lines. It is the part of the design that cannot be done honestly on paper. It has a fixed list; what else turns up is entered in the findings.

## Decisions for the owner

| | Decision | Our recommendation | Needed before |
| --- | --- | --- | --- |
| **D1** | direction | **M**, on condition of 4B | 4B |
| **D2** | several processors: nothing was observed | accept by name; design for them from the start; qualify on a mature native platform | D1 |
| **D3** | G2, G3, G4 | G2: a case in 4B. G3: check *h1* into the suite, then close. G4: the known faults once in M, then close ([why](prototype-m2-maturity.md#conditions-of-stage-3-that-are-not-met); corrected 2026-12-26) | D1 |
| **D4** | is *h2* owed? | yes, where the interface hands blocks to clients | 4B |
| **D5** | numbers and `select()`: S3, S4, or not offered | one divided space with a larger set; *who gives out the numbers goes with K1* (posixc alone or `fd.library`) | 4B |
| **D6** | a task that outlives its command, and threads at the end of `main()` (QA-014, T05, F29) | the contract first; no code | 4B |
| **D7** | what clients forget in a library that stays | state it as a limit, visible by a measurement; *not* silently accepted | 4C |
| **D8** | libraries with a base for each client: linked again, or done by `lddemon` | linked again; the other way looked at in 4B on paper only | 4C |

## 4A: ground

**Repairs, each by itself**, by the criteria used for `close()`: cause shown; Red first; controls; predictions; no regression; its own patch and name.

| | Repair | Why now | Done when |
| --- | --- | --- | --- |
| **A-1** | **slots**: a number that is handed out reads empty everywhere (F25) | **prerequisite**, rule set in advance | T22 *c* and own cases P1, P3 pass; it is *argued* for every task and for values put aside in a nested run; a slot that cannot be set is reported; the race is closed, not only unseen |
| **A-2** | **keys** of `libpthread` (F23, F24) | independent, but it hides A-1 in T22 | T22 *a, b* and T21 *k, r* pass; the rework patches are examined anew, not taken over |

**New base.** Upstream has moved on since `5e0716c030`. In this order, each step with the whole suite and B1, compared with the step before:

`upstream alone` → `+ close()` → `+ slots` → `+ keys` → `+ #2904`, *if it is still open then; if merged, it is in the first step* → **the whole, under a new name**

> **Put off, 2026-12-26, after the owner asked whether it is needed.** Of the 24 commits up to `229291c002` two touch what we use: `posixc/__fdesc.c`, *which our base already contains*, and `collect-aros` (section groups in the final link). `exec`, `task.resource`, `dos`, `lddemon`, genmodule and the rest of the C library are the same ([compared by file](upstream-audit.md#commits-5e0716c030-to-229291c002-2026-12-26)). So the repairs and 4B stay on `5e07+close1`, where all stored results can be compared, and **a refresh is no condition for 4C**. It is weighed at the deliberation after 4B, by these questions: has upstream changed `posixc`, `stdc`, `stdcio`, `task.resource`, `exec`, `dos`, `lddemon` or genmodule? Was a pull request merged that we would otherwise repair or carry ourselves (#2904, #2940)? Would the definitive code be written against something that no longer exists? If none, the base stays. If it is done, then once and in the order above. *Before anything is proposed upstream, a check against the upstream of that day is needed in any case* (owner, 2026-12-26).

- Upstream alone is run first, so that no change of upstream is taken for ours.
- `close()` is qualified again: its surroundings may have changed (K6).
- **If a symptom disappears, its cause is asked for** before it is called repaired. That holds for P1 to P6 and the late `Flush()` (F50) too.

## 4B: structure

On a prototype, thrown away afterwards. Predictions first, a wrong case for each.

| | Question | Test | **Goes on if** |
| --- | --- | --- | --- |
| **S2** | who holds a block | *h2* in both forms, clients in one Shell and in two processes; a client that lives long; T30 *u, e* | whole while a client is there, all back afterwards |
| **S3** | numbers | a library waits with `select()`, *new and old binary*; `dup()` across; table full | works for new code. For old code **a clean refusal, never a write outside the set**, or D5 accepts the limit by name |
| **S4** | end of a library | the n-th allocation fails, for each n; unloading while another task is stopped inside `malloc()`; address used again (G4 of the foundation) | a clean failure; nobody waits under `Forbid()`; no state of an ended run |
| **S5** | nobody's program | a library's thread works on after its client; two libraries that use each other; constructors of a library; C functions before `main()`; end by a break (G2) | all by one rule that can be said in a sentence |
| **A5** | place of the bracket | m68k in an emulator: load, open, unload | same meaning as on x86_64 |

**S1 is A-1.** S5 comes first: least known, closest to real software.

**Gate.** M falls, or is changed and evaluated again, if a condition in the [table of maturity](prototype-m2-maturity.md#what-can-still-compromise-the-architecture) holds. A failure is sorted into line, implementation or expectation first.

## 4C: definitive implementation

Order: identity and end of a run → memory → files and numbers → libraries with one base → with a base for each client → threads. Each part: contract written, Red, code, its tests, then the [rule for repeating runs](suite-versions.md#what-has-to-run-again-since-2026-12-26). **C++** has a front of its own, which begins when loading of libraries is stable; what S5 finds out about constructors is its input.

### The parts of the prototype

| Part | Proposed | Reason |
| --- | --- | --- |
| a block knows its pool (R 0001) | keep the idea, rewrite | small, no cost seen; the marked pointer needs a definition for every target |
| `dos` tells start and end (R 0002) | keep the idea, rewrite | nothing else sees every end. Named semaphore and at most four hooks: drop. Must be private (K2) |
| end of threads (R 0003, 0006) | rewrite after D6 | corrected twice |
| files and memory at the end (R 0004, 0005) | keep the behaviour, rewrite | T25, T16 |
| `lddemon` brackets the loading (M 0001) | keep the idea | no new linking for libraries with one base. Place on m68k open |
| high numbers (M 0002) | **drop the range**, keep one space | `select()` |
| library with a base for each client (M 0003) | rewrite | runs in `bz2`; depends on A-1 |
| thread through a library (M 0004) | rewrite with S5 | made for one case |
| who holds memory (M 0005, 0006) | **rewrite the rule** | *h2*, addresses, waiting, time |

## 4D: accepted when

1. All mandatory scenarios that apply are **shown**, or accepted by the owner by name. *Declaring a limit is not accepting it.*
2. No regression against the new base in suite and B1; no failure of unknown origin.
3. **For each model of use one real library in state 3**: the behaviour that depends on the mechanism was looked at in it. Models: acts for its client; state of its own; own threads; C++ (with its front); needs none.
4. Exceptional conditions A2, A6 and A7 run, not only read.
5. Costs measured and accepted: `malloc()` in a library, memory for a loaded library, start of a program with several libraries.
6. Each finding F, C and K has an outcome, *resolved* only with a test that failed before.
7. Designed for several processors, byte orders and word sizes. **Qualified** for x86_64 with one processor only; the rest is stage 5.
8. **[Compatibility of behaviour](behavioural-compatibility.md):** for each change the list of what differs and what is not known; everything unknown decided by the owner. *(Added 2026-12-27.)*

## The findings again

Expected, not shown; judged at the end by runs.

| | Findings |
| --- | --- |
| **Prerequisite** | F25; F27 (for m68k, with the base) |
| **Settle the contract first** | F28, F29 (D6); F05 with K1 (D5) |
| **Makes the work easier, or the base clearer** | F23, F24, F32; F01 to F04 (repair exists) |
| **Expected to be answered by M; do not repair before** | F07 to F09, F12, F14 to F18, F20 to F22, F26, F30, F31, F33, **F50**, F51. *F19 only in part* |
| **During 4C, where the code is touched** | F06, F10, F11, F13 |
| **Independent, any time** | F34, F35, F40, F41, F45, F47 to F49 |
| **C++ front** | F37, F38, F39 (order: from S5), F46 |
| **Needs investigation, not on the path** | F36, F42, F43, F44 |

Before an independent repair, look at who is working on it (K5).

## What can go wrong

- *4B grows.* It has five entries and ends with the gate.
- *S5 finds no single rule.* Then the direction is open again; that is what it is for.
- *Upstream changes the same places* (#2904, exec's locks, K4). The base is fixed for the whole of stage 4; a refresh is a decision.
