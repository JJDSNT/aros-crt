# The test of upstream #2904

`pertaskparenttest.c` is by **metaneutrons**, from the open pull request [#2904](https://github.com/aros-development-team/AROS/pull/2904), "genmodule: do not follow a per-task base that has been closed", unchanged. Copyright and licence are those of AROS (AROS Public License 1.1), *not* the MIT licence of this repository. It is kept here because it showed [F73](../../../docs/design-part-1.md#the-parent-of-a-base-f73) in our code, and an open pull request can change.

Its author also gave the diagnosis: a task without a base opens under the base of its parent task; that address stays in a slot when the base is closed; the next open follows it.

`build.sh OUT GENMODULE` builds it with `pertask.library` of the AROS tree (`PERTASK=` directory `developer/debug/test/library`), `PAIR=`, `SDK=`, `INC=` as in [`tests/part-1/step4/build.sh`](../../part-1/step4/build.sh).
