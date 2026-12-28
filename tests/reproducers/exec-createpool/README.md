# F78: `CreatePool()` without memory for the pool's index

With TLSF, `CreatePool()` does not see that the index of the new pool could not be allocated, and gives a pool that crashes when it is used. [`pool.c`](pool.c) is an ordinary C program: build with the SDK's compiler. State and results: [`patches/exec-createpool`](../../../patches/exec-createpool).
