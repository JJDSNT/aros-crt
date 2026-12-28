**Derived — conclusion.** My part 1 proposal does not satisfy this contract. It permits fallible bookkeeping allocations and does not bound the cost of retaining exported memory. More fundamentally, several readings of the contract conflict. I can describe a stronger architecture, but I cannot honestly claim that it meets every clause without resolving those readings.

**Read — scope.** I read `CONTRACT.md` and additional source paths below, all relative to `src/`. **Tried:** I added host models in [contract_models.py](/work/work/experimental-evaluator/contract_models.py), with predictions in [README-part2.md](/work/work/experimental-evaluator/README-part2.md) and results in [results-part2.txt](/work/work/experimental-evaluator/results-part2.txt). They ran in under a second. Neither the contract nor `src/` was changed.

**1. Understanding**

**Read — H1–H2, H8.** The library’s possible holders are the owners on whose behalf it was successfully opened. Closing does not remove an owner. Its eligibility ends only when work in its name ends. Allocation failure must neither remove a real holder nor invent another. An unfreed block must retain its address and contents while any eligible owner remains.

**Read — H3–H7, H9.** Forgotten blocks and their accounts must eventually have a definite end, with no accumulation through repetition. Tracking must introduce no additional fallible allocation site. Opening an already-loaded library and processing an end must require no fresh bookkeeping memory. Ends can occur concurrently and under `Forbid()`. A retained forgotten block may cost at most 5 KB beyond its own storage.

**Derived — “owner” needs an operational definition.** A program invocation and a loaded module are different owners, but a task can work for either. Nested commands, callbacks, worker tasks, and module initialization need rules for whose name applies. The identity must include an incarnation: an address reused for another program or module is insufficient.

**Derived — other important ambiguities.**

- Does opening later confer rights to blocks exported earlier?
- Does unloading and reloading the same library create a new H1 set?
- Does “last block” include internal runtime allocations or only exported blocks?
- Does H3 permit opener-history fields to remain while their owners or library remain?
- Does H9 count all tracking storage, or only storage retained because of the forgotten block?
- Does “does not wait” prohibit sleeping, spinning, retries, or merely waiting for another owner to end?
- Does “when” in H3 require physical reclamation before the end operation returns?

**Derived — H5 has two readings.** “Equal conditions” literally suggests identical available bytes. But allowing an existing allocation to grow can make it fail where its old size succeeded. The narrower, operational reading forbids additional allocation sites while allowing failures caused by permitted growth. Both statements cannot apply literally without qualification.

**2. Premises**

**Derived — necessary information premise.** Every successful opening must have an identifiable owner, and every owner must have a reliable final event. Without these facts, two otherwise identical executions can require different reclamation decisions. No allocator can recover the missing meaning from a pointer.

**Read — current interfaces.** `rom/exec/openlibrary.c:OpenLibrary()` receives a library name and version, then calls the open vector. It does not receive an owner token. `rom/exec/closelibrary.c:CloseLibrary()` receives a base. The inspected implementations do not maintain historical opener sets.

**Derived — attribution premise, necessary but currently unproved.** The system must derive ownership from execution context or receive it through another interface. Without that premise, automatic coverage must become narrower or ownership must become explicit. Inferring a module owner from the current task alone is not adequate.

**Derived — lifetime premise, necessary.** “Nobody works in that name” must include outstanding callbacks and workers, with a defined rule for abandoned work. If an end event can precede such work, H2 cannot protect that work. Conversely, an owner that never ends can legitimately retain forgotten memory forever.

**Derived — storage premise, a design choice.** Tracking can be reserved before an opening, attached to allocations already present, or encoded in existing persistent state. One of these is necessary because H6 excludes acquiring storage at the opening. Which one is used is a choice; assuming unlimited spare capacity is doubtful.

**Derived — scale premise, doubtful unless stated.** A fixed-size holder representation assumes a limit on independently eligible owners. Without such a limit, exact membership needs storage that can grow with the information represented. Scanning changes lookup cost, not the need for information somewhere.

**Derived — interpretation of repetition, necessary clarification.** Repeating a complete lifecycle should leave no residue. Repeating opens by the same owner should not create duplicate historical entries. But opening for additional, still-living owners creates genuinely new rights. If H4 forbids even that justified growth, it conflicts with exact membership.

**Derived — compatibility premise, doubtful as a universal claim.** The invariant requires preserving legitimate behavior, but the sources alone do not define every legitimate extension. A valid ownership practice might involve static task structures or unusual execution contexts. Requiring a newly allocated owner record could exclude it.

**3. Can everything coexist?**

**Derived — conflict under the strongest H3 reading.** Suppose A opens the library, closes it, and remains alive. The library exports a block, which is later explicitly freed. H3 releases everything the accounts took with the last block. If that means no opener-history information may survive, the system has forgotten A although H1 says closing did not end A’s eligibility.

**Derived — indistinguishable histories.** Compare that execution with one where B opened instead. Arrange identical current library open counts and identical live owners. After all historical information disappears, the states are indistinguishable. If another block is exported while the library remains loaded, H1/H8 require different possible-holder sets. The same state cannot produce both answers.

**Tried — history model.** I enumerated seven nonempty holder subsets of three owners. Erasing all accounts merged histories requiring different membership sets. Retaining the membership information avoided the collision. This demonstrates the information requirement; the retained version deliberately does not satisfy the strongest interpretation of H3.

**Derived — limit of that result.** H3 might mean reclaiming separately allocated block accounts while permitting history embedded in still-needed owner or module records. Then the particular conflict disappears. The contract does not clearly distinguish those accounts. I am identifying the consequence of an interpretation, not silently adopting an exception.

**Derived — H9 also depends on attribution.** With N independently eligible owners, there are \(2^N\) possible membership sets, requiring at least N bits somewhere. If all extra tracking for one forgotten block must fit within 5 KB, arbitrary N is impossible. If independently justified owner records are excluded from that charge, the counting argument does not establish a violation. Their actual contribution still needs measuring.

**Tried — bounded representation.** A five-owner model truncated membership to four bits and found a collision between the empty set and owner 4 alone. This is a deliberately faulty encoding. The general bound follows from counting possible states, not from this particular encoding.

**Derived — minimum facts.** Before an opening becomes successful, the mechanism needs the owner’s incarnation, library incarnation, and whether their relationship already exists. Before exporting a block, it needs allocation provenance and its applicable holder domain. At an end, it needs an authoritative owner identity and enough surviving information to remove exactly that owner’s rights.

**Derived — suppliers.** Startup and execution boundaries supply program identity; module management supplies loaded-module identity; library opening supplies the relationship event; the allocator supplies block provenance; lifecycle management supplies the final event. These can share storage, but their facts remain distinct.

**4. My revised architecture**

**Derived — revision.** I replace “a referenced runtime context owns the pool” with three separate concepts: an execution owner, a library incarnation’s eligibility history, and an allocation domain. Runtime bases become temporary clients of those records. Closing a runtime removes a client attachment, not an eligible owner or allocation domain.

**Derived — allocation mechanism.** Exported blocks receive private headers containing domain identity, size, and reclamation links. Headers grow the original allocation rather than requiring separate allocation. The release path resolves provenance from that header and uses permanent allocator code. It must not call into an unloaded library.

**Derived — retention mechanism.** Each domain tracks whether its library incarnation remains loaded, its live eligible-owner count, and its exported blocks. Explicit free releases one block immediately. Otherwise, unload plus the last eligible-owner end makes remaining blocks reclaimable. No new owner is added merely because memory is scarce.

**Derived — record lifecycles and failure behavior.**

| Record | Creation and destruction | Missing-memory consequence |
|---|---|---|
| Owner identity and end state | Established before work begins; storage ends after its final publication and references | Must use preexisting capacity or permitted growth of an existing allocation; a new mandatory allocation is not justified by H5 |
| Library/domain anchor | Established for a library incarnation; survives runtime closure and code unload while blocks need it | Prefer space in an existing creation allocation; retaining a large carrier allocation can violate H9 |
| Owner–library membership | Set on first successful open; cleared at owner end | Must already have capacity; dropping membership, rejecting an otherwise successful open, or substituting unrelated owners fails the contract |
| Block header | Included in the original allocation; destroyed with that block | Failure of the grown original allocation is allowed only under H5’s allocation-site reading |
| End/reclamation state | Embedded before it can be needed; retired after its final use | No allocation is permitted at end; queue storage must also be embedded |
| Runtime attachment | Created and closed with the runtime base | Its allocation failure must not alter existing block rights |

**Derived — unresolved admission problem.** For general shared-base libraries, first opening need not create a per-opener allocation to enlarge. My earlier proposal’s new membership allocation therefore fails H5/H6. I have no valid fallback that preserves H8 after that allocation fails.

**Derived — possible reservation scheme.** A system could reserve pair capacity when the younger of an owner and a library incarnation is created. Its existing creation allocation grows to cover the older endpoints. Subsequent opening sets an existing membership field. Repeated opening by the same owner is idempotent.

**Derived — why that is not a completed solution.** This scheme assumes an interceptable creation allocation for every legitimate owner. It can reserve substantial unused space, and its carrier records may outlive the objects that originally carried them. It also needs a precise H3/H9 accounting rule. I would not label it compliant merely because it avoids an allocation during open.

**Read — present obstacles.** `compiler/crt/stdc/malloc.c:__init_memstuff()` allocates a context and creates a pool; `__exit_memstuff()` acquires a semaphore and destroys the pool at the final base reference. `free.c:free()` chooses the current base’s pool. These are concrete reasons the present mechanism and my earlier context-only revision do not meet the stronger contract.

**Read — hidden allocation.** `rom/task/SetTaskStorageSlot.c:SetTaskStorageSlot()` may allocate or grow the task’s slot array. Therefore “put it in task storage” does not establish H6. `FreeTaskStorageSlot.c:FreeTaskStorageSlot()` also allocates its free-slot record, and can lose the returned slot when that allocation fails.

**5. Other approaches**

**Derived — alternative A: a reserved eligibility matrix.** Reserve a bounded number of owner and library identities and their entire membership matrix. Opening changes a bit; owner end changes a row and associated counts. No per-opening allocation is needed, and exactness is straightforward within capacity.

**Derived — strongest case and cost.** This offers predictable storage and simple failure-free admission after boot. It may suit a tightly bounded appliance. Its weaknesses are boot cost, unused capacity, and the compatibility consequences of exhaustion. A demonstrated existing system limit could justify capacity; an invented limit would not satisfy the invariant.

**Derived — alternative B: distributed historical witnesses and scanning.** Store an opening witness with each owner rather than maintaining a central holder set. Reclamation scans living owners for witnesses referring to the domain. Runtime closure leaves those witnesses intact.

**Derived — strongest case and cost.** This keeps ownership close to lifecycle knowledge and can avoid central membership counts. It trades cheap updates for scanning and requires safe access to owners ending concurrently. It still needs capacity for witnesses, exact incarnation handling, and an explanation of whether surviving witness storage satisfies H3/H9.

**Derived — deciding evidence.** Measure actual owner/library populations, unused reservation, retained carrier storage, and worst end latency. Demonstrate how legacy owner creation obtains storage without a new refusal. The alternatives differ in representation and synchronization, but none escapes the information requirement.

**6. Hard sequences**

**Derived — sequence one: closed runtime, unloaded code, surviving holder.** A opens L, receives p, and closes L. L closes its runtime and later unloads while A remains alive. My revised domain survives independently of both code and runtime. It preserves p. Explicit free uses permanent code; otherwise A’s final end permits reclamation. A pool owned solely by the runtime base fails this sequence.

**Tried — termination model.** I enumerated all 120 serial orderings of explicit free, unload, two owner ends, and runtime close. Reclaiming at runtime close violated safety. Ignoring runtime close and reclaiming after explicit free or unload plus the final owner end passed. This checks abstract serial rules, not concurrent implementation correctness.

**Derived — sequence two: tracking failure at successful open.** A opens loaded L when new bookkeeping cannot be allocated. A receives p; L unloads; all recorded holders end while A remains alive. Omitting A frees p too early. Retaining it for every live owner includes non-openers. My design succeeds only if A–L capacity already exists. Otherwise it fails admission to the contract.

**Tried — failure injection.** Across the three-owner subsets and ended-owner subsets, both “omit the failed opener” and “use all owners” produced membership errors. Exact preexisting state passed. The model establishes that those fallback policies are wrong, not that reservation is affordable.

**Derived — sequence three: final free races final end and unload.** All three operations may decide that domain destruction is due. The design needs one atomic claim to final destruction and protected access to the anchor until the claim is settled. An atomic block count alone does not protect the anchor itself. I have not implemented a reclamation protocol satisfying the strongest no-wait reading.

**Derived — sequence four: unload, address reuse, late end.** L unloads while its data survives; a new library occupies the same base address. A late end for old L must not alter the new domain. Non-reused incarnation identity or retained identity objects prevent confusion. Finite generation counters require a wrap rule.

**Derived — sequence five: zero blocks, then new exports.** Freeing the final block should release block storage and unnecessary domain machinery. The still-loaded incarnation’s eligible-owner history remains necessary under the historical H1 reading. This is where literal “all accounts” reclamation prevents my design from satisfying H3.

**7. Responsibility, placement, and runtime reopening**

**Derived — responsibility.** Lifecycle management should answer for owner identity and final events. Library management should answer for successful opening attribution and incarnation identity. Allocation management should answer for provenance and physical reclamation. CRT libraries should adapt their APIs to those mechanisms.

**Derived — physical placement.** The small identity, atomic-state, and reclamation core should be available from system startup and remain resident. It can reside in Exec or an equally early permanent component. A lazily opened runtime library is an unsuitable foundation for notifications that can precede DOS or outlive that runtime.

**Derived — modular cost.** Optional domain structures should exist only for participating libraries and allocations. Ordinary users would still pay for any universally added owner fields and lifecycle hooks. The complete matrix alternative has much higher baseline cost. Calling a component optional does not remove dependencies required for universal coverage.

**Derived — concurrency requirement.** `Forbid()` must not be treated as proof of exclusion across CPUs. Publication, membership changes, and final destruction require target-supported atomic operations with specified ordering. A blocking semaphore violates a no-sleep interpretation; a spinlock still waits; a lock-free retry loop does not prove bounded completion.

**Derived — deferred work qualification.** Publishing an embedded reclamation request can make notification short and allocation-free. Physical reclamation then happens later. That is acceptable only if H3 permits bounded deferral and H9 includes queued storage. Unbounded deferral would simply move the leak.

**Derived — runtime close/reopen.** Previously exported blocks remain in their original domains with unchanged addresses and eligible owners. Reopening attaches the new runtime base to appropriate existing provenance. It must neither reset ownership nor reclaim old pools merely because the previous base closed. If multiple old domains survive, release must identify the correct one independently of the new current base.

**8. What would refute this report?**

**Derived — counterevidence to seek.** Show that the approved meaning of H3 permits persistent historical witnesses and that H9 excludes their independently justified storage. That would remove my strongest apparent conflicts. Show an existing, failure-free source of membership capacity for every permitted owner and opening. That would answer the central admission objection.

**Derived — implementation experiments.** On AROS, inject failure at every allocation around opening and ending; repeat load/open/close/unload cycles until memory stabilizes; retain one tiny forgotten block and measure everything it prevents reclaiming; force simultaneous final free, unload, and owner ends on several CPUs. Test runtime closure and reopening while old allocations remain live.

**Derived — limits.** The host models do not prove legacy compatibility, actual retained-byte bounds, target atomicity, or end latency. They reject specific mechanisms and expose information that a working design must preserve. My revised architecture remains a conditional design, not a claim of satisfying the approved contract.

**Derived — what surprised me.** The difficult resource is opener history, even during periods with no exported blocks. Protecting an existing pointer is comparatively simple; knowing exactly when its possible holders disappear is the harder obligation.

**Derived — what in the questions may have led me.** Part 1 encouraged separation of lifetimes, which helped identify runtime closure as the wrong boundary. Part 2’s request for an architecture could encourage presenting one before proving its admission and accounting rules. I have resisted that: under the strict readings described above, I do not have a compliant architecture.