# Questions that the scenarios raise

For the [catalogue](catalogue.md). A question is recorded when a scenario could be written but its expected result could not. **None is answered here**, and an answer is not a choice of mechanism.

"Settled already" says what every answer must respect. "Front": **P** principles, **R** definition of a run, **B** binary interface, **U** needs upstream in the end. "Principle": the [candidates A to E](../contract-review.md#2-what-the-questions-share); "-" means independent.

| | Question | Settled already | What the design of the test showed | Front | Principle |
| --- | --- | --- | --- | --- | --- |
| **AQ-01** | May a program built without `nix=yes` change its Shell's variables? | with `nix=yes` it may not. POSIX: not through `system()` | the test can be written both ways; only the expected line differs | P, U | D |
| **AQ-02** | Do several processes of one program share directory and variables? | a new program inherits both | POSIX and AmigaDOS exclude each other for the same call | P, U | D |
| **AQ-03** | Who may write out another's buffered output, and when? | nobody after the lender took the handle back | the order of bytes can be tested, the right to act cannot | P | C |
| **AQ-04** | When, and in whose context, do a library's exit functions run? | before the code is gone. *Destructors* of C++ have a text of their own: at unloading (QA-058) | "at disuse" would settle the *time*, but the text on `atexit()` names the end of the process. And unloading happens in any process: which streams, errno and directory do they see? | P | B |
| **AQ-05** | What does `exit()` or `abort()` end inside a library? | other clients are not harmed | a test needs one observable result; today there are three (alert, end of the task, end of the program) | P, U | C |
| **AQ-06** | Is opening without closing a hand-over or a leak? | in both cases the next program starts clean | **QA-009 and QA-068 contain the same act.** One wants the memory back, the other wants it kept | P, R | E |
| **AQ-07** | Is a block allocated in a library the library's or the client's? | the text on `malloc()` names the application, and three known needs contradict it | **the same call serves both.** Confirmed by the [interface](../binary-interface.md#2-what-a-call-brings-with-it): for stdc the calling module is visible, the purpose never. **A choice, not something to find out.** When the client ends without freeing, nothing tells which it was | P, B | B |
| **AQ-08** | Does a library speak, read variables and open files for itself or for its caller? | never through a closed handle; never for the *first* client | as AQ-07. In posixc not even the module is visible | P, B | B |
| **AQ-09** | How is a group of modules known, and when does it end? | nothing: the text on `malloc()` even speaks against memory that outlives its application (QA-066) | no module sees the others' end | P | E |
| **AQ-10** | What is owed to a program that goes on in silence? | others are not harmed | no event can be observed, so no test can start from one | R | A |
| **AQ-11** | Can code ask for a run, or a state, of its own? | the need exists in two consumers | a test has nothing to call | R, B | - |
| **AQ-12** | Is a process or task made without pthread a thread of the program? | it has its own errno; its memory comes back | decides `exit()`, key destructors, and what a task may do after its program's end | P, R | A |
| **AQ-13** | How much may correctness cost? | no growth with the number of programs or threads | our conditions name no cost. A solution could meet all six and be unusable on a small system | P | - |
| **AQ-14** | Which existing binaries count, and may a correction require linking again? | present interface is kept | existing programs write into their base; 27 modules (m68k: 22) have one base for all clients until linked anew. Several expectations can be met for new programs only; the promises make no difference between old and new | B, U | - |
| **AQ-15** | After `Exit()`: do locks and console settings remain? | the next program's C state is clean | principle 5 says no, the documentation allows it. dos.library does notice this end | P | E |
| **AQ-17** | Must the two forms of `FILE` work with each other? | never a wrong handle | - | B | - |
| **AQ-18** | Is it intended that a library follows its client's path mode? | - | today's behaviour is useful *and* a consequence of sharing the base | P, U | B |
| **AQ-19** | Which C functions are guaranteed in a task that is no process? | - | "all" and "none" both contradict present use | P, U | - |
| **AQ-20** | Are `tzname`, `optarg` and others one for each program or each module? | - | no consumer found that needs either | B | - |
| **AQ-21** | Does a `vfork()` child's `umask()` reach the parent? | no harm to third parties | outside every text | P | C |
| **AQ-22** | What must come back after `RemTask()`? | no harm to others | today upstream frees some of it and not the rest | P | E |

AQ-16 is not used. It asked whether the way of linking may decide what threads share, and was answered while it was written: the owner follows from the state, so it may not ([QA-041](catalogue.md#qa-041)).
