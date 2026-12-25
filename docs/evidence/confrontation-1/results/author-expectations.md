# The author's expectations, fixed before the first phase

These are predictions, not judgements. m = meets, v = violates, i = insufficient, ? = I am not sure.

| | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 | Why |
| --- | --- | --- | --- | --- | --- | --- | --- |
| CS1a.1 | m | m | m | m | m | m | AC2: own door; errno saved |
| CS1a.2 | m | ? | m | m | m | m | AC2: address stays, value changes, no doors closed; directory not restored |
| CS1b.1, .2 | m | m | m | m | m | m | AC2 fresh door, errno cell of the thread: set to 0 at the start? |
| CS2.1, .2 | m | m | m | m | m | m | |
| CS2.3 | v | v | v | v | v | v | present pthread ending, common to all; or insufficient |
| CS2.4 | m | m | m | m | m | m | |
| CS3.1, .2 | m | m | m | m | m | m | |
| CS3.3 | m | m | m | m | m | m | AC3 could be questioned for a pair without allocation |
| CS4.1, .2 | m | m | m | m | m | m | |
| CS4.3 | m | m | m | m | m | m | by one lock for each account; perhaps i |
| CS5.1 | m | v | m | m | m | m | AC2: library with one base has only its own door |
| CS5.2 | m | v | m | m | m | m | the same |
| CS5.3 | m | m | m | m | m | m | |
| CS6.1 | v | v | v | v | v | v | gap between look-up and operation; common to all |
| CS6.2 | m | m | m | m | m | m | no register as a way |
| CS7.1 | m | - | m | m | m | m | |
| CS7.2 to .4 | m | - | m | m | m | m | |
| CS8.1, .2 | m | m | m | - | m | m | |
| CS8.3 | m | m | m | - | m | m | |

**Expected overall:** the mandatory guarantees separate the six little. The clearest difference is AC2 at CS5. The two failures common to all come from the present system. If so, the first phase says more about what the definitions share, and about AROS as it is, than about which idea is better.

**Where I may be biased:** I wrote the definitions so that they meet these guarantees. A table full of *meets* would in part show that.
