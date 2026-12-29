# Index of the documents

By subject. For an overview begin with the [README of the project](../README.md); for the present state with [current state](../AI_context/current_state.md). *Older texts are kept as they were written; where they differ, the [decisions](contract-decisions.md) and the newest evaluation count.*

## State, decisions, plan

- [Decisions on the contract](contract-decisions.md); [first decision on the research](adr/0001-research-before-design.md)
- **[Purpose](purpose.md)**
- **[Roadmap](roadmap.md)**; earlier ones: [2026-12-26](roadmap-2026-12-26.md) with [its assessment](roadmap-assessment.md), [2026-12-21](roadmap-2026-12-21.md)
- [Register by maturity](../AI_context/register.md), [findings](../AI_context/findings.md), [open points](open-points.md), [pending matters](pending-matters.md)
- [Scope](scope.md), [compatibility](compatibility.md)
- **[Which duty belongs to whom](responsibilities.md)**: the whole architecture after the experiments, begin here. With it [who leaves last](who-leaves-last.md), threads that outlive their program; [what only exec knows](what-only-exec-knows.md), run on several CPUs; [on record, and given back](record-and-recovery.md), 1996 as a way of its own; [memory that outlives a library](memory-after-a-library.md), H1 in three; and [the end by `Exit()`, told by the startup code](exit-by-statement.md)
- **[What a demand for old binaries has cost us](what-binaries-cost-us.md)**: alternatives that are open again

## The organization under evaluation

- **[A coherent C library](coherent-crt.md)**: access, identity, state and the end of each. Begin here. [Rules of state](rules-of-state.md), basis of the experiment
- **[Slice 1](slice.md)**: design, predictions, results on four platforms. **[Slice 2](slice-2.md)**: what libraries need, two facts in one call. **[Slice 3](slice-3.md)**: what passes from one holder to another, with [how a transfer is said](transfer-and-loans.md). **[The three together](three-slices.md)**, and [rights before mechanisms](rights-before-mechanisms.md). **[Slice 4](slice-4.md)**: how things end, [how a library ends](slice-4-libraries.md), [`exit()` and `abort()` in a library](ending-a-program.md), [guidance after the slices](guidance-after-the-slices.md), [the inherited defects](inherited-defects.md), [form is not ownership](form-is-not-ownership.md), [the basis for the judgement](judgement.md), [closing the evolution](closing-the-evolution.md), and **[the original problem of #2100 on all four](issue-2100-revisited.md)**
- [The three lines compared, and a synthesis](convergence.md); [viability of the third line](viability.md); [form of the memory](form-of-the-memory.md); [a holder without memory](holder-without-memory.md)
- [Compromises to overcome](compromises-to-overcome.md); [loading is no ownership](loading-is-no-ownership.md); [who owns a block that changes hands](handed-on-contracts.md)
- History: [possible then, possible now](possible-then-possible-now.md), [1997](convergence-1997.md), [2013](precautions-of-2013.md). [Parallels in other systems](parallels-by-question.md)
- Criteria: [compatibility of behaviour](behavioural-compatibility.md), [what each environment can show](validation-environments.md)
- Loading: [circles in `lddemon`](lddemon-deadlock.md), [the classic contract](f69-classic-contract.md), [other models](f79-other-models.md)

## The problem and its causes

- [Root-cause analysis](root-cause-analysis.md), [R0: reproduced](r0-results.md), [upstream audit](upstream-audit.md)
- [Contracts by layer](crt-contracts.md), [execution contexts](execution-contexts.md), [life cycle of resident libraries](resident-library-lifecycle.md)
- Restoring slots: [history](task-storage-restoration.md), **[what the history teaches](task-storage-history.md)**, [plan](r1-plan.md), [results](r1-results.md), [alternatives](r1-alternatives.md)
- [Who owns what a slot names](slot-ownership.md), [slots that are used again](task-storage-slots.md)
- From ports: [OpenAL](openal-findings.md), [C++ in resident libraries](cxx-resident-libraries.md)

## Foundation: ownership and lifetime

- [Architectural basis, consolidated](architectural-basis.md): begin here
- [Ownership and lifetime in the current model](ownership-lifetime-foundation.md), [its review](foundation-review.md), [its maturity](foundation-maturity.md)
- [Uses and guarantees of the CRT](crt-uses-and-guarantees.md), [whose is each kind of state](state-ownership.md), [binary interface](binary-interface.md)
- [External software](external-software-survey.md), [what the workarounds say](workaround-patterns.md)
- [Adversarial review](adversarial-review.md), [principles for unusual runs](ownership-principles.md)
- [Contract of the life of tasks](task-life-contract.md), [review of the contract](contract-review.md), [memory handed to a library](memory-handed-over.md)

## Alternatives, compared on paper

*Concluded.* [Integrated assessment](confrontation-assessment.md): begin here.

- First ideas: [candidate directions](architecture.md), [alternatives](alternatives.md), [their confrontation](alternatives-confrontation.md), [roles of the architectures](architecture-roles.md)
- [Space of alternatives](responsibility-space.md), [questions to decide first](confrontation-questions.md), [variants of the contract](contract-variants.md)
- [Compositions](compositions.md), [their review](composition-review.md), [modified](compositions-modified.md)
- Confrontation: [proposal](confrontation-proposal.md), [first phase](confrontation-results.md), [supplement](confrontation-supplement.md), [second phase](confrontation-second-phase.md)
- [Three proposals: R, M, O](proposals.md)

## Method

- [Architectural test-driven development](architectural-tdd.md)
- [Can the method tell good from bad?](meta-qualification.md), [does the contract presuppose its answer?](circularity.md), [readiness](readiness.md)
- [Rules for judgements](judgement-rules.md), [a check of them](rules-check.md)

## Test suite

- [Run it](run-the-suite.md), [versions of suite and bases](suite-versions.md), [maturity](suite-maturity.md), [assessment of a release](release-assessment.md)
- [Design](qualification-suite.md), [catalogue](qualification/catalogue.md), [open questions](qualification/questions.md), [quality attributes](quality-attributes.md)
- [Coverage](qualification/coverage.md) and [its review](coverage-review.md), [independent review of T01 to T19](review-t01-t19.md)
- Test sets: [first](first-test-set.md), [second](second-test-set.md), [third](third-test-set.md), [fourth](fourth-test-set.md), [complementary](complementary-test-set.md)
- Results: [upstream and R1](qualification-1.md), [resources of libraries](qualification-2.md), [reference models](qualification-3.md) ([configurations](reference-models.md)), [T09, T10](qualification-4.md), [T05 to T19](qualification-5.md), [T20 to T27, B1, `close()`](qualification-6.md)

## Prototypes

- R.1: [design](prototype-r.md), [results](prototype-r-results.md)
- M.1: [design](prototype-m.md), [results](prototype-m-results.md)
- M.2: [design](prototype-m2.md), [results](prototype-m2-results.md), [directed checks](m2-directed-checks.md), [maturity](prototype-m2-maturity.md)

## Stage 4: structure of line M

- **[Design of part 1: who runs, and whose is it](design-part-1.md)**, **[its evaluation](evaluation-part-1.md)**
- **[Design of part 2: whose memory, and when it goes](design-part-2.md)**, **[results of its step 0](step-0-part-2.md)**, **[closing of step 4, and where step 5 begins](closing-step-4.md)**, **[step 5: the contract](step-5-contract.md)**, **[its investigation](step-5-investigation.md)**, **[costs, and the late pool](step-5-costs.md)**, [who pays?](pay-for-use.md), **[part 1 looked at again](part-1-revisited.md)**, **[where the record lives](where-the-record-lives.md)**, **[its refusals and its lifetime](record-room-and-life.md)**, **[limits of AROS that shaped our choices](limits-of-aros.md)**, **[who should be responsible](who-is-responsible.md)**, **[what `iet_RT` was](what-iet-rt-was.md)**, **[plain entries](plain-entries.md)**, **[starting again from the invariants](from-the-invariants.md)**, **[four questions to it](four-questions.md)**, **[rights, and how each of them ends](rights-and-their-ends.md)**, **[convergence with 1997](convergence-1997.md)**, **[its architecture as an alternative of today](resource-tracking-evolved.md)**, **[a common core](common-core.md)**, **[the right level](right-level.md)**, **[closing the C library](closing-the-crt.md)**, **[independent evaluations, compared](evaluation-1.md)**, **[is H1 a need?](ground-of-h1.md)**, **[the tracking of 1998, run](tracking-of-1998-run.md)**, **[whose duty, and where](duty-and-place.md)**, **[which failure needs which fact](facts-and-levels.md)**, **[identity and ends: is the account a client?](identity-and-ends.md)**, **[the same, tried in AROS](identity-in-aros.md)**, **[H4 corrected](h4-corrected.md)**, **[do both mechanisms become one?](one-mechanism.md)**, **[rule Q in the CRT alone](rule-q-in-the-crt.md)**, [other systems](other-systems.md), **[what to preserve, simplify, replace](preserve-simplify-replace.md)**, [evidence for a later discussion](evidence-for-discussion.md), **[results of the steps](part-2-results.md)**, [who has to close a base (question C)](openings-and-responsibility.md)
- [`norootrellibs`, seen from M](norootrellibs.md)
- [Proposal for the stage](stage-4-proposal.md), [what M needs from AROS](aros-guarantees-needed.md)
- [Who holds a block (S2)](s2-holders.md), [numbers of files (S3)](s3-numbers.md), [end of a library (S4)](s4-end-of-a-library.md), code that is nobody's program (S5): [tests](s5-tests.md), [results](s5-results.md)
- [m68k](a5-m68k.md), [real libraries, linked again](real-libraries.md), [two real libraries on M](real-libraries-2.md), [unloading without waiting](unloading-without-waiting.md)
- Evaluations: [end of 4B](evaluation-4b.md), [what is uncertain about M](evaluation-m-uncertainties.md), **[before the definitive implementation](evaluation-before-4c.md)**

## Toward the definitive implementation

- [Several processors, on paper](smp-design.md); [a first look at them](smp-observation.md), exploratory
- [Criteria for memory](retention-criteria.md), [memory within limits](memory-within-limits.md), [efficiency of the structure](structural-efficiency.md)
- [Processes without a CLI](processes-without-a-cli.md)

## Independent corrections

- [Slots](slots-repair.md), and [whether M depends on them](slots-and-m.md)
- [Thread keys](pthread-keys.md), [ISSUE-0006](../AI_context/issues/ISSUE-0006.md)
- [`libpthread` in libraries](libpthread-in-libraries.md)
- [Patches](../patches/README.md)

## Community and upstream

- [Published comment on #2100](community/issue-2100-comment-draft.md) ([earlier draft](community/issue-2100-comment-draft-2026-12-24.md)), [the discussion](community/issue-2100-discussion.md)
- [Assessment by jonx](community/jonx-pomaros-2026-12-24.md), triage of pull requests: [2026-12-26](upstream-prs-2026-12-26.md), [2026-12-27, 29 open ones](upstream-prs-2026-12-27.md#29-open-ones-second-reading)

## Tests and evidence

- Tests: [suite](../tests/qualification/README.md), [prototype M](../tests/prototype-m/README.md), [prototype R](../tests/prototype-r/README.md), [`libpthread`](../tests/libpthread/README.md), [reproducers](../tests/reproducers/README.md) ([R0](../tests/reproducers/r0/README.md), [OpenAL](../tests/reproducers/openal/README.md))
- [Evidence](evidence), a directory for each campaign
