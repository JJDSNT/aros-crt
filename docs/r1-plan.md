# R1: when is the evidence sufficient?

Date: 2026-12-25. Written before the remaining runs, so that the end of this stage does not depend on their results.

**Goal, set by the project owner:** enough experimental confidence to contribute again to upstream [#2100](https://github.com/aros-development-team/AROS/issues/2100), relating the findings to the three fronts that jonx proposed ([messages](community/jonx-pomaros-2026-12-24.md)): 1 task storage around `RunCommand()`, 2 life cycle in genmodule, 3 ownership by resident libraries. Not the goal: a finished implementation or a qualification on every target. Publishing the comment needs the owner's explicit authorization.

## Questions, and what answers them

| # | Question | Sufficient evidence | Stop |
| --- | --- | --- | --- |
| Q1 | Does restoration isolate consecutive and nested programs? | R0 matrix, 10 runs of each of 17 scenarios, against 5 with an otherwise equal unchanged `dos.library`; the cases `sequence`, `nested`, `exit` | done when run |
| Q2 | What happens to memory: the first base, later ones, after the expunge? | `growth-*` of R0 and `pool` with its control | done when run |
| Q3 | What stays wrong (late close, foreign flush)? | R0 `late-close*`, `latenested`, `heir flush` | done when run |
| Q4 | What does restoration make worse, and is that inherent? | `keys`, `exitmany`, `expunge`, `orphan`, with and without it | done when run |
| Q5 | What do the reworked pthread library (P) and PR #2904 (L) change, alone and with restoration (R)? | the eight combinations of R, P and L in the cases they can influence, 5 runs each | no more than 5 runs for a deterministic result; an intermittent one gets one more round of 10 |
| Q6 | Is the late close corrected by the check that jonx suggests? | one variant of genmodule, with and without R | one variant, no tuning |
| Q7 | Would correcting ownership alone be enough? | a case without any resident library that contaminates the next program | done if one exists |

All on hosted x86_64 with one CPU, C libraries of `5e0716c030`. Enough for the discussion, because the mechanism is in generic code and the comment will say what was not tested: SMP, m68k, native systems.

Not required, and therefore not part of this stage: the m68k reload sample and the SMP cost of the pthread rework (they close the pthread front, separately), a service for owner contexts (R4), other placements such as the `NewStackSwap()` wrapper, a new identity mechanism.

## Classes for the comment

*Confirmed*: predicted beforehand, observed in every run, absent in the control. *Partly confirmed*: holds with a stated limit. *Refuted*. *Open*: not tested, or no design.

**Outcome, 2026-12-25:** all seven answered, see [results](r1-results.md). Q5 used the combinations in which each factor can act: P only in `keys`, because only the test library there has a libpthread; the other cases in the four arms of R and L, plus the check. The draft for #2100 is left for joint work, as the owner asked.

The stage ends when Q1 to Q7 have one of these classes, [the results](r1-results.md) and the [comparison of alternatives](r1-alternatives.md) are pushed, and the draft for #2100 is ready for the owner.
