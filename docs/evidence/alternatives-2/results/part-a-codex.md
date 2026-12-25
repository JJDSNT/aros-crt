# Part A: the space of possible solutions

This is a map of choices, without recommendation or ranking. “Failure” below means the characteristic case an answer must handle, not that every implementation necessarily fails. Choices conflicting with fixed contract clauses are boundary cases, not compliant solutions. A/B labels identify mechanisms present, not contract compliance.

## 1–2. Responsibilities and positions

**R1 — Responsibility.** Assign each state item one responsible, its authority, and an authorized transfer rule; otherwise a driver’s memory dies with its installer or becomes nobody’s obligation.

Positions: program/run, thread, module, explicit group, resource object, opener, or system domain. Each fails when its boundary differs from the state’s semantic lifetime: respectively detached services, shared program data, client results, unspecified membership, non-object settings, multiple openings, or run isolation. Mixed policies by state kind are possible; their failure is an omitted or contradictory classification. The contract already fixes several classifications. Borrowing and shared access need not transfer responsibility; transfer-on-use without authorization violates principle 2.

**R2 — Call beneficiary.** Select whose contents each operation uses, including nested calls and callbacks; otherwise a library prints into another client’s stream.

Positions: explicit context/capability (missing propagation); dynamically scoped task context with push/restore (unmarked transitions or nonlocal exits); library-base selection **A/B** (a fixed shared base cannot distinguish clients); calling-module/return-address inference (one module serves itself and clients); object-derived context (no object for `malloc` or locale); combinations with explicit overrides (precedence ambiguity). Task location alone cannot establish responsibility. Callback entry must select the client again.

**R3 — Representation and compatibility.** Represent and locate state while preserving whichever binary interfaces are promised; otherwise old code writes into an obsolete base layout.

Positions: state embedded in bases **A/B** (layout and lifetime coupling); stable base facade pointing to contexts (cached interior pointers bypass redirection); side tables keyed by base/task/run/object (ambiguous keys, stale entries); explicit context objects (requires interface changes); broker/service-held state (raw pointers and synchronous callbacks resist mediation). These can coexist. Separate bases need not mean separate contents: **A** shares allocation pools across bases. A common base need not mean common contents if calls perform another lookup.

**R4 — Resource provenance and aliases.** Resolve an existing resource’s backing state and distinguish access, duplication, and transfer; otherwise `free` selects the wrong pool or descriptor 4 names another file.

Positions: current-base pool/table **A/B** (cross-domain use); shared allocator/table domain (**A** shared memory contexts and system descriptor registry) (unintended lifetime or namespace coupling); owner metadata in object/header (overhead and stale owner); external provenance registry (address reuse); explicit owner-bearing handles or release functions (legacy callers lack them). Generation identifiers address reuse, not ownership ambiguity. A duplicated descriptor can reference the same open file while belonging to another descriptor table.

**R5 — Run identity and boundary evidence.** Identify run membership, nesting, continuation, and the event ending each responsible; otherwise returning from `RunCommand()` destroys a still-running worker’s state.

Positions: open/close observations **A/B** (not program boundaries); startup/exit announcements (constructors, destructors, abrupt termination); DOS command hooks (other launch paths and detached continuation); process/task hooks (nested runs and multiple tasks); explicit join/detach/end protocol (silent legacy participants); combined OS and runtime run tokens (coverage gaps). **A** uses task storage plus `pr_ReturnAddr` comparison for memory-context separation; repeated or unobserved transitions remain proof obligations. A membership count is insufficient unless membership changes are observable and an ending authority is defined.

**R6 — Readiness and publication.** Publish only usable state and handle failed initialization atomically; otherwise a callback sees a half-built descriptor table.

Positions: eager initialization before publication (startup failure and recursive constructors); lazy initialization (first-call races/reentrancy); staged publication by component (dependency cycles); transactional creation with rollback (rollback itself requires ready dependencies). Existing open hooks **A/B** initialize state, but that alone does not prove complete publication safety. The admission mechanism must also reject retired generations.

**R7 — Semantic retirement.** Specify what ends at the event, including external effects and cleanup ordering; otherwise a surviving reference keeps a file locked after the run ends.

Positions: retirement transaction at an explicit run event (must cover abrupt exits); synchronous OS-enforced revocation (needs control of external resources); bounded shutdown phases including callbacks and destructors (callbacks may recreate effects); close/disuse-triggered retirement **A/B mechanisms** (cannot substitute for an event when other users retain references). Streams, descriptors, underlying handles, buffers, and locks require separate rules. Cleanup may access only components still ready; ordering must prevent new effects from escaping retirement.

**R8 — Storage reclamation.** Keep retired storage until its last permitted use and determine how that use is known; otherwise a concurrent call dereferences freed memory.

Positions: reference counts (**A** memory-context base counts) (cycles and uncounted raw pointers); explicit leases/pins (missed releases); epochs/quiescence (stalled users); tracing (roots and finalization ambiguity); region destruction after joined users (escaping pointers); permanent retention (unbounded resource consumption). Combining methods is possible. Refcounts for bases are not automatically counts of active calls or object users. Delayed storage reclamation cannot delay external retirement.

**R9 — Access and concurrency.** Define which other tasks may operate and how operations serialize with retirement; otherwise a worker races descriptor closure.

Positions: confinement (existing cross-task sharing fails); synchronized shared state (**A/B** contain protected pools/semaphores) (deadlock or incomplete coverage); capability-based permissions (capability propagation); owner-task message dispatch (owner termination and reentrant callbacks); immutable snapshots (mutable operations still need authority). Permission and locking are separate: synchronization does not establish entitlement. Abrupt task removal while holding locks needs an explicit recovery or exclusion rule.

**R10 — Cleanup execution context.** Select who executes each cleanup action with which dependencies and credentials; otherwise expunge runs a process-dependent destructor in an unrelated task.

Positions: ending task (unavailable after `RemTask()`); last releaser/unloader (**background’s expunge mechanism**) (wrong DOS context); dedicated executor (must preserve required context and code); responsible’s designated worker (worker can die); split logical revocation and deferred context-free disposal (misclassified effects escape). Module code must remain loaded while its callbacks are possible. A rule selecting an executor does not make that executor available.

**R11 — Initialization and inheritance.** Define fresh, copied, shared, or transferred initial state and its source for every creation path; otherwise a nested program inherits its caller’s exit list.

Positions: fresh defaults (loses expected environment/descriptors); copied snapshot (stale values, pointer aliasing); live shared state (unexpected interference); selective inheritance (inconsistent dependencies); explicit transfer (source must relinquish authority). **A** explicitly selects parent memory-context inheritance for pthread/vfork paths; **B** has a fake-vfork base redirect. Fresh state can have the same responsible; inherited contents can have a new one. CWD/environment policy must resolve DOS-process versus program scope.

Apply these questions separately to program memory, streams, descriptor entries, umask, identities, global locale, signal handlers, random state, and exit lists; to thread errno, locale, and signal masks; and to open-file locks, buffered output, CWD, and environment. A stream’s integer descriptor, its table entry, and the underlying handle are different items. Library exit callbacks also require separate decisions about whose termination triggers them and whose contents they see. A group needs one collective authority and a rule for member departure. Exec/vfork transitions require explicit decisions about replacement, temporary sharing, and restoration.

## 3. Independence and dependence

The following covers the pairs with direct coupling; no claim of arbitrary Cartesian composition follows.

| Pair | Witness or dependence |
| --- | --- |
| R1/R2 | Constructed: keep run ownership, replace explicit arguments with a dynamic context stack. Selecting a client does not transfer ownership. |
| R1/R3 | Existing A: distinct stdc bases share a pool. Constructed: one facade selects several run domains. Storage topology does not determine responsibility. |
| R2/R3 | Constructed: the same side-table contexts can be selected by tokens or a task stack. ABI-exposed fields constrain transparent redirection. |
| R2/R4 | Constructed: allocation uses an ambient client; freeing uses recorded provenance. Conversely correct routing cannot recover a pool from an untagged foreign pointer. |
| R1/R4 | Constructed: retain the allocator identity when responsibility transfers. Allocator provenance and ending authority differ. |
| R1/R5 | Dependent: a run-owned domain needs a defined run-end event. OS process ownership could use process death, but changes the guarantee for nested runs. |
| R5/R11 | Constructed: the same nested-run token can start fresh locale or copy it. Inheritance does not establish membership in the same run. |
| R6/R7 | Common admission state machine, opposite transitions; independently choose eager initialization and OS retirement. Both require atomic visibility relative to calls. |
| R7/R8 | Constructed: revoke descriptors at run end, retain pinned table storage. Vary reclamation without changing the event. |
| R7/R10 | Constructed: synchronous broker revocation, later worker disposal. An event deadline constrains scheduling of effectful cleanup. |
| R8/R9 | Constructed: keep a mutex while replacing refcounts with epochs. Mutual exclusion alone does not prevent reclamation of a waiting user’s object. |
| R9/R10 | Constructed: same access permissions, owner or service executor. Context-sensitive operations constrain the substitution. |
| R3/R8 | Dependent for exposed pointers: preserving their usability forbids moving/freeing their backing storage until permitted uses cease. |
| R4/R11 | Constructed: copied descriptor tables share an open-file object. Namespace inheritance differs from underlying-resource duplication. |

Thus “the context” splits into responsible, beneficiary, namespace, storage, and executor. “Lifetime” splits into admission, external retirement, storage retention, and code retention. Conversely pool headers, stream back-pointers, and descriptor maps are instances of provenance; constructor ordering and exit ordering are parts of one dependency lifecycle. This does not require one physical mechanism per question.

## 4. Impossible or incoherent combinations

- Perfect inference of intent from two observationally identical library calls is impossible. Base, task, and return address cannot supply absent information.
- A fixed shared base with one embedded client state and no other discriminator cannot provide simultaneous independent client contents.
- One unstacked task slot cannot distinguish nested active runs; one task per domain cannot alone represent a run spanning tasks.
- Transparent per-run switching of exposed base fields is incompatible with arbitrary retained interior pointers unless storage, access, or compatibility promises change.
- A deadline at run end plus cleanup only at last close is incoherent when a different user may keep the library open indefinitely.
- Complete abrupt-exit coverage cannot rely solely on code executed by the dying task. Existing listed hooks do not establish universal coverage, especially for silent continuation.
- Freeing at the event despite outstanding permitted uses violates reclamation safety; leaving external effects active until those uses end violates retirement.
- Fresh independent namespaces plus unqualified foreign descriptor integers cannot preserve their meaning without a mapping or sharing rule.
- Arbitrary destructors needing a destroyed task’s exact context cannot be guaranteed merely by choosing a worker. Likewise unmediated raw-pointer reachability cannot be revoked by deleting a registry entry.

## 5. The silent library

Suppose the same library allocates a client string and a persistent private table through indistinguishable calls. No automatic rule can classify both perfectly.

| Rule | Error and who pays |
| --- | --- |
| Charge ambient client | Private table retires with client: library and later clients suffer invalid access; retaining it instead charges the client/system. |
| Charge module | Client result survives run end: system bears retention, client loses promised cleanup; wrong-pool release can corrupt either party. |
| Charge explicit group/system | Group/system bears retention and interference; run deadlines still require separate retirement. |
| Infer from call site/history | Misclassified branches, callbacks, or changed binaries impose either error above. |
| Require declarations, adapters, or separate APIs | Can distinguish intentions where supplied; library authors/integrators bear changes, unsupported binaries lose coverage. |
| Reject ambiguous operations | Caller loses availability; storage safety does not fulfill a promise that the operation succeeds. |

A declared default makes responsibility deterministic, but cannot guarantee the library’s unstated intention. Explicit adoption can repair ownership only before conflicting lifetime actions, with authorization from the current responsible; escaped private state cannot reliably be discovered afterward. Supporting unchanged ambiguous binaries requires defining which interpretation, and hence which losses, is acceptable.

## 6. Guarantee decisions and comparison questions

Before comparison, settle the supported population: unchanged binaries, constructors/destructors, raw tasks, silent detachment, drivers, hosting libraries, and abrupt exits. Universal coverage requires additional observable boundaries or mediation; excluding cases narrows the guarantee.

Define run completion: command return, designated end, or last registered continuation. These imply respectively explicit adoption of survivors, an ending authority, or mandatory membership tracking. Resolve whether “findable” includes cached pointers and already admitted calls; literal revocation of all raw access requires stronger controls than lookup removal.

Set per-kind responsibility, transfer powers, library defaults, CWD/environment scope, cross-task rights, inheritance sources, and shutdown callback semantics. Program scope implies isolation across nested commands; DOS scope permits their interference. Decide what immediate external ending means for shared open files, buffered output, failed flushes, and blocked I/O. Preserving another responsible’s live use requires separating aliases and obligations.

Clarify `Exit()` guarantees against its documented lack of freeing/closing: strengthening requires new coverage; retaining that exemption weakens the contract. Specify eventual reclamation, resource limits, and failure behavior.

Comparison can then clarify lookup/metadata costs, migration coverage, synchronization, executor requirements, hook completeness, and failure containment. It can expose incompatible guarantees or the cost of supporting a class; it cannot decide which class deserves support or which semantic error is acceptable.

## 7. Presuppositions

“One responsible” favors exclusive authority, though it permits groups and shared access. Nature/creation plus authorized transfer excludes opportunistic reassignment. Event/disuse and the two ends already exclude pure last-reference cleanup for event-owned effects. Thread/process location is expressly denied ownership authority. The C/POSIX table preassigns domains without supplying the normative texts or reconciling “program” with AROS runs. “Client’s contents” assumes the beneficiary is meaningful even when unobservable. “At the event” assumes a definable boundary and feasible cleanup deadline. These are constraints to expose, not neutral implementation facts.

## 8. Uncertainty and provenance

Used only PART-A.md, CONTRACT.md, FACTS.md, BACKGROUND.md and selected source files beneath src/model-A and src/model-B. Checks included runtime configuration, A malloc/free and initialization, and B initialization, exit wrappers, and build definitions. B retains older configuration files; its crt build/configuration governs the per-opener observation. No builds, execution of project code, network, helper agents, or outside subject information were used.

Unproved: complete hook coverage, pointer-use discipline, expunge ordering, actual binary dependencies, inherited-slot race safety, and exact conformance requirements. Supplied facts are accepted where not checked; mechanism presence is not a correctness proof. No architecture is recommended or ranked.
