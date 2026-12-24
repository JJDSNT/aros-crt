# Reproducers from the OpenAL port

Independent of OpenAL. Results: [findings](../../../docs/openal-findings.md), [logs](../../../docs/evidence/openal).

```sh
GENMODULE=/path/to/genmodule ./build.sh ../../../.work/openal
```

It uses the current hosted x86_64 pair of aros-sdk. Install `cxxprobe.library` in `LIBS:` and the programs in `C:` of a disposable guest. Every run needs a time limit: several cases hang on purpose. The logs were made with the guest runner of aros-openal (`tests/run-guest.sh`).

| Case | Commands | Seen | Should be |
| --- | --- | --- | --- |
| Foreign tasks and keys | `ctxprobe tls` | 528 bytes lost per task, 0 destructors, stale value | 0, destructors run, `0` |
| Environment through one base | `ctxprobe env` | parent's pointer reads the child's value | contract to be defined |
| Exception, `plain` library | `client throw` | never returns | `caught 1` |
| Exception, `frames` library | `client throw` | `caught 1` | the same |
| Static destructors | `client state`, `Avail FLUSH`, with the debug output | no `DESTROYED` line | two, before `library expunged` |
| Registered but not run | `client finalize` | both destroyed | the control for the case above |
| Retained by its loader's Shell | `client base >f1`, `Run client hold`, `Wait 1`, `client base >f2`, … | later files empty, or a hang, in 9 of 13 runs | all files written |
| Control: loaded elsewhere | `Run client hold` first, then the same | 0 of 6 | the same |

`plain` is the library as AROS builds it. `frames` registers its unwind tables itself. `calloc.c` is only compiled; compare `objdump -d` with and without `-fno-builtin`.
