# Roadmap

**In force since 2026-12-29, by the owner's [decision](contract-decisions.md#2026-12-29-slice-1-is-viable-the-new-roadmap-is-in-force-slice-2-begins).** It replaces the [roadmap of 2026-12-26](roadmap-2026-12-26.md), which is kept word for word as a record and a source of evidence, as is [that of 2026-12-21](roadmap-2026-12-21.md). What it says on independent repairs, pending matters, efficiency and the review of findings goes on, [as listed below](#where-everything-of-the-former-roadmap-goes). *No stage described here is thereby authorized.*

## Why a new version

The former roadmap was drawn when a line had to be chosen and built: three lines, then M, then its parts 4C-1 to 4C-5. Since then:

- the [purpose](purpose.md) has been set: *to turn the fragmented evolution of the CRT into a coherent one*;
- the parts of 4C were cut by kind of resource (memory, files, threads). The [slice](slice.md) showed that the duties cut across them: whose, by which opening, what the object says, until when;
- the slice holds together on x86_64 with one CPU, and compensations went away with it;
- **viability of the design and qualification of an implementation were one sequence.** The owner has separated them.

## Two activities, two measures

| | **Viability** | **Qualification** |
| --- | --- | --- |
| Question | is there an intrinsic obstacle, or a duty at the wrong place? | is *this code* fit to be integrated? |
| Object | an organization, shown on test builds | patches; *what of the test build is kept, revised or written anew follows from A4* |
| Stops it | classes I and D of the [slice](slice.md#81-what-is-asked-and-what-is-not) | any regression of its own, any failure without a known origin |
| Tests | few, chosen for the question; earlier evidence is used | the whole suite, all targets, repetition, missing memory, real programs |
| May pass with | recorded faults of the test build, of AROS, of SMP | nothing open without the owner's decision by name |

**Viability shown is no qualification,** and nothing from a test build enters the base. *The other way round:* a fault of the test build is no argument against the design until it is shown to be one.

## Stages

| | Goal | Done when | State |
| --- | --- | --- | --- |
| **A1** First slice | identity, state and custody in one organization, x86_64, one CPU | predictions met or explained; no compensation for a single case | **done**, [sections 1 to 7](slice.md) |
| **A2** First slice elsewhere | m68k, AArch64, several CPUs (*exploratory*) | each failure is classed; none of class I; those of class D placed anew and shown | **done; its viability is judged sufficiently shown, within its limits** (owner), [section 8](slice.md#8-other-targets-is-there-an-obstacle-in-the-organization) |
| **A3** Further slices, [2 to 4](#a3-the-next-slices) | what the first one leaves out, each confronted with the organization | each question has an answer *inside* the organization, or shows its border | **slice 2 done as a matter of viability**, [consolidated](slice-2.md#9-consolidation); **[slice 3](slice-3.md) run**, its viability is the owner's to judge; [the three together](three-slices.md), then [rights before mechanisms](rights-before-mechanisms.md); the owner is satisfied with the three and has opened **slice 4, run:** [programs, threads, loans](slice-4.md), [libraries](slice-4-libraries.md) |
| **A3b** [Inherited defects again](#before-the-judgement-the-inherited-defects-again) | what was set aside as upstream's, seen with what is known now | each defect of the inventory has one of four answers and the fifth question answered, with its evidence | **done** as far as the evidence goes, [page](inherited-defects.md) |
| **A4** Judgement | the organization as a whole against purpose, contracts and the three lines | **the owner decides:** direction, change, or back. Nothing before that replaces line M as the recorded direction | **decided: the new organization is the direction** ([owner](contract-decisions.md#2026-12-29-a4-the-new-organization-is-the-direction)), without approval of the implementation; [basis](judgement.md) |
| **A5** Closing the evolution | every fact that the guarantees need is kept, those of M among them; *not their mechanisms* | each guarantee of [the list](closing-the-evolution.md#3-the-guarantees-by-their-facts) is shown, shown to need another fact, or a question to the owner | **[steps 1 and 2](a5-first-steps.md) run,** [3](h1-on-paper.md) and [4](plain-process-on-paper.md) on paper: H1 waits for [what is pending of T07](closing-the-evolution.md#7-pending-of-t07); [files on paper](rights-to-files-on-paper.md), [two trials](base-and-name.md), [the declarations](declarations-on-paper.md), [the seven libraries](seven-libraries.md), [form and responsibility](form-and-responsibility.md), [for whom a resource is made](for-whom-a-resource-is-made.md), [one C library for a module](one-crt-for-a-module.md), [sharing an opening is not sharing state](shared-opening-client-state.md), [scopes of state](scopes-of-state.md). F128, F129 stay open under an [experimental direction](contract-decisions.md#2026-12-29-a-process-that-nobody-spoke-for-and-the-right-to-what-it-was-handed); **[joined build in six steps](room-and-last-use.md#7-what-it-means-for-the-joined-build): step 1 done, [the ring](last-use-in-aros.md) taken for the experiment (owner); step 2, [who has opened what](who-opened-what.md), taken as an experimental base (owner); step 3, [one C library for each module](one-c-library-in-the-joined-build.md), taken as an experimental base (owner); step 4, [memory and streams](keeping-and-streams.md), taken as a base, its memory on condition of K6; step 5 [on paper](what-a-resource-is-for.md), with [H1 and H8 proposed, hypotheses only](h1-h8-proposed.md) and [who asked, M, F135](who-asked-and-m.md); [trial for K6](opened-or-asked.md) taken as a base; [purpose of a resource](purpose-of-a-resource.md) on paper, for the owner to judge** **At its end an audit** against the contracts *and* every guarantee shown before; [none is dropped without a decision](contract-decisions.md#2026-12-30-k6-is-a-regression-not-yet-deliberated-no-guarantee-is-dropped-without-a-decision) |
| **B1** Contract and design | final contracts, interfaces, names; what upstream is asked to change | design agreed with the owner, with its sheet of differences in behaviour | |
| **B2** Implementation | in small steps, *kept, revised or written anew as the judgement shows* (owner, 2026-12-29); each step removes the compensation that it replaces | tests grounded and red before, green after | |
| **C1** Qualification | x86_64 with one CPU first, then m68k, AArch64 | the criteria of [4D](stage-4-proposal.md#4d-accepted-when), the whole suite, missing memory, long use, limits M4 to M6 | |
| **C2** Several CPUs | a mature native platform, if possible hardware | F60, F86, F88, F100, F105 have an outcome; class P for what emulation can not show | |
| **C3** Real software | Inference, Mesa, FreeType, C++ | pending matters closed; costs accepted | |
| **D** Upstream | small, explained changes | **the owner's explicit authorization for each** | |

*A is evolution, B consolidation, C qualification: [three activities with questions of their own](closing-the-evolution.md#1-three-activities-kept-apart).* *A3 to A5 and B1 may show that a stage before has to be opened again. That is a result, not a delay.*

## A3: the next slices

Each is one vertical piece through all components concerned, like the first: grounds, predictions and refuting cases before the code, on a test build, with what it makes superfluous taken out in the same step. *The order puts first what can most easily refute the organization.* Each begins only with the owner's agreement.

### Slice 2: two facts in one call

**Goal:** to see whether "for whom" and "which module" suffice when a library works for itself and for its client in the same call. *The hardest test of the separation:* if a third fact is needed, the organization changes.

| Question | From |
| --- | --- |
| a library's own files beside those of its client | F76, F36, [S3](s3-numbers.md) |
| a library that opens or closes the C library in a client's call: who says the name? | F87, F98, F99 |
| old native programs with the `*_rel` libraries work silently with the wrong state: refused or served. *No general duty to old native binaries, but no silent corruption either* | [decision](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only) |

### Slice 3: what passes from one holder to another

**Goal:** to settle until when, and for whom, custody keeps a resource.

| Question | From |
| --- | --- |
| new blocks that go from the child of `vfork()` to the parent (F and T); the form of the child's heap: need, adaptation or legitimate transfer | [slice 7.3](slice.md#73-first-realloc-a-fault-of-ours-measured-alone) |
| which openers hold the memory of an unloaded library (G3), and exactness without memory (H8) | [H1 is three guarantees](memory-after-a-library.md) |

*Both need the owner's answer about the contract. A slice can show consequences, not decide them.*

### Before the judgement: the inherited defects again

*Asked by the owner on 2026-12-29.* The defects that were set aside because upstream has them too are taken from the [inventory](../AI_context/findings.md), the [upstream audit](upstream-audit.md) and the evidence of all lines. Each gets **one** answer, with its ground:

1. it comes from the fragmented evolution of the CRT: *which duty was split or doubled, and when?*
2. the new organization resolves it by itself: *shown by a run, not by argument;*
3. it shows a gap at a border of duties, *also in our organization;*
4. it is independent of our proposal.

**And for each, a fifth question** *(owner, 2026-12-29):* does our implementation change how often it happens, or what follows from it? *That upstream has the defect does not show that we do not make it worse.* What is already known is read first; decisions are not opened again without new grounds.

What can not be placed stays "not known". Nothing is corrected at large and nothing qualified. *Used for the judgement (A4), also against us:* many answers of kind 3, or few of kind 2, speak against the organization.

### Slice 4: how things begin and end

**Goal:** the edges of a life: is there always a name, and always somebody who can say the end?

| Question | From |
| --- | --- |
| threads that are cancelled, blocked, or compute without end | QA-107, F54 to F56, [task life](task-life-contract.md) |
| start and end of modules, C++ among them | P1, F58, [pending matters](pending-matters.md) |
| tasks without a program, processes that are no pthreads | P3, F52, [rules](rules-of-state.md#3-common-rules) |

## What does not change

| | Where |
| --- | --- |
| Working agreement, principles 1 to 17; authorization for each contact with upstream | [AGENTS.md](../AGENTS.md) |
| Contract of the life of tasks; H1 to H9; rules of state *as basis of the experiment*; limits M4 to M6 | [tasks](task-life-contract.md), [step 5](step-5-contract.md), [rules](rules-of-state.md), [memory](memory-within-limits.md) |
| Behaviour of AmigaOS and AROS is kept; binary compatibility is owed to classic 68k programs only | [behaviour](behavioural-compatibility.md) |
| x86_64 with one CPU is the reference; the four classes of environment; hosted SMP is exploratory | [environments](validation-environments.md) |
| Efficiency of the structure, with its moments | [list](structural-efficiency.md) |
| A compensation goes in the step in which its reason goes. If one must stay, it is asked which duty it meets: *so in `lddemon` the translation of a thread into its program went, and who loads a library stayed* | [slice, section 8](slice.md#8-other-targets-is-there-an-obstacle-in-the-organization) |
| Every finding (F, C, K) gets an outcome before acceptance | [findings](../AI_context/findings.md) |

## Where everything of the former roadmap goes

| There | Here |
| --- | --- |
| Stages 0 to 3 | closed, unchanged. *Open rule of stage 3*, simultaneous cases with several CPUs before a direction: A2 as an observation, C2 as a condition |
| **4A** slots, keys, `libpthread` | independent repairs; base stays `5e07+close1` |
| **4B** | closed; M was the recorded direction until A4, and stays the reference for its guarantees |
| **4C-1** identity | qualified as patches of part 1; the slice takes another form. *A4 decides which goes into B1* |
| **4C-2** memory; step 5 (F91, F93, F95 to F99) | custody: A1; exactness and missing memory: slice 3, C1. **Mandatory before any integration, as decided** |
| **4C-3** files, directory, processes (F52, F56, F76, S9 to S11) | slices 2 and 4, then B2 |
| **4C-4** threads, ends held up (F54, F55, S12, S16, QA-107) | slice 4, then B2 |
| **4C-5** loading, unloading, C++ (S13, S14, P1) | slice 4, then B2 |
| **4D**, 5 | C1 to C3, criteria unchanged |
| **6** | D |
| Independent repairs, their order and authorizations | unchanged; F69, F71, F78, F80 to F84, F86, F106, F108, F109 stay on their own fronts |
| Pending matters P1 to P6 | the moment "in 4C" becomes A3 for the question and B2 for the work; "before acceptance" becomes the end of C3. P2 (F53): before a result of m68k counts for C1 |
| Review of findings | new base, beginning of B1, end of B2, end of C3 |

## What can be wrong with this

- *The two activities drift apart,* and faults pile up as "for later". So each class is given with a reason, and the same local remedy in several modules counts against the design.
- *A3 becomes a list without an end.* Its questions are those of the three slices; a new one enters only if it can change A4.
- *The slice is preferred because it is ours and the newest.* A4 confronts it with M, O and the present system by the same histories.
