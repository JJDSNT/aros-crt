# Inference ISSUE-0029 sequence

Integration regression only. It does not qualify an SDK and does not show that the CRT defect is fixed; see [scope](../../../docs/scope.md).

`first.c` and `second.c` are copies of `first4.c` and `second.c` from the ISSUE-0029 evidence. Use an Inference build without `src/runtime/crt.c`, since that workaround removes the trigger.

Scenarios: `original`, `separate-process` and `expunge-between` (controls), `probe` (shows whether later commands share a base even when nothing fails). Model paths are explicit (`SYS:model.gguf`), as in the original sequence; the later `MODELS:` convention does not affect direct paths.

Run with `R0_UPPER` naming a directory that holds `Libs/inference.library` and `model.gguf`, and `R0_MEMORY=512`:

    R0_UPPER=DIR R0_MEMORY=512 tests/reproducers/r0/run-guest.sh PAIR/guest PROGRAMS NAME SCENARIO 55
