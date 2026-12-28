# Working agreement

This project aims to improve upstream AROS, not replace its CRT. Begin with docs/root-cause-analysis.md, docs/upstream-audit.md and docs/roadmap.md; treat AI_context/current_state.md as the checkpoint and AI_context/register.md as the overview of what is qualified, experimental, inconclusive, suspended or refuted.

- Distinguish observations, source-derived hypotheses, proposed designs and qualified results. No completion claim without evidence.
- Pin upstream revision, SDK, toolchain, image, target, CPU count and all applied patches for each experiment. Prefer a matched SDK/image from aros-sdk.
- Reproduce the original failure and a negative control before changing behavior; retest with a current CRT including #2587 and relink absolute-startup clients.
- Open or update no pull request against upstream until every problem in it is precisely identified, its cause demonstrated, the solution defined and agreed with the project owner, its qualification finished, and the owner has given explicit authorization for that pull request. Approval of an investigation, an experimental implementation or a qualification is not authorization to open one. Comments and any other interaction with upstream AROS or its contributors also need explicit authorization. This does not restrict this repository: see "Upstream and this repository".
- A patch is not qualified while it has a regression of its own or while a failure in its tests has an undetermined origin. x86_64 with one CPU is the primary reference; every other target must also be free of regressions. Independent patches are desirable, but come after a correct design and the absence of regressions.
- Audit prior art and active upstream work. Do not submit or combine unrelated changes, or silently modify other repositories.
- Preserve native AROS conventions, public ABI, vector offsets, existing ownership contracts and library lifecycle. Propose any contract change explicitly before implementation; discuss with upstream maintainers.
- Design endianness-agnostic and pointer-width-agnostic code; do not assume x86 ordering, atomics or TLS behavior. Verify UP and SMP separately.
- Keep tests bounded, with logs of expected versus actual outcomes; use isolated hosted guests or QEMU. A timeout, crash or skipped test is not a pass.
- Original project material is MIT; preserve original upstream license and notices in derived files and patches. Do not duplicate third-party source unnecessarily.
- Document findings, alternative solutions, limitations, and follow-up issues; update current_state and roadmap after each evidence gate.

## Upstream and this repository

Permanent, set by the project owner on 2026-12-25.

- **Upstream AROS:** every pull request, comment, issue or other submission needs the owner's explicit authorization, each time.
- **This repository:** commit and push investigations, evidence, tests, candidate patches, inconclusive results and limitations regularly, without asking each time. A stage ends with its documentation updated, committed and pushed, so that a later session or agent does not repeat it. Do not leave evidence only in `.work/` or on one machine.
- The repository is public. Never commit credentials, personal data, or private messages and contributions of third parties without their consent; keep those in the ignored `.work/drafts/`. (The messages of jonx in `docs/community/` are cleared by the owner.)
- Keep the classes of [AI_context/register.md](AI_context/register.md) apart: qualified and accepted; demonstrated causes; experimental or candidate; inconclusive; pending or suspended; refuted or discarded, with the reason. Update it whenever an item changes class.
- Keeping a candidate here does not accept it as the solution. Small candidates are patch files in `patches/`, with their state in its README. Larger or unfinished implementations go on a branch named `candidate/<subject>` or `experiment/<subject>`, listed in the register, and reach `main` only when their maturity allows it.
- Suspending a front is a decision about priority, not abandonment: record what is known, what is missing and how to resume.

## Principle of investigation and development

Permanent, set by the project owner on 2026-12-25. Neither upstream nor our own code is an oracle of correctness: both meet the same technical and experimental rigour. The aim is not to preserve existing behaviour, defend earlier decisions or make tests pass, but to understand the problem well enough to propose the architecturally right solution. Understanding comes before speed of delivery.

1. Find the root cause. Keep symptom, mechanism and consequence apart.
2. Derive the expected behaviour from specifications, API contracts and the system's architectural invariants, and name the source. What the code does today is not a specification.
3. Treat every implementation, ours included, as a hypothesis open to revision.
4. Consider alternatives before settling on an approach, and record why they were rejected.
5. Confront hypotheses with independent tests: concurrency, life cycle, failures, resource use and portability.
6. A failure that upstream already has is not acceptable for that reason. Comparing with unchanged code shows who introduced a failure, not that it may stay unexplained.
7. A test suite that passes entirely is not sufficient evidence of a correct architecture.
8. Separate demonstrated facts, hypotheses, limitations and open questions.
9. Use what is already known, above all what contradicts the current hypothesis. Before a comparison of alternatives or an architectural decision, go through the earlier candidates, open questions, audit entries and issues, and state for each whether it is used, rejected with a reason, or open. When another implementation is read, ask who depends on a mechanism and what it guarantees, not only whether it exists. (Added 2026-12-25; the case behind it is in [the roadmap assessment](docs/roadmap-assessment.md#what-we-already-knew-and-did-not-use).)
10. A workaround does not remove the underlying defect; where its causal link to the defect is demonstrated, it is additional evidence of it. Software that works because it compensates is no evidence that the problem does not exist. Keep apart the visible manifestation, the architectural cause, the mechanism that prevents or masks it, and the cost and responsibility passed to the consumer. Ask whether workarounds that look independent answer the same deficiency. The aim is to understand what makes them necessary, not to build them into the solution. (Added 2026-12-25; first applied in [what the workarounds say](docs/workaround-patterns.md).)
11. Architectural test-driven development: the [method](docs/architectural-tdd.md) guides the evolution of the architecture, and does not only check it afterwards. The unit is the coherence of the whole contract, never a single test. (Added 2026-12-25.)
    - Ground an expectation and make it verifiable before testing it. Keep grounded expectations, predictions, open questions and experimental results apart.
    - *Red*: an executed, valid test shows that a grounded guarantee is violated. It may show a fault of the system or a wrong expectation. *Green*: all applicable guarantees are shown, not only the one that started the change. *Refactor*: the architecture is refined, the guarantees stay.
    - Legitimate behaviour that AROS already offers belongs to the guarantees.
    - An expectation is revised with a reason, on record, and separately from the change that would satisfy it.
    - Qualification is independent of mechanisms. Declaring a limitation is not its acceptance. Principle 7 stays in force.
12. Compatibility of behaviour is an invariant across the project, for our corrections and for the definitive architecture. No change may remove, restrict or alter a legitimate behaviour of classic AmigaOS or a valid extension of AROS as a consequence of correcting a defect, written down or not. Each change says what can be observed to differ, also in cases that worked, compares with the unchanged base and where possible with AmigaOS, is no wider than the defect, and names what is not known. Uncertainty goes to the project owner; a suite without regressions is no evidence that a behaviour is kept. Without a way that can be shown to be compatible, the historic behaviour stays and is documented. [Wording, procedure and application](docs/behavioural-compatibility.md). (Added 2026-12-27.)
13. Our criteria are grounded contracts, applicable specifications, compatible behaviour and our invariants. AROS as it is serves as an experimental reference; external pull requests are sources of knowledge, evidence and alternatives. Neither decides how our architecture works. Preserving legitimate behaviour does not mean reproducing internal mechanisms, limits or historic defects, and a solution of our own needs no proof that others are worse. Compare only where it helps to ground, simplify or qualify our proposal. (Added 2026-12-27.)
14. What earlier runs left behind is never part of an accepted baseline. A measurement keeps legitimate residents and orphans apart, and shows both growth and actual recovery. (Added 2026-12-27.)
15. Each result names the environment it comes from, and claims no more than that can show. Four classes, none of which stands in for another: on the build machine; AROS with one CPU; AROS SMP in emulation; AROS SMP on physical hardware. Keep apart what emulation showed, what only reading the code says about locking and memory order, what the emulation can not show, and what needs hardware. A run counts for several CPUs only if it shows which CPUs were used. The same holds for performance and scaling, with the configuration of each campaign. Results from emulation are not worth less for that; the reservation stays on record for the final evaluation of M and does not by itself stop the present steps. [Classes, limits and present state](docs/validation-environments.md). (Added 2026-12-28.)

If the investigation shows that our first approach or upstream's is inadequate, reconsider it, whatever effort has gone into it.
