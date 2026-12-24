# ISSUE-0005 — C++ runtime life cycle in resident libraries

Status: open; investigation recorded, no implementation. Independent of R1's answer.

A library in C++ gets its constructors run, but no registered unwind tables and no static destructors. Every port adds its own code: `inference.library` and `openal.library` do so far. Observed on hosted x86_64 with GCC 10.5 only.

Analysis, evidence and the comparison of genmodule, CRT and toolchain: [C++ in resident libraries](../../docs/cxx-resident-libraries.md). Reproducer: [cxxlib](../../tests/reproducers/openal/README.md).

Next, when resumed: answer the six questions there; check whether the upstream maintainers accept `libautoinit` as the place; run the reproducer on another architecture and GCC version. Related records in Inference: ISSUE-0016 (exceptions) and ISSUE-0017 (emergency pool).
