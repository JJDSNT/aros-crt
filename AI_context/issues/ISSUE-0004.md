# ISSUE-0004 — Hosted guest stalls when it opens a large file on an overlay

Status: open; infrastructure. **Not part of the CRT defect** and not a gate of this project.

## Observed

On Linux x86_64 hosted AROS, a guest whose root is an overlayfs mount can stop forever in `Open()` when the file is large and lives in the read-only lower layer. The AROS process uses all of one CPU.

| Root | 100 MiB file | Result |
| --- | --- | --- |
| overlay, lower layer | opened by dos.library, no CRT call | 6 of 6 stall |
| full copy on ext4 | the same | 0 of 6 |

The result is the same with and without a retained CRT base, so the two defects are independent; see [R0 results](../../docs/r0-results.md#output-and-the-hosted-file-layers) and the [logs](../../docs/evidence/r0/output-layer). Files of 11 MiB and more stalled in earlier R0 work. Host: Linux 6.18 (WSL2), ext4.

## Probable cause, not traced

- emul-handler tries to open host files `O_RDWR` first, even for reading (`arch/all-unix/filesys/emul_handler/emul_host.c`). On overlayfs that forces a copy of the whole file into the upper layer (copy-up).
- Hosted AROS runs a periodic `SIGALRM` with `SA_RESTART` (`arch/all-unix/kernel/kernel.c`). If the signal interrupts the copy-up and the open starts again from the beginning, a copy that takes longer than one timer period never ends.

A host trace of the system call would confirm or refute this.

## Workarounds in the tests

- Put large files in the writable layer (`R0_UPPER` in `run-guest.sh`), or use a full copy of the image.
- aros-inference has `INFERENCE_GUEST_COPY=1`.

## Next

Trace it, look for an existing upstream report, and decide with AROS maintainers whether reading should open `O_RDONLY`. No upstream report was found on 2026-12-22 (searched "copy-up", "overlayfs", "SIGALRM open", "EINTR open").
