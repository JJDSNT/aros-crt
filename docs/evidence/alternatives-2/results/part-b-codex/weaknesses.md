# Weaknesses before the verdicts

Read only: PART-B.md, RULES.md, FACTS.md, CONTRACT.md and results/part-a.md. No implementation is being inferred from the similarly lettered source models. This is a comparison of missing information and consequences, without ranking.

| Question | P | Q | R | S |
| --- | --- | --- | --- | --- |
| Which client's implicit state does a persistent library call select? | The library's called base, even across nested programs. | The currently running program. | The currently running program. | The party fixed at opening; unnamed legacy openings select their opening program. |
| Can a passed object select a different domain from the called base/current program? | No: the called base selects it. | Yes: object provenance or the system number registry selects it. | No: the running program selects it. | No: the called base selects it, even if its party was named explicitly. |
| Can private library data outlive the allocating client? | Library allocation belongs to the calling module through its own opening. A client's close is not that opening's close. | Joint program/library ownership explicitly lasts until both have ended. | Allocation belongs to the running client. No rule establishes surviving usability for library data after that client ends. | Explicit library naming can select library lifetime; an unnamed opening during A selects A. |
| Does a fresh/private domain imply loader-independent umask? | No initial value or source is specified by “fresh.” | The running program supplies umask, even for library-private work. | The running program supplies umask, even for library-private work. | A stable named party can supply its own umask; the unnamed opening program can supply a loader-dependent one. Initialization of a new party is unspecified. |
| Are all T1 boundary and state details supplied? | Shared library-base state gives a concrete interference path before boundary details matter. | Program selection is explicit, but initialization, aliasing and errno storage identity are not; the return wording does not expressly settle Exit. | Program selection and Exit notification are explicit; initialization, aliasing and errno storage identity still are not. | An unnamed persistent library base can select A while B runs; program-end announcements also miss Exit under FACTS. |

## The same structures

**P:T1 and S:T1.** A persistent library call lacks a discriminator for the nested beneficiary. B changes the same implicit state that A observes through that library. A is harmed. Selecting the active client for client work, with nested restoration, would supply the missing information. Explicit naming in S can change the opening party, but cannot make a single fixed opening select two successive clients automatically.

**P:T2, S:T2 and R:T2.** The selected ambient domain need not be the passed object's domain. The caller and object owner are harmed when a valid foreign object is looked up in the wrong pool or descriptor namespace. Provenance or an owner-bearing handle supplies the missing information. P/S use base identity; R uses active-program identity. The concrete successful subsets therefore differ, but the optional verdict is partly for each. Q contains the relevant provenance rule; it must not be denied credit merely because a concrete registry implementation was not supplied.

**Q:T1 and R:T1.** Selecting the current program does not specify how its initial streams, errno storage, or other backing state are created and kept independent. A can be harmed by an alias shared with B. Per-kind initialization, sharing and address-stability rules would settle this. Both receive insufficient for this missing evidence. Q additionally lacks R's explicit Exit coverage; that difference is recorded without turning silence into a proved failure.

**Q:T4 and R:T4.** They have exactly the same dependency: private library file creation still reads the current program's umask. The library and users expecting loader-independent output are harmed. An explicit private beneficiary/default for this operation supplies the distinction. Both have the same partly verdict, including the real subset of creation modes for which the changed mask does not change the result.

**R:T3 and the unnamed-program branch of S:T3.** Library-private allocation is charged to A. The missing distinction is the intended survivor; the library and B bear the risk after A ends. An explicit library responsibility, authorized adoption, or a specified surviving-use protocol is needed. Neither “end noticed” nor delayed physical reclamation alone specifies the entire post-end usability policy. Both branches are insufficient on this evidence. S also has a positively founded named-library branch; its combined verdict remains insufficient, rather than partly, because the other branch is unproved rather than proved to fail.

## Similar appearance, different structure

P's fresh openings and a stable library party in S can both isolate settings from the loader, but only the latter can explicitly select an already established party. Neither establishes the initial umask of a newly created domain. “Fresh” supplies a new beginning, not a numeric value or its source. P:T4 is insufficient. S:T4 is partly: its stable named-party branch supplies a positive case and its unnamed program-party branch supplies a negative case; a newly initialized party remains unproved.

Q's joint owner and R's current-program owner both mention the current program, but they give different endings: Q expressly waits for the library too. P's library ownership and Q's joint ownership both preserve T3's data while the library is live; they are not identical ownership rules. Their identical T3 verdicts have different positive foundations.

S's last-close rule and P's opener-close rule are not interchangeable. Neither a close nor remaining loaded universally identifies program return or Exit. S's start/end announcements are also not Q/R's abstract starter notification: FACTS places actual C announcements after constructors, before destructors, and outside Exit coverage.

The five causal questions in RULES section 4 are useful explanations, but section 4 is not prescribed for this part (4a is). Judgements nevertheless separate wrong selection, missing initialization and uncertain ending. There is no evidence about frequency. All paths below are conceptual paths through definition rows, not implementation or execution claims.
