# What the author expects, written before any evaluator was asked

2026-12-28. Not given to the evaluators. Our conclusions to be compared are those of `docs/four-questions.md`, `rights-and-their-ends.md`, `resource-tracking-evolved.md`, `common-core.md`, `right-level.md`.

| | Conclusion of ours | I expect it independently from |
| --- | --- | --- |
| E1 | the account belongs to a run or a module, not to a task | most |
| E2 | a pair of owner and library needs its own piece of information; a count does not do | all, in part 2 |
| E3 | room for it has to be there before the opening | most, because H5 and H6 nearly say so |
| E4 | exec alone knows that no CPU runs a task any more | at least two |
| E5 | who asks can only be known from the code that asks | at most two |
| E6 | lending as part of the account, one record for each pair | one or two, in other words |
| E7 | closing the C runtime does not end the holders' rights; one set of holders for each loading | all for the first half, one or two for the second |
| E8 | the shared part should know no policy of the C runtime | most |

**Premises of ours that I suspect:** that the *opening* is what gives a right (it is only what can be seen); that forgotten memory has to come back at all while the system runs; that a library's memory is one lot for each loading, not one for each client; that old binaries can not be helped by the place the call came from; that the exact set is worth its price against a bounded inexactness; that the C runtime is the case to build for.

**What would count against us:** two evaluators, independently, with a design that meets the contract without a record of pairs; a violated premise in E1 to E8 shown from the sources; a way that we never considered and that survives the referee of `loans.c`.
