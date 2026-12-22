# Architecture: candidate directions

No architecture selected. Separate a program's execution identity from its task identity, and a CRT owner's lifetime from the caller's lifetime. Preserve existing contracts unless a reviewed change explicitly evolves them.

## Alternatives

| Candidate | What it addresses | Tradeoffs |
| --- | --- | --- |
| A. Command-scoped identity and binding restoration | Prevents reuse of a different command's base in the same task | Must handle nested execution, vfork/exec, inherited slot state and delayed CloseLibrary. Does not alone give a resident library independent resources. |
| B. Explicit resident-owned CRT context | Can give persistent allocations and runtime state a stable owner | Requires well-defined binding/scope, worker ownership, stdio/descriptor semantics, reference counts and cleanup; ABI impact must be assessed. |
| C. Owner process executing CRT-dependent operations | Isolates the library from client runtime using native process ownership | May be suitable for Inference; IPC cost, callbacks, synchronous API behavior, shutdown and deadlocks require evaluation. Not necessarily a general upstream solution. |
| D. Per-opener CRT / norootrellibs | Existing solution for libraries whose state is per opener and root code needs no CRT | Not safe by assumption for shared globals, root constructors or persistent worker pools. Not a universal fix. |
| E. Local application runtime | Could avoid a specific dependency | Duplicates functionality and maintenance; last resort if platform contract cannot be changed, not project objective. |

For A, an existing mechanism is the first thing to test: AROS saved and restored task storage around `RunCommand()` until 2023. See [task storage restoration](task-storage-restoration.md).

Candidate A plus an appropriate form of B is the working hypothesis, not a commitment. Explore whether existing APIs and genmodule options can express it without global changes.

## Invariants

- An unrelated command must not silently inherit another command's stdio, umask, exit targets, path/TLS storage or allocator ownership.
- A resident library may retain resources only under a defined ownership/lifetime contract; explicitly shared resources are not silently converted into private copies.
- An operation must resolve a compatible CRT context consistently through all relative and absolute wrappers, including callbacks, workers and constructors.
- Closing a base from an expired context must not restore an invalid binding or overwrite another context's active binding.
- Correctness cannot depend on Forbid alone across CPUs; storage and references need appropriate synchronization.

See [execution contexts](execution-contexts.md) and [resident lifecycle](resident-library-lifecycle.md).
