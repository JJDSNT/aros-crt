# The relations written out: seven cases on paper

2026-12-30, agreed by the owner. **Reading, reasoning, and a small model on the build machine. No code of AROS and no contract is changed; H1 to H9 are in force.** It follows [are the foundations enough?](foundations-before-closing.md) and corrects two points of it (section 7).

Two distinctions of the owner are kept throughout:

- **A resource for several clients does not refute anything.** It can mean that a relation taken for singular has several participants.
- **Different mechanisms are no exceptions,** as long as they follow from the same principles and the duties are well placed.

## 1. What is to be shown, written before the model was run

*The reading was done before; the model was not yet written.*

**Four relations are stored, each once, by whoever sees it happen:**

| | Relation | Participants | Written by, when | Ends |
| --- | --- | --- | --- | --- |
| **works for** | task → owner | one at a time | who changes it: `dos`, `libpthread`, `lddemon`, `vfork()` | is put back |
| **opened** | owner → library | **many** | `lddemon`, at an opening | with the owner's *name*, not with `CloseLibrary()` |
| **made by** | resource → module or program | one | the C library, when it is made | never changes |
| **is for** | resource → its maker, or whom he serves | one word; *who is served can be many* | the author. Silence: the maker | never changes |

An *owner* is a run of a program, a loaded module, a child of `vfork()`, a plain process.

**Everything else follows and is not stored.** Who may hold a block of L = who opened L and lives, and L itself while it is loaded, unless L said that the block is not for itself.

| Prediction | |
| --- | --- |
| **R1** | *who asked* is not needed to decide how long memory lives. By the words of H1 the holders belong to the **library**, not to the block |
| **R2** | the rule gives back nothing that a holder of H1 may have, and keeps nothing without one, in every order of opening, closing, ending, unloading and loading again |
| **R3** | "back with who asked" and "back with the library" both fail in the same model |
| **R4** | if `png` opens `z1` for itself only, A loses a block that is safe today; if it opens it for each client, not |
| **R5** | an opening made by hand in a client's call hides the library that made it. *The rule needs something more there* |

**What refutes it:** a case that needs a fifth relation; the same fact kept in two places that can disagree; a consequence that needs a rule for one case only; a room that has to be found at an opening or an end (H6).
