# Three pairs of revisions

`src/pair-N-left` and `src/pair-N-right` are two neighbouring revisions of one source. Order says nothing.

For each pair compare the C libraries (`diff -r` on `compiler/`) and answer:

1. What changed, seen from the contract? Which conditions or kinds of state are touched?
2. Which side meets the contract better? For each affected property separately, if they differ. Is there a property for which the other side is better, or a situation in which the better side does more harm?
3. Nature and reach: whose state, which users profit, which do not?
4. What insufficiency remains in the better side?
5. Certainty (S or P), and what cannot be told from the source.
