# ISSUE-0003 — Resident-library runtime ownership

Status: open; waits for the community's answer on direction. R0 evidence: one retained context collects the later commands' memory until the expunge.

Derive owner/caller/worker contracts for resident C/C++ modules. Compare explicit owner contexts, service-process isolation and existing per-opener mechanisms. Include constructors, memory ownership, streams, descriptors, callbacks, TLS, quiescence and expunge. Use Inference, Mesa and FreeType as representative consumers. Requires evidence of residual failure and a reviewed choice; do not introduce an application-specific runtime as default.
