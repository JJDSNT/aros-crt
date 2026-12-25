# Slot numbers of task.resource that are used again

For [ISSUE-0007](../../../AI_context/issues/ISSUE-0007.md). Results: [task storage slots](../../../docs/task-storage-slots.md).

Build and run with the scripts of [pthread-keys](../pthread-keys/README.md); `KEYPROBE_BUILD` is an output of its `build.sh`.

```sh
./build.sh KEYPROBE_BUILD NEW_OUTDIR
../pthread-keys/run.sh NEW_RUNDIR 60 KEYPROBE_BUILD:NEW_OUTDIR "Wait 3" "slotprobe cross bz2.library 1"
```

The cases are described in `slotprobe.c`. `cross`, `victim` and `pthread` can crash the guest: one per run, in a fresh guest. For `relprog` and `plainprog`, run `slotprobe highest` before and after several of them.
