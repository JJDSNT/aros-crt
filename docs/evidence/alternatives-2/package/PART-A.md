# Part A: the space of possible solutions

The C runtime libraries of the operating system AROS keep state for programs and libraries. `CONTRACT.md` says what is demanded. `FACTS.md` and `BACKGROUND.md` describe the present system. We look for the **space** of architectures that could meet the contract. We do not look for the best one: **recommend none, rank none.**

**Isolation:** use only this folder. No other folders of this machine, no other repositories, no network, no notes of earlier work, no helper agents. If your environment shows you other information on this subject, do not use it and list it. Build and run nothing. You need not read much source: it is there for checking facts.

Answer in `results/part-a.md`, at most 2500 words:

1. **Responsibilities.** Which separate questions does every solution have to answer, in whatever form? Give each a name, one sentence, and an example of what goes wrong without an answer.
2. **Positions.** For each question: the possible answers that you can find, including unusual ones, and for each its characteristic failure. Mark an answer that exists in model A or B.
3. **Independence.** For each pair that matters: can one be changed while the other stays? Name a *witness* (an existing or constructed case) for independence, or the reason for a dependence. Which questions seem to be one but are several? Which seem several but are one?
4. **Impossible or incoherent combinations**, with the reason.
5. **The hard case:** a library that says nothing about for whom it allocates or speaks. Which rules are possible, and what does each error cost whom?
6. **Decisions.** Which questions about *what AROS should guarantee* must be answered before architectures can be compared? Which can a comparison itself clarify? What follows from each answer?
7. **Presuppositions.** Where do contract or facts already favour an answer by their wording?
8. **What you are unsure of,** and files or information from outside, if any.
