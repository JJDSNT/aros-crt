# Scope

Set by the project owner on 2026-12-22.

aros-crt investigates and corrects defects at their root cause, in AROS itself, independently of any consumer project. The goal is a structural, generic and compatible solution suitable for upstream AROS.

- [aros-inference](https://github.com/JJDSNT/aros-inference) is where the problem was first identified. It is a complementary regression and integration reference, not something this project fixes or improves.
- A passing run of the current Inference does not show that the structural defect is fixed.
- The independent R0 tests are the main experimental reference, for characterising the defects and for validating later corrections.
- A solution must benefit AROS programs and libraries in general, without adaptations in consumers.
- Removing Inference's workaround can be evaluated after a structural fix is validated. It is not part of this project's gates.

## The Inference workaround

Read in branch `codex/passarela-express-ii` at `782e207`; `src/runtime/crt.c` entered in `4c427c5` (2026-12-15). On the branches fetched on 2026-12-22 it exists only there, not on `main`.

**What it does.** Library init starts a process, "inference-runtime", and orphans it before it opens anything. The process opens posixc with `NIL:` streams and keeps it until expunge. The library's CRT base variables point to those bases, so the linklibs' automatic opens are not linked in.

**What it avoids.** The library no longer holds its first client's base, so no retained base is left in the Shell's slots. It is an application-level form of resident ownership (candidate C in [architecture](architecture.md)).

**What it does not use.** Its sources contain no reference to `NewStackSwap()` in the library, task storage or `pr_ReturnAddr`. It is independent of [task storage restoration](task-storage-restoration.md).

**What it leaves open.** AROS behaves as before for every other library. Inference's own notes say that operations inside posixc can still resolve dependencies through the calling task's storage.

**Consequence for tests.** This variant removes the trigger, so it hides the defect. The integration regression here uses Inference commit `a0983c6`, which does not contain the workaround. Any run must record whether the library under test has `src/runtime/crt.c`.
