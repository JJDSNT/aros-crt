# Decisions on the contract

Decided by the project owner. Each entry says what is settled, what is not, and what it changes. Conditions, catalogue, scope and roadmap keep their wording until the contract is consolidated.

## 2026-12-30: three observations on the trial for one file

Owner, on [the results](file-for-whom.md), while the suite was running. *To be recorded and made clear, without a new implementation.*

1. **Libraries that call each other:** the immediate client of a library is not necessarily the program that runs. Has the architecture what is needed to tell them apart, or is a relation still missing?
2. **An end that is blocked:** can the logical end of a right of access be separated from the physical release of the file, so that a program ends without waiting for a blocked operation?
3. **Numbers that pile up:** is it an unavoidable consequence of the guarantee against silent faults, or is there an alternative that fits our architecture and the conventions of AROS?

The solution for `umask()` seems to the owner to confirm the use of a statement of purpose. Whether the rest can be solved with the existing foundations, without compensating mechanisms, is to be evaluated: [the evaluation](after-the-file-trial.md).

## 2026-12-30: a trial for the purpose of one file

Owner, on [where a declaration is needed](purpose-of-a-resource.md). **No contract is changed; the new constant is experimental and no interface is approved.**

- **Dropped from step 5:** the general promise of a library, and the early return of memory. *The guarantee that is lost by it stays on the list for the audit of A5.*
- **Authorized:** [a trial for the statement about one file](file-for-whom.md), with the test library and our copy of `z1` only.
- **To be kept apart:** the right of access of the original client ends with him; a reference that was only lent answers with an error; an independent one, rightly acquired, is not made invalid by his end; an invalid descriptor never leads in silence to another file.
- **`umask()` is part of the trial:** does the statement naturally give a file made for a client his mask, and one of the library's own its own?
- Identity, context of work, purpose, ownership, permissions, right of access and duration stay independent. No compensating mechanism, no rule for `z1`.
- The results are to be deliberated on **before the sixth step begins.**

## 2026-12-30: the trial for K6 is taken as a base; the purpose of a resource on paper

Owner, on [the results](opened-or-asked.md). **H1 to H9 stay in force unchanged; H1 and H8 as proposed stay hypotheses.**

- **The trial for K6 is taken as an experimental base.**
- **Its cost for H5 is accepted for this phase only.** To be judged again in the consolidation, *above all on m68k, and with a view to the bytes lost to alignment.*
- **The condition on the memory of step 4 is met for C programs.** The other limits stay on record for the final audit of A5.
- **More lines than I had set are accepted:** simplicity of the architecture counts more than an arbitrary number.
- **The declaration of what a resource is for** is to be studied on paper. [The study](purpose-of-a-resource.md).

## 2026-12-30: the trial for K6 is authorized

Owner, on [who asked, and M](who-asked-and-m.md).

- **Authorized:** a trial of K6 in an experimental copy, with *who asked for the block* reconciled with *who opened the library.* Not to be widened.
- H1 and H8 as proposed stay hypotheses; the contracts in force are unchanged.
- To be seen: whether the guarantee comes back *without losing the simplifications of the fourth step.*
- **H5:** the effect of the larger allocation is to be put on record. *That there is no additional allocation does not by itself remove the problem.*
- **Agreed:** the process without a C library stays pending. F135 for numbers is a **known limitation, with an explicit refusal and no silent failure.**

*Predictions and trial:* [opened it, or asked for it](opened-or-asked.md).

## 2026-12-30: H1 and H8 as proposed are hypotheses; one allocation, M and F135 on paper

Owner, on the [clarifications](h1-h8-proposed.md). **Conceptual only: no wider scope, no trial.**

- The new wordings of H1 and H8 are **experimental hypotheses, not approved.**
- Allowed: to see *by reading* whether record and block can come from one allocation.
- To be judged: does memory by pairs bring back mechanisms of M that we had called unnecessary? The complexity that belongs to the guarantee is to be told from the one that an implementation adds.
- F135: the right of access to a descriptor is to stay independent of the general context of work, without unintended effects on other resources.

*Answer:* [who asked, and M](who-asked-and-m.md).

## 2026-12-30: three clarifications before H1 and H8 are touched

Owner, on the [study of the fifth step](what-a-resource-is-for.md). **No change of a contract is approved. No trial and no implementation is begun.**

- Allowed: proposals for the wording of H1 and H8, with the differences in guarantees and costs, and predictions for experiments.
- Asked first:
  1. Why would the receiver of a block have to become a holder of the *whole* memory? Is there a more exact way with the facts that the architecture knows?
  2. The purpose of a resource has to stay independent of the identity of the execution, the context of work, ownership and rights of access. Does the proposed act respect that?
  3. What new information is the name of a period, who answers for it, and does it double a duty that exists?

*Answer:* [clarifications, proposals and predictions](h1-h8-proposed.md). **H1 to H9 stay in force as they are.**

## 2026-12-30: the fourth step is taken as a base, its memory on condition; the fifth is studied on paper

Owner, on the [results of the fourth step](keeping-and-streams.md#6-results).

- **Taken as an experimental base.** The part on memory **on condition** that K6 is resolved or expressly deliberated.
- **The fifth step: a conceptual study, no implementation now.** With special attention to:
  - K6, keeping ownership, purpose and custody apart;
  - F135 for numbers, without harm to isolation;
  - which message is still missing for the second part of memory, and why the mechanism of the second step would not be enough;
  - how the purpose of a resource can be said in a natural way, *not tied to the form of the library and without compensating mechanisms.*
- The contracts in force stay. What is incomplete in the fourth step [is listed](keeping-and-streams.md#10-incomplete-for-the-audit-at-the-end-of-a5) for the audit at the end of A5.

*Answer:* [what a resource is for](what-a-resource-is-for.md). *For the owner to judge.*

## 2026-12-30: K6 is a regression not yet deliberated; no guarantee is dropped without a decision

Owner, on a case that the [fourth step](keeping-and-streams.md#a-regression-not-yet-deliberated-k6) foresaw and showed. *Reservations put on record. H1 is not widened, and the fourth step is not interrupted.*

- **K6 is a regression that has not been deliberated** ([F139](../AI_context/findings.md)): who gets a block of a library without having opened it loses a guarantee that the implementation before gave.
- That H1 does not expressly protect him **is by itself no reason** to give up a guarantee that was there.
- **To be examined at the right time, above all in the fifth step:** does telling apart whose a resource is, what it is for, and who has it in custody bring this guarantee back in a natural way, *without a mechanism that only compensates?*
- **The audit at the end of A5** confronts the joined implementation with the contracts in force **and with every guarantee shown before.** None is given up without an express evaluation and decision.

## 2026-12-30: the third step is taken as a base, the fourth is opened

Owner, on [one C library for each module](one-c-library-in-the-joined-build.md) and two questions about it. *For the experiment. No contract is changed, nothing goes upstream.*

- **The third step is the base for going on.**
- **A faster way to a client's results** is [noted for the consolidation](keeping-and-streams.md#5-kept-for-the-consolidation), and not looked into now.
- **The guarantees shown in the [trial with `FILE`](a-stream-says-whose-it-is.md) are taken over whole,** together with the correction of F137.
- **Accepted as an experiment:** a valid stream that was handed to another program may be used by it. *That is no transfer of ownership, and it does not make the resource live longer.* This answers F10 of the trial.
- **Numbers of files wait for the fifth step.** What a resource is for, whose it is, and who may use it stay three things.
- The plan stays; what was reached before is kept; this step is not made wider than it has to be.

[The fourth step](keeping-and-streams.md).

## 2026-12-30: the second step is taken as a base, the third is opened

Owner, on [who has opened what](who-opened-what.md). *For the experiment. No contract is changed, nothing goes upstream.*

- **The second step is the base for going on.** The results speak for the architecture: it fits the first step without changing its mechanism, and the relation has one keeper, `lddemon`.
- **The limits in H3, H6 and H8 stay explicit.** To keep in doubt is a temporary solution of the experiment, and does not fulfil the contracts.
- **H7** (a semaphore asked for under the `Forbid()` of a closing) is repaired now only if it stands in the way of the third step, or if that step makes it worse. Otherwise it stays on record for the consolidation.
- **Third step:** one C library for each module. State and results stay apart for each client, and the guarantees reached before are kept.
- Simplicity, independent responsibilities and the absence of compensations go on being what an architecture is judged by.

[The third step](one-c-library-in-the-joined-build.md).

## 2026-12-30: the ring is taken for the experiment, the second step is opened

Owner, on [ring, search, Slice 4](last-use-in-aros.md#4-ring-search-slice-4). *A choice of mechanism for the experiment. No contract is changed, nothing goes upstream.*

- **The ring tells the last use of a run in the experiment.** Grounds: right in the same cases as the search, no regression seen, better scaling, for little memory and complexity.
- **The search stays as an experimental reference** (`PLACES_SEARCH`, same source, same tests).
- **Limits of the evidence stay explicit:** hosted x86_64, one CPU; several CPUs only read; m68k only compiled. The gain in scaling was measured with an empty program. When a place is entered without a new run, both forms still look through the list.
- **A condition common to both:** when a task is removed by another, the last use is told under that one's `Forbid()`. Who hears it may not wait.
- **Second step:** the relation between holders and the libraries they have opened is kept in one place, with one question, so that its inside can be replaced in the sixth step. Who the holders are, whose a resource is, and what follows from an end stay apart. Limits of H6 and H8 are named. Predictions and what refutes them come before the code.
- A solution that only works by further compensations is not enough. The third step waits until the results of the second are judged.

[The second step](who-opened-what.md).

## 2026-12-30: the ring in an experimental copy of AROS

Owner. *Authorized as an experiment; no contract is changed, nothing goes upstream.*

- **First step of a joined build, and only this:** the ring, and telling the last use of a run. No room is reserved yet.
- **The ring is a candidate.** Whether it is needed is judged apart from the responsibility that it serves.
- To be shown: the run keeps its identity whichever task has its record; the end is told once and at the right moment; it goes with what `RemTask()` and `Forbid()` allow; simplicity and cost beside the alternatives already studied; no dependence on model J.
- Growth of allocations stays for the evaluation under H5. Temporary limits of H6 and H8 stay explicit.
- **Programs linked before do not decide the choice** (owner, same day, after the first runs). An old `libpthread` in a program makes false messages: that is on record, and is treated later. The alternatives are compared with programs linked with the new SDK, by coherence of the architecture, correctness, simplicity and cost. *That old programs do not fail silently* stays required.
- **Resumed after the disk was full** (owner, same day): only this step; ring, search and Slice 4 are compared by correctness, speed, scaling, memory and complexity. *No mechanism is chosen and no second step begun before we have deliberated.* The budget for a project is a guide, no order to delete what is of use; a safe margin on the host's disk is an obligation.

[The step](last-use-in-aros.md).

## 2026-12-30: the handing on of a record, and what stays marked

Owner, on [room and last use](room-and-last-use.md). *Contracts stay in force; AROS is not changed.*

- **What a resource is for** is said in our experimental libraries only. No public interface is defined.
- **The handing on of a record** is tried in the model of J. It has to keep identity and all relations, whichever task keeps the record.
- **Growth of existing allocations** stays on record, to be set against H5 later.
- **The last use of a run** has to be judged for the different kinds of life. The model does not show that it is right on several CPUs.
- **68k programs in the emulation** stay marked as a gap, with respect for what is particular to AmigaOS.
- **Room from birth is the last step** of a joined build: it shows whether that duty has a good place in the architecture or asks for changes elsewhere. Until then violations of H6 and H8 are named as experimental limits.

[The trial](handing-on-the-record.md).

## 2026-12-30: ownership is not to be said by the form of opening

Owner, on [the seven cases](relations-on-paper.md). *No contract and no code is changed.*

- **`norootrellibs` gets no new duties** for the ownership of blocks and files. That could bring back the historic tie between how a library is opened and whose its resources are.
- To note possible holders for the library as a whole is a legitimate simplification. It does not by itself remove the need to tell **what each block is for.** Ownership and custody stay independent.
- To be examined on paper: how room and information can be there at the right moment without new ways to fail (H1, H5, H6, H8); who knows the last use of a run; openings by hand and Mesa, *before a new interface is supposed to be needed*.

[The answer](room-and-last-use.md).

## 2026-12-30: seven cases on paper before a joined build

Owner, on [are the foundations enough?](foundations-before-closing.md). *No contract and no code is changed; H1 to H9 stay in force.*

- The proof on paper for the seven cases is agreed, **before** a joined implementation. It is to ground that build and the criteria for closing A5.
- A resource made for several clients does not by itself refute the architecture. It may show that a relation taken for singular has several participants.
- Specialized mechanisms are not by themselves architectural exceptions, if they follow from coherent principles and well placed duties.
- To be judged: not only whether each case can be represented, but whether access, keeping and giving back follow naturally and simply. No prior commitment to the mechanisms of M, the slices or J.

[The proof](relations-on-paper.md).

## 2026-12-30: what was forgotten does not go before what is rightly held

The owner's understanding, given as a question and confirmed by [the texts in force](what-is-forgotten-and-h1.md). *No contract is changed or widened.*

- For whom a resource was first made does not say how long it finally lives.
- Giving back what was forgotten does not prevail over keeping what still has legitimate holders. If A gives a block to B and H1 covers B, H1 is enough to keep it.
- Ownership, custody and duration stay independent of each other.

## 2026-12-30: a stream is asked whose it is, nothing else at the same time

Owner, after the [scopes of state](scopes-of-state.md):

- The trial with `FILE` is authorized, **limited to using what the object already keeps.** It is to show whether that preserves the identity of the resource in indirect calls between libraries, *with its validity and its time of life respected.*
- The fifth scope, a module's work for one program, seems coherent, since it joins two facts that are known. **It is still to be shown that its implementation does not bring a complexity out of proportion.**
- Numbers of files, state of clients and ownership of resources are kept apart. They need not be solved together.
- H1, the other contracts and AROS as published stay as they are.

[The trial](a-stream-says-whose-it-is.md).

## 2026-12-29: access to the C library and the organization of its states are two things

Owner, after [the results with `z1` and `png`](shared-opening-client-state.md#6-what-this-says); a study is authorized, no code and no contract:

- Sharing the opening is not enough. Access to the C library and the organization of its different states are to be independent of each other.
- For each kind of state its legitimate scope is to be named: module, run of the program, thread, single resource. **One wrong generalization is not to be replaced by another.**
- M's mechanisms are to be considered, and which information really has to be kept in indirect calls between libraries.
- The aim stays: earlier guarantees recovered, isolation kept, less cost, **without a new layer of compensations.** To be judged above all: does the separation make the implementation simpler, or does it only move the complexity elsewhere?

[The study](scopes-of-state.md).

## 2026-12-29: `z1` and `png` as builds of our own; what is forgotten stays a guarantee to recover

Owner, after [one C library for a module](one-crt-for-a-module.md#3-results):

- The trial with experimental copies of `z1` and `png` is authorized. System, contracts and official libraries stay as they are.
- The result is *first* concrete evidence that the convergence of M and the slices can give a simpler and more efficient implementation.
- **Sharing an opening of the C library is to be kept apart from sharing the state of the clients:** exit functions, locale, and any other state whose independence could suffer.
- **Composition is to be observed,** `png` and `z1` above all: do the responsibilities stay coherent in indirect calls?
- **Giving back what a client forgot stays a guarantee to be recovered. It is no architectural concession.**

[What was done](shared-opening-client-state.md).

## 2026-12-29: one C library for a module is tried; silence and lifetime stay open

By the owner, on [the study](for-whom-a-resource-is-made.md). **An experiment in the generated code of our test library only. H1 and all contracts are unchanged.** [Trial](one-crt-for-a-module.md).

- M's way, one opening of the C library for a module whatever its form, is tried as a concrete case of the [convergence](#2026-12-29-m-and-the-slices-may-converge-a-hypothesis-kept-open).
- **That silence means "mine" is an experimental hypothesis,** not a contract.
- **To know for whom a resource was made does not settle how long it lives,** above all in view of H1 and of other rightful holders.
- *Judged:* isolation, keeping of resources, cost of each further client, simplicity. The missing declaration does not have to be solved at the same time.

## 2026-12-29: "for me" or "for whom I serve" is asked of the resource

By the owner, on [form and responsibility](form-and-responsibility.md). **Conceptual study, no code, no contract changed.** [Study](for-whom-a-resource-is-made.md).

- The distinction is examined *at the resource*, not at the form of the library or the opening of its base.
- *To be seen:* whether the mechanisms of the slices and of M can already express it in one uniform way, keeping isolation without silent faults, the return of what a client forgot, the library's own resources, independence of `pertaskbase` and `peropenerbase`, and a simple implementation.
- Legitimate mechanisms of M need not be removed on principle. **No new interface before it is known whether the present information is enough.**
- *Aim:* an organisation in which the guarantees follow from the distribution of responsibilities, not from one exception after another.

## 2026-12-29: M and the slices may converge: a hypothesis kept open

By the owner. **For a later assessment. No change of direction or plan, no third experimental line, no return to M.**

- There need not be an absolute opposition between M and the new architecture. *Possible:* a convergence that keeps the organising principles of the four slices and takes up, selectively, mechanisms of M whose need and effect have been demonstrated.
- **To eliminate a mechanism of M is not an aim in itself.** What counts: whether the responsibility it meets is legitimate, where in the architecture it is placed, and how much complexity the guarantees need.
- *When the present gaps are better understood,* this is to be assessed by simplicity, coherence, guarantees, portability and cost of implementation.

## 2026-12-29: withdrawal as an experiment; no guarantee is given up for simplicity

By the owner, on [the seven libraries](seven-libraries.md). **Experimental results and contract decisions are kept apart; nothing here is a contract.**

- The three exceptions may be withdrawn *as a controlled experiment, not as a final decision*. Memory is measured with 1, 2, 4 and 8 clients.
- **Simplification must not let a library write silently into another client's file again.** That the real libraries studied do not show the case does not remove the gap.
- **A library with a base for each client and a file of its own is not contradictory.** To say so would give the form a meaning of ownership again.
- To be separated: organisation of data, context of work, access, ownership, duration, now gathered in `pertaskbase`.
- *Wanted:* isolation kept and resources given back rightly, however the library is opened, without rebuilding the complexity of M and without new compensations. Simplicity has to come from a better distribution of responsibilities, not from guarantees taken away.
- What contradicts the hypothesis is recorded as well.

## 2026-12-29: the seven libraries; form, ownership and lifetime are independent

By the owner, on [the declarations](declarations-on-paper.md). **Conceptual: no library is converted, no contract changed.** [Analysis](seven-libraries.md).

- The seven real libraries are studied *with a possible architectural simplification in view*, not only to recover former behaviour.
- **Hypothesis:** the duty to release a resource made for a client should not depend on whether the library has a base for each task. The form of the library, the ownership of resources and their lifetime stay independent dimensions.
- *For each:* what justifies `pertaskbase`; what is the library's and what is made for clients; which responsibilities the interfaces express already; whether one base keeps all legitimate guarantees without new compensations.
- The three exceptions of the experimental branch are to be *removed by a better distribution of responsibilities, if possible, rather than perfected*.
- Doing without `pertaskbase` there, with isolation kept and less memory, would be concrete evidence of progress over M.

## 2026-12-29: the declarations that exist; lost or unknown; the options of genmodule

By the owner, on [the two trials](base-and-name.md). **Conceptual; no new mechanism, no contract changed.** [Analysis](declarations-on-paper.md).

- Identity of execution, context of work, right of access, ownership and duration are to be kept apart.
- *What did M keep that the slices no longer do?* **What the system really does not know is not to be confused with what our implementation stopped keeping or considering.**
- Declarations and mechanisms that AROS has come first, with its historical conventions.
- No specific exception for each situation that is found.
- Can `norootrellibs`, `pertaskbase` and `peropenerbase` be kept to their legitimate purposes, and stop being compensations for problems of the CRT?
- The aim is not only to recover M's guarantees, but to see whether the new organization gives them *more naturally, uniformly and with less complexity*.
- **Simplicity of the implementation stays a criterion for the architecture.** If exceptions, auxiliary mechanisms or redundant checks multiply, the distribution of responsibilities is to be reconsidered before going on.

## 2026-12-29: two trials that observe; what a stale number is, and is not

By the owner, on [the right to use a file](rights-to-files-on-paper.md).

- **Two trials that observe may run,** with the code of the systems compared unchanged. *Of particular interest:* when the identity of who runs wrongly overrides the access that the base has already set. [Trials](base-and-name.md).
- **Two kinds of old reference are to be kept apart:** one that somebody keeps *after closing it explicitly*, and one whose right *should still be valid*. The system is not to be asked to deduce an intention that can no longer be observed.
- **Keeping numbers reserved stays a hypothesis** and is no decided solution; its consequences for legitimate operations have to be considered.
- No new mechanism and no decision on the contract is anticipated.

## 2026-12-29: a process that nobody spoke for, and the right to what it was handed

By the owner, on [step 4](plain-process-on-paper.md#8-for-the-owner). **An experimental direction, no contract.**

- A plain process has an identity and a state of its own, *when no other relation was declared*.
- Without a recognized right of access, the use of a descriptor of another context gives an error. It does not rest on an implicit loan that can endanger the system.
- **This does not forbid legitimate sharing, and it does not close F128 or F129.**
- Identity, right of access and duration of a resource stay apart. *A process can have an identity of its own and rightly use what was handed to it.*
- To be considered in the analysis of what is pending of T07: [first result](rights-to-files-on-paper.md).

## 2026-12-29: step 4 on paper; identity, rights and resources are dimensions of their own

**By the owner:**

- **Step 4 of A5, the plain process, may proceed, conceptually first.** [Result](plain-process-on-paper.md).
- **Hypothesis to be kept in view:** the identity of the execution, the rights on resources, and the identity and duration of the resources are distinct dimensions. *References:* Zircon, Plan 9, Linux; COM and NetWare where they help ([recorded](parallels-by-question.md#6-added-by-the-owner-identity-rights-and-the-resource)).
- **Nothing is to be imported:** no mechanism, no central infrastructure of ownership, no new interface. The interest is whether structures and conventions of AROS can give these principles a simpler form.
- The difference between a file, whose use the system mediates, and memory behind a pointer is to be respected.
- No contract in force is changed, the plan is not widened, no separate comparison is begun.

## 2026-12-29: access, ownership and lifetime are three questions; step 3 on paper

**By the owner:**

- **The right of access, ownership and lifetime of a resource are kept apart,** for memory and for files, *without presuming that both need the same mechanisms*. To be taken into the evolution of the architecture ([rules of state](rules-of-state.md#access-ownership-lifetime)).
- **The principle stays:** an invalid resource never leads silently to another one.
- **Step 3 of A5 (H1) may proceed, conceptually first.** No solutions in advance, no needless abstractions. [Result](h1-on-paper.md).
- What is pending of T07 stays on record; the order of the plan is unchanged.

## 2026-12-29: A4, the new organization is the direction

**By the owner,** on the [basis for the judgement](judgement.md):

- **The new organization goes on as the architectural direction.** *This is no final approval of the implementation of the four slices.* It takes the place of [line M](#2026-12-27-m-confirmed-as-the-direction) as the recorded direction.
- **No sufficient ground was seen to go back to M.** What M achieved stays the reference for the evolution.
- **Guarantees not yet tested are not to be counted as lost;** gaps that were found are not by themselves intrinsic limits.
- **The information that a guarantee needs is one thing, the mechanism that got and kept it another.** To regain a guarantee of M does not mean to regain its mechanism. T07 is the example: the implementation did not keep a fact that our own principles call necessary.
- **H1 stays in force** until there is an express decision to the contrary. A dated note in the release was authorized; the published code is not changed.
- **The purpose of the synthesis stands:** to take in, coherently, the knowledge and the guarantees of the earlier approaches, keeping legitimate duties and overcoming compensations of circumstance.
- **Next stage** to be prepared with evolution, consolidation and qualification kept apart: [plan of A5](closing-the-evolution.md). *Its steps are not authorized by this.*

## 2026-12-29: binary compatibility with compiled programs comes last

**By the owner:** at this stage we want to understand and judge the coherence of the organization. *Binary compatibility with programs already compiled is the last priority.* It must not shape decisions of architecture too early, nor lead to new compensating mechanisms. Incompatibilities are recorded and understood; **their resolution belongs to a later stage.**

**Not to fail silently stays in force, and is a different thing** from guaranteeing binary compatibility.

*How we read it:* the [decision of 2026-12-28](#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only) on programs of classic AmigaOS is not withdrawn; its time is later. **Changes of behaviour that also meet programs linked again are not binary compatibility** (F125, F128): principle 12 holds for them as before.

## 2026-12-29: two results of equal weight; no silent wrong behaviour; form is no ownership

**By the owner:**

- **T16 is recorded with both results alike:** linked again, the loss after `Exit()` falls by 99.6 %; linked before, it grows almost tenfold. *Merits of the organization and consequences of the experimental implementation are kept apart* ([cause](inherited-defects.md#8-t16-two-results-of-equal-weight)).
- **An incompatibility must not produce silently wrong behaviour.** *This asks for no full binary compatibility:* what is not served may be refused, but it has to be said.
- **The review of inherited defects** is to understand what each says about the order of duties. It is no campaign of corrections.
- **T07 to be thought over:** we seemed to give the form of an opening a meaning of ownership. [Answer](form-is-not-ownership.md): so it was. The options of genmodule stay; M's mechanisms do not come back.

## 2026-12-29: release authorized on a condition; guidance after the four slices

**By the owner,** [in full](guidance-after-the-slices.md): `experiment-1` may be published, source only, as a pre-release, once the way in which AROS builds its own compiler has been tried. The comment on #2100 needs its own word afterwards; no pull request upstream. *That the implementation has to be written anew is no longer taken as settled:* it follows from the judgement (A4). No contract is approved by this.

## 2026-12-29: the first experimental release shows a direction, not only what is settled

**By the owner:** an architectural preview need not be limited to policies that are finally agreed. `exit()` and `abort()` in a library both stay in it, with [behaviour, ground, differences, results and open questions](ending-a-program.md) written down. *Including them approves neither contract.* The implementation is not qualified, and the release says so. *(An earlier decision of the same day, to leave `exit()` out, is replaced.)*

Publication, and any word on #2100, still need the owner's authorization.

## 2026-12-29: abort(), and a stage before the judgement

**By the owner:** facts in `task.resource`, policy of ending in `stdc`: that distribution seems right. That unchanged AROS and the slice both stop does not make a stop legitimate. Limits of AROS are told apart from faults of the design; no forced interruptions, no change of classic contracts to suit the CRT. A guarantee must not rest on a fact that the system can not know (`fd.library`).

**New stage:** before the organization is judged, the defects set aside as inherited [are gone through again](roadmap.md#before-the-judgement-the-inherited-defects-again). No correction of AROS at large, no early qualification.

**Open for the owner, from [slice 4](slice-4-libraries.md):** may a library end its client by `abort()`, and by `exit()`? What is the default when a library's own thread aborts? `fd.library` required at the first number above 2? On which side to err with undeclared rights? What a plain process works for (F125).

## 2026-12-29: keep with caution, but not for ever; slice 4 opened

**By the owner:** the consolidation of slices 1 to 3 is satisfactory. **H1, H8 and the classic contracts of `dos` stay.**

- **Where rights can not be fully seen, resources are kept with caution,** *as long as that does not mean keeping them without end, nor takes a presumption of ownership for ownership.*
- **F113:** a promising direction. *No behaviour that exists is given up before it has been verified by experiment.*
- **`fd.library`:** its duty for unique numbers is legitimate. Whether it is required is judged by the coherence of the modules and the contracts of `posixc`, not by convenience.
- **Slice 4 may begin:** tell apart the return of `main()`, the logical end, the leaving of the code, the end of the threads and the release; who knows each, and who reacts. No complete qualification yet.

**What the first point asks of us, open:** with "opened or asked for" a block is kept until the last of those ends. *A program that never ends, a server for instance, and opened the library once, would keep it for good.* That is the case to be examined before any wording of H1.

**First results:** [slice 4](slice-4.md).

## 2026-12-29: rights before mechanisms; the memory of the vfork() child; F113 may be tried

By the owner, on the three slices together, whose evaluation is found favourable.

- **Child of `vfork()`:** memory shared with its parent program is *a direction well grounded* by the evidence.
- **`realloc()` replaces an object. That does not by itself transfer ownership to who calls it.** Keeping a library open, getting a reference of one's own and transferring custody are potentially distinct relations too. *The meaning given to existing operations is to be examined more precisely.*
- **The former approximation by who opened is not to be replaced by another one that is just as circumstantial.** G3, H1 and H8 are to express the rights that we want to keep, not the mechanisms at hand for them.
- **F113 may be tried as an experiment,** keeping classic DOS, and telling *the end of a loan* from *the actual destruction of the resource*.
- **To be examined:** the duties of `fd.library`, and the state doubled between `posixc` and DOS: legitimate duties, or new compensations?
- **The memory missing on AArch64 stays on record;** this step is no full qualification.
- To be consolidated before slice 4.

## 2026-12-29: how a transfer is said; the border of DOS; the three slices as one whole

By the owner.

- **The distinction of asking, handing over and transferring custody** seems fundamental for the consolidation of H1.
- **To be investigated: how a legitimate transfer could be expressed,** without presuming that a new interface is needed, and set against the archaeology and the parallels.
- **F113: studying the border of DOS is authorized,** above all the mechanisms that exist for the validity and the end of handles. *A new notification is not presumed to be the solution.*
- **DOS answers for the facts that are its own; the CRT answers for what follows from them for its resources.** Classic contracts stay, and DOS gets no duties that are specific to the CRT.
- **The planned experiments and the reduced matrix are to be completed,** and then what the three slices say together is to be consolidated, before the fourth: *the coherence of the organization as a whole, not only the success of its parts.*

## 2026-12-29: to ask in somebody's name, to hand over and to transfer custody are three relations

By the owner, on the first series of slice 3.

- **Three relations are to be told apart:** asking for something in somebody's name, handing a resource over, and transferring its custody. They may coincide, and are not equivalent.
- **G3 is to be reworded, if at all, from there.** Perhaps opening was only a circumstantial approximation of the right that was meant. **H1 and H8 are not changed yet.**
- **`vfork()`:** the contract originally meant, the historical adaptations, and a legitimate transfer of resources stay apart.
- **F113 deserves special attention:** do we confuse the *dynamic identity of the call* with the identity of, or the rights in, an *object acquired earlier*?
- **Different resources need no identical rules,** but coherent principles that let their contracts be expressed without artificial compensations.

## 2026-12-29: slice 2 is viable; slice 3: one principle perhaps, not one contract

By the owner.

- **The architectural viability of slice 2 counts as sufficiently shown.** Slice 3 goes ahead.
- **Memory that outlives a library, and memory that outlives a child of `vfork()`:** a common architectural principle is worth investigating, *without presuming that both have the same contracts.*
- **To be used above all:** what is known on H1, M.2, the layer of ownership, and the initiatives of 1996-97 and 2001-02.
- **That no program is known to depend on G3 must not by itself decide its rejection.** Its intention, legitimacy and coherence are to be understood, apart from the circumstantial limits of earlier implementations.
- **The aim is not to fit the contracts to the implementation,** but to find a coherent organization that can carry them, keeping the nature of AROS.

*Settles neither G3 nor H8 nor the heap of the child.*

## 2026-12-29: slice 2 on other targets, consolidated; slice 3 prepared; four questions stay open

By the owner.

- **A short matrix for slice 2,** using earlier evidence and with the checks of slice 1 that were still missing. Viability and full qualification stay apart; defects that AROS had before are no artificial blockers.
- **Consolidation** asks for the coherence of the modules, the compensations that lost their reason, and the borders of responsibility made clear.
- **The [four open questions](slice-2.md#76-what-this-says-and-what-it-does-not) stay on record and are not decided early to suit the experimental code.**
- **Without an architectural obstacle, slice 3 is prepared,** with what M.2, the layer of ownership, the archaeology of AROS and the parallels have taught.

*Settles no contract. Done: [results and consolidation](slice-2.md#82-results), [slice 3](slice-3.md).*

## 2026-12-29: slice 1 is viable, the new roadmap is in force, slice 2 begins

By the owner.

- **The architectural viability of slice 1 counts as sufficiently shown, within the limits stated.** Not a qualification.
- **The [new roadmap](roadmap.md) is in force.** The former one is kept as a record and a source of evidence.
- **Slice 2 begins.** It is to widen the organization and confront it with *what libraries really need*, using earlier investigations, the archaeology and fitting parallels; above all the real cases of Mesa and FreeType, and the new report on #2100.
- Access, identity, state and custody stay apart. **But the experimental decisions of slice 1 are no premises beyond question.**
- Matters of qualification stay on record, and do not hold up the investigation where nothing points to an intrinsic obstacle.

## 2026-12-29: viability is judged now, qualification later; classic behaviour is accommodated; the entrance to the project

By the owner, in four messages. No contract in force is changed; nothing leaves the experiment.

- **The slice goes to m68k, AArch64 and several CPUs,** x86_64 stays the architectural reference. Runs with several CPUs are exploratory and are not the qualification of AROS's own SMP.
- **Viability of the design is not qualification of an implementation.** Asked now: is there an intrinsic obstacle, or a duty wrongly placed? Faults of circumstance, faults AROS already has and known limits of SMP are recorded and classed, and do not necessarily block. The second activity has a time of its own. *Our addition, agreed:* the same local remedy in several modules counts against the design. Earlier evidence is used, not repeated.
- **`lddemon`:** what stays of the compensating mechanism (K4) has to be understood by the duty it really meets. Its set-up of libraries in its own context on m68k (AROS commit `6fc7c724`, 2014) is a deliberate match with AmigaOS and is preserved: *the context in which something runs is not the identity in whose name it is done.* The proposal accommodates classic behaviour, and does not change it for the needs of the CRT. [Carried out](slice.md#85-class-d-who-loads).
- **Old native binaries** that would work silently with the wrong state stay on record, by the [earlier decision](#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only), without a general duty of binary compatibility.
- **Roadmap:** a new version was proposed, *accepted since*; the former one is preserved as a record, with invariants, evidence and pending matters carried on.
- **README:** the entrance for those who have not followed the investigation: why the CRT is reorganized and how that relates to the history of AROS. Earlier results are kept as its heritage, and not shown as decisions in force where they have been overtaken.

## 2026-12-29: refute first, then build once; what a compensation that stays has to show

By the owner, in two messages. No contract in force is changed.

**Order agreed:** (1) try to refute the proposed organization, with nothing built in AROS: threads of a module with relative bases, a thread that outlives its program, `vfork()`; (2) write the rules for each kind of state, for deliberation; (3) build one complete slice on a new experimental branch **from unchanged AROS**, free of the contingent compromises of our earlier work and using all the knowledge of the three lines; (4) confront it with today's system and the three lines.

- Difficulties of the present implementation are not to be taken for intrinsic limits of the architecture.
- G2, G3 and the other questions of contract stay open. The convenience of an implementation does not decide which guarantees are legitimate.
- What is sought is a coherent continuation of the evolution of AROS itself.

**The criterion for compensating mechanisms.** The first message called their removal a consequence of duties rightly placed, not an artificial obligation. The second restores the rigour, and *this is the form in force:*

1. The compensating mechanisms are taken out **in the same step** in which the new context comes in. This is what tells a reorganization that removes the causes from one more layer.
2. If one has to stay, it is investigated: **does it meet a legitimate and independent responsibility, or does it show that the organization is insufficient?**
3. Until the first is shown, it counts against the proposal. The reservation must not weaken the power to refute our own hypothesis.

## 2026-12-29: the heap of the vfork() child is open again until the evidence is together

By the owner, after ports were read that depend on today's behaviour. That programs depend on a behaviour does not make it the right contract. To be told apart: a legitimate need; an adaptation to historical limits of AROS; and **a legitimate transfer of property from child to parent, which deserves special attention.** Both forms of the heap are tried and judged by architectural coherence and by the guarantees they offer, without making an oracle of what exists. *No final decision before the evidence is consolidated;* point (2) below is suspended until then. [The slice](slice.md#4-the-heap-of-the-vfork-child-two-forms-not-decided).

## 2026-12-29: the rules of state, and the slice

By the owner, on the [rules of state](rules-of-state.md).

- **Accepted as architectural foundation:** the separation of three facts: for whom a task works, which module calls, what the object says.
- **Approved:** (1) files after `Exit()`: usable until the program's last legitimate user has ended, then closed, *preserving T1 and the rights of legitimate users*; (2) a heap of its own for the child of `vfork()`, by the historical intention shown; (3) `free()` from any caller, back to the origin, overcoming the limit recognized in 2001.
- **Stays a hypothesis:** that each kind of state asks for one of the three facts only. Some operations may need several.
- **S5 corrected:** a pointer by itself proves no right, but a legitimate handing on may give one that the system can not observe. **H1 is not to be decided indirectly by that wording.**
- **Authorized:** the experimental slice, from unchanged AROS, using what the three lines taught, under the criterion for compensating mechanisms. Its aim is to judge the coherence of the organization as a whole, *not to prove an implementation chosen beforehand.*

*Not authorized by this:* integration into the common base; anything towards upstream.

## 2026-12-29: use what is decided on tasks and roles

By the owner. The results are to be confronted with the [contract of the life of tasks](task-life-contract.md) and the [three roles](design-part-1.md#creator-responsible-beneficiary): what stays valid, what is new, what has to be revised. Not to restore the earlier implementation, but to give its guarantees a place in the organization now investigated. Neither rediscover, nor make oracles of earlier decisions. **No mechanism of its own for threads.** Result: [the three together](coherent-crt.md#12-the-three-together-and-what-we-knew-before).

## 2026-12-29: the architectural purpose of the initiative

By the owner: *to turn the fragmented evolution of the CRT of AROS into a coherent architectural evolution.* [Full text](purpose.md). No contract changed.

## 2026-12-29: access, identity and state; an end is not the end of everything

By the owner. No contract in force is changed.

- Keeping access, identity and state apart gives fitting form to the aim of the investigation. AROS has gone partly that way itself; the work is to make that evolution coherent, without a paradigm foreign to the system.
- **Reservation:** the logical end of an identity is to be told from the life of resources that still have legitimate holders.
- The trial with `posixc` and threads is agreed to **as an instrument to judge the organization, not as a front of repair**; confronted with the invariants, the classic contracts and the evidence of the three lines.
- Not a smaller implementation is sought, but a coherence that makes the compensations unnecessary. The proposal stays open to refutation.

**Result:** [revised wording, and the first run](coherent-crt.md#8-the-thread-of-a-program-run).

## 2026-12-29: coherence of the modules is meant, not a count

By the owner. No contract changed.

- Lower complexity does not mean counting code. It means the modular coherence of the CRT's architecture: duties in the right place, clear borders, legitimate dependences, and an end of the compensating mechanisms that came up over the years.
- No new front of measuring. Back to the central question: how the architectural intention of AROS is given form by a more coherent organization of its components, invariants kept, character kept.

**Proposal, for deliberation:** [a coherent C library](coherent-crt.md).

## 2026-12-29: the purpose: overcome compromises and lower the complexity

By the owner. No contract changed.

- The archaeology seeks the architectural intentions and the obstacles that kept them from being fully realized, not old solutions to repeat.
- The means of 2026 are to be used to remove historical obstacles, overcome limits of circumstance and **reduce the complexity accumulated in AROS**.
- Difficulties of the past are no permanent restrictions. **Nor are limits set in advance by conjecture about what the community can understand, bring in or maintain; that is judged on concrete solutions.**
- To be shown: a simpler, more coherent and more robust architecture that keeps the guarantees and the character of the system.
- History, present implementations and our own lines are instruments, no oracles.

**First application:** [compromises to overcome](compromises-to-overcome.md).

## 2026-12-29: intention, need, technical possibility, practicability

By the owner. No contract changed.

- Technically possible is not practicable: effort, people, means of investigation and of showing guarantees conditioned the decisions of the time. AI changes this, not the intrinsic limits.
- The finds of history are no new oracles. The intention of the pioneers does not decide what we build, nor their limits what we leave.
- Sought are the problems behind those initiatives, and answers under the circumstances of today, by guarantees that can be verified.

**Assessment:** [four questions, not one](possible-then-possible-now.md#6-four-questions-not-one). *Practicability as a criterion was proposed by us and not taken up; see above.*

## 2026-12-29: intention and the means of an age are two things

By the owner; [principle 17](../AGENTS.md). No contract changed.

- Whether our guarantees go beyond the original intention, or unfold aims that were hard to formulate, build or show at the time, has to be assessed for each.
- Neither is every historical limit taken for circumstance, nor a decision under the means of its time for a permanent restriction.
- To be found: what was possible, what has become possible, what stays intrinsically necessary. AROS evolves without losing its character.

**First application:** [possible then, possible now](possible-then-possible-now.md).

## 2026-12-29: parallels are chosen by the problem they solve

By the owner. No contract changed.

- Wanted are mechanisms that teach something about identity, ownership, sharing, handing on and life, also from other settings; not systems that solved the problem of AROS's CRT. Each is pertinent by its problem and its guarantees. No implementation, old or new, is an oracle.
- The interpretation that our work continues ABI V1 is to be assessed with what could refute it.
- Historical intention, limits of circumstance and intrinsic needs are kept apart.

**Result:** [parallels by question](parallels-by-question.md).

## 2026-12-29: the precautions of 2013, a hypothesis to be confronted

By the owner. No contract changed.

- To be told apart: the original intention, the guarantees really delivered, and the restrictions of the time.
- *Hypothesis, not premise:* our work may be an evolution of the same aim, beyond limits that stayed through the later reworks of the CRT.

**Result:** [it holds for G1, not for G2 or G3](precautions-of-2013.md); a common `free()` was an aim of 2001. **Open, for the owner:** the ground of G2 (today's behaviour is two months old); "nothing outlives the library" as a control in the comparison; who may free a library's block.

## 2026-12-29: loading alone gives no right; H8 and G3 stay open

By the owner.

- Three situations are to be told apart: X opens Y in A's name; X opens Y for itself and later hands a resource to A; A only loaded X. **The relation of loading should not by itself make a transitive relation of ownership.** To be investigated as a hypothesis before any change of the contract is recommended.
- To be assessed: whether "a correct program must not depend on who loaded a library first" can be a ground of G3, apart from implementations.
- **H8 and G3 stay open on these questions. The contracts in force are not modified.** Comparison and synthesis go on, keeping the duties and borders found.
- Asked as well: whether the archaeology of 1996 and 1997 and parallels elsewhere are worth taking up again, more narrowly; not as oracles, and without interrupting the work.

Followed up in [loading is no ownership](loading-is-no-ownership.md).

## 2026-12-29: the third line is viable; now convergence

By the owner.

- **The viability of the third line counts as shown, within the present limits of the experiments. It is not thereby chosen.**
- The next stage favours convergence: M.2's experience and shown solutions; the rigour of the ownership layer, above all that it can be checked through a common core; the division of duties and the borders reached by the present investigation.
- **G3 stays open.** Whether it is needed is established apart from implementations and costs. The other invariants are kept; the limits of H5, H7, H9 and F99 stay on record.
- Before a final comparison: equal experimental conditions, and what is intrinsic to an architecture told from decisions of its implementation.
- None of the three has to be chosen whole. **A synthesis is possible if it keeps the guarantees, can be verified, and is a coherent evolution of AROS,** with special attention to duties, APIs and ABIs of the classic components.
- The work stays experimental.

Followed up in [convergence](convergence.md).

## 2026-12-29: three lines side by side; no guarantee dropped for the sake of one

By the owner.

- **Three lines are kept explicitly: M.2, the layer of ownership (parts 1 and 2), and the present investigation.** None is discarded early, none is favoured.
- H1 in G1, G2 and G3 is accepted as an advance in understanding. **No guarantee is taken away to favour an architecture.** Whether it is needed is judged apart from the cost and the difficulty in each implementation. *G3 stays open; the contract in force, H1 to H9, is unchanged.*
- What M.2 has found is used, above all the forgotten memory at some 2 KB. Nothing known is searched for again.
- The three are confronted later, under the same invariants and criteria. **A synthesis is admitted.** *The commitment is to the best architecture that we can show, not to an implementation.*

## 2026-12-29: viability first; faults of AROS on the way are no blockade

By the owner. We examine exec, dos and the others **to learn whether our CRT can be built upon this approach,** and not to qualify or perfect them as a whole.

- **A contingent fault of an implementation does not refute what a component can guarantee.** F105 is the example: exec *can* say that a task has stopped. It stays on record as a condition of the later qualification with several CPUs, and neither blocks nor diverts this investigation.
- **First:** recovery of what was put on record voluntarily, how long resources last, whose duty is what, with the classic contracts kept.
- Not every deficiency of AROS has to be solved before we can say whether to build on this.

*This does not relax the qualification:* a patch with an unexplained failure is still not qualified.

## 2026-12-28: responsibilities and borders of AROS itself; freedom is no need

By the owner, in several messages of the same day.

- **What is asked now is wider than before.** We looked for an architecture that satisfies our invariants for the CRT. We also want to understand *how these guarantees can come from the natural evolution of AROS's own architecture*, with the duties of its components in the right place.
- **Exec and dos are especially sensitive:** they carry interfaces and contracts of classic AmigaOS, which are kept. Their code is not unchangeable, but a change of duty there is judged more strictly.
- **The initiative of 1996 and 1997 has a special weight,** as it was born within AROS: was its intention coherent, were its limits intrinsic, can it be evolved? Other systems complement this. *None is an oracle.*
- **Neither a general resource management put upon AROS, nor a defence of parts 1 and 2 or of the small build.** The small build is an instrument, not presumed to be the final form. F72 is no front of its own.
- **Freedom to change the binary interface is no need to change it.** Public interfaces are kept where that brings no artificial complexity. A clean refusal protects against incompatibility that was shown, and is no excuse to introduce one. Less code is no aim apart from the right architecture.
- **The end of the main execution is not the end of the use of its resources.** Where a common infrastructure is needed, the guarantee is named that can not be had without it.

Followed up in [which duty belongs to whom](responsibilities.md).

## 2026-12-28: binary compatibility is owed to 68k programs of classic AmigaOS only

By the owner.

- **The commitment to binary compatibility is limited to 68k programs of classic AmigaOS.** The protection of [D5](#passage-to-stage-4-owner-2026-12-26) stays: no configuration that is called supported may corrupt silently.
- **On modern architectures** interfaces, the code that genmodule writes and the internal mechanisms of AROS may be changed, *if it is grounded in our invariants and agreed by argument with the community.*
- No unnecessary changes. But no complexity is kept for restrictions that are not part of our contract.

*Not touched:* compatibility of **behaviour** ([principle 12](behavioural-compatibility.md)) on every target; every contact with upstream needs authorization; a change of a contract is proposed before it is made.

**How we read it, open to correction:**

1. Native AROS programs for m68k, linked with `stdc.library` or `posixc.library`, are not programs of classic AmigaOS. They are in the same position as those of other targets.
2. The [attention to old and new modules working together](#2026-12-27-step-0-of-part-2-accepted-b-decided-c-still-open), asked for with short bases, becomes: *together, or refused cleanly.*
3. "Old programs" in the conditions of step 4 of part 2 is read as programs whose *source* is unchanged, and classic 68k programs.

[What the demand that was never made has cost](what-binaries-cost-us.md).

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

## 2026-12-25: after the third comparison

- **The [third comparison](qualification-3.md) is accepted** as a concluded step. The comparison with deadwood2's line is closed as a front of its own. Only T09 may still use it, with a build of its newer revision; if that becomes disproportionate, the limit is recorded and nothing more is done.
- **Three classes for a result that differs from our contract**, never mixed:

| Class | Meaning | In the third comparison |
| --- | --- | --- |
| **Insufficient for this project** | the guarantee of our contract is not met | T08, T17 and T11 in dw2 |
| **Restriction declared by the model** | the implementation never promised it. We need not adopt the restriction, and do not call it a broken promise | T08 and T17: its `SPECIFICATION`. **T11: no restriction known** |
| **Breaks a public contract of its own interface** | an interface that is offered does not do what its own documentation says | z1: `zlib.h` in the SDK of dw2 says of `gzdopen()` that descriptors "are obtained from calls like open, dup, creat, pipe or fileno"; none of a client works |

- **What a verdict says.** *Pass*: the expected behaviour **was observed in the valid runs made**. It never shows that there is no defect. Kept apart: *observed as expected*, *fault not reproduced* (where a rare fault is looked for), *inconclusive*. T01b on *next* counts as inconclusive, T03b in dw2 as not decided; the raw verdicts stay.
- **New common base:** posixc of `a6367f8b2c` on the older image, for upstream and for R1. This is a *new experimental configuration*. One run of the earlier tests on it is a first check of consistency, no new qualification.
- **T09 covers `exec()` more widely**: what is handed on and what is not. Each expectation has its own ground, especially exit functions and buffered data. What the present implementation does is no ground. An `exec()` that cannot start the new program stays open.
- **T05, T06, T13 and the rest of T17** run on upstream and R1 only. T13 reports; it judges nothing.

### When the initial set is complete

Set before the last results are known:

1. T10, T09, T05, T06, T13 and the rest of T17 each have a valid result with working controls, **or a recorded gap**. A gap is not a guarantee met; it does not by itself stop the transition either.
2. No system has to pass.
3. Gaps and open questions are listed, divided into those that *spoil a comparison of alternatives* and those that can be settled while they evolve.
4. Before an alternative is implemented, its expected behaviour, limits and undetermined points are recorded. It is judged by the whole applicable initial set. Expected failures are admissible in an experiment and are **no acceptance**.
5. Every alternative has to answer how a library's own resources and those it works on for its clients are reconciled. No mechanism is anticipated.

Then follow a formal revision of the roadmap and a proposal for architectural experiments. Until then the roadmap, implementations of solutions and upstream stay as they are.

## 2026-12-26: after T10 and T09

- **[T10 and T09](qualification-4.md) are accepted** as a concluded step. T05, T06, T13 and the rest of T17 are authorized, on upstream and R1.
- **errno zero at the start of a program is no new guarantee:** QA-003 already has it. Its executable coverage is widened. *Our proposal to add it was an oversight; the catalogue had not been consulted.*
- **Finding, without a mechanism.** T10 and T11 together show: *for the ownership of C library state, the identity of a task and the identity of a run are not necessarily the same.* One task can carry several runs, nested or in turn; one run can have several tasks. Upstream gives errno to the task, dw2 to the run; each is wrong where the two differ. **The need is architectural:** state has to be attributed to the right one of the two, or to both. Whether identifiers, contexts, task storage or something else does it is a question of implementation and stays open.
- **The end of T01 to T18 closes the set planned at first. It does not by itself show that qualification is enough** to begin architectural experiments.
- **Sufficiency:** the smallest set that represents the architectural responsibilities well enough to compare our proposals, find regressions and expose solutions that only move a defect. Not all 106 scenarios. A recorded gap is no guarantee met; a guarantee needs no new test where adequate, reproducible evidence exists.
- Finding such gaps is our task and must not depend on the owner's questions.
- To be delivered with the results: coverage by responsibility, evaluation of the gaps, a proposal of indispensable tests, a proposal for the roadmap. Upstream stays suspended.

## 2026-12-26: after the coverage review

- **The [last results](qualification-5.md) and the [coverage review](coverage-review.md) are accepted.** T20 to T27 and B1 are authorized: design, independent review, code, runs. Tests and controls are reviewed *before* the first run of a subject.
- **Two statements are kept apart in every result:** the test *can detect* a wrong behaviour; a violation of the contract *is shown*. The second needs a grounded, mandatory expectation. For entries that are *preserve*, *proposed* or open, a detected difference is reported and is no violation.
- **QA-044 becomes mandatory where the interface of the library states the exchange** (class *conditional*). The contract of allocation and release of that interface is respected; *not* every memory may be released by every allocator. This says nothing about bases, pools or internal ownership. *Order of events, for honesty: the result of T13 was known before this decision. Its ground is that of QA-043, fixed earlier.* The interface of our library L states: `QAlloc()` "gives memory that the caller frees", `QFree()` "frees the caller's memory". So **T13 *b one* fails**, on both systems.
- **QA-100 is a guarantee not met today.** A missing function is kept apart from an insufficient architecture. An independent front may repair it.
- **`close()`:** a local, independent correction may be prepared and qualified. The diagnostic library is not automatically the solution; the possible second gap has to be examined. The original configuration stays the reference. A corrected base gets its own name, passes the regression suite, and is then used by all lines alike.
- **The [new roadmap](roadmap-2026-12-26.md) is in force.** The discussion on #2100 no longer blocks internal work. No action towards upstream is authorized.
- Common failures of two lines do not by themselves show that an expectation is wrong; they may show a deficiency they share.
- At the end: evaluation of the sufficiency of the suite, the sheets, and a recommendation which lines are worth an experiment. **No architecture is chosen.**

## 2026-12-26: after the complementary round

- **The [results](qualification-6.md) of the complementary round are accepted.**
- **The four gaps are accepted provisionally, for experiments only.** They are *no* guarantees shown. Each stays [in the list](../AI_context/findings.md#gaps-accepted-provisionally) and is taken up again before the decisions that depend on it.
- **First the instruments are made stable, without new tests:** D06 becomes part of T06, with the old results kept; the records of simultaneous programs are repaired and the repair is validated; versions of suite and bases are named ([record](suite-versions.md)).
- **After that `5e07+close1` is the common base of all lines.** `5e07` stays the reference. The limits of the repair's qualification stay visible.
- **The first prototype is the smallest form of R, as a strategy of experiment, not as an early choice.** M stays a real alternative. Faults of the shared core are not to be taken for insufficiencies of R or M.
- **O stays a reference for comparison**, without a prototype for now.
- A first release of the suite: [assessment](release-assessment.md) asked for. **No release and no contribution to upstream is authorized.**

## 2026-12-26: after the prototype M.1

- **M.2 is authorized:** T30 and two corrections (memory held by library and run; the bases left by `Exit()`). It remains an experiment.
- **Shared memory** stays valid while it has legitimate owners, *and* is really recovered when their responsibility ends. Both halves have to be shown.
- **`random_state_release`** is accepted *provisionally* as dependent on the earlier mechanism, if its original result is kept and the guarantee behind it is shown to hold.
- All open points stay recorded, also results better than predicted whose cause is not known: [list](open-points.md).
- **Regression runs in proportion to the change;** valid evidence is not repeated.
- After M.2 its maturity is evaluated, with the aim of ending the architectural experiments and beginning the definitive implementation. That is the owner's decision.
- No intervention upstream is authorized.

## 2026-12-26: direction for the passage from stage 3 to stage 4

By the owner, during the last run of M.2. **The architecture, the new base and the beginning of stage 4 are not decided;** that follows from the three deliveries below.

- **Independent repairs are looked at again between stages 3 and 4**, in the light of the architecture: which are *prerequisites*, which *make the implementation easier*, which stay *independent*. Neither put off artificially nor done early where the architecture may make them needless.
- **First: thread keys and storage slots that are used again**, by directed tests. *Not to reproduce a failure is not to show that a dependence is safe.*
- **New base:** a newer upstream and the repairs that belong into it. One base, but each change qualified by itself, and then the whole: newer upstream alone, each repair on it, all together with the suite and B1.
- **Before the definitive code** the end of threads, and the ownership and validity of descriptors, are decided on grounds.
- **C++** stays an explicit front, with its dependence on how libraries begin and end.
- **A symptom that the architecture may resolve is not repaired by itself** (late flush) before the resulting behaviour was looked at. Where a symptom has gone, *the cause has to be shown*, not only a test that passes.
- **What stage 3 requires before a direction is chosen** is stated in the evaluation, item by item: an observation with several processors, with the known limits of the instruments; G2; G3 and G4 looked at again.
- **Prototypes are evidence, not code to be promoted.** Contracts, tests and lessons are taken over; each part of the code is kept, written again or left out, with a reason.
- **Deliveries:** report of M.2, evaluation of its maturity, integrated proposal for stage 4 with priorities, dependences and criteria of acceptance.
- All open points stay. No intervention upstream is authorized.
- **SMP** (owner, 2026-12-26): hosted SMP is no valid platform for qualifying the architecture; what is seen there is exploratory only. Qualification needs a native implementation that is mature enough, real execution on several processors, and preferably hardware. *Limits of a platform are not to be taken for defects of the C library's architecture*, nor a pass there for a guarantee.
- **For the evaluation of maturity** (owner, 2026-12-26): (1) what the base does is no limit of what is required; memory between clients is judged by the contract of ownership, sharing and lifetime. (2) A *possible* solution is kept apart from a *demonstrated* one. (3) Guarantees of the infrastructure are looked at in exceptional conditions too. (4) Libraries that were only linked again are kept apart from those that were shown to run the new mechanisms. No new round of investigation.

## Passage to stage 4 (owner, 2026-12-26)

Experiments with R.1, M.1 and M.2 are concluded and accepted as a foundation; *no implementation is accepted as definitive*. **4A and 4B are authorized; 4C waits for a deliberation at the end of 4B.** No intervention upstream.

| | Decided |
| --- | --- |
| **D1** | M is the *provisional* direction. 4B confirms, revises or ends it |
| **D2** | no observation on SMP: accepted for this provisional choice. The definitive design considers concurrency from the start. Qualification on a mature native platform stays mandatory before final acceptance; hosted SMP is exploratory only |
| **D3** | G2 goes into 4B. G3 and G4 stay open until their criteria are met: *h1* in the suite; the known faults put into M. G1 as recorded |
| **D4** | memory handed over is valid wherever the interface provides for the handing over, whatever today's implementation does |
| **D5** | `select()` is kept for code compiled anew. Old binaries are no mandatory requirement, *but no configuration that is called supported may corrupt silently*. **Only a module that was compiled for the new numbers gets them.** This is a protection, no general duty of binary compatibility. Mechanism to be chosen with K1, `fd.library` included |
| **D6** | contract of the life of tasks: threads, a library's own tasks, detached processes, exceptional ends. **Deliberated before the tests of S5** |
| **D7** | retention is measured, understood and judged by criteria. **Criteria are fixed before the results are judged**; limits in numbers are grounded in needs of the system and in reference measurements. No growth without end is accepted in advance |
| **D8** | linking again is admissible. Alternatives are judged by architecture, with their cost of adaptation recorded |

First experiments of S5 may run on M.2; their results are **preliminary** until confirmed on the new qualified base. #2904: state looked up again when the base is made; if still open, taken in locally as a step of its own, with its authorship.

**Contract of the life of tasks** (owner, 2026-12-26): [in force](task-life-contract.md). QA-107 is created, *mandatory* and *not met*; its limit is not accepted as a final solution and stays visible until the evaluation of acceptance. A logical end respects what was legitimately handed on, lent or shared while the responsibility lasts; protecting what is in use is not keeping the state of a run that is over. A library that works for a client deals with the client's end and touches nothing that is no longer its to use.

**Refresh of the base:** no condition for 4C; weighed again at that deliberation.

## Rules for the rest of 4B (owner, 2026-12-26)

- **Closed list:** memory handed over; work on behalf of clients, in Mesa's form; what is left of S5 (T32, T33, T34, T24 *b*, T25 *b*); G3 and G4; S2, S3, S4; m68k. Each question ends as *shown*, *not met, with what is missing*, or *a decision of the owner*. New findings are recorded and come in only if they could change the decision on M. No question is examined twice in S2 and S5.
- **Not met is not accepted.** What could still endanger the architecture is brought out for the owner's deliberation.
- **A cause counts as shown** only after an experiment that removes it, with the prediction written before, *and which tells a cause removed from a symptom hidden*.
- **A statement by the library** (who owns a block, for whom a task works) is no deficiency of the architecture by itself. It is judged by its cost, its reach and what it means for real consumers.
- **What the system enforces is kept apart from what the contract only asks for.** In one shared memory AROS can enforce little of the second.
- **The slot repair does not go to upstream before F50 is resolved there:** with it the crash of F50 was seen more often ([T26 *d*](slots-repair.md#t26-d-the-crash)). Its qualification goes on, and is no condition for the deliberation on M.
- **#2940** (metaneutrons): the crash and the limits of the repair are recorded apart; the end of the symptom is not taken for a resolution.

## 2026-12-27: after stage 4B

On the [evaluation](evaluation-4b.md). **M is not yet confirmed definitively:** first the architectural uncertainties that are left are to be reduced.

- **Authorized, both as experiments:** (1) show that files can be closed without waiting under `Forbid()`, with the guarantees of the life cycle and the *legitimate flushes* kept; (2) try one real library with state of its own and one with workers, *and find out what they really need in sharing and handing over*.
- **Agreed in principle:** the other recommendations, that is: a library owns what it keeps beyond a client; a thread is only what was created as one; `dup2()` to a library's number is refused and D5's restriction to newly compiled modules falls. **Condition: interfaces that legitimately provide for a transfer of ownership or for sharing are preserved.** So none of these rules may be used to declare such an interface unsupported.
- **The limits of memory stay:** M4 5 KB, M6 8 KB, M5 0.
- **Not authorized:** the complete definitive implementation, and anything upstream.
- **Asked for at the end:** a new evaluation: which doubts are resolved, which can still compromise M, which can be passed on to the definitive implementation.

## 2026-12-27: M confirmed as the direction

By the owner, on the [evaluation of what is uncertain](evaluation-m-uncertainties.md).

- **M is confirmed as the architectural direction, on condition of three verifications:** (1) a design for several processors, on paper, before the code of identity, ends and threads; (2) a search for programs that live from the present rule for processes that are not threads; (3) the limits of memory shown on the prototype.
- **The comparison of architectures is closed,** unless new evidence justifies opening it again.
- **`libpthread`:** the two corrections (F54, F55) are prepared and qualified by themselves, *in our repository only*.
- **A library's worker uses the library's own base.** *The legitimate context of clients is preserved where it is needed.*
- **Several processors are considered from the beginning.** *Hosted SMP is not used as the platform of qualification.*
- **The limits of memory stay real requirements:** M4 5 KB, M6 8 KB, M5 0.
- **C++, m68k, processes that are not pthreads, and QA-107 stay on record,** each with the moment when it is taken up again and what has to be shown: [pending matters](pending-matters.md).
- **Independent corrections stay apart from the changes of architecture,** with evidence of their own and their dependencies named.
- **Asked for at the end:** an evaluation of the conditions for beginning the definitive implementation. *Experimental code is not promoted automatically.*
- **Nothing goes upstream without the owner's authorization.**

## 2026-12-27: efficiency of the structure

By the owner, a directive for the definitive implementation.

- **It does not only correct ownership and ends while it keeps every inefficiency of the present C library.** Where we find structural costs that are not needed, structures kept twice, memory held back, or mechanisms that do the same thing, an improvement is considered.
- **That upstream has an inefficiency already is no sufficient reason to keep it.** The comparison with the base says *whose* a cost is and what an improvement is worth. It does not justify a limit.
- **Each optimisation has a reason, a measurement and a qualification of its own,** and keeps our invariants and compatibility.
- **The limits of memory are not bought with a significant regression elsewhere** ([P6](pending-matters.md#p6-what-may-get-worse-without-pools)).
- *The aim:* a C library that is more correct, more robust and, wherever possible, more efficient than the present one.
- **It does not widen the present investigation.** What is known is on record: [efficiency of the structure](structural-efficiency.md).

## 2026-12-27: the evaluation is accepted

By the owner, on the [evaluation of the conditions](evaluation-before-4c.md). End of the session.

- **The next session begins with the design of part 1:** who runs and whose is it, start and end of a program, the interface between `dos`, `lddemon`, genmodule and the C libraries. Then the design of part 2, memory. *Each design comes to the owner before its code.*
- **M6 stays at 8 KB** until the ways to do without copied tables of functions have been examined ([E1](structural-efficiency.md#memory)). *Not counted as met, and not relaxed beforehand.*
- **Slots, keys and `libpthread` are qualified independently,** with their dependencies kept. **A new base needs the owner's approval.**
- **Experimental code is not promoted automatically. Nothing goes upstream without authorization.**

## 2026-12-27: part 1 approved, implementation begins

By the owner, on the [design of part 1](design-part-1.md).

- **The design is approved and its implementation authorized,** in the order proposed, *Red* before code.
- **`task.resource` and the field `iet_RT` are accepted.** The mechanism stays separable from its place, in case another has to be discussed with upstream.
- **Without the infrastructure a C library refuses to load, and says so.** No silent return to the behaviour that is to be corrected.
- **The limit of old libraries that open another one during a client's call is accepted provisionally,** *as long as it means no corruption, no access to what belongs to others and no invalid reference.* The final word depends on part 2.
- **Special attention:** functions of an end when their library is unloaded; ends at the same time; circles of references; numbers of owners used again or used up.
- **The aim is all of 4C,** with an evaluation after each part. The exploration of architectures is not opened again without evidence.
- Independent corrections go on in their scope; a common base needs their dependencies weighed and the owner's approval. **Nothing goes upstream without authorization.**

## 2026-12-27: compatibility of behaviour is an invariant

By the owner, after F64, F66 and F69.

- **No change may remove, restrict or alter a legitimate behaviour of classic AmigaOS or a valid extension of AROS as a consequence of correcting a defect.** [Wording, our reading of it, procedure](behavioural-compatibility.md).
- **It holds for independent corrections and for the definitive architecture M,** in qualification and in acceptance. Uncertainty is recorded and decided by the owner.
- **F69:** no way keeps the classic behaviour whole; preserved and documented. No new implementation asked for. **F64** is measured by the same rule before anything is decided about it.
- *It does not widen the present stage.*

## 2026-12-27: F66, the difference is accepted

By the owner, on the [results of F66](design-part-1.md#f66-results). `RemLibrary()` and `RemDevice()` refuse a module while another task sets it up. Before, and in exec, it was asked in any case.

| Condition of the owner | How it is met |
|---|---|
| only the module itself, only while its set-up is running | compared by list, name and task, and not with an older one of that name; the record exists only during the set-up. What the module has made, as a device, goes at once (S6 c, d) |
| no partial release | the expunge function is not called at all. Nothing is freed; the only change is `LIBF_DELEXP` |
| a legitimate removal later is not prevented | right after the set-up the same module goes at once; after a set-up that failed, the next one does, also at the same address (S6 c, d; S3) |

**Reason, by the [invariant](behavioural-compatibility.md):** what is lost is no legitimate behaviour. A module that agreed would be freed while its set-up runs in its code and data; no correct program can rely on that. And a caller always had to expect a refusal. *Remaining:* a program that only looks whether the library has gone finds it there for a moment longer.

## 2026-12-27: #2632, one question upstream

The owner authorized **one comment** on #2632: our measurements, and the question of who takes the frame from the stack. No patch and no commitment to another solution. [What it rests on](../patches/m68k-supervisor-stack/README.md). Every further word needs a new authorization.

## 2026-12-27: threads have three roles; abandoned bases are a regression

Two remarks of the project owner on step 4, to keep what was decided. The step is not widened.

- **Creator, responsible and beneficiary of a thread are three roles.** A thread of a library can belong to the library and do work for different clients. *Ownership is not the context of execution.* [Checked and tested](design-part-1.md#creator-responsible-beneficiary): the implementation keeps them apart.
- **Bases left behind by programs that leave by `Exit()`** are an intermediate regression that is measured and must be resolved in part 2 ([F72](../AI_context/findings.md)). Recovering them is not an optional optimisation, and the growth is not an inherent cost of architecture M.

## 2026-12-27: part 1 is closed as qualified within its limits

By the owner, on the [evaluation](evaluation-part-1.md).

- **Part 1 is closed as qualified within the limits documented there. It goes into no base;** that is not authorized.
- **F72 (part 2) and F76 (part 3) stay mandatory,** with their criteria of acceptance as they are.
- **The design of part 2 may begin;** alternatives, benefits, costs, risks, compatibility and criteria come to the owner before any implementation. [Design](design-part-2.md).

## 2026-12-27: step 0 of part 2, as an investigation

By the owner, on the [design of part 2](design-part-2.md). **No implementation is authorized.** The evaluation of step 0 comes first.

- **Ownership of memory:** who *allocates*, who *uses* and who is *responsible for releasing* are not to be confused. *A base for each client does not by itself decide whose the resources are.* Legitimate transfer and sharing are kept.
- **F72:** the code that called `OpenLibrary()` matters, but need not be enough to tell who is responsible for the opening. To be examined before the design is settled.
- **M6 stays at 8 KB as the aim.** To be examined: sharing what never changes, above all the tables of functions, without harm to the binary interface or to behaviour. RISC OS's SharedCLibrary may serve as a conceptual reference.
- **Performance** is more than the time of `malloc()` and `free()`: contention, scaling, fragmentation, shortage of memory, m68k above all.
- **A, D and E are approved, with these reservations. B and C stay provisional** until their premises are shown.
- The aim: solve the structural problems of the C library, keep all invariants, remove existing inefficiency where possible, and put no new restriction on clients.

## 2026-12-27: step 0 of part 2 accepted; B decided, C still open

By the owner, on [step 0](step-0-part-2.md).

- **B is approved** in its new form: the first responsible is whoever the base was opened *for*, and the interface may hand a block on.
- **Short bases are approved as a step of their own,** *with attention to old and new modules working together.*
- **C is not decided.** A child process does not mean that the base is used, and no child does not exclude a legitimate transfer. *One inexact link must not be replaced by another.* [Looked at anew](openings-and-responsibility.md); the owner decides.
- **The steps that do not depend on C may be implemented,** in the proposed order, with our invariants, limits and method.
- Suggestions in the discussion upstream are neither duties of the roadmap nor premises of the architecture. **Nothing goes into a base or upstream without the owner's approval.**

## 2026-12-27: C decided; F72 in three categories; F78 on its own

By the owner.

- **C is approved in its new form:** [who took on the duty to close decides](openings-and-responsibility.md). The C library, the application and libraries each answer for their own openings.
- **The criterion of F72 is not replaced by a narrower one. It has three parts,** and each is reported by itself:

| | Openings | Has to be shown |
| --- | --- | --- |
| **F72-a** | made by the C library for the program (startup code) | **0 orphaned bases, 0 bytes abandoned** |
| **F72-b** | explicit, and legitimately handed over | **kept whole** |
| **F72-c** | explicit, and abandoned | **counted apart.** Neither taken for a handover, nor for something recovered |

- **The growth from 34 to 113 KB is followed until it is resolved,** with losses that were hidden before kept apart from costs that our code adds. [Ledger](part-2-results.md#ledger-of-f72).
- **F78 is an independent repair,** with [criteria and a time to take it up](part-2-results.md#found-f78-exec).
- The evaluation of the comment on #2100 is accepted; the scope is not widened.
- Step 2 and the following ones may go on in the agreed order. **Nothing goes into the common base or upstream without the owner's approval.**

## 2026-12-27: step 2 accepted, step 3 may start

By the owner, after the report on step 2 and the correction of step 1.

- **Our instruments:** whether the wrong comparison of verdicts touched earlier qualifications has to be checked; only evidence that is touched is made again. [Done: none is](suite-maturity.md#audit-of-comparisons-2026-12-27).
- **F79 stays mandatory in step 4,** and its criterion has two sides that hold together: memory that was abandoned comes back, blocks that still have a legitimate user stay.
- **F80:** the 280 bytes on m68k that nobody can explain stay open, with a criterion and a moment.
- **Efficiency:** the gains, above all on m68k, are to be kept, and confirmed by more measurements.
- The scope is not widened and step 4 is not begun early. Faults that we inherited and regressions of our own are kept apart. Nothing goes into the common base or upstream without the owner's approval.

## 2026-12-27: no orphaned bases is not yet full recovery

By the owner, on the first results of step 3.

- **What the startup code leaves besides libraries is still the C library's duty:** the copy of the command line, `argv`, the channels of the console window. These are inherited and different from F72, and are [registered by themselves](part-2-results.md#three-inherited-losses-that-are-not-f72), F82 and F83, with a criterion and a moment. So is the loss of programs with relative bases, F81.
- **"0 orphaned bases" must not be read as "everything the C library answers for comes back".**
- They are not repaired early, and the scope of step 3 stays.

## 2026-12-27: F84, the contract comes before the solution

By the owner. The registration and the moment of [F84](part-2-results.md#somebody-in-front-of-openlibrary-f84) are accepted. When it is taken up: original documentation, the classic ROMs, equal tests, as for F64, F69 and #2632. *That the startup code states what it opened is promising, but not taken for granted,* above all because of old programs. Classic tools and recovery both have to be kept. The scope of the present steps does not change.

## 2026-12-27: step 4 as an experiment

By the owner. [Conditions](part-2-results.md#authorized-as-an-experiment): the criteria of F79 stay; the block handed on indirectly on m68k is a potential regression and F85 stays open, both to be settled before integration; optional extensions are no excuse for a loss in old programs; no new interface without deliberation; the target for the start of a program on m68k stays on record as not met, and the proposed way of measuring is not accepted by itself. Results come before a definitive solution.

## 2026-12-27: an owner that ends with its last hold

By the owner. A private kind of its own, told apart in the code and not by how it is used today; clients that may wait are refused, not only advised against; `HoldTaskOwner()` and `DropTaskOwner()` stay as they were for all others; tests for one end, re-entrance, concurrency and `Forbid()`. An end that may wait would need a deferred mechanism, to be judged when it is needed. [What it is](part-2-results.md#first-version-and-what-was-wrong-with-it).

## 2026-12-28: the ground of H1 is examined before its means are perfected

By the owner, after the independent evaluations:

- First it is to be found out whether the guarantee of H1 answers a real need or is a premise of ours. H4 is judged again by M2 and M3.
- A further development of the initiative of 1996/97 stays possible, above all for its level and for what it could simplify.
- No oracle: neither AROS as it is, nor history, nor the evaluators, nor our own constructions. The aim is the simplest architecture that meets invariants with a sufficient ground.
- **The approved contracts stay, and no implementation goes ahead without deliberation.**
- The evaluators are to stay independent, also where they contradict each other. Consensus is not the aim.

[Study](ground-of-h1.md), [evaluations compared](evaluation-1.md). *Nothing in H1 to H9 is changed by them.*

## 2026-12-28: the two blocks that change hands, contracts first

By the owner, before step 5: the two open cases are investigated as F64 and F69 were, without taking a loss as unavoidable or acceptable, with the contracts of Exec and DOS apart from those of the C libraries; missing memory for a holder's record and the coincidence on several CPUs are tested. No code or interface changes before that, no alternative is approved in advance. [Results](handed-on-contracts.md). *Waiting for the owner: what c2 and F85 are, and the repair of F87.*

## 2026-12-28: *c2* and F85 are accepted differences

**Decided by the owner:** the two differences are accepted, on the historical, contractual and experimental evidence.

| | What a program can see | Why it is accepted |
| --- | --- | --- |
| **c2** | m68k only: a block that a library handed out goes when the library is unloaded and nobody who opened it is left. The unchanged m68k keeps it for good; the unchanged x86_64 does not | no text promises it; the block came to B without B opening the library; before #1809 it was lost on both |
| **F85** | x86_64: a client's plain `malloc()` block that a library keeps goes with the client, also if that client had loaded the library | the text of `malloc()`: freed "when the application exits". Before #1809 lost on both; unchanged m68k loses it |

What keeps such blocks today came with #1809 (2026-10-25) and is the leak of F79 seen from its other side. `AllocMem()` and `AllocVec()` do outlive their task and serve such transfers, today and in classic AmigaOS. Evidence: [contracts and runs](handed-on-contracts.md).

**Limits of the investigation.** Classic behaviour was run on Kickstart 2.0 and 3.1 with libnix, other C libraries were only read. No real program was searched for in a systematic way. *That none depends on it is not shown.*

**Open to revision:** a legitimate consumer that depends on one of the two reopens this decision.

**For step 5:** the form of memory has to leave room for one block to change its owner, or to be let go, alone and without a copy. That is a requirement on the design and *no authorization for a new API*; legacy programs must not have to change.

By the same decision: F87 is repaired and our call leaves the window, on the branch of step 4 only. **F86 is a front of its own**, on which the qualification of M on several CPUs depends; its design comes before any code. The semaphore error, the unusual refusals and the slow end are not put down to F86 unless that is shown. Closing step 4 as a stage of implementation is not the qualification for SMP on hardware.

## 2026-12-28: no winner is sought between T and P; the level is to be examined

By the owner: a synthesis may emerge if it is better by architecture. Simplicity is judged by separation of duties, coupling, inner invariants, special cases and by how well correctness can be shown, not by lines alone. Second, the hypothesis that some complexity comes from the wrong level is to be refuted, with mechanisms and policies kept apart; neither exec nor the present borders of AROS are an oracle. [Common core](common-core.md), [level](right-level.md). No choice is made.

## 2026-12-28: the initiative of 1997 is an architectural hypothesis

By the owner: the question is viability, not authorship. Resource tracking is to be refuted like our own alternatives. A function missing in 1997 is no evidence of impossibility. If it stands, its evolution is considered on equal terms; nothing has to be new for its own sake. It stood the first round: [T, with four rules changed](resource-tracking-evolved.md). No choice is made.

## 2026-12-28: the nature of the rights leads

By the owner: the next studies follow the nature of the rights and their life cycles, without fixing beforehand how many phases, parties or structures are needed. The present implementation is no reference of correctness when alternatives are judged by the approved contracts. H9 stays; the form of the relation comes last. The conclusion on 1997 is accepted: convergence of needs and principles, no continuity of design. [Study](rights-and-their-ends.md).

## 2026-12-28: tuning of J suspended; the derivation is to be attacked

By the owner: the new order and the suspension of the tuning of J are agreed. H1 to H9 stay as they are at this stage. I1 to I8 are hypotheses, not new oracles, and are to be refuted if possible. The intention of 1997 stays relevant without its mechanism; a convergence with it is to be recorded, with recognition of its authors, *if* the investigation shows it. [Four questions](four-questions.md), [convergence](convergence-1997.md).

## 2026-12-28: invariants, not oracles, for our own work too

By the owner: an intention can be legitimate though its implementation failed. Invariants hold for AROS, its history **and our own constructions**, part 1, J and `dnssd` included. The next steps follow from what is intrinsic to ownership, not from the way taken so far; earlier decisions of ours may be revised. `dnssd` is an object of self-criticism, not evidence for shared infrastructure. Implementations stay untouched, approved contracts are kept, no alternative is privileged. [Answer](from-the-invariants.md).

## 2026-12-28: responsibility decides, not the number of users

By the owner:

- **Which component should be responsible for the life of an execution context,** apart from today's distribution? Do we give the CRT duties of exec or of shared infrastructure? [Study](who-is-responsible.md).
- **A second, independent need is not required for a change to exec.** The investigation of the CRT can reveal a real lack in the core. The criterion is whether the duty belongs to exec by its nature. A change that fits our implementation and an evolution grounded in what the investigation reveals are kept apart.
- **H5 is not relaxed.** A new allocation is not necessarily forbidden, if it brings no new possibility of refusal and that can be demonstrated within the intended contract.
- **Simplicity of the architecture, clear responsibilities and right lives come first,** with x86_64 as the reference, AArch64, SMP and the future of AROS considered. Complexity is not kept because it did well in earlier experiments: a simpler way that satisfies the contracts at acceptable cost is to be reconsidered.
- m68k stays a target of compatibility and qualification, not the centre. *This confirms the reading below.*
- No alternative is privileged, J and `IntETask` included, and the space of solutions is not restricted artificially. The implementation stays untouched.

## 2026-12-28: the weight of m68k

By the owner: *support for m68k is a very small part of the architecture of the system, and must not weigh more than what it sets out to offer.*

How we read it, open to correction by the owner:

- **m68k does not choose the architecture.** A limit or a cost that exists only there is no reason by itself to prefer or reject a form, and none to change the core. The same goes for 68k programs under emulation.
- It stays a target that has to work, without regressions, and is measured in proportion.
- *Not touched by this:* compatibility with the behaviour of classic AmigaOS ([principle 12](behavioural-compatibility.md)), which concerns every target; and the approved targets (M4, M6, cost), which only the owner changes.

**Consequence at once:** the limit of 140 bytes for a task's entry exists on m68k only; with 64 bits there are 248 of 672, so the numbers and bits of J fit. *One of three arguments for a record inside `IntETask` loses its weight* ([page](limits-of-aros.md)).

## 2026-12-28: AROS as it is, is no fixed restriction

By the owner, a permanent principle, [number 16](../AGENTS.md): intrinsic restrictions, legitimate contracts and contingent limits of the present code are kept apart; a limit that stands in the way of a promising alternative is itself looked into; no change to the core only to suit our hypotheses. [Applied](limits-of-aros.md) to what we had taken as given. *No change to AROS is proposed by this, and none is authorized.*

## 2026-12-28: history informs, it does not bind

By the owner, on the [history of the saved slots](task-storage-history.md):

- Not to start from the premise that the mechanism has to be used again.
- Weigh the technology and the means of the time against ours, investigation with AI agents included. Keep **limits of the architecture** apart from **limits of circumstance**: implementation, investigation, validation, maintenance.
- What was given up in 2012 is not ruled out today for that reason. *New tools do not make the technical reasons for giving it up invalid.*
- On the block of its own: is the absence of new refusals a property or a condition of the experiment, and how is the life of the record independent of the task? [Answer](record-room-and-life.md). **No architectural decision is to be anticipated;** these questions come before the choice.

## 2026-12-28: where the record of an owner lives

By the owner:

- *Who begins gives the room, the core only manages its life:* **promising.** Not decided.
- **A third way is to be looked for** before choosing between the place beside the stack and an allocation of its own: a structure that is allocated anyway and lives as long as the owner. The place beside the stack is not ruled out. [Result](where-the-record-lives.md).
- F95 adds to the concern about system records in memory that lives and dies with a task.
- Asked for: simplification, H5 and integrity together, without compensating mechanisms out of proportion. Models and reading only.
- *Open, for the owner:* may an allocation be added that can be shown never to be the reason of a refusal?

## 2026-12-28: part 1 may be looked at again

By the owner:

- **A study of part 1 is authorized, in models and by reading only.** The implementation stays as it is; the evidence is for a later decision. [The study](part-1-revisited.md).
- Not only speed: also complexity, dependencies, states in between and reasons to fail.
- **That a stage is closed does not make its decisions irreversible.** A revision has to keep the guarantees that were shown, and to justify what it gains.
- "Who does not use it does not pay" is agreed to *as a criterion of design below the contract*, not as an absolute requirement. [Assessment](pay-for-use.md).

## 2026-12-28: the late pool, and who pays

By the owner:

- **Making the pool of `stdc` with the first `malloc()` is in principle compatible with H5 by the point.** To be shown: same meaning, new try after a failure, nothing half made, safe with several tasks. [In a model](step-5-costs.md#1-the-pool-of-stdc-made-by-the-first-malloc-f93-b).
- The results justify *investigating* J further. **The main concern is what it costs tasks that do not use the libraries.** The contract is not relaxed for it.
- The three problems of F91 and F93 stay apart; one mechanism is not required.
- **"Who does not use it does not pay" is looked at as a premise, and is no requirement.** Asked for is a critical assessment: [here](pay-for-use.md).

## 2026-12-28: H1 to H9 are approved

**Decided by the owner,** on the second version of the [contract of step 5](step-5-contract.md):

- **H1 to H9 are in force. H5 is read by the point of failure.** H8 stays strict, without an exception for missing memory.
- To represent what was not known before may take **more memory in structures whose allocation is already mandatory.** *No leave for growth out of proportion:* the cost is shown, measured and submitted for acceptance.
- **J is a hypothesis of architecture, no decision to implement it.** Not authorized in AROS.
- To be deepened, in models and by reading: bound and physical form; properties of the relation; identity, use again and duration of records; room and time, at worst and in representative cases; concurrency, time under the lock and H7; the real cost on m68k; F91 and F93 together, *without presuming one mechanism*. [First results](step-5-investigation.md).
- **The qualification of F78 is closed.** It stays an independent repair, in no base.
- Refuted hypotheses and limits of what was shown are published too.

## 2026-12-28: H8 is strict

**Decided by the owner,** on the first version of the [contract of step 5](step-5-contract.md):

- **H8 is not relaxed. M5 holds without memory too.** Missing memory may change the mechanism, not the meaning of possession and lifetime.
- **No artificial relations of ownership** as a way out. The mark in the owner is excluded as a final solution.
- Numbered places are worth investigating, but have to be exact above any limit too, without undue retention, new reasons for refusal or artificial limits. *This is no step towards choosing them.*
- To be investigated first: whether structures that exist can represent the relation without a new allocation.
- **If the guarantees and the classic model are fundamentally incompatible, that is to be demonstrated.** Neither is a solution to be presumed, nor a guarantee to be relaxed without showing the need.
- Models outside AROS continue: places used again, saturation, concurrency, tasks that live long. **No solution of F91 is implemented in AROS yet.**
- **F80 is closed.** The cause shown is sufficient; the test keeps its criteria.
- H1 to H9 are to be presented completely. *Approved later the same day, above.*

## 2026-12-28: step 4 is closed, step 5 begins

**Decided by the owner,** on the [closing report](closing-step-4.md): step 4 is closed as a stage of implementation, its limits of qualification stay. Step 5 begins as planned.

- **F91 is first a problem of the contract,** no reason to take the mark in the owner in advance. That stays a candidate and is compared with the alternatives.
- The sequence is contract, tests, implementation.
- Inherited defects and nonconformities of our own strategy stay traceable, apart from each other.
- **Inconclusive cases are no evidence in favour.** Targets for performance are not relaxed by us alone.
- Progress and evidence are published here. No common base and no pull request upstream without the owner's authorization.

## 2026-12-28: F91 is a mandatory requirement of step 5, and step 4 may close

**Decided by the owner,** on the [assessment](holder-without-memory.md):

- **F91 stays on record as an open nonconformity.** It is no accepted behaviour and no relaxation of the invariants. To be resolved in step 5, *before any integration*.
- Marking the owner without an allocation is a **candidate**. It is not approved in advance.
- Step 5 looks in particular at: tasks that have no owner; blocks held for too long; contention on one place for all; the cost of keeping the records; ends that run at the same time.
- **Four criteria of acceptance:** (1) a block is preserved as long as a legitimate holder may use it; (2) everything comes back after the last possible holder has ended; (3) nothing grows by repetition; (4) no opening is refused that succeeds today under equal conditions.
- **F90 is a finding of its own.** That the libraries tried open again without an allocation on classic AmigaOS is a reference for efficiency and later compatibility.
- The report keeps apart what is inherent in the classic model and what comes from our strategy.
- **Step 4 may close** when the suite and the pending checks have ended satisfactorily, with guarantees, nonconformities and limits of qualification named. Step 5 is not begun in the same session. Nothing enters the common base or goes upstream without the owner's authorization.

## 2026-12-28: what an environment can show

By the owner. A permanent criterion: tests on the build machine, AROS with one CPU, AROS SMP in emulation and AROS SMP on hardware are kept apart, also for performance and scaling. What is shown in emulation keeps its value and gets no guarantee that the environment can not give. On record for the final evaluation of M; no obstacle by itself to the present steps. [Text](validation-environments.md).

## 2026-12-28: the mechanisms of H1 rest, its ground is examined

**Decided by the owner:**

- **Work on mechanisms that serve H1 is suspended** (J, plain entries, loans, rules for a closed C library). H1 to H9 stay approved and in force while their ground is examined.
- The investigation of responsibility, identity, lives and level goes on, whatever becomes of H1. No commitment to any architecture. *The present code, the historic design, the reports and our own hypotheses are no oracles.*
- **Survival that is observed is no promise of survival.** Each case is asked who allocated, whose it is, who frees, and whether it depends on unloading.
- **Faults of an implementation are kept apart from limits of its architecture,** for historic designs too.
- **What Kalamatee asks in #2100 becomes a demand on the investigation:** understanding of the present borders that can be shown, and a precise explanation of how a change addresses the failure. Solutions at different levels are confronted by *what disappears* and *what only moves*. No answer to the community for now.

**Open, for the owner** (none is urgent; nothing waits for them but the mechanisms that rest):

1. Does a library that has closed its C library keep a right to its blocks *while it stays loaded?* [Rule N assumed no, F87 assumed yes](closing-the-crt.md#in-short). **Recommended: yes,** as nothing then is lost that a user could still get; the price is growth in a library that restarts its C library and forgets.
2. H1's "closing does not end it": [keep, drop, or change](ground-of-h1.md#5-between-the-two). *No legitimate user found so far, by a narrow search. Too early to decide.*
3. The [wording of H4](ground-of-h1.md#4-h4-after-m2-and-m3), which contradicts M2 and M3 as it stands.
4. Whether the *names* (which run, which library, which thread) may be studied as a front of their own, [apart from the account](facts-and-levels.md#4-what-follows-for-our-own-hypotheses).

## 2026-12-28: rule Q on the small build; need and infrastructure are two questions

**Decided by the owner:**

- Rule Q is tried on the reduced implementation; **the prototype before it is kept as an experimental reference** (branch `names-alone-4`).
- **That a resource has to be preserved does not imply a shared infrastructure for it.** Accounting and the policy of ownership may stay the CRT's own.
- Other systems are instruments to confront our hypotheses, *never oracles*; also with the initiative of 1996-97 and the evolution of what exists.
- **Equal verdicts of the suite are no architectural equivalence.** The invariants, our own tests, the investigation of H1, and the demands on SMP, threads and the order at an end stay.
- No commitment to an implementation; a commitment to the guarantees.

**Results:** [rule Q in the CRT](rule-q-in-the-crt.md), [other systems](other-systems.md). **For deliberation:** [what to preserve, simplify, replace](preserve-simplify-replace.md).

## 2026-12-28: rule Q on the experimental branch; first the convergence

**Decided by the owner:**

- **Rule Q is approved for the experimental branch of part 2 only,** not for the common base, not for upstream. Ground: F98 is gone in the experiment, and memory falls. **This is no statement that H9 is met, nor that it is qualified for several CPUs.** Patch [`0007`](../patches/part-2/0007-a-loaded-library-keeps-one-memory.patch).
- **First: do the existing mechanisms and our layer of identity and ends converge?** With special care for the validity of records and code during notifications, removals at the same time, and unloading.
- **What exists is favoured if it is shown to satisfy our invariants, not because it exists. Our own infrastructure is justified only by what it adds.**
- The connection by `iet_RT` between 1997 and today is to be explored, *without presuming that the historic design is superior*.
- H1 stays under investigation. Evidence that a later discussion with Kalamatee may rest on is [collected](evidence-for-discussion.md). **No new contact with upstream for now.**

**First result:** [one mechanism](one-mechanism.md).

## 2026-12-28: H4 is corrected; experiments authorized

**Decided by the owner:**

- **H4 gets back the conditions of M2 and M3.** *A correction of how these criteria were carried over into the contract, no loosening of what has to come back.* **H3 and H9 stay whole.** [Former and new wording, reasons, consequences for acceptance and tests, earlier results judged again](h4-corrected.md).
- **A test build** that keeps identity, participation and news of ends apart from the account. The independence has to be shown, not presumed. What exists in `task.resource` is examined before anything is built beside it.
- **Rule Q may be tried**, with regard to the library's rights, to compatibility, and to growth by forgotten blocks. *The experiment is authorized, not the rule.*
- H1 stays open.

**Results:** [identity in AROS](identity-in-aros.md); [rule Q, run](closing-the-crt.md#rule-q-run).

*Since decided: rule Q, above.* **Open, for the owner** (nothing waits for it): which way the front on identity goes on.

## 2026-12-28: identity and ends are a front of their own

**Decided by the owner:**

- **The names of runs, libraries and threads, and the news of ends, may be studied as an independent front** (question 4 above). Confronted with the CRT, `dnssd` and others where it fits, *without forcing a generalization.* The question: is the account a client of it, instead of its core?
- The potential of 1996 to 1998 goes on being examined: intrinsic limits, faults of the code, circumstances of the time, and demands of ours are kept apart.
- H1 stays open. For H4 a wording is to be weighed that brings back the conditions of M2 and M3. At the closing of the C library, the library's own legitimate rights are to be kept while it is loaded, without unjustified retention.
- **What Kalamatee asks is a measure for our reasons, not a direction for the architecture.**
- Contracts in force stay. Changes come to the owner first.

**First result:** [the account can be a client](identity-and-ends.md), at the price of more code.

*Since decided: H4, below; rule Q may be tried.* **Was open, for the owner:** (1) [H4, second proposal](ground-of-h1.md#4-h4-after-m2-and-m3); (2) [the right of a library to its own blocks while loaded, and rule Q](closing-the-crt.md#6-the-right-of-the-library-itself). H1 waits for more evidence.

## 2026-12-29: `realloc()` confirmed; a library's worker; a descriptor that is no longer valid

By the owner, on the results of [A5, steps 1 and 2](a5-first-steps.md).

- **`realloc()`:** changing the size does not transfer ownership. *Confirmed with its price known* ([O6](a5-first-steps.md#5-step-2-what-came-out)).
- **A library's worker** may legitimately use a resource that the client handed to it, *as long as that right is valid*. This does not necessarily mean that it takes on the client's identity.
- **Whatever is decided about lifetime: a descriptor that is no longer valid must never lead silently to the file of another holder.**
- *Not decided:* how long a file lives that a library made in a client's call.

