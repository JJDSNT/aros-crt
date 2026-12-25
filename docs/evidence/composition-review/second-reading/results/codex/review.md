# Second reading

I examined the changed definitions and their direct consequences, using CHANGES, DECISIONS, the first report, the requested catalogue entries and selected unchanged source. No architecture is judged or ranked. A stated limit counts as an answer; an open answer blocks only dependent judgements. The twelve findings distinguish new additions from surviving earlier gaps.

## 1. Earlier findings

These are dispositions of the original witnesses, not claims that every implementation detail is proved:

| Earlier findings | Disposition |
| --- | --- |
| F4 | Settled for default library streams by independent NIL handles; program borrowing now has an explicit validity interval. |
| F16–F19 | Shared-header necessity and cross-table register withdrawn; absent local numbers now fail. G1 corrects the source description. |
| F23–F25 | Own-process executor, detach statement, explicit client-door selection and one keeper now defined. |
| F27, F31, F37, F39, F41, F44–F45 | X policy, scoped main membership, nonreused numbers, survivor endpoint, effective-party precedence and unloading attribution now defined. |
| F21, F26, F28, F35–F36 | Answered partly by definition and partly by limits: outer record restored; abnormal self-sections remain; old doors differ; old per-client openings have weaker identity; pthread waiting is explicit; early AC5 constructors can acquire the program number. |
| F9, F15, F38, F46 | Postponed answers now explicit for non-reporting calls, groups/hosts, unknown library work and signal-handler unloading. F15's broad inventory complaint is substantially answered. |
| F1–F3 | Partial: state inventory, errno and initial values improved; G9–G10 remain. Initial mask is postponed; thread keys/link-library variables have an “as today” alternative, not a new mechanism. |
| F5–F8, F10–F14 | Partial/open: G2–G6 and G11. F6's S/X synchronization remains open; F7's cross-table part disappears. F12's ending-task and abandoned-other-task cases are stated; atomic admission and code retention remain. F14's library finalization event is now explicitly postponed, with composition policies distinguished. |
| F20, F22, F29–F30, F32–F34, F40, F42–F43, F47 | Partial/open: stream dispatch/lifetime details, object-transfer transaction, library-only state, pair metadata, membership-hook capability, late closing, unmarked cleanup and callback/unwind details. G12 narrows F33. Stack pruning and wrapper requirements answer parts of F42–F43; stack changes and unmarked callbacks have explicit limits. Adaptation predictions inherit these dependencies. |
| F48 | Settled in the revised compositions: mechanisms are no longer judged once universally. The unchanged VARIANTS text still needs to be read with that correction. |

I did not reopen each residual technical question as a new finding.

## 2. Every marked A addition

**S1:** The five header choices have composition-specific reasons: handover, pairs, moved blocks, separated opener accounts, and phase ownership. Those reasons justify choices, not unique necessity. AC2's door-only routing and undefined cross-door use follow its idea and are legitimate limits.

**S2:** NIL streams avoid first-client borrowing. Generated initialization selecting the library party is a plausible replaceable mechanism; relinking is acknowledged. Neither is imposed as a universal architecture. Missing other initial values remain G10; construction failure remains G11.

**S3:** Descriptor copies, shared open files, close-on-exec, discarded output/X, failed-exec nonchange and child status are useful definitions consistent with the cited catalogue observations. The catalogue does not itself supply composition-specific bindings or resolve retained-state boundaries. G2–G4 identify these missing answers; no external POSIX text was imported.

**S4, all six policies:** Memory protection follows their ideas: active calls for AC1, keeper responsibility for AC2, the second holder for AC3, living members for AC4, openings for AC5. AC6's postponement is justified because library marks do not count C operations. Their different memory rules are not invented diversity. File settlement is an additional policy choice, not a deduction from those memory rules; G5–G6 and G12 remain. AC2's undefined concurrent closing and AC5's unprotected plain process are explicit limits. Existing pthread shutdown precedes normal cleanup: “does not wait” describes the later policy stage, not the whole termination path.

**S7:** Passing the effective party to a new task is a defined inheritance policy, not proof of the task's purpose. The documented wrong-party worker/callback cases remain limits. The new client-first descriptor exception lacks an operation-level discriminator (G7).

**S10.5:** One cell per thread gives a stable address and cross-door errno visibility. Save/restore defines normal nesting. The Exit value exception is explicit; qualify W3 accordingly (G8). Do not silently add abnormal restoration.

S5, S6 and S8 are accepted definitions, not adequacy claims. S9 makes a source fact available equally. S10.1–S10.4 correctly distinguish policy, postponed contract choices, F classification and the keeper rule.

## 3. Section 2 and source checks

W1–W8 now distinguish required properties from organization and replaceable means. Headers, locks, call counting and routing registers are no longer necessary shared mechanisms. Remaining shared assumptions are the new transition table (G2–G4), common defaults with insufficient scope, and actual present behaviour. A shared fact is legitimate; it must be exact.

Each Present behaviour bullet was checked:

- **Numbers:** inaccurate without qualification (G1). Local lookup, subsystem hooks and EBADF are supported by `__getfdesc`, `__getfdhooks`, and `close.c`.
- **Open files:** `__fdesc.h` defines descriptor counts and `io_lock`; `close.c:76–84` waits only on last close; its final path releases flock. This describes posixc open-file descriptions, not every socket or stdcio object.
- **pthreads:** `pthread.c:2766–2835` registers normal-exit cleanup and cancels then polls without a deadline. It processes workers sequentially: a blocked early worker can prevent cancellation of later ones. “Cancels each” needs that qualification. Exit bypasses this cleanup; this is not a universal impossibility of cancellation by other code.
- **Exit:** `dos/exit.c` jumps to CallEntry's saved state. `runcommand.c` and `createnewproc.c:900` confirm the two stated return contexts.
- **Standard streams:** both getter files read their base fields; both makefiles include those getters in link libraries. Relinking modules to change selection is therefore grounded. A fixed base field does not imply immutable stream contents.
- **Unloading:** `exec/closelibrary.c:70` and `remlibrary.c:65` call close/expunge under Forbid. The statement is supported.

## 4. Mandatory walks

This matrix concerns the catalogue scenarios with completed initialization and required adaptations. **D**: a course is stated; **L**: an explicit limit is part of that course; **U**: missing answer; **P**: explicitly postponed. None means satisfied or unsatisfied. Additional concurrent-end/failure branches remain subject to G5–G6/G11–G12 and the residual findings above.

| QA | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 |
| --- | --- | --- | --- | --- | --- | --- |
| 002, 003 | D | D | D | D | D | D |
| 004, 005, 006 | D | D/L after Exit | D | D | D | D/P running calls |
| 008 | D | L delayed door end | D | D | D | D |
| 010 | D | L errno, G8 | D | D | D | D; T caveat G9 |
| 012 | D | D/L delayed close | D | D | D | D/P running calls |
| 019, 020 | U G2–G4 | U G2–G4 | U G2–G4 | U G2–G4 | U G2–G4 | U G2–G4 |
| 021, 022 | U G2 | U G2 | U G2 | U G2 | U G2 | U G2 |
| 026, 027, 028 | D | D using same door | D | D | D | D |
| 036 | D | D | D | D | D | P end policy |
| 043 | D | D/L client-door support | D | D | D/L private context | U G7 for keeps |
| 045 | D | D | D | D | D | U G9 for keeps |
| 061, 069 | D | D | D | D | D | D |
| 081 | U G1/G6 | U G1/G6 | U G1/G6 | U G1/G6 | U G1/G6 | U G1/G6/G7 |
| 082 | D | D through valid doors | D | D | D | D |

For QA-036, the common unbounded cancellation wait is already a describable branch in every composition; it is not an unspecified bounded-wait mechanism.

## 5. Owner decisions and limits

No new architectural choice is needed to begin independent judgements. The author can correct factual wording, scope defaults, and supply missing composition bindings without changing the contract. Owner clarification is needed if S3 is intended to impose universal reclamation overriding retained-state definitions; that affects QA-019/020 and survivor comparisons. Library exit-function timing remains the owner's open AQ-04/QA-057; library ids and other CV4 initial values remain restricted dependencies. AC6 end policy must stay postponed until defined. No explicit limit is silently repaired or used to suspend unrelated judgements.

I used only this folder, no network or helper agents, and built or ran no source. I did not repeat the first general review, reproduce experiments, measure costs, or audit unchanged launchers, targets and complete implementations.
