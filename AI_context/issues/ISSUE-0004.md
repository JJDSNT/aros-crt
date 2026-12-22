# ISSUE-0004 — Hosted guest stalls when it opens a large file on an overlay

Status: open; infrastructure. **Not part of the CRT defect** and not a gate of this project.

## Observed

On Linux x86_64 hosted AROS, a guest whose root is an overlayfs mount can stop forever in `Open()` when the file is large and lives in the read-only lower layer. The AROS process uses all of one CPU.

| Root | 100 MiB file | Result |
| --- | --- | --- |
| overlay, lower layer | opened by dos.library, no CRT call | 6 of 6 stall |
| full copy on ext4 | the same | 0 of 6 |

The result is the same with and without a retained CRT base, so the two defects are independent; see [R0 results](../../docs/r0-results.md#output-and-the-hosted-file-layers) and the [logs](../../docs/evidence/r0/output-layer). Files of 11 MiB and more stalled in earlier R0 work. Host: Linux 6.18 (WSL2), ext4.

## Cause

Diagnosed on 2026-12-15 in the Passarela project (its BUG-0002), with controls; not repeated here.

- emul-handler opens existing files `O_RDWR` even for a DOS read: `ACTION_FINDINPUT` passes `ACCESS_WRITE` (`arch/all-hosted/filesys/emul_handler/emul_handler.c`, `arch/all-unix/filesys/emul_handler/emul_host.c`). On overlayfs that open first copies the whole file up.
- The hosted timer's 5 ms `SIGALRM` interrupts the copy. With `SA_RESTART` the open starts again from the beginning, without end.
- Controls recorded there: opening `O_RDONLY`, masking only `SIGALRM` during the open, or a private copy of the file all pass.

## Workarounds in the tests

- Put large files in the writable layer (`R0_UPPER` in `run-guest.sh`), or use a full copy of the image.
- aros-inference has `INFERENCE_GUEST_COPY=1`.

## Next

A [candidate fix](https://github.com/JJDSNT/AROS/commit/509de0b3eb8d289dea9cfe72a510fa1b40aff856) exists and is not qualified. It is followed there, not here. No upstream report was found on 2026-12-22 (searched "copy-up", "overlayfs", "SIGALRM open", "EINTR open").
