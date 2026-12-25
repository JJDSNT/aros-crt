# Architectural alternatives, confronted

Date: 2026-12-25, at the project owner's request. The [descriptions](alternatives.md) and the [protocol](evidence/alternatives/protocol.md) were committed first. Judgement for each scenario: [table](evidence/alternatives/judgements.tsv).

**On paper only.** Nothing was built or run, so there is no Red and no Green here. No alternative is chosen, and none is recommended. Upstream at `5e0716c030`. Certainty: **S** static analysis or logic, **P** predicted, **H** needs an experiment, **U** undetermined.

> **Examined later the same day:** the marks treat one weakness unequally, in favour of RUN ([circularity](circularity.md#4-unequal-treatment-in-the-first-confrontation)), and "by design" is weaker than it sounds ([meta-qualification](meta-qualification.md#8-do-these-limitations-stop-the-confrontation)). Text and judgements below are as first published.

> **Second delivery:** results 1, 2 and 5 hold as worded for whole designs; [seen by responsibility](responsibility-space.md#4-what-the-separation-changes-in-the-first-confrontation) they divide. The four decisions of section 5 are [reworded](confrontation-questions.md#4-what-changed-against-the-four-decisions).

## Result

1. **The alternatives fall into two families.** State is found either through *who is running* (RUN, PROCESS) or through *the door that is used* (DECLARED, OPENER; today a mixture). Each family fails exactly where the other works: libraries that one program loads and others use (section 2).
2. **For a library that says nothing, no rule by itself serves both needs** (S). The same call, from the same module, through the same base, in the same task, allocates for the client one time and for the library the next. This is the core of the open questions AQ-07 and AQ-08. It is a decision about the contract, and no mechanism takes it away.
3. **Both references fail as final states.** Writing the contract down (REF-0) leaves a correct program exposed to the fault of another. Minimal corrections (REF-1) separate programs, but promises at a program's end still wait for the last close.
4. **PROCESS does not stand as a design.** It breaks commitments of AmigaDOS, and for threads it needs what it set out to replace. A process owned by a *library* remains a usable means.
5. **OPENER is coherent and strong for programs, but cannot share by itself.** What a client shares by number, such as a descriptor, does not reach the library's own table.
6. **DECLARED is close to upstream's recent steps, but existing programs announce themselves too late, and end without announcing after `Exit()`.** For nested programs, only somebody outside can say that the inner one is over.
7. **For RUN we found no contradiction with a grounded guarantee.** This is **no recommendation**. Its weak points lie where our catalogue is weakest: libraries that keep state, drivers that remain. We proposed it earlier, and our conditions are themselves worded around the *run*. An independent reader should attack this point first.

## 1. Each alternative

"Strongest defence" is the best completion that we found within its own principle.

### 1.1 REF-0, contract written down

| | |
| --- | --- |
| **Coherent?** | as a description, yes. As a contract, no: it gives duties to the author of the library and the damage to the next program |
| **Fundamental limit** | QA-008 (S): `Exit()` is legal and announced, nobody neglected a duty, and the next program still starts with foreign state. R1 showed it in 30 of 30 runs |
| **Strongest defence** | "All libraries comply": helps against retained bases, not against `Exit()`, nested programs or threads |
| **What it is good for** | the text is needed in *every* alternative. Without it a library's author has no rule |

### 1.2 REF-1, minimal corrections

| | |
| --- | --- |
| **Coherent?** | yes, and most of its parts were tried in [R1](r1-results.md) |
| **Fundamental limit** | QA-004 to 006 (S for the logic, the effects predicted): files, locks and directory end with the last close. While a library holds the base, there is none |
| **Strongest defence** | let the program's end code release them, whatever the count says. This works, but then the last close is no longer the end: it is DECLARED in small, beyond the line drawn |
| **Also** | a library without need for state still holds the first program's memory (QA-061); after `Exit()` about 125 KB remain instead of 12.8 KB (R1) |
| **What it is good for** | several corrections are needed in every alternative (section 5) |

### 1.3 RUN, the program that is running

| | |
| --- | --- |
| **Coherent?** | yes for programs. For libraries only with two completions: **a hand-over** and **a change to the library's own execution** |
| **The case named beforehand** (QA-068 to 070) | *detach* is harmless (S): `detach.c` acts before any library is opened, so all state arises in the new process. A *driver that remains* breaks unless its state is handed over. AROS drivers do give a sign, they clear `cli_Module`; whether that may count as the act is a decision (AQ-06) |
| **Found in addition** | **a silent library's own memory** (QA-053). It is allocated during some client's call and would end with that client. Today it survives *because* the base is retained. Ending the retention turns waste into use of freed memory. Keeping ended memory for as long as any library is loaded brings back the growth (QA-007, 061) |
| | **callbacks:** a library that has changed to its own execution has to change back before it calls its client (QA-101) |
| | **which process is a program?** The system would have to tell a program's start from a worker's. A segment list against a plain entry point may do; not examined for all callers (P) |
| **Relation to the direction** | keeps the model; adds a notion to the system outside the C libraries |

### 1.4 DECLARED, the one who says so

| | |
| --- | --- |
| **Coherent?** | in itself yes. Its premise "programs already make both statements" is true for all 215 m68k programs whose opening list we [read](evidence/alternatives/library_order.txt), and **does not carry as far as we had written** |
| **The beginning comes late** (S) | libraries are opened and constructors run before the announcement. 15 of the 215 open another library before their first C library, among them bz2, z1, usergroup and freetype2, which use the C library themselves. For whom are those openings? They can be assigned later, by a guess of the kind that the design wanted to abolish |
| **The end comes early** (S) | destructors run after the announced end (QA-103). It can only mark that the end is *near* |
| **The case named beforehand** | after `Exit()` of a single program the next announcement gives a clean start: harmless. **In a nested program it is a contradiction** (QA-010, S): the inner program never said that it is over, so a library opened next by the outer one is counted to the inner one |
| **Second contradiction** (S) | a module with one base for all clients has one door. A second program's call arrives at the first one's state (QA-046, 047). 27 modules (m68k: 22) are of this kind |
| **Strongest defence** | ask who is running where the door does not say. This repairs both and is RUN |
| **Its strength** | the only design in which a library or a **group** can say what it is, inside the C libraries alone |

### 1.5 OPENER, the module that opens

| | |
| --- | --- |
| **Coherent?** | yes, more than the others: nothing is found, so nothing wrong is found. Clean starts, `Exit()`, a library's memory and end follow without completion |
| **The case named beforehand** (QA-043) | contradiction with today's interface (S). It reaches further than expected: a posixc `FILE` also holds only a number, looked up in the table of the base that is called (`fwrite.c`). So QA-042 falls too |
| **Strongest defence** | descriptors known to the whole system, or interfaces that carry more than a number. The first leaves the principle, the second needs changed clients and libraries |
| **Also** | a library's streams are still those of the process that opens it, as the line of AROS that uses this design [found](community/issue-2100-discussion.md) |
| **Relation to the direction** | in conflict, by the owner's decision. Nothing here speaks for reopening it. It remains useful as a measure: it shows which guarantees need no search at all |

### 1.6 PROCESS

| | |
| --- | --- |
| **Coherent?** | no. A pthread *is* a DOS process, so "each process for itself" separates a program from its own threads (QA-026 to 031, S). A group of processes repairs that and is a run |
| **The case named beforehand** (QA-016) | contradiction (S): a command in another process has another CLI, directory and variables. In addition `RunCommand()` promises to run in the caller's process |
| **What remains** | a process that belongs to a library. Known from Inference and OpenAL. It costs a process and a stack, and messages for each request |

## 2. The difference that matters most

A library with one base, loaded by program A, is called by program B and does not say for whom it acts:

| What the library does | Through *who is running* (RUN, PROCESS) | Through *the door* |
| --- | --- | --- |
| writes to a stream or descriptor of B | right | DECLARED: A's state. OPENER: its own |
| prints a message, reads a variable | B's | DECLARED: A's. OPENER: its own |
| allocates what B will free | right | DECLARED, OPENER: only if the block knows where it came from |
| allocates a cache that it keeps | **ends with B** | lives as long as the door |
| starts a worker of its own | worker belongs to B | belongs to the door |

- **S, by logic:** what arrives with a call ([interface](binary-interface.md#2-what-a-call-brings-with-it)) is the same in the first and the last rows. Whoever wants both has to add information: an act of the library, or a rule by *kind of state*.
- **Rule by kind of state.** Streams, descriptors and settings go with the client, memory with the door. This would cover the table without any act. It is a **combination** and was not examined, by our own rule. It has a visible price: a block that the client forgets to free stays until the library goes, not until the client ends.
- **Today** both work by accident, as long as there is one client. That is why the fault appears "the second time".

## 3. By criterion

| | REF-0 | REF-1 | RUN | DECLARED | OPENER | PROCESS |
| --- | --- | --- | --- | --- | --- | --- |
| **Programs, one after another** (001 to 009) | fails | starts clean; end waits for a library | by design | on condition | by design | by design |
| **Nested programs** (010) | fails | by design | by design | contradicts | by design (P) | contradicts |
| **Threads of a program** (025 to 041) | as today | on condition | by design | by design | on condition | contradicts |
| **Client's contents in a library** (042 to 047) | as today | on condition | by design | contradicts for modules with one base | contradicts | by design |
| **A library's own state** (053 to 058) | as today | on condition | on condition | on condition | mostly by design | on condition |
| **Commands that change the Shell** (015 to 018) | as today | as today | as today | as today | as today | contradicts |
| **Public interface** (089) | kept | kept | kept | kept; additions | needs new forms | contradicts |
| **Existing programs** (088, 090) | as today | H | H | H | H | contradicts |

A cell sums up a group in words. Exceptions are in the table of judgements. Beside these, single faults (pipe, thread keys, exceptions, children after their parent: QA-023, 038, 059, 086) do not depend on the architecture.

### Qualities

Only what follows from the number of objects and steps. **Nothing measured**; the baseline is missing.

| | REF-1 | RUN | DECLARED | OPENER | PROCESS |
| --- | --- | --- | --- | --- | --- |
| **K1 memory** | as today; more left after `Exit()` | one record for each run; less retained | one record for each responsible | a full base for each opening module | a process and stack for each command and library |
| **K2 start and end** | copy of the task's storage | begin and end of a run, also for commands that never use C, unless it costs nothing without users | little | as many openings as today, more state for each | creation of a process for each command |
| **K3 call** | as today | how to find the run: undetermined | none for the program's own calls | could lose the search | messages for a library's own purposes |
| **K4, K6** | U | U | U | U | U |
| **K5 growth** | with the storage slots in use | none by necessity | with the responsibles, if searched | with openings | with processes |
| **K7 processors** | nothing new | nothing new by necessity | nothing new | nothing new | nothing new |
| **K8 for authors** | "keep no base of a client", hard to check | say when you act for yourself | the same; and declare groups | pass on whatever is shared | keep a process, avoid deadlock |

**One point for RUN and REF-1** (P): they put work into the start of *every* command, also of those that never use the C library. The [quality text](quality-attributes.md#4-when-may-a-number-become-a-limit) asks for a reason in that case.

### Structure and transition

| | New concepts | In steps? | What can break on the way | Can it be taken back? |
| --- | --- | --- | --- | --- |
| **REF-1** | none | yes, corrections are nearly independent. In R1 some were not: restoring slots needs the thread keys and #2904 | errno into foreign memory, if incomplete (R1) | yes |
| **RUN** | run; hand-over; a library's execution | yes: the end of runs first, kind by kind of state | **silent libraries that keep memory**, as soon as memory really ends with the run | until other software uses the notion |
| **DECLARED** | responsible apart from the base; naming; groups | yes, kind by kind. Upstream has begun: memory, locale, errno | the same | new public functions stay |
| **OPENER** | forms for passing | hardly: program and libraries have to change together where they share | everything shared by number | hardly |
| **PROCESS** | another start of commands | no | scripts and commands that change the Shell | yes |

## 4. Open questions: what the alternatives answer

| | RUN | DECLARED | OPENER | Does it separate the designs? |
| --- | --- | --- | --- | --- |
| **AQ-07** memory in a library | the client's | the door's | the library's | **yes, most of all** |
| **AQ-08** messages, variables | the client's | the door's | the library's | **yes** |
| **AQ-06** open without closing | leak, unless handed over | leak, unless declared | the opener's matter; works for a driver | **yes** |
| **AQ-09** groups | free | a named group | free | yes; only DECLARED has a place for it |
| **AQ-12** plain processes | the creator's program | whose door they use | whose base they are given | yes, in the edge cases |
| **AQ-04** a library's exit functions | end of its execution: unloading | free | at its close | partly |
| **AQ-14** existing binaries | gain without linking; silent libraries at risk | programs gain; modules with one base do not | no search; sharing at risk | **yes** |
| **AQ-15** `Exit()` | noticed; what to do is free | unnoticed until the next start | unnoticed | yes |
| **AQ-10** silent continuation, **AQ-22** `RemTask()` | free | free | free | no |
| **AQ-01, 02** variables, directory | free | free | free | no; only PROCESS forces an answer |
| **AQ-03, 05, 11, 13, 17 to 21** | free | free | free | no |

**Of the 14 proposed guarantees,** four pull the designs apart: QA-046 and 047 (serve each client) against QA-053 and 056 (keep what is one's own). QA-055 and 058 cost each design a completion. The others (013, 050, 060, 072, 083 to 085, 101) hardly separate the designs that remain. **Principle D** separates none but PROCESS. **Principle E** (a visible act) is what RUN and DECLARED both need for a driver that remains.

## 5. What follows

**Settled by analysis alone** (S):
- `Exit()` and nested programs can only be noticed from outside the program;
- the existing announcements enclose `main()`, not the program;
- a module with one base cannot tell its clients apart by its door;
- a silent library cannot be served in both roles by one rule for all state;
- a descriptor does not cross to another table by its number;
- a process for each command breaks AmigaDOS.

**Needs experiments** (H), in no order and **not authorized**:

| Question | Bears on |
| --- | --- |
| How many existing libraries keep memory from one client's call to another's? Partly by reading | RUN, DECLARED: size of the risk in transition |
| Do existing programs and drivers work, above all those with [workarounds](workaround-patterns.md)? | all |
| Cost of a run's start and end for commands without C; baseline K1 to K4 | RUN, REF-1 |
| Behaviour on several CPUs, on m68k and on native systems | all |
| `vfork()` before `exec()` | all |

**Contract decisions that are really necessary** before a choice:

| | Decision | Why |
| --- | --- | --- |
| **1** | Whose is what a *silent* library creates: one rule for all, or by kind of state? (AQ-07, 08) | separates the families, whatever the mechanism |
| **2** | Is there an act by which state outlives its program, and does an existing sign count? (AQ-06, principle E) | a driver in AROS depends on it |
| **3** | May the definition go beyond the C libraries, that is, may AROS know what a run is? | without it `Exit()` in nested programs stays open. **Upstream has to agree** |
| **4** | Does a plain process belong to its creator's program? (AQ-12) | needed for the end of a run |

All others can wait. This is shorter than the [list in the readiness assessment](readiness.md#33-must-be-closed-before-a-choice), which had asked for all 14 guarantees and D.

**Common to all serious alternatives,** hence useful whatever is chosen (an observation, not a proposal to start): the text of the contract; no closed base as parent; thread keys; a close that touches only its own; stream memory from the common pool.

**Observation, not examined:** RUN lacks a way for libraries and groups to say what they are; DECLARED lacks somebody who notices the end. Each lacks what the other has. That suggests a combination, and it is exactly the kind of conclusion that pleases its authors. It should be formed and attacked separately.

**Relation to the established direction:** nothing found requires leaving the present model of one base for each program. What does come up is whether the definition of lifetime can stay inside the C libraries (decision 3).

## 6. Were our predictions right?

| | Prediction | Outcome |
| --- | --- | --- |
| 1 | both references contradict a mandatory guarantee | yes |
| 2 | no pure design does without completion | yes |
| 3 | every design comes to need a run | **no.** OPENER does not. It pays with new interfaces |
| 4 | no design answers AQ-07 and 08 without an act by libraries | **badly worded.** Every design *gives* an answer. None gives one that serves both roles |
| 5 | differences concern end and existing binaries more than ordinary operation | **no.** The largest one concerns ordinary calls from libraries |

## 7. Limits

- **One author** for foundation, designs, criteria and judgement. RUN stands best and is ours: treat this as a warning.
- **The catalogue leans towards programs.** Most grounded scenarios concern them, most open ones concern libraries. An alternative that is good for programs looks better here than it may be.
- **"No contradiction found" is not "none exists".** "By design" means that it follows from the principle, not that it can be built well.
- Completions were sought for each design, but not with equal knowledge: we know RUN and REF-1 from experiments, OPENER from reading, the others from thought.
- The rule of not combining keeps the comparison clean and unrealistic.
- No expectation, class or condition was changed. Nothing found here contradicts one.

**Before a choice:** the four decisions, an independent reader (first for point 7 of the result and section 2), the combination examined by the same protocol, then experiments with whatever survives.
