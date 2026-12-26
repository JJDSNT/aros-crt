# Evidence: a late close writes to the output of an ended program

2026-12-26, hosted x86_64, one CPU, unchanged system except where stated. Meaning: [ISSUE-0003](../../../AI_context/issues/ISSUE-0003.md). Program: [late-flush](../../../tests/reproducers/late-flush/libl.c).

Each guest gets 60 s. *Ended*: all commands came back.

| Log | What | Ended | Crashed |
| --- | --- | --- | --- |
| `nr` | upstream's `norootreltest`: unchanged / the same source rebuilt / with the `close()` candidate | 7, 7, 6 of 20 | 1, 2, 3 |
| `nv` | the same test: as it is / without `CD` / after 8 s | 3, 7, 5 of 12 | 4, 2, 3 |
| | `Avail FLUSH` twice, *no program of ours* | 7 of 12 | 0 |
| | another test, no flush | 12 of 12 | 0 |
| `nf` | `Avail FLUSH`; `Avail` | 5; 16 of 16 | 3; 0 |
| | the same two with an empty `posixc.library` | 16; 16 of 16 | 0; 0 |
| `lp` | only `png.datatype` expunged; two others | 16; 16 of 16 | 0; 0 |
| `la` | every unused library, one by one, name written first | 12 of 24 | 3 |
| `le` | **unchanged library**: one by one; `Avail FLUSH` | 8; 5 of 12 | 2; 2 |
| | **`Flush()` left out when the closing task is not the opening one** (`diagnostic.diff`) | **12; 12 of 12** | **0; 0** |

- In `la`, all 12 that did not end had `png.library` as the last name. Every crash was in the task `EMU`, at the same place of the hosted file handler.
- `ll`: libraries and open counts of an idle system.
- `diagnostic.diff` is a **diagnostic, no proposed repair**: it says nothing about what should happen to the data.
- *Not shown:* that the handle's memory was already reused in each run. From the source: `Output()` of the opener is kept as a pointer, and nobody keeps the opener alive.
- Guests ran 8 at a time, beside others. Load may change the rates, not the comparison within one log.
