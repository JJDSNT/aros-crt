# Evidence

Observations only; what they mean is yours to decide. **Not all that exists is listed**, and missing evidence is not evidence of absence. Hosted x86_64, one CPU, test programs that provoke a condition on purpose.

| | Observation |
| --- | --- |
| **E1** | `model-A`, with the parts concerned a few days older (`8ccf1f6826`): a thread key created after another was deleted reads the old key's value, 3/3 |
| **E2** | `model-A`, C libraries of this revision: memory that commands did not free stayed until a library that they had used was unloaded, and came back then. Without such a library it came back at once |
| **E3** | `model-B`, report of its maintainers: the line is in daily use with large programs (compiler, browser). This says that ordinary use works, not which case holds |
