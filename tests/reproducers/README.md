# Reproducers and qualification plan

No new binaries or runtime tests have been run here. Start from the published evidence rather than inventing a successful baseline.

## Inputs

- [Inference clients and logs](https://github.com/JJDSNT/aros-inference/tree/e2-model-query/AI_context/research/evidence/issue-0029) (first, second, pbase, holder, probe).
- [Upstream #2100](https://github.com/aros-development-team/AROS/issues/2100) and its trace comment with probe program/script.
- [Upstream #1699](https://github.com/aros-development-team/AROS/issues/1699) (stand-in resident module shape).
- [#2587 regression](https://github.com/aros-development-team/AROS/pull/2587) (randomhold, bindings/path storage).
- [#2383](https://github.com/aros-development-team/AROS/pull/2383) (umask discriminator and compression control).

Use exact revisions/hashes for copied or built inputs. Do not copy upstream source without preserving licensing/provenance.

## Minimal probe specification (to implement)

Create a stand-in resident module retaining a CRT base, exposing a small operation to read state and allocate/free a persistent object. A first client marks its own umask via POSIXC, opens and exercises the module, closes and exits without expunging. A second client prints observations via native DOS (independent of potentially damaged stdio), checks a fresh default state and uses the same resident object. A separate-process control and open-only control are mandatory.

Compare before/after candidate fix: base/context IDs, dependent bindings, output redirection integrity, umask, memory ownership, worker count, exit code, deadline, crashes and expunge. Check a nested command restores its parent, delayed cleanup doesn't overwrite a new frame, and a concurrent worker does not attach to a different client's context.

## Evidence format

Record UTC time, upstream SHA, SDK/image identity, compiler options, branch/patch IDs, configuration and commands, timeout, observed/expected results, logs, and limitations. For each case mark PASS/FAIL/SKIP/BLOCKED. Repetition counts and exact environment are required; do not interpret survival alone as correctness.
