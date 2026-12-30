# The organization against the whole catalogue: what is missing to close A5

2026-12-30, asked by the owner. **From evidence on record. Nothing was run for it; no plan, contract or expectation changes.** Every scenario with its reason: [table](qualification/confrontation-slices.tsv), made by [this list](qualification/confront-slices.py).

**How it was judged.** *Demonstrated* means a valid run on the slices, hosted x86_64, one CPU, mostly our own test libraries, often one run. Evidence from M, from other lines or from unchanged AROS does not count for the slices. What only an experimental copy shows is *in part*. The state is given by hand, one reason for each; a second reader may judge some differently.

## 1. In short

1. **25 of 107 scenarios are demonstrated, 36 in part, 6 not incorporated, 23 not verified, 16 wait for a decision of contract;** one is withdrawn.
2. **No scenario shows a fault in the division of duties.** One question was *not on our list:* **the end of a group of modules** (section 4).
3. **Of the 81 pending ones only 16 hang on the gaps of A5.** The others are repairs with a known cause, runs that were not made, or contracts.
4. **What is retained is not inevitable.** M retained the same. Most of it goes if we know who opened and for whom a thing was made (section 5).
5. **The strongest lack is none of the single rows:** the pieces were shown in *different builds*. No build has them all.

*QA-014 was corrected the same day: [its state, not its expectation](foundations-before-closing.md#qa-014).*

## 2. The contracts H1 to H9, and the guarantees of the lines

| | State | What is missing |
| --- | --- | --- |
| **H1** who may hold | **in part** | the default keeps for who asked; with the setting "opened", for those with a C library. With a base for each client: not at all |
| **H2** safety | **in part,** as far as H1 | F99 on every line |
| **H3** all comes back | **demonstrated** | - |
| **H4** growth | **demonstrated** | *(b) without end in a program that never ends, as it allows* |
| **H5** no new refusal | **not verified** on the slices | was compared on earlier builds |
| **H6** nothing asked for at an opening | default **demonstrated by its form;** with "opened" **not incorporated** | room before the opening |
| **H7** an end comes once | **in part:** one CPU | several CPUs, F116 |
| **H8** possession exact | **not incorporated.** Safety held in what was run | the exact relation |
| **H9** price of a forgotten block | **demonstrated,** 1.4 to 1.5 KB | - |
| **M's guarantees** | nine back, some in part | [list](guarantees-recovered.md) |
| **J** | exact, in a model only | [two conditions](h1-and-what-is-left.md#the-two-open-conditions) |

## 3. The pending scenarios, by what holds them

| Holds them | Scenarios | Known? |
| --- | --- | --- |
| **the word** *for whom it is made* | QA-007, 047, 055 | A5 |
| **a module is one holder in every form** | QA-053, 054, 056, 105 | A5; shown in copies |
| **who opened** (H1) | QA-044, 066 | A5; *066 waited for a contract and has it: H1* |
| **results and places of a module's work for one program** | QA-052 | A5, trial 2 |
| **for whom in this job** | QA-050 | A5, F129 |
| **for whom a plain process works** | QA-014, 034, 072, 084 | A5; F125, F128 |
| **who may wait at the end** | QA-080 | known, F56; consolidation |
| **the end of a group of modules** | QA-065, 067 | **not considered in A5** |
| a repair of its own, cause known | QA-003, 019, 020, 023, 037, 038, 058, 059, 060, 087, 100 | independent of the organization |
| limit of AROS | QA-036, 107 | known |
| a run is missing, or real libraries | 30 scenarios | verification |
| a decision of contract that was open before A5 | 18 scenarios, most of them AQ questions | owner; *none is needed to judge the organization* |
| last in priority | QA-088, 089 | by the owner |

*The rows add up to the 81. They cut across the classes of section 1: a scenario shown in part can wait for a contract as well.*

**Mandatory, never run on the slices, and able to touch the organization:** first uses at one moment (QA-079), unloading while others open (080), `system()` (076), a child that outlives its parent (086), libraries that hold each other (065). *The rule "who runs says so" is meant to cover them. That it does is read, and T07 was read too.*

## 4. Questions not considered so far

| | | Kind |
| --- | --- | --- |
| **1** | *(Looked into [the same day](foundations-before-closing.md#groups-of-modules): no foundation of its own.)* **The end of a group of modules.** We name one module, and its end is its unloading. Two libraries that hold each other open are never unloaded, so *no end is ever told*. H3 waits for the unloading: what clients forgot in them stays while the system runs. QA-065 is mandatory. *`posixc` and `usergroup` are the known pair; the ends of the slices have not been tried on it* | **architecture, to be looked at on paper.** It may turn out to be a duty of the two libraries alone |
| **2** | **An address taken for an identity.** A stream notes the *address* of its opener's state. After an end the same address can be another's. We [ask for a name that is never used again](step-5-investigation.md#3-identity-use-of-places-again-duration), and do not keep to it here ([the trial](a-stream-says-whose-it-is.md#5-results)) | our own rule, broken; small |
| **3** | **The state of a process** (directory, console, variables) when a thread or library changes it: QA-032, 033, 084. It is `dos`'s and not the C library's | contract; *outside this organization, as far as we see* |

**All other pending cases lead back to what is known.** *That is weaker than it sounds:* the catalogue was written before the slices and asks what we knew to ask.

## 5. What is retained, against M and J

### The same test on every line

T30 *e*: each program forgets a block of 20,000 bytes, the library stays. Bytes left for each program:

| | One base | A base for each client |
| --- | --- | --- |
| unchanged AROS | 2,500 | 36,000 |
| **M.2** | **35,800** | **34,800** |
| **slices** | 27,900 | **2,600** |
| experiment *own* (the module holds) | - | 27,100 |

**M had no way that we lost.** It retained in both forms, for a module was the holder of everything. *A later state of M shows 2,500 with a base for each client. The likely reason is that this library was not linked again there, which M needed; that is not shown, and we do not count it.*

### Each cost, and whether it is inevitable

| Cost | Size | Inevitable? |
| --- | --- | --- |
| a pool for each library that was unloaded | 78 KB, on earlier builds | **no.** 1.4 KB since, by M's form |
| each client without a C library | 117 KB | **no.** 6.3 KB with M, 0.7 to 2.6 with one C library for a module |
| a base of its own for each C client | 27 KB | **no,** the same way |
| a note for each pair of owner and library | 208 bytes | **no.** 1 bit in the model of J |
| **a forgotten block, nobody else has opened the library** | 46 KB for a picture, 312 for a packed file | **no.** *Needs the word, and to know that nobody else opened* |
| a forgotten block, kept for somebody who never opened | the same | **no.** H8 forbids it; J is exact |
| **a forgotten block while another holder lives** | the same | **yes, by H1:** the system does not see who has it. *Only somebody who says it can shorten that* |

- **J does not make a block smaller.** It makes sure that only real holders keep it, and at a lower price for the note.
- **J and the word answer different halves.** J without the word gives nothing back while a library stays; the word without the relation could give back what B still uses.
- **Not measured:** how often libraries like `z1` have an opener that never ends. *Without that number nobody can say whether the last row matters.*

## 6. What is really missing for A5

| | Missing | Kind |
| --- | --- | --- |
| **a** | a module as **one holder, in every form,** without a second C library for each client | shown in copies; to be joined |
| **b** | results and places of a module's work for one program | way on paper, simplicity not shown |
| **c** | who opened, *before* anything is given back while a library stays | in doubt it is kept: an experiment can do it; exactly: two conditions |
| **d** | the word | **the one unsolved question of architecture** |
| **e** | the two merged facts (F129 *f*, F130); names in place of addresses | small |
| **f** | the group of modules | on paper |
| **g** | **a to e in one build,** with one count of its parts | not begun |

## 7. Criteria for closing, proposed

> **Set by the owner, 2026-12-30:** the audit at the end of A5 confronts the joined implementation with the contracts in force *and with every guarantee shown before*. [None is given up without an express evaluation and decision](contract-decisions.md#2026-12-30-k6-is-a-regression-not-yet-deliberated-no-guarantee-is-dropped-without-a-decision). The [guarantees of the earlier lines](guarantees-recovered.md) and the regressions in the [findings](../AI_context/findings.md), K6 among them, belong to its list; so does [what step 4 left incomplete](keeping-and-streams.md#10-incomplete-for-the-audit-at-the-end-of-a5).

*For the owner. They follow [the measure of A5](closing-the-evolution.md#2-the-measure-fact-conservation-consequence) and judge the whole, not single tests.*

1. **For every guarantee** (H1 to H9, M's, the mandatory scenarios) it is written which fact it needs, who knows it, where it is kept and who draws the consequence. *No row with "not known", or with a fact that stands in for another.*
2. **One build holds all of it together.** What is right in it is right at the same time.
3. **No rule for a form of library, for one library or for one case.** Parts are counted against the slices and against unchanged AROS. *An exception reopens the division of duties.*
4. **In doubt nothing is lost and nothing goes to somebody else in silence.** What is then kept too long is named and measured.
5. **Two real libraries,** `z1` and `png`, are right in results, handing on, `umask()` and what is forgotten, and cost each further client no more than in the shared form. *They refuted us last time.*
6. **Each pending scenario has one of four places:** contract with its consequences, repair of its own, verification, or limit of AROS. *None is left without a place.*
7. **Nothing right today became wrong,** or it is named and accepted by the owner.

**Not asked for closing:** finished code, J in AROS, several CPUs, m68k in full, performance, programs linked before. *That is consolidation and qualification.*

**Where we stand against them:** 1 nearly (the word, the group); 2 and 5 not; 3 not shown; 4 broken in one known place, a file after its client's end; 6 by this page; 7 F125 and F128 are named and open.
