# Real libraries: linked again, and shown to run the new mechanisms

2026-12-26. Steps and predictions **written before the runs**. Four states are kept apart, for each library:

| | State | Shown by |
| --- | --- | --- |
| **0** | used as it is | it ran, unchanged |
| **1** | linked again | the hook's name is in the file, and not in the stock file |
| **2** | **the mechanism ran** | the number of openings of the C libraries (`mcount`): while the library is loaded and *nobody uses it*, it holds a `posixc` base of its own; after unloading the number is as before. The stock library holds none |
| **3** | the mechanism *mattered*: a behaviour that depends on it was looked at in this library | a test in which the library has a file, memory or errno of its own |

*Predicted:* `z1`, `bz2`, `png` reach 2 on M.2-b; `posixc` one more while loaded, the same as before after unloading; stock: no difference. T08 *z1* and T03 *b* (`freetype2`, which opens `z1`, `png`, `bz2`) as with the stock libraries. **None can reach 3 by these tests:** all three act for their client and keep nothing of their own.

## Results

One guest for the openings, two runs for the cases of the suite ([record](evidence/prototype-m/m2-final/real-libraries.txt)). The guest is M.2-b with the three libraries in place of the stock ones.

| Library | Model of use | State reached | Shown by |
| --- | --- | --- | --- |
| `bz2` | a base for each client, acts for the client | **2** | `posixc` 5, then **6** while it is loaded and unused, then 5. Stock: 3, 3, 3 |
| `z1` | the same | **2**, *together with `png`* | the system itself keeps both loaded, so they could not be unloaded and loaded. With both exchanged there are two more `posixc` bases from the start. T08 *z1*, four cases: pass, as with the stock library |
| `png` | the same | **2**, *together with `z1`*; no call was made into it by a test of ours | as above |
| `freetype2` | one base for all, needs no state | 0: it needs no new linking, for `lddemon` does it. That the mechanism ran *in it* was not measured | T03 *b*: pass, it holds back nobody's memory |
| `mbedtls`, Mesa, OpenAL, Inference | state of its own across clients, own threads, C++ | **none** | not run on M |

**Prediction not confirmed as written:** for `z1` and `png` *"one more while loaded, as before after unloading"* could not be looked at. That is a matter of the test.

**What it says.** Three real libraries can be linked again without a change of their source, the new code runs in them, and nothing that was looked at got worse. **What it does not say:** that M is of use to a real library. *No real library has reached state 3.* Files, memory, errno and threads of a library's own were exercised by our test library only. The libraries for which M was conceived are exactly those that were not run.
