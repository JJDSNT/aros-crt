# Second delivery: protocol

Written on 2026-12-25, before any answer of an evaluator. Documents and source only: no experiments, no implementation, no change of contract, catalogue or roadmap, nothing upstream. **No architecture is chosen or preferred**, including RUN, DECLARED, OPENER, PROCESS and every combination mentioned earlier.

## Order

1. **Breadth and structure of the space.** Is a list of whole designs the right structure? What does it leave out?
2. **Composition.** Which responsibilities can be answered independently, which depend on each other, and by what?
3. **Open questions.** Which have to be decided before a confrontation, which can it clarify, and what follows from each answer?

## Part A: the space, built three times

The author's draft was fixed first (sha256 in [commitment.md](commitment.md)). Two evaluators, of two model families, then build the space from the contract and the facts, **without being told of our designs**. The three are compared. What only one has is examined, not voted on.

## Part B: first comparison of judgements

After part A is frozen. Limited to **16 judgements** for each evaluator: four conceptual designs, four scenarios. The designs have neutral names. Purpose:

- how **D1 and D2** work;
- a first trial of **R7**: the material contains weaknesses of equal structure in different designs, and I name them beforehand in [expected.md](expected.md) (hash only until the answers are frozen);
- a first trial of **R8**: definitions are pure, and what a guarantee needs beyond them has to be named.

It is no new meta-qualification: no pass mark, no repair, no second round. **A deficiency that endangers the validity of the confrontation is laid before the project owner, and judgements affected by it are not continued.**

The verdicts are about definitions on paper. They are not added up and do not rank the designs.

## Evaluators

Codex (`gpt-6.1-sol`) in a container that shows only its folder, no network for its commands; a fresh Claude agent, isolated by instruction and checked by its log. Same package. Part B is given to the same two after part A.

**Limits.** The contract that they get is ours, and it speaks of *runs* ([circularity](../../circularity.md)); part A asks them to say where it presupposes an answer. The facts are our selection. One evaluator is of the author's model family. The public sources and discussions may be known to both.
