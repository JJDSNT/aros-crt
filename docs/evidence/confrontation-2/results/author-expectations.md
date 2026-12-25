# The author's expectations, fixed before the second phase

Outcomes in the silent case. y = yes, n = no, d = depends, c = client, l = library. For CS12.3, .4, .7 and CS17.1 *y* means harm.

| | AC1 | AC2 | AC3 | AC4 | AC5 | AC6 |
| --- | --- | --- | --- | --- | --- | --- |
| CS9.1 | y | y | y | y | y | y |
| CS9.2 | n | y | y | n | y | n |
| CS9.3 | n | d | y | n | n | n |
| CS10.1 | y | n | y | y | y | y |
| CS10.2 | y | n | n | y | n | y |
| CS11.1 | n | y | y | n | y | n |
| CS11.2 | y | n | n | y | n | y |
| CS12.1 | c | l | c | c | c | c |
| CS12.2 | c | l | c | c | c | c |
| CS12.3 | y | n | y | y | y | y |
| CS12.4 | y | n | y | y | y | y |
| CS12.5 | n | y | n | n | n | n |
| CS12.6 | y | n | y | y | y | y |
| CS12.7 | y | n | y | y | y | y |
| CS13.1 | y | y | y | y | y | y |
| CS13.2 | n | n | n | y | n | n |
| CS13.3 | n | n | n | y | n | n |
| CS13.4 | n | y | n | y | y | n |
| CS13.5 | y | y | y | y | y | y |
| CS13.6 | d | y | d | n | n | d |
| CS15.1 | y | n | y | y | n | y |
| CS15.2 | n | n | y | n | n | n |
| CS16.1 | n | y | n | n | d | n |
| CS16.2 | n | y | n | n | d | n |
| CS17.1 | n | n | n | n | n | n |

**Expected overall.** Now the compositions separate. Two groups: *run* (AC1, AC4, AC6), timely and without silent caches; *kept* (AC2, AC3, AC5), with silent caches and waste. AC2 stands apart in everything that concerns references: it isolates best and shares worst. No composition satisfies CV4 in objects *and* sharing. AC4 alone satisfies CV3. No variant is satisfied by any composition in everything.

**Where I may be biased:** I inferred the difficulty in CS12.3 and CS12.7 myself before this phase and proposed the question. AC3 contains my own idea.
