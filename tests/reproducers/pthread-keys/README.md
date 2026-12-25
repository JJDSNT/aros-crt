# Thread-specific keys

For [ISSUE-0006](../../../AI_context/issues/ISSUE-0006.md). Results: [pthread keys](../../../docs/pthread-keys.md).

```sh
GENMODULE=/path/to/genmodule [PTHREAD=/path/to/libpthread.a] ./build.sh OUTDIR
```

It uses the current hosted x86_64 pair of aros-sdk. Without `PTHREAD` it links the pair's library. Give the archive itself: with only `-L`, the compiler takes the SDK's copy first. Compare the checksums of two variants before you compare their results.

Put `C/keyprobe` in `C:` and `Libs/keyprobe.library` in `LIBS:` of a disposable guest (`../r0/run-guest.sh`, with `R0_UPPER` for the library) and set a time limit.

| Command | Unchanged | Should be |
| --- | --- | --- |
| `keyprobe basic` | all `ok` | the same |
| `keyprobe threads` | the new key reads `0x111` and `0x222`; the new destructor gets `0x222` | NULL, no destructor call |
| `keyprobe foreign` | the new key reads `0x111` and `0x222` | NULL |
| `keyprobe leak` | 528 bytes per task | 0 |
| `keyprobe reload none` (control) | NULL | the same |
| `keyprobe reload value` | `0x7777`, from the library's earlier load | NULL |
| `keyprobe reload self` | bus error in `pthread_getspecific()`; the run does not end | NULL |
