# ISSUE-0008 — a per-task library base that another task closed is still used as the parent

Status: open upstream, with a fix under review in [#2904](https://github.com/aros-development-team/AROS/pull/2904). Reproduced here on 2026-12-24. No patch of ours; nothing submitted.

A task opens `posixc.library`, another task closes that base (an expunge sweep does this to bases that the Lib & Dev Loader Daemon opened), and the first task opens the library again. The code that genmodule generates rejects the old base for reuse, but still records it as the parent. `__init_fd()` then follows a pointer to freed memory.

Observed with `slotprobe closed`, unmodified system libraries, the freed memory filled by the test:

| Target | Closed by another task | Closed by its opener (control) |
| --- | --- | --- |
| hosted x86_64, one CPU | crash 2 of 2 | no crash 2 of 2 |
| raspi-aarch64 SMP, upstream's nightly in QEMU | crash 1 of 1 | no crash 1 of 1 |
| m68k, Amiberry 68030 | crash 2 of 2 | no crash 2 of 2 |

Hypothesis: most guests that crashed while a test forced expunges, also with unchanged libpthread, met this fault. On m68k three of the logs name `__init_fd()` in the loader daemon. **Confirmed on m68k, 2026-12-25:** with posixc, z1, bz2, lzma, png, jfif and zstd built with #2904, `slotprobe closed` survives (1 of 1) and `keystress unload` ends (4 of 4); with the system's own libraries it never ended (0 of 10 finished).

Independent of the pthread patches ([ISSUE-0006](ISSUE-0006.md)) and of reused slot numbers ([ISSUE-0007](ISSUE-0007.md)): here the number stays the same and the base is gone.

Next: with the owner's authorization, offer these results on #2904, whose author tested pc-x86_64 only.

2026-12-25, R1 on x86_64: the same trap, in `__init_fd()`, in 2 of 27 runs of the unchanged system and 4 of 29 with restored slots; 0 of 59 with PR #2904 and restored slots ([results](../../docs/r1-results.md)).
