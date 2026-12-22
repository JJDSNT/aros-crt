# Upstream audit

Snapshot: 2026-12-21. Status is historical and must be refreshed before development.

## Primary evidence

- [#1699](https://github.com/aros-development-team/AROS/issues/1699), open: resident Vulkan libraries retain the first opener's cached standard streams.
- [#2100](https://github.com/aros-development-team/AROS/issues/2100), open: verified POSIXC base reuse in GL drivers and FreeType; same Shell task and return address, retained reference count, no fresh stdio initialization.
- [Inference ISSUE-0029](https://github.com/JJDSNT/aros-inference/blob/e2-model-query/AI_context/issues/ISSUE-0029.md): independent GGUF/ORT evidence, base ownership and runtime-binding analysis.

## Existing fixes and proposals

| Reference | Status | Relevance |
| --- | --- | --- |
| [#1253](https://github.com/aros-development-team/AROS/pull/1253) | Merged 2026-09-19 | genmodule norootrellibs; root-base opens omitted for opted-in duplicated-base libraries. Does not change general reuse identity. |
| [#1254](https://github.com/aros-development-team/AROS/pull/1254), [#1302](https://github.com/aros-development-team/AROS/pull/1302) | Closed | bz2, lzma and z1 precedent for norootrellibs; verify exact merged revisions in baseline. |
| [#2028](https://github.com/aros-development-team/AROS/pull/2028) | Merged 2026-11-05 | Prevents stdio flags restoration on unrelated or closed handles during expunge; does not eliminate retained-base reuse. |
| [#2438](https://github.com/aros-development-team/AROS/pull/2438) | Merged 2026-11-30 | Frees slot storage when a task removes itself; separate task-lifecycle leak. |
| [#2587](https://github.com/aros-development-team/AROS/pull/2587) | Merged 2026-12-13 | Restores dependent CRT bindings; independent storage for random state/path buffer. Requires relinking absolute-startup programs. Merge 240d16aa2f93e8ee600790ff8c44cc863d4b3069 postdates original Inference image. First retest priority. |
| [#2383](https://github.com/aros-development-team/AROS/pull/2383) | Open | zstd opt-in norootrellibs; reproduces prior-command umask reuse; cannot simply be transplanted to a shared-state resident runtime. |
| [#2335](https://github.com/aros-development-team/AROS/pull/2335) | Open | Distinguishes pthread workers from ordinary CLI-less processes for descriptor borrowing. |
| [#2812](https://github.com/aros-development-team/AROS/pull/2812) | Open | Race in lazy initialization of static pthread synchronization objects. |
| [#2855](https://github.com/aros-development-team/AROS/pull/2855) | Open | Fast pthread ID lookup using task storage; not execution-context isolation. |
| [#2856](https://github.com/aros-development-team/AROS/pull/2856) | Open | Reuses timer.device template. |
| [#2857](https://github.com/aros-development-team/AROS/pull/2857) | Open | Corrects pthread_mutex_timedlock acquisition. |
| [#2014](https://github.com/aros-development-team/AROS/pull/2014), [#2025](https://github.com/aros-development-team/AROS/pull/2025) | Open drafts | Descriptor-table ownership and publication; independent from resident ownership. |

## Source audit entry points

Start at a pinned current AROS commit; the 2026-12-21 PR base inspected was `15cc4529906d955dbd21aac104a8225653f62d4a`.

- [RunCommand](https://github.com/aros-development-team/AROS/blob/15cc4529906d955dbd21aac104a8225653f62d4a/rom/dos/runcommand.c): command frame and return address save/restore; inspect all error and nested paths.
- [genmodule/writestart.c](https://github.com/aros-development-team/AROS/blob/15cc4529906d955dbd21aac104a8225653f62d4a/tools/genmodule/writestart.c): duplicated-base identity, task storage, oldpertaskbase, reference count, foreign close and expunge.
- `rom/lddemon`, task.resource sources and APIs: loader context, slot allocation, inheritance, teardown, SMP ownership.
- `compiler/crt/{posixc,stdc,common}`, `compiler/autoinit`, `compiler/startup/relbases.c`: ownership, malloc pools, stdio, descriptor flags, absolute and relative startup, bindings and shutdown order.
- `compiler/pthread` and POSIXC thread hooks: worker identity, TLS, entry/leave, creation failure, ownership handoff.
- Audit genmodule options and generated code, not only source templates. Source locations may change; record exact revisions and line references as findings are verified.
