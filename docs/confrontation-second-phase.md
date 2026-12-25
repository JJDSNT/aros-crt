# Second phase of the confrontation: results

Date: 2026-12-25. The [modified compositions](compositions-modified.md) AC1′ to AC6′ in the scenarios CS9 to CS17, under the [four variants](contract-variants.md). Documents and source; **nothing was executed, nothing here is *Red* or *Green***. No architecture and no variant is chosen or ranked. [Protocol](evidence/confrontation-2/protocol.md), [scenarios](evidence/confrontation-2/package/SCENARIOS.md), [Codex](evidence/confrontation-2/results/codex/report.md), [Claude](evidence/confrontation-2/results/claude/report.md), [author's expectations](evidence/confrontation-2/results/author-expectations.md). The evaluations are frozen; what is said *about* them is the author's reading. What follows from all phases together: [integrated assessment](confrontation-assessment.md).

## Result

1. **Here the compositions differ.** The same outcome in 127 of 150 cases, and the same four verdicts in 123.
2. **No composition gives everything that any one variant asks**, without a word from the module. In every one something is lost: a cache, the timely return of a result, a client's descriptor, or a part that goes on.
3. **CS12 is the most important finding.** In five compositions a library that opened a file for itself, and kept the number, can later reach **another program's file**. AC2′ avoids this and pays elsewhere: its libraries cannot use a client's descriptor. Both are effects of the same choice.
4. **Whether the first of these is a violation is disputed.** Both evaluators agree on what happens. Claude says *violates*, Codex says *scope undetermined*. That is a decision about the contract.
5. **A driver without a process** can say that it stays only in AC2′ and AC5′. In AC4′ it is seen. AC1′, AC3′ and AC6′ offer nothing.

## 1. Outcomes

Silent case: the library's source is unchanged, it is linked again. Codex, then Claude: **y** yes, **n** no, **d** depends, **?** not defined, **c** the client's, **l** the library's. **Bold**: they differ.

| | Question | AC1′ | AC2′ | AC3′ | AC4′ | AC5′ | AC6′ |
| --- | --- | --- | --- | --- | --- | --- | --- |
| CS9.1 | table made at loading stays | yy | yy | yy | yy | **yd** | yy |
| CS9.2 | table made in a client's call stays | nn | yy | yy | nn | **yd** | nn |
| CS9.3 | the same, a base for each client | nn | dd | yy | nn | dd | nn |
| CS10.1 | client can free a result | yy | **?n** | yy | yy | yy | yy |
| CS10.2 | a forgotten result comes back in time | yy | nn | nn | yy | nn | yy |
| CS11.1 | one function does both: the table stays | nn | yy | yy | nn | **yd** | nn |
| CS11.2 | one function does both: the result comes back | yy | nn | nn | yy | nn | yy |
| CS12.1 | whose `stderr` | cc | ll | cc | cc | cc | cc |
| CS12.2 | whose umask | cc | ll | cc | cc | cc | cc |
| CS12.3 | *harm:* own number reaches a foreign file | yy | nn | yy | yy | yy | yy |
| CS12.4 | *harm:* the same with a `FILE` pointer | **?y** | nn | **?y** | **?y** | **?y** | **?y** |
| CS12.5 | own file stays usable | nn | yy | nn | nn | nn | nn |
| CS12.6 | client's descriptor works, another client in between | yy | nn | yy | yy | yy | yy |
| CS12.7 | *harm:* a client's number kept after its end | yy | **yd** | yy | yy | yy | yy |
| CS13.1 | next program clean, and untouched later | **yd** | **?d** | **yd** | **yd** | **?d** | dd |
| CS13.2 | driver without a process, silent: memory stays | nn | nn | nn | yy | nn | nn |
| CS13.3 | process that goes on, silent: memory stays | nn | nn | nn | yy | nn | **dn** |
| CS13.4 | driver without a process, by statement | **?n** | yy | **?n** | yy | yy | **?n** |
| CS13.5 | process that goes on, by statement | yy | yy | yy | yy | yy | yy |
| CS13.6 | their streams | dd | dd | dd | **dn** | nn | dd |
| CS15.1 | C library opened for each use: client's result | yy | nn | yy | yy | nn | yy |
| CS15.2 | the same: library's table | nn | nn | yy | nn | nn | nn |
| CS16.1 | client's function on a worker made at loading | nn | **ny** | nn | nn | **?d** | nn |
| CS16.2 | the same, made in another client's call | nn | **ny** | nn | nn | nn | nn |
| CS17.1 | *harm:* exit function after its code is gone | nn | nn | nn | nn | nn | nn |

Equal results of AC1′, AC4′ and AC6′ count once. The equal results of five compositions in CS12 rest on **one** mechanism: files and settings follow the running program.

## 2. CS12: property, permission, validity, context

| | Five compositions | AC2′ |
| --- | --- | --- |
| **Property** of a silently opened file | the client's | the library's |
| **Permission** | for whom L acts follows from the moment; nobody sees whether it means itself | the module says it, by the door |
| **Validity** | the number ends with the client; its holder is not told | L's own number stays valid; a client's is never known |
| **Context of resolution** | the table of the program that runs | the table behind L's door |

**Sharing and isolation are at odds here.** The table that lets a library use its client's descriptor (CS12.6) is the one in which its own old number means something else (CS12.3). The [inference](confrontation-supplement.md#4-an-inference-that-the-evaluators-did-not-draw) from the supplement is thus confirmed by two evaluators, as a consequence of the definitions.

- **What belongs to numbers as such:** they are reused and carry no trace of their first meaning. The system-wide register prevents that a number is used twice *at one time*, not that it is used again *later*.
- **What belongs to the compositions:** that a library's *own* number becomes void by the end of a client, although the library did nothing.
- **Adaptation:** AC1′ ("for myself"), AC5′ (private base) and AC6′ ("keeps") avoid it if the library says so. **In AC3′ and AC4′ a kept file works through a stream; for a bare number nothing is defined.**
- **Sockets (source, not run):** `posixc` hands a number that is not in its table to the owner registered for it in the whole system, without checking the caller (`read()`, `close()`, `__getfdhooks()`). So AC2′ is not closed either. What the socket library does then was not in the material.

**Is this worse than today?** *Author's inference, judged by nobody.* A library linked in the ordinary way now holds the `posixc` base of its first client and always looks there. Its own file should therefore stay open and its number keep its meaning, while the descriptors of *later* clients are not found. If so, today's system fails CS12.6 for later clients and passes CS12.3, and the five compositions would exchange one failure for another, **silent** one. By rule R5 that would be a regression. The source supports the first half: each base counts its openings, and is closed only with the last (`writestart.c` at `5e0716c030`, `taskopencount`). *But the comparison is not in favour of today's system as a whole:* in the same Shell process the next program can take over the base that the library holds, with everything in it, which is the known contamination. It can be tried on the present system without any new architecture.

## 3. The variants

What is given **without a word** from the module:

| Demand | CV | Given by | Not given by |
| --- | --- | --- | --- |
| a client's results come back in time | 1, 3 | AC1′, AC4′, AC6′ | AC2′, AC3′, AC5′ |
| a library's cache stays | 2, 4 | AC2′, AC3′; AC5′ for `malloc()` | AC1′, AC4′, AC6′ |
| ... also with a base for each client | 2, 4 | AC3′ | AC1′, AC4′, AC6′; open for AC2′, AC5′ |
| ... also with a C library opened for each use | 2, 4 | AC3′ | the others |
| speaks and creates files as its client | 1, 2, 3 | all but AC2′ | AC2′ |
| speaks and creates files as itself | 4 | AC2′ | the others |
| a part that goes on is seen | 3 | AC4′ | the others |
| results can be passed and freed | all | all but AC2′ | AC2′ |
| a client's function on any worker | all | AC2′ in part, *disputed* | the others |

**Conflicts between demands, whatever the composition:**
- *Timely* and *retained*, for the same silent call. CS11 shows both in one function, and nothing in the call tells them apart.
- *As client* and *as itself*, for the same reason.
- *Seen to go on* and *timely*: one permanent part keeps the whole memory of its run.

**CS14.** Without a statement AC4′ keeps all memory of such a run for ever; the others keep at most a small record, or, in AC1′ and AC3′, the whole account if the part waits *inside* a C function at that moment, which its author can hardly control. In AC6′ the answer is postponed. With a statement every composition keeps memory for each program that makes one; AC1′, AC3′ and AC6′ also its files and locks.

## 4. The 23 differences

| Cases | Assigned to |
| --- | --- |
| CS9.1, 9.2, 11.1, AC5′ | **definition.** Memory from `getline()`, `realpath()` and `getcwd()` goes with the program. Claude counts it, Codex does not. The scenario names no function |
| CS10.1 AC2′; CS13.4 AC1′, AC3′, AC6′ | **words only:** "undefined" or "nothing offered" against "no" |
| CS12.4, five | **confidence.** Claude names the way (the place is given to another stream); Codex finds it not established. Whether it happens depends on the allocator |
| CS12.7 AC2′ | **two ways, both right:** L's own file has the same number (Codex); a socket has it (Claude) |
| CS13.1, five | **my scenario:** two questions in one. Both agree that the start is clean |
| CS13.3 AC6′ | **definition:** postponed policy |
| CS13.6 AC4′ | **reading:** a stream handed over separately |
| CS16.1, 16.2 AC2′ | **reading.** By AC2/1 and AC2/5 the client's function uses its own program's door on any task; that supports Claude, for programs linked in the ordinary way. For a base for each thread it is open |
| CS16.1 AC5′ | **definition** incomplete |

In CS12.3 the outcomes agree and the **verdicts** differ, by scope alone.

## 5. New findings by their nature

- **Founded violation:** AC2′ at CS12.6, known from CS5. *Already known, common to all six:* a program waits without limit for a blocked thread; Codex found it again without being told.
- **Insufficient evidence:** what the socket library does with a foreign number; AC2′ and AC5′ with a base for each client; workers of programs with a base for each thread; AC6′ at the end of a run with other tasks inside.
- **Scope undetermined:** a library's own number after the client's end (CS12.3; disputed); a *client's* number after its end (CS12.7); what a left-behind part does through pointers to lost memory (CS13.1). In AC5′, closing waits for a blocked read, and with it the end of the program. In AC1′, AC4′ and AC6′, a library's exit function runs at the first client's end while the library goes on (AQ-04).

**Libraries that are not linked again:** not part of this phase. Compatibility is *not shown* for any composition, and the earlier claim is [withdrawn](compositions-modified.md#libraries-that-are-not-linked-again).

## 6. About the method

- **Independence was better.** Both evaluators saw only their folder. The Claude session had no project instructions, commit titles or messages; it was shown the account's address by its program.
- **The author's expectations** agree with Codex in 129 and with Claude in 137 of 150 cases. The definitions, scenarios and expectations have one author, so this shows clear definitions rather than good ones.
- **The scenarios are loaded,** as both say: one base for all clients weighs on AC2′, CS11 on AC6′, CS15 on compositions that go by opening. Nothing asks for the price of AC4′'s permanent memory or AC5′'s waiting end by a verdict.
- *Demanded in* mixes the variants with the classes of the catalogue; both evaluators kept *violates* for what is mandatory.
- Agreement shows that a judgement can be repeated, not that it is right.
