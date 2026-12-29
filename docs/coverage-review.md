# Is the qualification enough to compare alternatives?

2026-12-26. Asked for by the owner: a review of the whole catalogue by architectural responsibility, not only of the tests planned at first. Data: [coverage, generated](qualification/coverage.md), one entry for each of the 106 scenarios. **It runs nothing, changes no expectation and chooses nothing.** The [roadmap](roadmap-2026-12-26.md) builds on it. **Accepted by the owner on 2026-12-26**, with [precisions](contract-decisions.md#2026-12-26-after-the-coverage-review).

## Answer

**Not yet. Eight tests and one baseline are missing. They fit into one bounded round.**

- T01 to T19 are good at what they were chosen for: programs that follow or contain each other, and a library with its client.
- They say **nothing** by an executable test about four responsibilities in which the known lines of solution differ or in which a correction is known to move a defect: *state shared by the threads of a program; what ended threads leave behind; references that are used again; identity when the same program runs several times or detaches.*
- For nine of the 24 scenarios that come first, evidence exists and can be reused, but in a form that looks inside, comes from an older base or has no wrong case.

## 1. Coverage

| | All 106 | mandatory or conditional: 56 |
| --- | --- | --- |
| **executable test** with both controls | 19 | 17 |
| **part** of the scenario | 7 | 5 |
| **evidence** that can be reused | 21 | 15 |
| **nothing run** | 33 | 19 |
| **open**: nothing can be judged yet | 26 | 0 |

*Covered is not passed.* Most of the 17 fail in at least one system.

| Responsibility | State | Gap that matters for a comparison |
| --- | --- | --- |
| **A** start of a run | good | after `Exit()` and after a base that was never closed |
| **B** end of a run | memory and output only | locks, directory, unfinished files, when a library holds the base |
| **C** nesting and handing on | good | none |
| **D** identity | **none by a test of its own**; T10 and T19 touch it | the same program several times, detaching |
| **E** shared by threads | **no test** | all of it, in both forms of linking |
| **F** of one thread | errno only | what ended threads leave; keys that are used again |
| **G** library and client | good | two clients that take turns |
| **H** a library's own | files only | memory after the client's end |
| **I** loading, reused references | two of nine | reused slot numbers, reload, unloading during another program |
| **J** simultaneous use | descriptors only | none before a choice: needs a prototype and several CPUs |
| **K** callbacks | nothing | context put back after a callback |
| **L** existing software | nothing | results of upstream's own tests *before* any change |
| **M** cost | reported values | none |

## 2. What decides whether a gap comes first

A gap must be closed **before** alternatives are compared if there is no adequate, repeatable evidence and one of these holds:

1. **It separates.** The three known lines (state follows the run; the run and the module; the opening) promise or risk different things there.
2. **A defect is known to move there.** R1, dw2 or another partial correction has shown it.
3. **Without it later results cannot be attributed.** That is the baseline.

Otherwise it is closed **during** development, **before acceptance**, **independently**, or it waits for a **decision**.

*Why so narrow:* a scenario that all alternatives must meet in the same way does not help to choose. It is still owed.

## 3. Would the set unmask wrong solutions?

This is our main test of sufficiency. Each row is a simple but wrong idea; the first six exist in some system or in our own experiments.

| Wrong idea | Caught today by | Still missing |
| --- | --- | --- |
| state is separated, but what is left is lost (R1) | T15, T16 | loss for each *thread*: **T21** |
| saved references outlive their object (R1) | T18, errno only | other state and slots: **T22, T26** |
| everything belongs to the opening (dw2) | T08, T11, T17 | |
| state belongs to the task (errno upstream) | T10, T19 n | |
| each worker has a state of its own (`relbases.o`, by source) | **nothing** | **T20** |
| the end is noticed only by the program's own end code | T16 shows loss, not the next program | **T25** |
| the run is recognized by its code or return address | **nothing** | **T23** |
| everything ends when the Shell's call returns | **nothing** | **T24, T27** |
| the state of the client is switched on at each call, and not put back | **nothing** | **T23, T27** |
| one state for all | T07, T10, T11 | |

**Seven of ten can slip through at some point today, and four of them entirely.** A comparison now would favour whoever makes these mistakes.

## 4. Proposed complementary tests

**Not authorized, not written.** Design and predictions would be published first, as before.

| | Situation, in short | Scenarios | Verdict | Reuse |
| --- | --- | --- | --- | --- |
| **T20** | What a program sets, its thread finds: umask, locale, handler. A stream and a file opened by a thread outlive it; its exit function runs at the program's end; a descriptor given to a library from a thread. **Each linked in the ordinary way and with `relbases.o`** | 026, 028 to 031, 041, 043 | judged | upstream `fd_concurrent` |
| **T21** | 200 threads and tasks of each kind use the C library and a key, and end; free memory | 037 | judged | `keystress` |
| **T22** | A key is deleted and created again; a library with keys and slots is unloaded and loaded again while a client lives; another library gets the numbers | 038, 060, 087 | judged | `keyprobe`, `slotprobe` |
| **T23** | The same program several times: at once, nested twice, with shared code. Two clients with different state take turns in one library | 074, 102; 046 | judged; 046 reported | T10, T08 |
| **T24** | A program detaches; the Shell runs others and ends; the program works on | 069; 014 | judged; 014 reported | - |
| **T25** | A ends by `Exit()`, by a break, or leaves a base open; the next one starts clean. With a library that stays: locks, directory and unfinished files are settled when A has ended | 008, 009; 004 to 006 | judged | `r1driver` |
| **T26** | A library is unloaded while another program runs; that program's state, and the directory of the process that caused it | 011; 013 | judged; 013 reported | R0, R1 |
| **T27** | A library reads its own memory after its client has ended. A callback uses a second library while the first C function is still at work | 053, 101 | **reported**, assumptions | L |
| **B1** | Upstream's own C library, dos, pthread and library tests, and a list of public structures and vectors: the state before any change | 090; 089, 040, 027 | recorded | upstream |

- **Two of the mandatory ones are expected to fail for reasons outside the architecture** (T22: keys, a libpthread fault). They are needed as guards, and a repair does not wait for the architecture.
- **QA-100** stays in the catalogue as a guarantee that is **not met**: the function is missing (ENOSYS). *Corrected by the owner: I had called this "left out".* That is want of a function, no insufficiency of the architecture. One call confirms it in the baseline.
- **QA-040** needs no new test. Upstream's `pthreadselftest` ran on x86_64, m68k and AArch64 and belongs to B1. Its limit: one pthread library.

The six scenarios named by the owner: **037** T21, **038** and **087** T22, **074** T23, **040** existing evidence, **100** not implemented.

## 5. What can wait, and until when

| When | What | Why it does not decide the comparison |
| --- | --- | --- |
| **During** | simultaneous first use and unloading (079, 080, 082); early code (078); libraries that use each other (051, 065); redirection, `system()`, `popen()` (015, 076); destructors after `main()` (103); own threads of a library (056); measuring cost (099) | they examine a concrete implementation. Without a prototype there is nothing to examine |
| **Before acceptance** | existing programs (088), full interface comparison (089), failures while opening (064), trials with Mesa, Inference, SDL (092 to 096), scaling (104), all targets | they judge a finished solution |
| **Independent** | `exec()` (T09), end with blocked threads (T05), `close()` (T06), keys, `rand()`, `pthread_sigmask()`, C++ (057 to 059) | the same repair fits every line |
| **Decision** | E3 to E6 with 048, 053 to 055, 068; AQ-01, 02, 10 to 12, 15, 17 to 20 | an expectation is missing, not a test |

**One reservation.** For simultaneous use, "later" is a risk: a line may turn out to need a lock in a place where none is allowed. So each proposal has to say where it needs one, before a prototype exists.

## 6. Our own premises, examined

- **"T01 to T18 represent the problem."** *Wrong.* They were chosen from what we had found: R0, R1 and the uncertain points of six compositions. Threads came in only through errno. The gap in E was in the catalogue since 2026-12-25 as *predicted, coverage none*, and no step of ours looked at it by responsibility.
- **"The catalogue is complete."** Not claimed. This review sorts it; it does not search for new needs. Three findings in two days (`rand()`, `close()`, parent's exit function in dw2) came from running, not from the catalogue.
- **"By base" is a good word for ownership.** *Too coarse.* stdc is for each opener, posixc for each task, errno for the task, locale for the program's memory record. Our predictions failed twice at exactly that point.
- **"A test with controls is sound."** One author writes expectation, program, controls and judge. In four sets we had to repair controls each time. That it was found is good; that it happens each time is a warning. *A second reader for T20 to T27 before the first run would be worth more than further repetitions.*
- **The three lines** come from our own confrontation. A fourth could separate elsewhere. The table in section 3 does not depend on them.
- **The placement of each gap is a judgement.** Most open to dispute: 046, 053 and 101 are assumptions and yet come first, because they separate; 079 and 080 are mandatory and yet wait.

## 7. When it is enough

The set is sufficient **to compare** (not to accept) when:

1. each of T20 to T27 has a valid result on upstream and R1 with working controls, or a gap that the owner has accepted by name;
2. each wrong idea of section 3 is caught by at least one test **that has been seen to fail**;
3. each of the responsibilities A to J has at least one *judged* test; for K a reported one, as no grounded expectation exists;
4. B1 is stored.

**After that no further test is added before the experiments**, unless a proposed alternative promises something that no test can see. Then that proposal names the test.
