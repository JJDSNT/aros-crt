# AROS CRT

Research, qualification and upstream contributions for the AROS C runtime (CRT), with emphasis on execution-context isolation, resident-library ownership, thread safety and lifecycle correctness.

## Motivation

A native resident library can retain the POSIXC base of its first client. When that program exits, another command in the same Shell may reuse the retained base, including state tied to the earlier program. This has been observed independently in Inference, Mesa/OpenGL and FreeType; similar ownership defects have also been addressed in other upstream libraries.

The aim is to resolve the underlying ownership and lifetime contracts in AROS, not to introduce a competing CRT or require applications to work around residency by expunging libraries.

## Status

Research and diagnosis consolidated; implementation not started. Architecture below is a hypothesis to qualify, not an accepted ABI or design. The first gate is a reproduction on a current, paired AROS SDK and image, including already-merged CRT fixes.

## Documentation

- [Root-cause analysis](docs/root-cause-analysis.md)
- [Scope and the Inference workaround](docs/scope.md)
- [R0 results: before and after](docs/r0-results.md)
- [Upstream audit](docs/upstream-audit.md)
- [Task storage restoration: history and evaluation](docs/task-storage-restoration.md)
- [Architecture and alternatives](docs/architecture.md)
- [Execution contexts](docs/execution-contexts.md)
- [Resident library lifecycle](docs/resident-library-lifecycle.md)
- [Compatibility and qualification](docs/compatibility.md)
- [Roadmap](docs/roadmap.md)
- [Research decisions](docs/adr/0001-research-before-design.md)
- [Reproduction and test plan](tests/reproducers/README.md)
- [Current state and issues](AI_context/current_state.md)

## Scope

The defect is to be fixed at its root cause in AROS, independently of any consumer. Inference is where it was found, and serves only as a regression reference; see [scope](docs/scope.md).

DOS program execution, genmodule, task.resource, POSIXC/STDC/STD C I/O, pthread hooks and TLS, and the boundaries between them. Native AROS lifecycle and ABI compatibility come first; no external platform dependencies. Hosted x86_64 is the initial evidence target, with i386, m68k (big-endian), ARM/AArch64 and SMP qualification planned.

## Upstream

The target is [AROS](https://github.com/aros-development-team/AROS). This repository records evidence, design decisions, tests and isolated candidate patches; it is not a forked runtime distribution.

Original project material is MIT licensed. Imported AROS material and upstream-derived patches retain their applicable licenses and notices.
