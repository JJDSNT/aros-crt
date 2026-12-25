# Current state — 2026-12-25

**Gate R0: closed.** Scope is fixed in [docs/scope.md](../docs/scope.md).

- [R0 results](../docs/r0-results.md): the defect is present in upstream `d02e9b6ff6`, with #2587 and relinked programs, and does not come from the hosted file layers.
- [Upstream audit](../docs/upstream-audit.md); [history and evaluation of task storage restoration](../docs/task-storage-restoration.md).
- The new SDK pair `2026-12-22-d02e9b6ff6-gcc10.5` is `current` in aros-sdk since 2026-12-22.
- **R1:** experiment done on 2026-12-25, see below. No solution chosen or implemented.

- **New evidence from the OpenAL port**, 2026-12-24: [findings](../docs/openal-findings.md) and [C++ in resident libraries](../docs/cxx-resident-libraries.md). Recorded for the resumption; nothing was implemented. New issues: [ISSUE-0005](issues/ISSUE-0005.md) (C++ life cycle), [ISSUE-0006](issues/ISSUE-0006.md) (pthread storage of foreign tasks).

- **ISSUE-0006 in progress**, 2026-12-25: the first patches are superseded by a [rework](issues/ISSUE-0006.md), experimental and not qualified. The order of submission is suspended; no pull request is authorized.
- **[Contracts by layer](../docs/crt-contracts.md)**, 2026-12-25: what Exec, task.resource, genmodule, pthread, posixc and dos.library each guarantee, assume or lack. No layer is chosen yet. Retention became more harmful with upstream `5e0716c030`: a retained base now flushes foreign files and gives wrong permissions to other programs' files.
- **New:** [ISSUE-0007](issues/ISSUE-0007.md) (reused storage slots), [ISSUE-0008](issues/ISSUE-0008.md) (stale parent base; #2904 confirmed on m68k), [ISSUE-0009](issues/ISSUE-0009.md) (two handlers for one device; explains `fd_concurrent` on AArch64).
- **R1:** our findings and the question about the contract of slots were [published on #2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8058495976) on 2026-12-25, with the owner's authorization. **Discussion in progress**: deadwood2 and Kalamatee answered on 2026-12-25 ([evaluation](../docs/community/issue-2100-discussion.md)). **Owner's direction, 2026-12-25:** aligned with Kalamatee: keep the current model, define ownership and lifetime; no per-opener conversion; no further comment until we have something new. Until the owner decides: no new implementation, no R2, no change of the gates, no further upstream comment.
- **ISSUE-0005 (C++)** is an independent front in the roadmap, not started.
- Upstream PR #2904 (2026-12-24) changes the per-task base code of genmodule: see the [audit](../docs/upstream-audit.md#update-2026-12-24).

- **[Architectural foundation](../docs/ownership-lifetime-foundation.md)**, 2026-12-25, at the owner's request: inventory, diagnosis, invariants, 16 entries of earlier propositions confronted, conditions C1 to C11 for a contract, gaps G1 to G13. Analysis only: it changes no plan, starts no experiment and chooses no mechanism. 
- **[Second-order review](../docs/foundation-review.md)** of it, 2026-12-25: five determining questions, what can wait, what we cannot formulate yet. By reading only; plan unchanged.
- **[Uses and guarantees](../docs/crt-uses-and-guarantees.md)**, 2026-12-25, two surveys by reading only: 28 of 49 resident modules need no CRT state; promises "at program exit" are partly carried out at "last close"; legitimate sharing found lies within one run. Question 3 to be reworded, questions 6 and 7 added. Plan unchanged.
- **[Architectural basis, consolidated](../docs/architectural-basis.md)**, 2026-12-25: **read this before the three texts above.** Three distinctions (function or state, contents or object, run or object) are separate responsibilities that meet in one act; five conditions, five ordered questions; external software is the gap that could overturn it. No solution preferred, plan unchanged.
- **[External survey](../docs/external-software-survey.md), [state and ownership](../docs/state-ownership.md), [maturity](../docs/foundation-maturity.md)**, 2026-12-25, by reading only. No counterexample in a chosen sample, which is no proof; the hypothesis now concerns state *of a program* only, and "run" is redefined. 15 of 22 kinds of state have a settled owner. The problem can be stated as a working basis; a mechanism cannot be chosen yet (G-run, G-compat, G-feasible, G-arch). Criteria of sufficiency are in the last text. Roadmap, experiments, implementations and upstream stay suspended.
- **[What the workarounds say](../docs/workaround-patterns.md)**, 2026-12-25, by reading only, after the owner's principle on workarounds (AGENTS.md, 10). Five families; four answer one deficiency (the owner of CRT state is inferred and cannot be stated), the fifth another (only a program has an end). Interpretation, not yet tested on other cases. New: a group of modules as owner; IntelGMA hands CRT bases on after its program ends.
- **[Design of the qualification suite](../docs/qualification-suite.md)**, 2026-12-25, design only: [catalogue](../docs/qualification/catalogue.md) (edit the TSV files, then run `render.py`), [questions](../docs/qualification/questions.md). **First delivery done** (method, AGENTS.md principle 11; [review of the expectations](../docs/evidence/expectation-review/README.md): 53 grounded, 21 assumptions, 25 open; [review of the contract](../docs/contract-review.md); rules of acceptance). **Decided by the owner, 2026-12-25:** first delivery accepted; condition 3 unchanged; the addition to condition 1 stays a proposal (since [reworded](../docs/contract-review.md#14-responsibility-authority-carrying-out)); principles D and E not adopted; the proposed guarantees wait. **Second delivery done:** [binary interface](../docs/binary-interface.md), [quality attributes](../docs/quality-attributes.md), and an integrated assessment, [Can we begin to formulate alternatives?](../docs/readiness.md): formulating and confronting on paper yes, choosing no. **Waits for the owner:** whether to begin that confrontation, and by the rules in section 5 there. AQ-07 and AQ-08 need a choice, not more reading. Do not implement or run tests, do not change the roadmap.
- **[Adversarial review](../docs/adversarial-review.md), [principles](../docs/ownership-principles.md), [maturity, second version](../docs/foundation-maturity.md)**, 2026-12-25, by reading only: **read these first.** 41 new cases chosen by rule, protocol published beforehand. The common cause is reworded (no rule from what the owner follows; a declaration is not required). Six conditions. Findable and existing are separate ends. Stating the problem and the 15 owners can be sustained; the rule for a run can be proposed to the owner; a mechanism still waits for G-feasible, G-compat, G-arch. Everything suspended stays so. Next: the owner's assessment.
- **[Alternatives](../docs/alternatives.md) and [confrontation](../docs/alternatives-confrontation.md)**, 2026-12-25, on paper only, protocol and descriptions committed first. References: contract only, minimal corrections. Designs: RUN, DECLARED, OPENER, PROCESS. **Nothing chosen or recommended.** Main result: state is found through who is running or through the door used, and a library that says nothing cannot be served in both roles. Four contract decisions are needed before a choice (section 5). **Next:** those decisions by the owner, an independent reader, then the combination of RUN and DECLARED by the same protocol. Implementation, tests, roadmap and upstream stay suspended.
- **[Meta-qualification of the method](../docs/meta-qualification.md) and [circularity](../docs/circularity.md)**, 2026-12-25, by reading only, first of two deliveries. The method discriminates between two real models and three pairs of revisions, but is not safe with one evaluator and source alone. The first confrontation marked the same weakness unequally in favour of RUN; its judgements are unchanged. The owner accepted this delivery. [Revised rules](../docs/evidence/meta-qualification/rules-proposal.md) are proposed, not applied; after the decision a limited check of the rules is intended. **The second delivery (space of alternatives, combinations, open questions) waits for the owner's authorization.**
- **[Rules for judgements](../docs/judgement-rules.md), consolidated and [checked once](../docs/rules-check.md)**, 2026-12-25, by reading only, two fresh evaluators of two model families. Five of six criteria hold. Reliable for *violates*, not yet for *meets*. D1 and D2 accepted with changes by the owner. **The meta-qualification is concluded for conceptual exploration only**; the method is not fully qualified and not enough for a choice of architecture. **Second delivery done**, on paper: [space by responsibility](../docs/responsibility-space.md) (built three times separately), [questions to decide first](../docs/confrontation-questions.md) (V1 silent libraries, V2 when a run ends if parts survive, V3 old binaries), [16 judgements by two evaluators](../docs/evidence/alternatives-2/results/comparison.md). Accepted by the owner, with M1 and M2 ([wording](../docs/judgement-rules.md#m1-and-m2)); V3 (binaries not linked again) withdrawn as variant and precondition. [Four contract variants](../docs/contract-variants.md) accepted for the confrontation; [six compositions](../docs/compositions.md) defined and **[reviewed by two readers](../docs/composition-review.md): 95 findings; the common base was a premature convergence.** Wording and presuppositions corrected. S1 to S10 decided and worked in, short second reading done. **[First phase of the confrontation](../docs/confrontation-results.md) done:** mandatory guarantees separate the six little; 24 of 26 agreed violations come from the present system; AC2 contradicts CS5. **Waits for the owner:** the open answers N1 to N5, one rule, whether AC2 stays, and the second phase, which is **not authorized**. When the contract is consolidated, scope.md, QA-102 and QA-007 have to be [reconsidered](../docs/contract-variants.md#8-decisions-and-what-waits-for-the-consolidation-of-the-contract). No variant or architecture chosen. The check also gave four new observations about the sources (its section 7), not run.

## Resuming

Start with the [register](register.md): every item with its maturity. Then the [roadmap](../docs/roadmap.md) and [ISSUE-0002](issues/ISSUE-0002.md).

**R1 experiment done, 2026-12-25.** Read in this order: [results](../docs/r1-results.md), [slot ownership](../docs/slot-ownership.md), [alternatives](../docs/r1-alternatives.md), [roadmap assessment](../docs/roadmap-assessment.md).

Decided by the owner on 2026-12-25: close the pthread front with two measurements; suspend ISSUE-0005, 0007 and 0009; run R1 locally; next goal is enough confidence to contribute to #2100 again, naming jonx. No implementation, pull request or comment before a joint decision.

The formal revision of the [roadmap](../docs/roadmap.md) waits for the discussion on #2100 (owner, 2026-12-25): do not redefine the gates and do not start R2. Reflection and recording knowledge go on.

Waiting for the discussion on #2100, then for the owner: the direction for program runs; the [roles of the architectures](../docs/architecture-roles.md).

Rules for a new finding (proposed by us, in use): it enters the critical path only if it blocks the correction, invalidates its validation or changes the choice between alternatives; prediction, refutation and limit are written before the experiments; a fault shown to lie outside a patch, and not made worse by it, stops blocking it.

The owner's guidance behind this (2026-12-25): relate each finding causally to the original problems; do not assume every fault must be corrected now; define when an investigation ends; keep independent problems resumable; review regularly whether the work approaches the original goal.

Working data on the owner's machine, not needed to read the results: `.work/pthread-keys` (source branches, builds, full guest logs), `.work/wt-x64-5e07` and `b-x64-5e07` (C libraries of `5e0716c030`; the full build was stopped in Mesa), `.work/wt-m68k-2904` and `b-m68k-2904`.

Infrastructure notes, separate from the CRT findings:

- Hosted guests stall on large files in an overlay: [ISSUE-0004](issues/ISSUE-0004.md).
- AROS `configure` rewrites `crosstools/x86_64-aros-uname` inside a pair it is configured against.

## Earlier state, 2026-12-21


Project initialized with source-based diagnosis and upstream references. No upstream changes or implementation, build, or runtime qualification performed in this repository.

Original failure documented in [Inference ISSUE-0029](https://github.com/JJDSNT/aros-inference/blob/e2-model-query/AI_context/issues/ISSUE-0029.md). Independent upstream reports #1699 and #2100 support the mechanism. #2587 merged after the original test pair: first retest priority, not evidence of full resolution.

Next: R0, reproduce on current paired SDK/image and freshly linked clients; compare original behavior, capture identities and resource ownership; update issue evidence. Owner's direction is root-cause correction upstream rather than a competing CRT. Exact architecture remains open.

Open investigation items:
- [ISSUE-0001](issues/ISSUE-0001.md): baseline and residual fault.
- [ISSUE-0002](issues/ISSUE-0002.md): program execution identity and bindings.
- [ISSUE-0003](issues/ISSUE-0003.md): resident CRT ownership and workers.

Use [roadmap](../docs/roadmap.md) as gate tracker.
