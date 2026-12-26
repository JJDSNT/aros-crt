# Decisions on the contract

Decided by the project owner. Each entry says what is settled, what is not, and what it changes. Conditions, catalogue, scope and roadmap keep their wording until the contract is consolidated.

## 2026-12-25: E1, E2, E7

Origin: [integrated assessment](confrontation-assessment.md#4-what-reasoning-can-decide-now). Adopted **with precisions that change my suggestions**.

### E1. Isolation of resources

A library must not reach resources of another program unduly, *whatever rule is chosen for ownership and for resolving references*.

**Preventing this is not enough.** If a legitimate resource is still valid, its use has to be preserved as well. Three things are judged apart:

| | Question | An error returned instead of harm |
| --- | --- | --- |
| **Isolation** | is somebody else's resource reached? | satisfies it |
| **Validity** | does the resource still exist by the contract? | says nothing about it |
| **Continuity** | does legitimate use of a valid resource go on working? | **violates it** |

*Changes my suggestion,* which called an error or the own file "both acceptable".

### E2. References of a client that has ended

There is no obligation to keep a reference usable whose lifetime has *really* ended.

- **Not covered:** resources legitimately transferred or shared, or whose duration does not depend on the original execution.
- **Unsupported use is no licence** for the C library to disturb the state of others.
- **The end of an AROS execution is not deduced from the POSIX process.** My reason for E2 did just that ("descriptors end with their process: POSIX") and is **withdrawn**. The decision stands without it. *What ends an execution in AROS stays open.*

### E7. Limits of the guarantee on references

The C library need not provide a general protection of memory that the platform does not have, nor guarantee what the language leaves undefined. It stays responsible for the validity of the references *that it manages*, for the supported interfaces, and for the isolation that it promises.

### Effect on what was judged

Verdicts stay as given. Read with these decisions:

| | |
| --- | --- |
| **CS12.3, isolation** | scope is settled: reaching another program's file by a library's own kept number is a violation. It concerns AC1′, AC3′, AC4′, AC5′, AC6′ in the silent case. Codex's *scope undetermined* was right at its time |
| **CS12.3, continuity** | *new question, not judged:* is the library's own file still valid? **While its client still runs: yes**, in every variant, since nothing has ended. Afterwards it depends on E4 |
| **CS12.7** | no continuity owed if the reference has ended. The harm to a third party is still not excused. How far the C library must *recognise* a stale number is open |
| **CS13.1** | old pointers to returned memory are outside; calls through the C library are inside |

### Still open

E3 (does QA-007 cover what a library allocated), E4 (timely or retained), E5 (whose voice and settings), E6 (by statement or seen), E8 (private mode at CS5), E9 (when exit functions run). Also: what ends an execution; how stale numbers are recognised. The variants CV1 to CV4 stay open where the foundation does not decide.

## 2026-12-25: three lines of investigation

The compositions are grouped to organise the work and to avoid counting one mechanism several times. **This selects, approves and eliminates nothing.** Differences and earlier results stay.

| Line | Compositions | Differences that are kept |
| --- | --- | --- |
| **State by execution** | AC1′, AC4′, AC6′ | how a deviation becomes known: statement, observation, mark on a function |
| **State by execution and module** | AC3′, AC5′ | AC3′: memory by the pair. AC5′: memory by the *opening*, files by the execution; it stands between this line and the next |
| **State by opening** | AC2′ | - |

## 2026-12-25: beginning of the executable suite

The conceptual exploration is closed. The ten [criteria](confrontation-assessment.md#6-criteria-for-beginning-the-executable-suite) are accepted with the precisions above. Authorized: the [design of the first set](first-test-set.md). **Not authorized:** running tests, implementing solutions, changes of the roadmap, upstream.

## 2026-12-25: expectations of the catalogue

Adopted by the owner, recorded **before** any test was written or run, in a commit of its own.

| | Before | Now | Reason |
| --- | --- | --- | --- |
| **QA-007** | "After a warm-up, memory in use does not grow with the number of programs" | the memory that a program left is back when it has ended, *also that of the first one, and also while the library stays*; what system and libraries keep for themselves is told apart and does not grow | that a library stays loaded is no reason to keep a program's memory. "After a warm-up" hid the first program |
| **QA-019** | "finds them as set" | and descriptors marked close-on-exec are closed; for an `exec()` that succeeds | the mark was not named |
| **QA-043** | "a program passes a descriptor to a library that works on it" | what an *interface offers* has to work for each client, the first or a later one, *however many bases the library has* | the contract of the interface decides, not the way it is built. No library is obliged to offer such an operation |
| **QA-105** | - | new: a library's own file stays usable while it is valid | E1, continuity |

**Classes** are unchanged; QA-105 is *mandatory*. **Open:** how long a library's own file lives after its client (QA-054, E4); what holds when `exec()` cannot start the new program. Where an interface does not say what it offers, behaviour is recorded without a verdict. Isolation stays owed in every case.

*Consequence for earlier work:* QA-007 now also fails for a system that only stops the **growth**. By the measurements of R1 this concerns the R1 restoration.

## 2026-12-25: after the first comparison

- **The [first comparison](qualification-1.md) is accepted** as a concluded step. It does not approve R1.
- **T01c** becomes a case of its own. It came from an *experimental finding*, not from a prediction. T01b keeps its *inconclusive*.
- **Errno in foreign memory has to be covered**, by behaviour that can be observed, without regard to mechanisms. If that is impossible, the probe stays and the gap is recorded.
- **T07 and T08 come next**, together: isolation of a library's own resources, continuity of their legitimate use, legitimate sharing with clients. *Independent of the model of bases.*
- **T15 and T16 stay comparisons** until their contract is decided.
- **The 128 bytes** missing once after the unloading with R1 are recorded, and are no line of investigation of their own.

**New entry QA-106:** a program does not change memory that somebody else owns. *Mandatory*, on the ground of exec's `AllocMem()` and of E1 and E7. *(Wording made precise and class confirmed below.)*

## 2026-12-25: after the second comparison

- **The [second comparison](qualification-2.md) is accepted** as a concluded step. It shows the limits of the *configurations examined*. **It does not show that sharing and isolation cannot be reconciled in general.**
- **QA-106 is confirmed as mandatory**, in the owner's wording: *supported operations of the C library must not unduly change memory that belongs to other consumers; legitimate sharing is preserved.* No general protection of memory that the platform lacks (E7).
- **T07 stays a failure.** A library is not written wrongly merely because it does not fit the present C library. Kept apart: the violation observed, the limits of the contract, who caused it. If documentation or another independent ground shows a legitimate restriction, the contract may be revised *explicitly*; the result is never set aside for it.
- **Isolation is owed; continuity after the client's end stays undetermined** (E4).
- **Current upstream:** the reference is brought up to date. A new posixc.library on the older image is named as exactly that, and is no qualification of current upstream as a whole.
- **deadwood2's line** is a *reference model*: neither a solution chosen nor a reopening of the decision about per-opener bases. Kept apart: published version and revision read before; system and C library; default behaviour and behaviour that needs changes in the consumers.
- No score, no ranking, no choice of an architecture.
