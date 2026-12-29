# Compatibility and qualification

> The matrix below is carried on, scenario by scenario, in the [design of the qualification suite](qualification-suite.md). The constraints stay valid here.

**Each result names its [environment class](validation-environments.md):** build machine, AROS with one CPU, AROS SMP in emulation, AROS SMP on hardware.

## Constraints

- **Binary compatibility is owed to 68k programs of classic AmigaOS only,** and no supported configuration may corrupt silently ([decision, 2026-12-28](contract-decisions.md#2026-12-28-binary-compatibility-is-owed-to-68k-programs-of-classic-amigaos-only)). Native binaries of AROS may have to be linked again.
- Vector offsets, calling conventions and public structures are changed only deliberately: grounded in our invariants, proposed beforehand, reviewed. *This is a rule for how we change, no promise to old native binaries.*
- Preserve classic native DOS/Shell semantics, nested RunCommand, Workbench launch, Run, vfork/exec, descriptor inheritance and task/resource cleanup.
- Architectures: hosted x86_64 first; native pc-x86_64, i386, m68k (big-endian), ARM/AArch64 as available. Test ABIv1; document ABIv11 separately where feasible. Do not infer target correctness from host-only checks.
- Endianness and pointer width agnosticism: no serialized host pointers, fixed pointer-width assumptions, x86-specific ordering assumptions or unaligned accesses. Test UP and SMP; synchronization must not rely solely on Forbid.
- No forced expunge between real consumer commands, no mandatory program launch via Run, no client-specific masking as acceptance criteria.

## Matrix

| Area | Cases |
| --- | --- |
| Identity | Same task, same return address; sequential commands; nested command; separate process; failed start |
| Ownership | Retained root base; independent opener; shared library globals; late close; expunge from a different task |
| CRT | Umask, stdio redirection, errno/TLS, allocation/free, path storage, exit handlers |
| Threads | Worker create failure, start/exit/join, concurrent opens, TLS destructors, pool ownership |
| DOS | Shell and Workbench, Run, vfork/exec, descriptor inheritance and cleanup |
| Stress | Repeated client pairs, concurrent clients, memory pressure and bounded timeout, UP/SMP |

Pin SDK/toolchain/image/upstream SHA and record each target's PASS/FAIL/SKIP/BLOCKED status and logs. For leaks measure warmed steady-state deltas and distinguish retained caches from unbounded accumulation. No blanket compatibility claims based on a single target.
