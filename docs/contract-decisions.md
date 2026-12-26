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
