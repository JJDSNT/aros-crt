# Survey: C runtime functions linked into resident modules

Taken on 2026-12-25 from the reference guest `2026-12-22-d02e9b6ff6` (hosted x86_64), by reading symbol tables. Nothing was run in AROS.

- `scan.py`: the scan and its classification of functions. `scan.py GUEST_DIR NM > modules.tsv`.
- `modules.tsv`: one line per module that links a C runtime stub.

324 module files, 52 with the C runtime. Without `posixc.library`, `stdcio.library` and the test device `fidosim.device`: **49**.

What it does not show: whether a linked function is reached, by whom and in which task; data read through a base without a call (ctype tables); modules inside the kernel packages; modules not built for this target (lavapipe, llvmpipe, `radeonsi.amdd`, Vulkan drivers). `strerror`, `gmtime`, `rand` and `strtok` are listed as "hidden-state" because they return or keep storage of the base.
