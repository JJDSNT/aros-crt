# Threads of a library

F54 and F55: [document](../../docs/libpthread-in-libraries.md). Original project material, MIT.

    . sdk.env
    run.sh NEW_OUT SYSTEM GENMODULE PTHREAD_SOURCE

`GENMODULE` and `PTHREAD_SOURCE` (`compiler/pthread`) are the unchanged ones, or with [the patches](../../patches/libpthread/). `ptl` is the library in both forms, `puse` the client, `pown` an ordinary program.

| Line | Right |
| --- | --- |
| `address` | 1: a new task has the address of the task that loaded the library. **0: the moment was not reached, no statement** |
| `is-loader` | 0 |
| `own-self` | 1: `pthread_self()` is what `pthread_create()` gave |
| `reads-foreign-value` | 0 |
| `ready`, `jump` | 1: the thread started, `setjmp()` works |
| `stopping`, `stopped` | 1, 1. *`stopping` as the last line: it hangs* |
| `destroyed`, `destroyed-foreign` | 1, 0 |
| `new-key-reads-old` | 0; 1 today (ISSUE-0006) |
| `unloaded` | 1 |
