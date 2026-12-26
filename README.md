# AROS CRT

Research, qualification and upstream contributions for the AROS C runtime (CRT), with emphasis on execution-context isolation, resident-library ownership, thread safety and lifecycle correctness.

## Motivation

A native resident library can retain the POSIXC base of its first client. When that program exits, another command in the same Shell may reuse the retained base, including state tied to the earlier program. This has been observed independently in Inference, Mesa/OpenGL and FreeType; similar ownership defects have also been addressed in other upstream libraries.

The aim is to resolve the underlying ownership and lifetime contracts in AROS, not to introduce a competing CRT or require applications to work around residency by expunging libraries.

## Status

Gate R0 is closed: the defect is reproduced on upstream AROS `d02e9b6ff6`, including the already merged CRT fixes ([results](docs/r0-results.md)). No fix for it has been implemented. Candidate patches for separate faults in libpthread are experimental and not qualified. Nothing has been submitted upstream. The architecture below is a hypothesis to qualify, not an accepted ABI or design; the AROS community is consulted before R1 starts.

## Documentation

- [Root-cause analysis](docs/root-cause-analysis.md)
- [Scope and the Inference workaround](docs/scope.md)
- [R0 results: before and after](docs/r0-results.md)
- [Upstream audit](docs/upstream-audit.md)
- [Thread-specific keys in libpthread](docs/pthread-keys.md)
- [Task storage restoration: history and evaluation](docs/task-storage-restoration.md)
- [Architecture and alternatives](docs/architecture.md)
- [Execution contexts](docs/execution-contexts.md)
- [Resident library lifecycle](docs/resident-library-lifecycle.md)
- [Compatibility and qualification](docs/compatibility.md)
- [Findings from the OpenAL port](docs/openal-findings.md)
- [C++ in resident libraries](docs/cxx-resident-libraries.md)
- [Roadmap](docs/roadmap.md)
- [Assessment by jonx of PomAROS](docs/community/jonx-pomaros-2026-12-24.md) and the [comment published on upstream #2100](docs/community/issue-2100-comment-draft.md)
- [Research decisions](docs/adr/0001-research-before-design.md)
- [R0 reproducers](tests/reproducers/r0/README.md) and [output layer test](tests/reproducers/r0/output-layer/README.md)
- [Reproducers from the OpenAL port](tests/reproducers/openal/README.md)
- [Original test plan](tests/reproducers/README.md)
- **[R1 results](docs/r1-results.md)**: restoring the storage slots, alone and combined; [who owns what a slot names](docs/slot-ownership.md); [alternatives compared](docs/r1-alternatives.md)
- **[Architectural basis, consolidated](docs/architectural-basis.md)**: start here. Need, sharing and duration as three responsibilities; conditions, determining questions, limits of the evidence
- **[External software and the CRT](docs/external-software-survey.md)**, **[whose is each kind of state](docs/state-ownership.md)**, and **[is the foundation mature enough?](docs/foundation-maturity.md)**: a search for counterexamples, ownership for 22 kinds of state, and which gaps block which decision
- **[What the workarounds say about the CRT](docs/workaround-patterns.md)**: five recurring families, the deficiency behind them, their cost, and what is not evidence
- **[Architectural test-driven development](docs/architectural-tdd.md)**: the method; with the [review of every expectation](docs/evidence/expectation-review/README.md) and of the [contract](docs/contract-review.md)
- **[Can we begin to formulate alternatives?](docs/readiness.md)**: the current assessment; with [the binary interface](docs/binary-interface.md) and [quality attributes](docs/quality-attributes.md)
- **[Architectural alternatives](docs/alternatives.md)** and their **[confrontation](docs/alternatives-confrontation.md)**: two references and four designs, on paper; none is chosen
- **[Can our method tell a good architecture from a bad one?](docs/meta-qualification.md)** Two evaluators, two real models, two rounds; and **[does our contract presuppose its own answer?](docs/circularity.md)**
- **[Rules for judgements](docs/judgement-rules.md)** and **[what a check of them showed](docs/rules-check.md)**: reliable for finding violations, not yet for granting merits.
- **[The space of alternatives, by responsibility](docs/responsibility-space.md)** and **[which questions must be decided first](docs/confrontation-questions.md)**: no architecture chosen.
- **[Variants of the contract](docs/contract-variants.md)**, four accepted for the confrontation, and **[six compositions](docs/compositions.md)**, [reviewed](docs/composition-review.md) twice; [first phase of the confrontation](docs/confrontation-results.md) and its [supplement](docs/confrontation-supplement.md), and [second phase](docs/confrontation-second-phase.md) done. **[Integrated assessment](docs/confrontation-assessment.md)**, which closes the conceptual stage.
- **[Decisions on the contract](docs/contract-decisions.md)** and the **[design of the first executable tests](docs/first-test-set.md)**: none chosen or ranked.
- **[First comparison](docs/qualification-1.md)** of upstream and R1 by [executable tests](tests/qualification/README.md): R1 repairs three, leaves two failing, brings three regressions. Neither is acceptable.
- **[Second comparison](docs/qualification-2.md)**: a library's own file and its clients' files. No form of the test library keeps all its promises on either system.
- **[Third comparison](docs/qualification-3.md)**: current posixc.library and the published release of deadwood2's line as [reference models](docs/reference-models.md). That line keeps what upstream loses and the reverse; nothing is chosen.
- **[T10 and T09](docs/qualification-4.md)**: a nested program, and what `exec()` hands on. Two guarantees of `exec()` fail on every system tested.
- **[T05, T06, T13, T17, T19](docs/qualification-5.md)**: threads at the end of a program, descriptors in simultaneous use, memory between library and client, start state.
- **[T20 to T27, baseline B1, repair of `close()`](docs/qualification-6.md)** and the [sheets of the three lines](docs/proposals.md): threads, keys, several clients, what a program leaves behind; is the set enough to compare?
- **[Run the suite](docs/run-the-suite.md)** yourself
- **[Prototype R.1](docs/prototype-r.md)**: design, predictions and progress of the first experiment; [results](docs/prototype-r-results.md); the second: [M.1](docs/prototype-m.md), [results](docs/prototype-m-results.md)
- **[Versions of suite and bases](docs/suite-versions.md)** and **[maturity of the suite](docs/suite-maturity.md)**: what our instruments can and cannot tell; [assessment of a first release](docs/release-assessment.md)
- **[Is the qualification enough?](docs/coverage-review.md)** Coverage of all 106 scenarios [by responsibility](docs/qualification/coverage.md), and the tests that are still missing. The [roadmap](docs/roadmap.md) was replaced on 2026-12-26.
- **[Architectural qualification](docs/qualification-suite.md)**: what any solution must achieve, as 100 traced scenarios and 21 open questions. A design; nothing implemented
- **[Adversarial review](docs/adversarial-review.md)** of the common cause and the responsibilities, with the present wording of the six conditions; **[principles for unusual runs](docs/ownership-principles.md)**
- **[Ownership and lifetime in the current model](docs/ownership-lifetime-foundation.md)**: inventory, diagnosis, invariants, our propositions put to the test, conditions for a contract; and its [second-order review](docs/foundation-review.md): what decides the contract, what can wait, what escapes us
- **[What resident libraries need from the CRT, and what it promises to programs](docs/crt-uses-and-guarantees.md)**: legitimate uses of the present model, guarantees and where they are carried out, by reading only
- Proposals for the owner: [roadmap assessment](docs/roadmap-assessment.md), [roles of the architectures](docs/architecture-roles.md)
- [Contracts by layer](docs/crt-contracts.md) and [reused storage slots](docs/task-storage-slots.md)
- **[Register: qualified, experimental, inconclusive, suspended, refuted](AI_context/register.md)**
- [Current state and issues](AI_context/current_state.md)

## Scope

The defect is to be fixed at its root cause in AROS, independently of any consumer. Inference is where it was found, and serves only as a regression reference; see [scope](docs/scope.md).

DOS program execution, genmodule, task.resource, POSIXC/STDC/STD C I/O, pthread hooks and TLS, and the boundaries between them. Native AROS lifecycle and ABI compatibility come first; no external platform dependencies. Hosted x86_64 is the initial evidence target, with i386, m68k (big-endian), ARM/AArch64 and SMP qualification planned.

## Upstream

The target is [AROS](https://github.com/aros-development-team/AROS). This repository records evidence, design decisions, tests and isolated candidate patches; it is not a forked runtime distribution.

Original project material is MIT licensed. Imported AROS material and upstream-derived patches retain their applicable licenses and notices.
