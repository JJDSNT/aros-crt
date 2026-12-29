# Architectural qualification of the CRT: design of the suite

Date: 2026-12-25, at the project owner's request. **Design only: nothing was implemented or run, no mechanism is preferred, the [roadmap](roadmap-2026-12-26.md) is unchanged.** Marks **D-exp**, **D-src**, **I**, **Q** as in the [basis](architectural-basis.md).

| Part | Content |
| --- | --- |
| This text | purpose, rules, what the design taught us |
| [Catalogue](qualification/catalogue.md) | 100 scenarios, each traced from origin to coverage ([data](qualification/catalogue.tsv)) |
| [Questions](qualification/questions.md) | 21 points at which no expected result could be written |
| [Trace](qualification/trace.tsv) | the reverse way: 218 items, each with its scenarios or the reason why it has none |

> **First executable tests:** [design](first-test-set.md), 2026-12-25; [first comparison](qualification-1.md) accepted; [second](qualification-2.md), own and shared resources of libraries, accepted; [third](qualification-3.md), the same tests on reference models, accepted; [fourth](qualification-4.md), T10 and T09, accepted; [fifth](qualification-5.md), the rest of the first plan. **[Coverage by responsibility](coverage-review.md).**

## Result

1. **What a solution must achieve can be written down without naming one.** After the [review of every expectation](evidence/expectation-review/README.md), 53 of 100 were grounded outside our own conditions. With the four scenarios added after reading the [binary interface](binary-interface.md) it is 54 of 104; 23 are assumptions, 26 open, one was withdrawn. (Before the review: 79 with an expected result.)
2. **An assumption may guide, but not decide.** 14 of them would become guarantees if the owner decides so; six protect present behaviour with known users.
3. **Little of it is tested today.** By their descriptions, upstream's tests check 6 scenarios fully and 20 partly or by internals. 25 are touched only by our experiments, 53 by nothing.
4. **The weakest side is what must be preserved.** Of 36 legitimate behaviours, 17 have no test at all and 13 a partial one. A solution could today break them unnoticed.
5. **Writing the scenarios corrected our foundation in three places** (section 4), and predicted a group of faults in one way of linking programs, for which we know no user.

How the suite guides the architecture: [architectural test-driven development](architectural-tdd.md).

## 1. Two suites, two purposes

| | Experimental suite | Qualification suite |
| --- | --- | --- |
| **Question** | why does it happen? | is this solution acceptable? |
| **Looks at** | mechanisms: slots, addresses of bases, open counts | only what a consumer can observe |
| **Conditions** | provoked on purpose, one cause isolated | as consumers meet them, and the provoked ones |
| **A good result** | separates two explanations; a failure can be a success | the expected behaviour |
| **Tied to** | the present implementation | the need |
| **Changes when** | a hypothesis changes | the contract or our knowledge of needs changes |
| **Where** | `tests/reproducers`, `tests/integration` | the catalogue; no code yet |

**An experiment does not become a qualification test by being run again.** It has to lose its look inside. Two examples:

- Our R0 verdict `isolation` compares addresses of bases. A solution without such bases would make it meaningless.
- Upstream's `random_state_release` compares base pointers, and `usergroup_release` compares open counts. They are good tests of the present design. A correct solution of another kind could fail them. Such a failure needs an explanation, not automatically a repair.

**The experiments keep a second role:** the unchanged system and our partial measures (restoration alone, for example) are known to fail certain scenarios. A qualification test that passes there does not work.

## 2. A scenario

| Field | Answers |
| --- | --- |
| origin, evidence | where do we know it from, and how well? |
| need | what does somebody legitimately want? *Not:* what did a correction do? |
| conditions | which of the [six](adversarial-review.md#conditions) are concerned? |
| situation, expected | in terms of a consumer, without mechanism |
| status, strength, kind | `grounded`, `assumption`, `open`; how strong; standard, documentation, interface, comment, own condition ([protocol](evidence/expectation-review/protocol.md)) |
| class | what a failure means for a solution (3.2) |
| today | what we know of the present system: `failed`, `reported`, `predicted`, `held`, `unknown`. No verdict |
| questions | what still depends on the contract? |
| coverage | which test exists, and how far does it reach? |
| role | `fault`, `keep`, `workaround`, `bound`, `decide` |

**From history to need.** Of 69 cases of the adversarial review, 64 lead to a scenario and five to none, with a reason. Often several lead to one: eight corrections about descriptors ask for the same thing. Other items are left out on purpose. That a library's `umask()` changes its client's is a side effect today; a test would turn it into a requirement.

**Workarounds** appear twice: as the need behind them, and as a trial in which the consumer drops the workaround (QA-092 to QA-096). A trial that fails is no verdict by itself. The remaining reason has to be named, since some workarounds are only partly the CRT's concern.

## 3. Rules for a verdict

Second version, 2026-12-25, after the owner's guidance.

### 3.1 One test

| Verdict | When |
| --- | --- |
| **pass** | the situation demonstrably arose, and the expected result was observed |
| **fail** | the situation arose, and the result differs |
| **invalid** | the situation did not arise. For example: the second program did not get the conditions under which it could inherit anything |
| **inconclusive** | crash or timeout of undetermined origin, or a result that varies |
| **not applicable** | the target cannot show it, with the reason |
| **reported** | the behaviour is recorded, not judged |

- Only *pass* counts as passed. Repetitions, their number and the limit of time are fixed beforehand.
- **Each test has to be seen failing** where a fault is known. For `keep` scenarios, which pass today, this needs a deliberately broken variant.
- Fresh system for each run, except where the sequence is the subject.

### 3.2 A solution

| Class | Scenarios | Rule |
| --- | --- | --- |
| **mandatory** | 52 | one failure excludes the solution, whatever else it achieves |
| **conditional** | 2 | mandatory wherever its condition holds |
| **preserve** | 6 | present behaviour with known users. A loss needs a decision by the owner *before* the evaluation |
| **proposed** | 14 | reported with reasons. Becomes mandatory only by a decision |
| **unresolved** | 22 | the solution states what it does |
| **quality** | 2 | measured and compared, no limit yet; [what, why, and when a number may become a limit](quality-attributes.md) |
| **trial** | 5 | result, and the reason that remains |

1. **No score, no compensation.** A foreign file overwritten is not outweighed by 50 passed scenarios.
2. **First x86_64 with one CPU, then every other target** ([working agreement](../AGENTS.md)).
3. **A condition** can be checked by anybody, has a reason, and is written down before the evaluation. Today there are two: a system that offers more than one way of linking the C library (QA-041), and a target whose compiler supports C++ exceptions (QA-059). **No class is changed after a result is known.** Who thinks that a failure should not count revises the expectation by the [procedure](architectural-tdd.md#when-an-expectation-is-revised), and all solutions are judged again.
4. **Correctness under simultaneous use is a guarantee** (QA-079 to 082, mandatory). **How well it scales is a quality.** A lost or mixed-up result is never a matter of speed, and a slow result is never by itself an error.
5. **Declaring is not acceptance.** For each open point a solution states its decision, limits and premises. The owner accepts, rejects or leaves it open. Until then it stays open, also if everything else passes.
6. **Quality does not buy off a guarantee.** But a guarantee that can only be met at a cost that excludes a supported system is a reason to go back to its foundation. That has to be decided openly.
7. **Combinations:** retained library, nested program, workers and abnormal end also occur together. Which combinations are needed depends on the solution and is part of its test plan.
8. **Cases that its authors did not know.** Some are drawn anew from upstream's history by the [protocol](evidence/adversarial-review/protocol.md) before the evaluation. Otherwise a solution can be fitted to the catalogue.

9. **[Compatibility of behaviour](behavioural-compatibility.md) is an invariant above all classes** (owner, 2026-12-27). *Preserve* covers known users; the invariant also covers legitimate behaviour that no scenario names. A solution brings its list of differences and of what is not known. No scenario and no verdict changes by this rule, so the suite keeps its version.

Passing everything is favourable evidence. It proves neither a correct nor a complete architecture.

### 3.3 Variants

Not separate scenarios, but forms in which a scenario is run where it can matter:

- target, byte order, word size; one or several CPUs (formerly QA-091);
- program linked anew or unchanged; the program's C libraries linked in the ordinary or the relative way;
- retaining library with one base for all, one for each opener, one for each task;
- same process, nested, separate process.

## 4. What the design showed about the foundation

A scenario forces a decision on one expected line. Where we could not write it, the foundation was incomplete.

### 4.1 Contradictions and gaps

| | Finding | Effect | Level |
| --- | --- | --- | --- |
| **1** | **The same act, opposite expectations.** A program that forgets to close a CRT library and one that keeps it for its driver do exactly the same (QA-009, QA-068) | *Isolation* can be required of both: the next program starts clean. The *end* cannot: whether memory comes back is open (AQ-06). The separation of findable and gone is what makes half of it decidable | 3, sharpens a known question |
| **2** | **The same call, two owners.** `malloc()` in a library can serve the library or the client, and so can `fprintf(stderr)` and `getenv()`. Nothing at the call shows which | Our principle 2 says: where nature does not settle the owner, its creation does. **Here creation does not settle it either.** "Memory belongs to the program" is settled for a program's own calls, not for those of a library (AQ-07, AQ-08) | **2**, principle 2 and kind 1 |
| **3** | **State can end too early.** See 4.2 | Condition 3 forbids that a program's state depends on *others letting go*. It does not say that it must last as long as the program. Our wording looked only at the late end | **2**, condition 3 |
| **4** | **Cost appears in no condition** | a solution could meet all six and be unusable (AQ-13) | 2, a criterion is missing, no condition contradicted |
| **5** | **Old programs.** The promises make no difference between programs linked before and after a change. A solution may have to | decides which scenarios can be required of unchanged binaries (AQ-14) | 3 |

**Proposed wording for condition 3**, since [examined and not recommended](contract-review.md#1-condition-3); the gap lies in condition 1: *what is promised to a run holds from its start to its end; neither others that hold on nor parts of it that end earlier change that.*

### 4.2 A group of faults that we had not seen (D-src, nothing run)

Programs can reach the C libraries in two ways. Linked in the ordinary way, all threads of a program work with one posixc base. Upstream also offers a relative way for programs (`relbases.o`, since `966097d4c0`): **each thread gets a base of its own**. Descriptors and memory are then passed on from the creator. This is not:

| State | In a thread's own base | Consequence, predicted |
| --- | --- | --- |
| `umask` | set anew; inherited only by children of `vfork()` and `exec()` | a program's `umask(077)` does not reach its threads: files get more rights than wanted |
| streams | `FILE` lies in the memory pool of the thread's base, which is deleted with the base | a stream opened by a thread and handed over points into freed memory after the thread ends |
| `fflush(NULL)` | goes through the list of one base | leaves out the streams of other threads |
| exit functions | list of the thread's own stdc base; only the program's end code runs a list | never called, if registered by a thread |
| `rand()`, `setlocale()` | field of the thread's own base | the thread does not see `srand()` or `setlocale()` of the program |

- **Reach: small, as far as we know.** We found no program that is linked this way, neither in the build files of AROS and contrib nor in our external sources. Upstream describes it as the way for programs whose threads use the C library. Mesa's drivers use the relative libraries too, but through the table of their own library, so this does not apply to them.
- By C and POSIX all this state belongs to the program. So the *owner* was settled, and the state still ends or splits with the *thread*.
- **It is a mirror of the original fault.** There, a base outlives the program. Here, it ends before it. In both, the life of a base stands for the life of a program (I).
- It was found by asking for each kind of state "what if a worker does it?", not from a report. It matters above all as a warning: *a base for each thread* is an obvious idea for a solution, and by itself it would bring these faults to every program.

### 4.3 What held

- Every one of the 204 items of the first version could be given a scenario or a reason. No seventh condition was needed for behaviour. **Limit:** the same people wrote conditions and scenarios.
- Isolation of the next program can be required everywhere, without a single open question about *whether*.
- The open questions gather in few places: what a library does for itself or for others (AQ-04, 05, 07, 08), what belongs to a program beyond its first process (AQ-02, 10, 12), and state shared with the Shell (AQ-01, 03).

## 5. Keeping it open

- **Numbers carry no meaning and are never reused.** Tags are free and overlap. No chapter structure is laid down, and the grouping can change without touching a scenario.
- **New knowledge enters through its source:** add the item to `trace.tsv`; then a scenario, or a reason why not. `render.py` refuses items without either, open scenarios without a question, and questions without a scenario.
- **A scenario changes** when its need is understood better. When an expectation changes from `open` to settled, the decision is linked.
- **A scenario is withdrawn** with its reason and stays listed.
- Whoever proposes a solution may propose scenarios, but may not change expectations in the same step.

## 6. How it moves with the other fronts

| Front | The catalogue gives | It receives |
| --- | --- | --- |
| [Principles](ownership-principles.md) | the cases in which they give no answer: AQ-04, 06, 07, 08, 09, 12 | settled expectations |
| Definition of a run | what it has to decide: AQ-06, 10, 11, 12 | start and end that tests can refer to |
| Binary interface | which needs are touched: AQ-07, 08, 14, 17, 20 | what can be required of unchanged programs |

**Most useful next** (I): AQ-12, then AQ-07 with AQ-08. The first settles what belongs to a program. The second decides whether "for itself" and "for the caller" can be told apart at all within the present interface. AQ-12 needs a decision; AQ-07 needs the reading of the binary interface that is already proposed.

**Later the same day** the questions were [grouped by principles](contract-review.md#2-what-the-questions-share), and AQ-12 was divided. The [binary interface](binary-interface.md) has been read since: AQ-07 and AQ-08 cannot be answered from it, they need a choice. [Can we begin to formulate alternatives?](readiness.md) says how to go on. Before any scenario is implemented, the owner would have to decide on the proposed ones and on an order. None of this is started.

## 7. Limits

- **Coverage was judged from descriptions and names of tests,** and from the code of only a few. "Checks it" means that it claims to. Nothing was run.
- The needs come from software that we could read. Programs without source are present only as a question.
- The [quality attributes](quality-attributes.md) are described, not measured.
- One author wrote conditions, scenarios and expectations, and reviewed them. Errors common to all three do not show. Rule 7 in 3.2 is a remedy only for the later evaluation.
- Networking, wide characters, mathematics and formatting are left to the suites of upstream (QA-090). They are not part of the ownership of state.
- 104 is an accident of counting. It is no measure of completeness.
