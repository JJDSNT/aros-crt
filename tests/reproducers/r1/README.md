# R1: program runs that follow or contain each other

For [ISSUE-0002](../../../AI_context/issues/ISSUE-0002.md). Results: [R1](../../../docs/r1-results.md).

```sh
./build.sh KEYPROBE_BUILD NEW_OUTDIR      # KEYPROBE_BUILD: output of ../pthread-keys/build.sh
../pthread-keys/run.sh NEW_RUNDIR 90 PROGRAM_DIR "Wait 8" "r1driver expunge freetype2.library"
```

`PROGRAM_DIR` has `C/` and `Libs/`; a changed `dos.library` or `posixc.library` goes into `Libs/`.

- `r1driver.c` runs the programs as the Shell does and uses no C library itself. The cases are listed at its top.
- `r1child.c` is an ordinary C program that checks its own state. `WRONG`, `ANOTHER`, `CHANGED`, `STILL NAMES IT` and `DRIVER'S MEMORY` are failures.
- `keys` needs a server first: `"Run r1driver serve keyprobe.library" "Wait 3" "r1driver keys 100"`.
- The errno test is decisive because the driver owns the memory while the program runs. Comparing addresses is not: the address may be in legitimate use again.
- `expunge` and `expungecrt` can stop in the kernel with `free-list corruption` ([ISSUE-0010](../../../AI_context/issues/ISSUE-0010.md)). Such a run says nothing about the CRT.
