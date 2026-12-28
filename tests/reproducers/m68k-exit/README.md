# m68k: `Exit()` of a C program damages memory (F71)

T16 *a* of the suite (a program that leaves by `Exit()`, 50 times), with `leave()` of [leave.h](leave.h) in place of `Exit(0)` in `tests/qualification/cases/qprog.c`. Two builds that differ in one instruction: A2 points to memory of the program, or it stays as it was. Results: [evidence](../../../docs/evidence/part-2/t16-exit-m68k.txt).
