# ISSUE-0003 — Resident-library runtime ownership

Status: open; waits for the community's answer on direction. R0 evidence: one retained context collects the later commands' memory until the expunge.

Derive owner/caller/worker contracts for resident C/C++ modules. Compare explicit owner contexts, service-process isolation and existing per-opener mechanisms. Include constructors, memory ownership, streams, descriptors, callbacks, TLS, quiescence and expunge. Use Inference, Mesa and FreeType as representative consumers. Requires evidence of residual failure and a reviewed choice; do not introduce an application-specific runtime as default.

2026-12-24: more evidence in the [OpenAL findings](../../docs/openal-findings.md), F2 (second library with its own runtime process) and F4 (owner of returned storage).

2026-12-25: with upstream `5e0716c030` a retained base, when it is closed at last, flushes the `FileHandle` of its ended program, whose memory may belong to another file by then ([evidence](../../docs/crt-contracts.md#5-retained-base-and-upstreams-recent-changes)).

2026-12-25, R1: the foreign flush remains with every measure tested (30 of 30), so ownership by the library is needed whatever is chosen for program runs. It would not be enough alone: a program that ends by `Exit()` contaminates the next one without any library. The late close is corrected by one check in `CloseLib` on top of PR #2904 ([results](../../docs/r1-results.md)).

2026-12-26: **the foreign flush happens on an unchanged system without any program of ours.** `Avail FLUSH` expunges `png.library`, whose posixc base was opened by a process that has ended; `close()` calls `Flush()` on that process's output, and the guest stops or the hosted file handler crashes. With that call 13 of 24 ended, without it 24 of 24 ([evidence](../../docs/evidence/late-flush/README.md)). Hosted x86_64, one CPU. This may be behind part of the guests that crashed in earlier tests with forced expunges; [ISSUE-0008](ISSUE-0008.md) is another cause, with its trap in `__init_fd()`.
