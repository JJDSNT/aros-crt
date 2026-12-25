# Evidence: confrontation of alternatives

Paper work of 2026-12-25; nothing was built or run. Result: [confrontation](../../alternatives-confrontation.md). Descriptions: [alternatives](../../alternatives.md).

| File | Content |
| --- | --- |
| [protocol.md](protocol.md) | rules, criteria, marks and predictions, committed before the descriptions |
| [judgements.tsv](judgements.tsv) | one line for each scenario, one column for each alternative; mark and certainty (S static analysis or logic, P predicted, H needs an experiment, U undetermined). QA-091 is withdrawn and not judged |
| [library_order.py](library_order.py), [library_order.txt](library_order.txt) | order in which the programs of the m68k image `2026-12-22-5728b2fb7e-gcc6.5` open their libraries. The script reads linker symbols; that the list is opened forwards is read in `compiler/autoinit/libraries.c` at `5e0716c030` |

**Do not count the marks.** Scenarios differ in weight, overlap, and were collected around the faults of programs. An alternative with one contradiction is not better than one with two.
