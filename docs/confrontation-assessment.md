# Integrated assessment of the conceptual exploration

Date: 2026-12-25. Closes the conceptual stage: [first phase](confrontation-results.md), [supplement](confrontation-supplement.md), [second phase](confrontation-second-phase.md). For the project owner's deliberation. **It chooses no architecture and no variant, and changes neither contract, catalogue nor roadmap.** Everything rests on definitions and source; nothing was executed. Suggestions are marked as such.

> **Afterwards:** the owner [adopted E1, E2 and E7 with precisions](contract-decisions.md) that correct the suggestions in section 4, accepted the three lines and the ten criteria, and authorized the [design of the first tests](first-test-set.md). The text below stays as it was.

## In short

- The six compositions differ in **one main choice**: does state follow the *program that runs*, the *module that creates it*, or *both*? Everything else follows largely from it.
- **None is sufficient as defined.** Each needs at least one extension or a decision on scope. None drops out by the criterion fixed beforehand.
- **For memory there is a way out:** a block can carry its account, so *using* and *keeping* can be separated. **For descriptors there is none in any composition:** a number carries nothing. This is the hardest open problem.
- Much can now be decided by reasoning. What reasoning cannot give is cost, frequency, and whether the paths found in the source really occur.

## 1. Architectural differences that were found

| Difference | Who | What follows |
| --- | --- | --- |
| **State follows the program that runs** | AC1′, AC4′, AC6′: one family | results come back in time; silent caches of libraries are lost |
| **Memory follows module and program together** | AC3′ | results *and* caches stay; what is forgotten grows until unloading |
| **Memory follows the opening, files the program** | AC5′ | caches stay as long as the opening; two rules in one library |
| **Everything follows the opening** | AC2′ | libraries isolated best; exchange with clients only by an explicit word |

Inside the first family the difference is **how a deviation becomes known**: a statement (AC1′), observation of code and processes (AC4′), a mark on a function (AC6′). It matters for parts that go on, and hardly elsewhere.

**Not real differences:** separation of successive and nested programs, `vfork()`, `exec()`, detaching, errno, exit functions before unloading. All six give these on paper, partly by additions made to order. *Reservation:* for descriptors at `exec()` only the text was corrected (N1b); nobody has judged the corrected text at that point, and a failed start is open.

## 2. Guarantees and commitments of each variant

| | Obtains | Gives up | Needs from the architecture |
| --- | --- | --- | --- |
| **CV1** timely, as client, by statement | bounded memory in a system that runs long; messages reach the user | silent caches, so each library with one must say so; silent drivers | a way to say "mine" and "I stay"; the second is missing for drivers without a process in AC1′, AC3′, AC6′ |
| **CV2** retained, as client | existing caches work without a change | the bound on memory: forgotten results grow with each client | to know the *module* that creates; `posixc` has no such information today |
| **CV3** as CV1, but parts that go on are seen | drivers and processes that go on work unchanged | the bound for each program with a permanent part | a relation between code, processes and run; what counts as seen is open |
| **CV4** retained, as itself | what a library does depends on nobody else | messages reach nobody unless directed; work for a client needs a word | settings for each library; an explicit act on behalf of the client |

**Fit, without preference.** On silent objects, speaking and survivors, AC1′, AC4′ and AC6′ correspond to CV1, AC3′ to CV2, AC4′ to CV3, AC2′ to CV4. **This is hardly a discovery:** the compositions were defined with these variants in mind. It shows that they are consistent. Two results were not aimed at: AC5′ falls short of CV2 when a library opens the C library for each use, and AC4′ also gives most of CV1.

**Common to all variants:** isolation between programs, exchange of memory, a clean start, an end in bounded time. They do not depend on the choice.

## 3. What remains viable for later investigation

By the criterion fixed beforehand, all six. **That is weaker than it sounds**, and no approval:

| | Stays with | Must have before it can be qualified |
| --- | --- | --- |
| **AC1′** | the family's simplest form | a library's own number (CS12.3); statement for a driver without a process |
| **AC4′** | the only one that sees survivors | the same number problem, here *without* a defined adaptation; a bound or an accepted cost for permanent parts |
| **AC6′** | kept by decision, on the terms of AC2′ | contradiction at CS5; policy at the end of a run; marks for less than a whole function |
| **AC3′** | the only one that keeps caches in every way of linking and opening asked for | the number problem, without a defined adaptation; a limit on growth; whether module *and* program can be known in `posixc` |
| **AC5′** | caches and shared files with little new in the system | two rules in one library explained to authors; blocked reads at the end; three functions whose memory goes elsewhere |
| **AC2′** | the only one whose libraries keep their own files silently | contradiction with QA-043 (CS5, CS12.6); a change in every library that works for clients |

- **Three lines rather than six:** *by run* (AC1′, with AC4′ and AC6′ as ways to know more), *by run and module* (AC3′, AC5′), *by opening* (AC2′). Going on by line would avoid counting the family three times. *Suggestion, not decided.*
- **Adaptations are part of the price.** AC1′, AC4′, AC6′ ask it of libraries that keep something; AC2′ of libraries that work for clients. How many there are of each is unknown, and matters more than any single verdict.
- **Libraries not linked again:** limits of compatibility (not shown for any), adaptations (linking again, sometimes source) and isolation (owed in every supported context) are three separate records. None excludes a composition.

## 4. What reasoning can decide now

| | Question | What speaks for an answer | Suggestion |
| --- | --- | --- | --- |
| **E1** | May a library's **own** number, never closed by it, end up in another program's file? (CS12.3) | the harmed program did nothing; the contract protects *it* | **no: isolation is owed.** Error or own file are both acceptable |
| **E2** | May a library use a **client's** number after the client has ended? (CS12.7) | descriptors end with their process, and numbers are reused: POSIX, outside the compositions | **unsupported**, stated in the contract |
| **E3** | Does QA-007 cover what a library allocated? | who allocates is not who owns | no answer for all cases; follows from E4 |
| **E4** | Silent objects: timely or retained? | both needs exist; the system cannot tell them apart | **owner.** Weigh silent damage against waste |
| **E5** | Whose voice and settings? | a user expects messages where they work; a library's own files should not depend on a stranger's umask | **owner.** Perhaps by kind of state, which no variant contains |
| **E6** | Goes on by statement, or seen? | known drivers already take their code from the Shell | **owner**, with "seen" defined |
| **E7** | "Untouched later" (QA-014): through C functions, or also through old pointers? | without memory protection the second cannot be promised | through C functions and references |
| **E8** | Does code in private mode act for its client? (CS5) | it follows from E5 | after E5 |
| **E9** | When do a library's exit functions run? (AQ-04) | only "before the code is gone" is settled | may stay open |

**E1, E2 and E7 do not depend on a variant.** They sharpen isolation and could be decided first. If E1 is decided as suggested, AC1′, AC3′, AC4′, AC5′ and AC6′ have a violation of their own for silent libraries, as AC2′ has one at QA-043. Then every composition has at least one.

## 5. What only experiments can show

| | Question | Needs an architecture? |
| --- | --- | --- |
| **X1** | Does a program end while its thread is blocked in `read()` or on a mutex? (QA-036) | no |
| **X2** | Can an operation reach another file when a descriptor is closed between look-up and use? (QA-081) | no |
| **X3** | What does the present system do in CS12.3 and CS12.6? The author infers: the own file stays; descriptors of later clients fail, except where the next program takes over the held base (known contamination) | no |
| **X4** | What happens with a kept number that has become a socket? | no |
| **X5** | Are descriptors that `exec()` must close closed today, and in time? | no |
| **X6** | How many libraries keep something silently; how many work on objects of clients? | no; a survey and a trace |
| **X7** | Cost of accounts, records and marks, in time and memory, also on a small system | yes |
| **X8** | Do slots, records and marks survive `Exit()`, `longjmp()` and changes of the stack? | yes |
| **X9** | Order at start, constructors and unloading; behaviour with more than one CPU and on other targets | yes |

X1 to X6 say something whatever is chosen later. X3 decides whether five compositions would bring a **regression**.

## 6. Criteria for beginning the executable suite

*Suggested.* To begin, not to finish:

1. **Decisions:** at least E1, E2 and E7. E4 to E6 can wait if tests that depend on them are marked so and give no verdict.
2. **Each expectation is ready:** source, situation, expected result, permitted variation, and whether it holds in all variants. What is *unresolved* becomes an observation, never a pass or a failure.
3. **Three kinds, kept apart:** *guarantees* common to all variants; *dependent* ones, with the variants named; *measurements* of cost.
4. **Each test can fail and can pass:** a negative control that it must detect, a positive control in which the guarantee holds. Without both, a failure is no *Red*.
5. **No test knows a mechanism:** only behaviour that a program can see.
6. **One fixed base:** revision, toolchain, image, patches; x86_64 with one CPU first. *To decide:* the revision that was read, `5e0716c030`, or a current one, with the source facts checked again.
7. **Bounded runs:** a time limit for each test, a separate system for each run, logs of expected and actual. A timeout is a finding only where the bounded end itself is asked for.
8. **Repetition fixed beforehand** for races, with what counts as reproduced, not reproduced or inconclusive.
9. **Legitimate behaviour of today** is captured first, so that no later candidate loses it unnoticed.
10. **The owner's authorization**, with scope and list of the first tests.

**A first small set** that needs neither variant nor architecture: X1, X2, X3, X5, and two guarantees that should pass today as a check of the suite itself, such as a clean start of the next program after a normal return, and exchange of memory between program and library.

## 7. What stays open

Recorded here, **without another conceptual round**:

- *Definitions:* the bare number in AC3′ and AC4′; the driver without a process in AC1′, AC3′, AC6′; end of a run in AC6′; descriptors and inheritance if `exec()` cannot start the new program; keepers in AC2′; the second opening on threads.
- *Not covered:* groups of modules (Mesa and others), several libraries that call each other, libraries not linked again beyond unloading, 68k and big-endian targets, more than one CPU, the combination *retained* with *seen*, voice and settings by kind of state.
- *To be reconsidered when the contract is consolidated:* scope.md, QA-007, QA-102, and the classes of QA-053, 054, 055, 068 and 070.
- *Limits of the whole stage:* one author for variants, compositions and scenarios; two evaluators, of which one belongs to the author's model family and the other was the same model throughout; cases chosen and not sampled.
