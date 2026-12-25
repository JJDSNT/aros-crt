# From the second to the third state

2026-12-25. Decisions of the project owner on [S1 to S10](../../composition-review.md#2-substantive-changes-for-deliberation), and what the author made of them. **O** decided by the owner; **A** content added by the author in carrying it out, for the second reading to examine.

| | Decision (O) | Worked in |
| --- | --- | --- |
| **S1** | accepted. No obligatory base; each composition defines its way; for memory only the property; no mechanism forbidden if the composition justifies it | section 2: W1 to W8 divided into property, organization, means, unfounded. Row 4 of each. Register removed. **A:** AC1, AC3, AC4, AC5, AC6 take the header, each with its reason; AC2 takes the door for everything, and using an object through another door is undefined |
| **S2** | accepted for compositions that know a library as a party; its life and that of its states are different; no dependence on the first client; no universal rule | section 2, start content; rows 1 and 3. **A:** 0 to 2 on `NIL:`; the generated start code of a library sets its party, so linking again |
| **S3** | accepted; creation, inheritance, replacement and end told apart; what is not determined stays open; the end of a run is not the end of all that came from it | section 2, table. **A:** the assignment in the table; it follows QA-019 to 022 and POSIX |
| **S4** | **no common policy**; each composition its own, following from its idea; QA-036; no counting as a requirement | row *Policy at the end*. **A:** all six; AC6 postponed because its idea says nothing |
| **S5** | accepted as definition of AC4, not as adequate | AC4/5, 6; limits |
| **S6** | accepted as hypothesis of AC5; what exists and what changes told apart | AC5, head, rows 5, 6, *not covered* |
| **S7** | accepted as definition of AC6; mixed operations are not solved | AC6, *effective party*, limits. **A:** a client's number in a function that "keeps" is looked up in the client's table first; a new task receives the party of the moment |
| **S8** | accepted as definition of AC3; module and opening told apart; joint holding gets no further properties | AC3/5, limits |
| **S9** | possible mechanism, no common base | row 3 of each; the present behaviour is described once as a fact, so that the same limit is treated equally (R7) |
| **S10.1** | dropping exit functions after `Exit()` is a policy, no guarantee | row X of each |
| **S10.2** | exit functions of libraries stay open (AQ-04, QA-057) | postponed table; row X is a policy only |
| **S10.3** | streams of `stdcio` are F; AQ-17 stays | section 1; postponed table |
| **S10.4** | one keeper for each door, AC2 only | AC2/6 |
| **S10.5** | errno in AC2, with the whole of QA-010, also the address | AC2/T. **A:** one cell for each thread, value saved and put back |

**Found while working it in** (source, `5e0716c030`): at a normal end pthreads are cancelled and waited for *without limit*; after `Exit()` nobody cancels them; closing a file waits for a running operation. The earlier "as today" hid all three. They are now stated as present behaviour, equal for all.

**Of the answers filled in near the border** ([list](../../composition-review.md#answers-filled-in-near-the-border)): the lock order of W5 is withdrawn, as a means; the rest is now part of each composition.
