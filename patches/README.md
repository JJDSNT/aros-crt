# Candidate patches

Experiments, stored to be reproducible. None is submitted, and none is submitted without the owner's direction.

| Patch | Base | Subject | State |
| --- | --- | --- | --- |
| [pthread-keys/0001](pthread-keys/0001-key-generation.patch) | upstream `8ccf1f6826` | a new key does not show an old key's values | tested on hosted x86_64 only |
| [pthread-keys/0002](pthread-keys/0002-foreign-task-records.patch) | 0001 | records of foreign tasks end with the task or the library | tested on hosted x86_64 only |

Rationale, results and limitations: [pthread keys](../docs/pthread-keys.md). The patches change libpthread and stay under its license, stated at the top of `compiler/pthread/pthread.c`.
