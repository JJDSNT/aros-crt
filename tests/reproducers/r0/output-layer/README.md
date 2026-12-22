# Where does the output go wrong?

Separates the stale descriptor 1 from the hosted file layers (emul-handler, overlay). Results: [r0-results](../../../../docs/r0-results.md#output-and-the-hosted-file-layers).

```
python3 run.py PAIR EVIDENCE_DIR [--repeat N] [--only TEXT]
python3 analyse.py EVIDENCE_DIR
```

`run.py` crosses the root (overlay, or one full temporary copy) with the output device (`SYS:`, `RAM:`) and with a retaining library or a control. `outprobe.c` reports over the serial line, so no guest file carries evidence. It compares descriptor 1 with `Output()` before any write, then writes one line through dos.library and one through stdio.

The copy (about 750 MiB with a 100 MiB test file) lives in `.work/tmp-output-layer`. It is removed at the end, on failure and on interruption; after a `kill -9`, the next start removes it. The SDK pair is only read. Uses X displays 150 and 151.
