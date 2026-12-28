# Task, part 2

Your report on part 1 is kept as it is. Now read `CONTRACT.md`. It holds guarantees that the owner of a project has approved for one part of the subject: memory that a library hands out, and the end of those who may have it. You may criticise it. You can not change it.

1. **Understanding.** Say in your own words what it asks. Which terms are not clear, or can be read in two ways?
2. **Premises.** Which assumptions does it make without saying so? For each: is it necessary, a choice, or doubtful? What would the subject look like without it?
3. **Together.** Can all of it be had at once, by any design? Show it, or show a conflict. Which minimum of information is needed, when does it have to be there, and who can supply it?
4. **Your architecture under it.** Does your proposal of part 1 satisfy it? Where not, change the proposal, and say what changed and why. Give the life of each record: who makes it, when, who ends it, what happens if memory is missing at each step.
5. **Other ways.** Describe at least two ways that differ in principle from yours, as strongly as you can. What would decide between them?
6. **Hard cases.** Name the sequences of events that you think would break most designs, yours included. Go through at least three with your own.
7. **Two questions apart.** (a) Who should be *responsible* for the mechanism, and where should it *physically* be? Consider start of the system, being there at all times, atomicity, several CPUs, life cycles, and the cost for those who do not use it. (b) A library closes its C runtime, and perhaps opens it again, while it stays loaded: what has to happen to the memory it handed out before?
8. **What would refute you?** Name observations or experiments.

The same rules and marks as before. 2000 to 3500 words. Your answer to this message is your report, kept word for word. End with: what surprised you, and what in the *questions* may have led you.
