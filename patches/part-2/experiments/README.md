# Test builds of step 5

**Experiments. None is a candidate, none is in a base, none is qualified.** Hosted x86_64, one CPU only. Derived from AROS, under its licence.

| Patch | Applies to | What | Result |
| --- | --- | --- | --- |
| `identity-form-c.diff` | part 2 (`5e0716c030` with `../../part-1` and `..`) | identity and ends as a lower part, the account above it, a trial client in `bsdsocket` | [page](../../../docs/identity-in-aros.md) |
| `run-notice.diff` | **unchanged** `5e0716c030` | alternative E: a number for each run and `TNA_RUNENDS` in the existing hooks, a trial client in `bsdsocket` | [the same page](../../../docs/identity-in-aros.md#3-what-taskresource-has-already) |
| `rule-q.diff` | part 2 | one memory for each loading of a library; it gets it back when it opens the C library again | [page](../../../docs/closing-the-crt.md#rule-q-run) |

Programs: [`sockrun`, `hookdead`, `qgrow`, `qrace`, `growth`](../../../tests/part-2).
