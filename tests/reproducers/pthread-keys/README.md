# Thread-specific keys

For [ISSUE-0006](../../../AI_context/issues/ISSUE-0006.md). Results: [pthread keys](../../../docs/pthread-keys.md).

```sh
export TARGET=up                       # or smp, m68k: see target.sh
./build-pthread.sh SOURCE/compiler/pthread NEW_LIBDIR
GENMODULE=/path/to/genmodule PTHREAD=NEW_LIBDIR/libpthread.a ./build.sh NEW_OUTDIR
PTHREAD=NEW_LIBDIR/libpthread.a ./build-upstream.sh AROS/developer/debug/test NEW_UPSTREAM_DIR
./run.sh NEW_RUNDIR LIMIT_S NEW_OUTDIR "keyprobe basic" "keystress mix 8"
```

- Give `PTHREAD` the archive itself: with only `-L`, the compiler takes the SDK's copy first. Compare the checksums of two variants before you compare their results.
- `run.sh` uses an overlay on the pair's read-only image, without a network, and stops 5 s after a trap. A command without `rc` did not end: that is not a pass.
- `TARGET=smp` needs a **hosted SMP build, which upstream AROS does not have**: `SMP_SDK` and `SMP_LAYER`. The programs ask task.resource for any CPU by themselves (`anycpu.h`).
- `TARGET=raspi` is upstream's AArch64 SMP system in QEMU: `RASPI_CC`, `RASPI_AR` (target.sh), `run-raspi.sh` with `SYSTEM` and `CARD`. The compiler needs `-mcmodel=large`: the loader refuses GOT relocations. QEMU does not show faults that need a weak memory order.
- On m68k `unload` ends only with per-task libraries built with PR #2904 ([ISSUE-0008](../../../AI_context/issues/ISSUE-0008.md)).
- `fd_concurrent` can fail or hang if `PIPE:` was not used before ([ISSUE-0009](../../../AI_context/issues/ISSUE-0009.md)).
- Run the cases that can crash in guests of their own.

| Command | Unchanged | Should be |
| --- | --- | --- |
| `keyprobe basic` | all `ok` | the same |
| `keyprobe threads` | the new key reads `0x111` and `0x222`; the new destructor gets `0x222` | NULL, no destructor call |
| `keyprobe foreign` | the new key reads `0x111` and `0x222` | NULL |
| `keyprobe leak`; `keystress end`, `remove`, `process` | 528 bytes per task (264 on 32-bit) | 0 |
| `keyprobe reload none` (control) | NULL | the same |
| `keyprobe reload value` | `0x7777`, from the library's earlier load | NULL |
| `keyprobe reload self` | crash in `pthread_getspecific()`; without memory protection a wrong value | NULL |
| `keystress mix 8` | errors 0; old values in new keys; bytes lost | 0, 0, 0 |
| `keystress unload 10` | the survivor's value is wrong in each cycle | 0 wrong |
| `keystress stall` | 0 ms, destructor still running | the same; with the first patch 0002 1980 ms |
| `keystress cost`; `keystress race 15` | time of the calls; creation of keys against tasks that end | run them on a quiet host; no old value, no error |
| `keystress first`, with a library from `widen.sh` | for changes to patch 0002 only | 0 of 20 |

At the start the guest is still loading its desktop, which disturbs the byte counts of the first program. Put `Wait 3` first, or repeat.
