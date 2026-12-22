# Root-cause analysis

## Independent evidence

The initial case is [Inference ISSUE-0029](https://github.com/JJDSNT/aros-inference/blob/e2-model-query/AI_context/issues/ISSUE-0029.md), discovered during Passarela Express E2 qualification on 2026-12-13 using hosted x86_64 pair `2026-12-12-37ec9a91d0-image`.

One client reads a GGUF through inference.library, closes it and exits. The library remains resident. A second command in the same Shell can hang, lose stdio or fault inside posixc's `__strtoll_StdCBase_relwrapper`. Merely opening/closing the library, or expunging between clients, avoids the original reproduction. A separately launched process is an important negative control; mixed backend sequences were not uniformly reproducible.

The original diagnostic measured the same POSIXC base returning to later Shell commands, including an inherited umask value (0123 rather than the fresh 022). It traced the mechanism to genmodule's per-task base reuse. Independent upstream evidence: [#1699](https://github.com/aros-development-team/AROS/issues/1699) (resident Vulkan modules retaining streams) and [#2100](https://github.com/aros-development-team/AROS/issues/2100) (OpenGL and FreeType, including a confirmed trace and separate-process control).

## Mechanism

1. A disk library can initialize in the first opener's program context on the tested target.
2. POSIXC is a per-task library. A resident module linked to CRT linklibs, or with root rellibs, can acquire bases belonging to that loading program.
3. The module's references outlive the command; closing the program's own references does not reduce the retained base's count to zero.
4. The Shell executes multiple commands in a single task. The generated OpenLib reuse check uses task identity and pr_ReturnAddr; the latter can repeat across commands. RunCommand restores its previous return address but does not by itself provide a new program identity to this check. Until 2023 it also restored the task storage slots, which kept an ended command's base out of this check; see [task storage restoration](task-storage-restoration.md).
5. A subsequent command can receive the old base, whose state and dependent bindings may not belong to it. This has manifested as invalid streams, stale allocations, faults and hangs.

## Two independent contracts

**Execution isolation:** a new command must not acquire a previous command's runtime merely because it has the same task and return address.

**Resident ownership:** state that must survive a client needs a lifetime independent of that client's CRT and resources. Even perfect isolation between commands does not make an old client's standard streams or heap safe for a resident library.

## Limits

The original traces predate the merged #2587 change; compare before/after on a matched current SDK/image and relinked clients before assigning residual symptoms. Inference's backend-specific paths and task-local offset tables need separate audit. This document does not assert that all crashes or memory leaks have the same cause, or that a particular solution is ABI-safe. See [upstream audit](upstream-audit.md).
