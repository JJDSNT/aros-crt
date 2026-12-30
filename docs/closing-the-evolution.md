# Stage A5: closing the architectural evolution

2026-12-29, prepared on the owner's [decision on A4](contract-decisions.md#2026-12-29-a4-the-new-organization-is-the-direction). **Steps 1 and 2 are [run](a5-first-steps.md), steps [3](h1-on-paper.md) and [4](plain-process-on-paper.md) are thought through on paper.**

## 1. Three activities, kept apart

| | Asks | Ends with | Is not |
| --- | --- | --- | --- |
| **Evolution** (A5) | does the organization hold *every fact that its guarantees need*? | each row of section 3 answered | a repair of the test build; a contract |
| **Consolidation** (B1, B2) | which contracts, interfaces and code? | an agreed design, built in small steps | the place to find out whether the organization suffices |
| **Qualification** (C1 to C3) | is *this code* fit to be integrated? | nothing open without the owner's word by name | evidence for or against the architecture, unless a failure is shown to come from it |

A question that comes up is put into the activity where it belongs, and does not hold up the others.

## 2. The measure: fact, conservation, consequence

For each guarantee three things are asked apart. *M joined them in its mechanisms; the slices kept some facts and lost others.*

1. **Which fact is needed?** This belongs to the guarantee and can not be saved.
2. **Who knows it, when, and where is it kept until it is needed?** This is the mechanism, and may differ from M's.
3. **Who draws the consequence?**

## 3. The guarantees, by their facts

| Guarantee | Fact needed | On the slices today | M kept it by |
| --- | --- | --- | --- |
| **a library's own file,** a base for each client (T07) | *a library made this opening, and which* | **known and dropped** by the generated code. *Kept on branch `evolution`: [enough while the file lives, not afterwards](a5-first-steps.md#4-step-1-what-came-out)* | bases of the module |
| **a block for one client reaches a later one** (*h2*; H1) | *who opened the library* | **said and not used:** `lddemon` tells it, `stdc` ignores it by default. With the other setting it is used, *but the room to keep it is asked for at the opening, against H6 and H8*. With a base for each client a second fact is missing: *which library made the block* ([paper](h1-on-paper.md#3-two-facts)) | a note of each run at the library |
| **a library's thread goes on** (T31) | *which module started it* | noted by `libpthread`. *[Run](a5-first-steps.md#5-step-2-what-came-out): right with one base, crash at loading with a base for each client* | the same |
| **that thread works for one client, then another** (T31 *e*) | *for whom, in this job* | a word exists (`BeginTaskRun()`); **who has to say it is not settled.** *Run: missing, also while the client lives (F129)* | a copy of the number made in the client's call |
| **nothing of an unloaded library in its successor;** libraries that use each other; constructors (S4, T32, T33) | *which loading* | told by `lddemon`. **Not run in this form** | bases of the module |
| **`select()` on a library's file** | *whose number* | `fd.library`, table of the library. **Not run** | the same |
| **a plain process keeps what it may use** (F125, F128; *no guarantee of M*) | *for whom it was made* | **known to its maker only.** `dos` sees who made it, which is another fact. *[On paper](plain-process-on-paper.md): the fact is not needed for state; F125 belongs to H1; for F128 there is an [experimental direction](contract-decisions.md#2026-12-29-a-process-that-nobody-spoke-for-and-the-right-to-what-it-was-handed)* | taken for a thread: a guess |

**Not in the table:** closing files without waiting under `Forbid()`. No fact is missing there, only somebody who may wait. The way is known from M and goes to consolidation.

**What it shows already:** the first two are one kind of gap. The fact was there each time, and we did not keep it. *That does not yet show that it can be kept at a fair price; H1 is where this is hardest.*

## 4. Steps proposed

*A closed list. Each step has its predictions and refuting cases before any code, on a new branch; `experiment-1` stays as published. Each begins with the owner's agreement.*

| | Step | Question | Refutes, or changes the direction |
| --- | --- | --- | --- |
| **1** | **T07: keep the fact.** The opening states the library beside the client; files first, then a look at new blocks | does isolation follow from the fact alone, without bases of the module? | it needs M's bases after all, or a rule for this one case |
| **2** | **Observe what was never run:** T31, T32, T33, S4, `select()`, on the slices as they are. *No code of ours is changed* | do the facts that we keep suffice? | a fact is missing that nobody could say |
| **3** | **H1: keep who opened,** without asking for memory at the opening. On paper first: room that comes with births ([model J](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown)), a narrower sign, others | can H1, H6 and H8 be had together inside this organization? | only a common account of ownership can do it. *Then the owner has a real choice* |
| **4** | **The plain process.** First what is legitimate today, then who could say for whom it works, and what holds when nobody does | is there one rule for silence, or only cases? | a rule for each case |

**Why this order.** Step 1 is the clearest gap and small. Step 2 costs least and may add a row or take one away, so it can run beside step 1. Step 3 is the hardest and is better thought about with the answers of 1 and 2. Step 4 can end in a question to the owner.

**Done when** each row of section 3 is *shown*, *shown to need another fact*, or *a question to the owner with its consequences*. A new question enters only if it can change the direction; others go to B or C.

## 5. What waits, and where

| Consolidation | Qualification |
| --- | --- |
| waiting under `Forbid()`; `fd.library` required or not; `exit()` and `abort()`; how long a file made for a client lives; `stdcio.library`; `EXEC_PARENT`, `PRETEND_CHILD`; names and form of the new functions; the switch for holders goes | several CPUs, F116, m68k in full, cost, missing memory compared, long use, real libraries |
| **last:** programs linked before. *They may not fail in silence* | |

## 6. What stays in force

- **H1 to H9,** H1 included, until the owner expressly decides otherwise. A step may show what H1 costs; it may not presume that H1 falls.
- M's results as a reference: for each row, its test is the measure. *Its mechanism is neither the aim nor forbidden.*
- A compensation that comes back has to show a duty of its own.
- Not tested is not lost, and not shown either.

## 7. Pending of T07

*On record. Files are [thought through on paper](rights-to-files-on-paper.md); nothing is built, and no code is authorized.*

1. New blocks of a library with a base for each client: which are the library's, which the client's. H1 depends on it.
2. The file after its client has ended (isolation still fails), and the client that replaces a number of its own library.
3. Who may use a library's file, whose it is and when it ends are answered by one table.
4. A lighter carrier for *which module calls* than a whole base (21 KB).
5. How a library tells a file for one client from one for all.
6. A number handed to somebody who runs under another name (F128, F129): [one cause](plain-process-on-paper.md#4-what-the-rule-does-not-settle).
7. A state of one's own is taken for a declaration of whom one works for (F129 *f*, F130, F131): [shown by two trials](base-and-name.md#4-when-the-name-goes-before-the-base). *[On paper](declarations-on-paper.md): the fact "was it said?" exists and we merge it; one rule covers what was said.*
8. Seven libraries have a base for each client without data for a client: [whose duty is the duration](declarations-on-paper.md#5-the-options-of-genmodule) of what they make for him? *[Read one by one](seven-libraries.md): the form carries one statement, and a net for what a client forgets; the three exceptions of `evolution` serve none of them. [A trial without them](form-and-responsibility.md#5-results): access and duration do not need the form; ownership has no word yet. [One rule for each resource](for-whom-a-resource-is-made.md): everything is there but one bit that only the author has. [One C library for a module, run](one-crt-for-a-module.md#3-results): isolation and keeping in both forms, 0.7 KB for each further client. [With `z1` and `png`](shared-opening-client-state.md#6-what-this-says) it is not enough: an opening carries three facts, and sharing it keeps one. [Scope of each kind of state](scopes-of-state.md).*
