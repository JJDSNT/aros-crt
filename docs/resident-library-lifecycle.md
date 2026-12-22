# Resident library CRT ownership

Resident modules may run constructors at load, serve clients from arbitrary tasks, maintain shared caches and start workers. Inference's model/runtime data and backend worker pools are intended to outlive individual callers. A per-client allocation pool cannot safely own all such state.

## Candidate contract

- Distinguish root/module state, per-opener state, per-program state and per-thread state.
- A resident owner context can retain CRT bases and resources until its final reference is released; no references to a client's closed stream or exit frame by default.
- Bind all code that requires a resident context consistently, including absolute linklibs, relative wrappers, constructors, destructors, asynchronous callbacks and pthread entry/leave. A process-owned service is one implementation alternative.
- Explicitly decide which semantics are caller-relative: file descriptor namespaces, stdout/stderr, locale, errno, environment, current directory, signals and cancellation must not be silently reassigned to the resident owner.
- Cross-boundary allocations need a documented allocator and matching release operation. Do not free shared runtime state using a client pool.
- Quiesce workers/callbacks before final cleanup and expunge; no blocking joins while holding locks needed by workers.

## Qualification

Use both a minimal resident-library probe and real modules (Inference GGUF/ORT, Mesa and FreeType where available). Exercise first-open, repeat clients, concurrent clients, last-close, expunge, load failure, repeated cycles, library-internal tasks and callbacks. Record resource counts and memory high-water/steady state. Existing single-base modules cannot necessarily adopt norootrellibs; a root using CRT or constructor state requires special evaluation.
