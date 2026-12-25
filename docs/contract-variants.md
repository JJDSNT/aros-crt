# Variants of the contract

Date: 2026-12-25. On paper only. **CV1 to CV4 are accepted by the project owner for the confrontation, with precisions that are worked in here. None is adopted as the contract, none is preferred, and no composition is judged.** Contract, catalogue and roadmap are unchanged. Marks: **S** follows from source, interface or logic; **I** our interpretation; **P** predicted.

## Result

1. **V1 and V2 ask the same thing twice:** who bears the consequences when somebody says nothing? Either the silent party, who must speak up, or the system, which keeps things longer (I).
2. **Existing binaries are not an axis.** By the owner's correction, working without linking again is neither a requirement nor a condition for admitting a composition. It is recorded as a consequence (section 5).
3. **That does not make V1 easier.** A silent call stays silent when its library is linked again. Only a change in the library's source can say for whom it acts (section 1).
4. **V2 becomes smaller.** Two answers contradict guarantees that are already founded. And the survivors that we know are not silent: they take their code away from the Shell, which can be seen (section 2).
5. **Four variants are confronted** (section 4). Each differs from another in exactly one answer, so that a difference in the results has one origin.

## Two spaces

| | Contract variants | Compositions |
| --- | --- | --- |
| Say | *what* is guaranteed, and which failure is admitted | *how* it is provided: the [thirteen questions](responsibility-space.md#1-the-questions) |
| Example | "a library's silent object is not lost while the library is loaded" | joint ownership; ownership by the module; a statement by the library |
| Fail when | they contradict a founded guarantee or themselves | they do not provide what one variant demands |

**A composition that fails under one variant is unsuited to that variant, and nothing more.** Only a failure of a guarantee that holds in *every* variant (section 3) says more, and then only about the composition as defined.

No variant names a mechanism. Where a guarantee seems made for one mechanism, this is said.

## 1. V1: what is owed to a call that does not say for whom it acts?

Three levels, which we had mixed:

| Library is | Can the system know the *module*? | ... the *purpose*? |
| --- | --- | --- |
| not linked again | for `stdc` yes, for `posixc` no (model A) | no |
| linked again, source unchanged | can be arranged | **no** |
| changed in its source | yes | yes, where it says so |

So [impossible combination 3](responsibility-space.md#6-compositions) holds for silent *calls*, not only for unchanged *binaries*. **Correction of our earlier wording.**

### Objects that live in memory

| Answer | Admitted failure | Standing |
| --- | --- | --- |
| **timely:** comes back when the client's run ends; a library that wants to keep something says so | the silent cache of a library is lost while others need it | **open.** For it: `malloc()`'s text, "freed for you when the application exits". Against it: QA-053 (*proposed*) |
| **retained:** not reclaimed while the client's run *or* the creating library remains; may stay until unloading | waste, bounded by the library's stay but growing with each client | **open.** For it: QA-053. Against it: the same text. Whether QA-007 (*mandatory*) covers it is **undetermined** (section 8) |
| the library's: not lost while the library is loaded | in addition, the client's result can go too early | **no variant of its own:** a weaker form of *retained*. A composition of this kind is judged under *retained*, and the edge (client uses a result after the library was unloaded) reported apart |
| **both** retained and timely | none | **impossible** for silent calls (S) |
| **no promise**, no responsible | anything | **contradicts condition 1** ("one responsible at any time") |

**What *retained* provides, and what not.** It provides one property: the memory of a silent object is not reclaimed too early *because the system took the wrong one of two parties for its owner*. It does **not** protect against: a pointer used after `free()`; use by several tasks at once; use by a third module after both have ended; loss of files or settings. Its commitments: memory returns late, by an amount that depends on others; nobody is urged to say what is a result; the end of a library has to be noticed. The first wording, "safe", promised more than that.

### Objects that act outside

For a file or a lock, *late* is the damage (principle 5). *Retained* therefore cannot simply be extended to a file that a library opens silently: either its own log closes with a client (QA-054), or a client's forgotten file stays locked. **Open.** It is not varied: every composition states what it does, and both failures are reported. What the *program itself* opens is settled (QA-005, 006).

### Speaking: `stderr`, umask, variables

| Answer | Admitted failure | Standing |
| --- | --- | --- |
| **as the client** of the moment | a library's own file gets the client's permissions (QA-055, *proposed*) | **open** |
| **as itself**, from a fixed start | work for the client ignores the client's settings, unless the library says so | **open** |
| as the *first* client; through a closed handle | - | **excluded** already (AQ-08) |

errno is not concerned: it is the calling thread's (QA-025, 045). What a client *passes* is not concerned either.

## 2. V2: when does a run end if parts of it go on?

| Answer | Standing |
| --- | --- |
| at the **command's return**, always | **contradicts QA-069** (*mandatory*): a program that detaches by the documented way goes on after it. The end must be that of its main code |
| with the **last thread** | **contradicts QA-036** (*mandatory*): a program ends although its threads wait |
| with the **last process**, for everything | **contradicts QA-006** (*mandatory*): `exit()` writes and closes the streams. Possible only for what does not act outside |
| at the end of the **main code**; what is to stay is handed on **by statement** | **open.** Admitted failure: whoever goes on without a statement loses its memory |
| at the end of the main code for effects outside; **memory stays for parts that can be seen to go on** | **open.** Admitted failure: memory kept as long as the part lives, perhaps for ever |

**What can be seen?** Read in upstream `5e0716c030` (S): the display drivers IntelGMA, SDL and Cocoa, `GfxControl` and `detach.c` all clear `cli_Module` before they return. They must, since otherwise the Shell unloads their code. FileX does the same according to our [survey](external-software-survey.md). Consequences:

- [AQ-10](qualification/questions.md) says that "no event can be observed". **For the known cases that is too strong.** The sign can be read at the program's end, also from inside the program.
- The sign says that the *code* stays. It does not say which *state* is still needed.
- **Counting processes is not enough:** a driver may stay without any process of its own. *Can be seen to go on* must mean a living process of the program *or* code taken from the Shell.
- **Not covered by the sign:** resident commands, whose code stays anyway; processes that run a library's code. Without a Shell, IntelGMA clears `pr_SegList` instead; the others were not checked for this. Not examined further.
- A base that is opened and not closed is **no sufficient sign**: QA-009 and QA-068 contain the same act. In both cases the next program starts clean (*mandatory*).

**Streams of a driver** (QA-068, *preserve*) are lost under both open answers unless they are handed on by statement.

## 3. What holds in every variant

Not for deliberation; a composition that fails here fails under all variants:

- the next and the outer program find their own, clean state, also after `Exit()` and after a forgotten base (QA-001 to 003, 008 to 010);
- what the program itself opened is written, closed and unlocked at its end, also if a library stays (QA-005, 006); its own memory comes back (QA-007, 061);
- what is passed works: descriptors and errno (QA-043, 045); threads share the program's state (QA-026 to 031);
- a program can detach (QA-069), and ends although threads wait (QA-036);
- whoever goes on after its run does not reach the next program's state. This is condition 4; QA-014 itself is still *unresolved*.

**Legitimately open, but not varied:** AQ-01, 02 (directory, variables), 04 (exit functions of libraries), 09, 11, 15 (`Exit()` and own files), 22, and C1 to C6. A composition states them as defined or postponed. The variants touch some of them, without deciding: *retained* presupposes a yes to C2 for what a library creates (may a library prolong something of a program that ended?); V1 as a whole is C3 and C4.

## 4. How the answers depend on each other

| Pair | Effect |
| --- | --- |
| *timely* and the end of a run | **strong.** *Timely* needs the end that V2 defines. If memory stays for surviving parts, a permanent part suspends timeliness for that run |
| *retained* and the end of a run | weak. The two demands can largely be tested one after the other |
| V1 inside V2 | **a process has a silent creator too.** A worker that a library starts during a client's call (QA-050, 056) looks like the client's own process. *Seen to go on* then keeps the client's memory for a library's worker |
| speaking and the end of a run | none known. Speaking concerns a moment, not a duration |
| speaking and objects | independent in demand; but both ask whether a library can be a party of its own |

### Proposed variants

| | Silent objects in memory | Silent speaking | Parts that go on | Differs from CV1 in |
| --- | --- | --- | --- | --- |
| **CV1** | timely | as the client | by statement | - |
| **CV2** | **retained** | as the client | by statement | V1, objects |
| **CV3** | timely | as the client | **seen to go on** | V2 |
| **CV4** | **retained** | **as itself** | by statement | V1, both; from CV2 only in speaking |

| | Idea | Who pays for silence | Needs a decision that we do not have |
| --- | --- | --- | --- |
| **CV1** | everything follows the program; exceptions are stated | libraries with caches, drivers | QA-053 would not hold for silent libraries; QA-068 (*preserve*) would be given up for drivers without a statement |
| **CV2** | memory outlives the doubt about whose it is | the system | QA-068 as in CV1; QA-007 stays undetermined |
| **CV3** | a program lasts as long as something of it does | libraries with caches; the system, for permanent parts | what "seen" includes |
| **CV4** | a library is a party like a program | the system; libraries that write or read settings for their client | a library's initial values; QA-068 as in CV1; QA-007 stays undetermined |

CV1 serves as the point of comparison because it is closest to the texts on `malloc()` and `exit()`. **It is a reference of the method, no architectural preference.**

**Why these four.** Each open answer occurs, and each step changes one thing: CV1 to CV2 the objects, CV1 to CV3 the end, CV2 to CV4 the speaking.

**Left out:**
- *retained* with *seen to go on*. Its two demands seem to interact weakly, so CV2 and CV3 should largely foretell it. **This is a simplification for the start, not a finding that the combination is irrelevant.** If a composition surprises us there, it is added;
- *timely* with speaking *as itself*: the same step as from CV2 to CV4;
- mixtures by kind of state, such as `stderr` of the client and umask of the library. They become useful when CV4 shows for which kinds it matters.

**Suspicion against our own choice:** *retained* describes what *joint ownership* provides, and that idea is the author's. Other ways exist (the library's ownership with the edge reported, a statement, holding everything), and its cost is named in CV2: waste that grows with each client. CV1 and CV3 ask for the opposite.

## 5. Existing software

**Binaries that are not linked again:** no axis, no criterion of exclusion. Compatibility is assessed separately. For every composition we record what existing software would need: **nothing**, to be **linked again**, or a **change in its source**.

**Changes in the source are admissible** as an architectural possibility, not only for the confrontation (owner's decision). The absence of adaptations does not restrict the investigation beforehand. Four kinds are told apart, with cost and benefit: those that *express* a legitimate responsibility, that *remove* a workaround, that *compensate* a deficiency of the architecture, and that *shift* responsibility to the consumer without need. [Tests for the four](compositions.md#4-adaptations).

## 6. Which differences can change what is viable?

What a variant demands of a composition, in terms of the thirteen questions. **Predictions to be tested (P), no judgements.**

| Step | Becomes necessary | Loses its importance | Weight |
| --- | --- | --- | --- |
| **objects: timely to retained** | noticing the end of a *library* as well; knowing the *module* at creation, or keeping without distinction; for `posixc` that information is missing today | a way for a library to state that it keeps something | **high:** changes attribution, extent and reclamation. Ownership by the running program alone does not provide *retained* |
| **end: by statement to seen** | relating processes to a run; reading the sign of the code; two ends for one run | the act of handing on, for memory | **high:** changes identity, extent and executor. Noticing by the program's announcement alone sees no later end |
| **speaking: client to itself** | settings for each library, with an initial value; a statement when acting for the client | knowing the running program, *for speaking* | **high for compositions that take the beneficiary from the task or from the opening module**, otherwise small |
| *statement* demanded (CV1, CV3 for objects; CV4 for speaking; CV1, CV2, CV4 for survivors) | an interface that does not exist today (for survivors only `detach.c`, which starts a program again in a second process) | - | medium: an addition that nearly every composition can take up (rule R8: named, judged apart) |

**Expected to be the same in all variants:** the way to a passed object, a clean beginning, content at the start, access by several tasks. These can be judged **once for each composition**, not once for all: the [review](composition-review.md) showed that they depend on it. That limits the work: only attribution, beneficiary, extent, reclamation and executor need a judgement for each variant.

## 7. Limits

- The variants come from the author of the earlier designs. No second evaluator has read them.
- How many libraries keep something silently, and how many create a process for a client, is unknown. It decides how much each admitted failure would *cost*, not whether the variant is consistent.
- That known survivors clear `cli_Module` was read in five places of upstream. It does not show that there are no others.
- *Mandatory* and *proposed* are the present classes of the catalogue. Some *proposed* expectations would be decided by choosing a variant; they were not used here as reasons for exclusion.

## 8. Decisions, and what waits for the consolidation of the contract

Decided by the owner on 2026-12-25: the four variants, with the precisions above. Nothing in contract, catalogue or scope was changed. **To be reconsidered explicitly when the contract is consolidated:**

| Text | Point | Until then |
| --- | --- | --- |
| [Scope](scope.md): "without adaptations in consumers" | no longer restricts the investigation beforehand | adaptations are recorded by kind, cost and benefit |
| QA-102 (*mandatory*): programs "linked before the change" run side by side | contains two demands | **isolation between programs stays mandatory**; the part about old binaries is reported apart and excludes nothing |
| QA-007 (*mandatory*): memory "not freed by a program" | does it cover what a library allocated? | *scope undetermined*; CV2 and CV4 stay |
| QA-088, 089 and the working agreement on the public interface | old programs; changes with approval | reported; a change is named for approval |
| QA-053, 055, 068 | would be decided by choosing a variant | classes unchanged |

**On QA-007: who allocates is not who owns.** A library can allocate for itself (a table), for the program (a string that it returns), or for an activity that several share (a common cache, a device). In all three the *same module* makes the *same call*. So "a library allocated it" does not yet say whether QA-007 applies: for the second case its reason holds, for the first and third it does not obviously. The system sees who allocates, and never which of the three it is.

Next: the [compositions](compositions.md), defined and not judged.
