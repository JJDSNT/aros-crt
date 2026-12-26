# Reference models: configurations and predictions

2026-12-25. Authorized by the owner after the [second comparison](qualification-2.md). **Fixed here before any test ran on the two new systems.** Before this, only the working of the environment was tried: boot, `Wait`, the driver, and one program alone (S0). [Results](qualification-3.md).

Tests, expectations, controls and verdicts are those of the [first](first-test-set.md) and [second test set](second-test-set.md), unchanged. Nothing here selects a solution, and there is no score.

## Systems

| Name | What it is | What it is not |
| --- | --- | --- |
| **next** | the *upstream* system of the first two comparisons (base image of the pair `2026-12-22-d02e9b6ff6`; dos, stdc, stdcio of `5e0716c030`), **with only posixc.library 0.57 of `a6367f8b2c`** (master on 2026-12-25) | not a qualification of current upstream as a whole. Checked: the two source files of posixc that differ are identical to master; stdc and stdcio built again are identical to those in use; in the 13 commits between, nothing in dos.library or genmodule changed. **Not** in the system: changes in `collect-aros` (linking of programs), in configure and in the patch for gcc 16.2; the rest of the image is older |
| **dw2** | the published release **ABIv11_2026.09** (`fbc242c104`) of the line kept by deadwood2, complete and unchanged, with its SDK | not the revision `90b917a214` read earlier, which is 46 commits later. In the C library the two differ only in how a program started by `exec` receives descriptors |

*next* differs from *upstream* in one library. **dw2 differs in everything**: kernel, dos.library, tools, C library. So a result on dw2 is first a result *of that system*. It is assigned to its C library only where source and an observation show the mechanism.

Programs for dw2 are the same sources, built against its SDK with our gcc 10.5.0 (the SDK's own compiler has the same version) and the flags of that line for x86_64: `-mcmodel=large -mno-red-zone -ffixed-r12`. The last one is needed: its libraries receive their base in r12, and without it programs and the driver misbehave.

## Ways to share in dw2

Every opening of `crt.library` gets its own state. A library therefore has a state apart from that of its clients. Sharing one state is described in its `SPECIFICATION` as "currently not supported". An experimental, private interface exists, used by `bz2.library` and Regina.

| Form of L | Base of L | C state of L | Adapted |
| --- | --- | --- | --- |
| **one** | one for all | one, its own | nothing; the ordinary form, also of z1 there |
| **each** | one for each opening | one for each opening, not the client's | library: other options and a relative C library |
| **share** | one for each opening | **the client's**, when the client allows it | library: open and close hook, private function. Program: two calls around the opening |
| **half** | as *share* | as *each*, because the client is an ordinary program | library only |

*one* is **default behaviour**. The others need the consumer to change; their results say what an adaptation can reach and are never credited to the default. The relative stubs `crt_rel` are not in the published SDK: we generate them with the genmodule of the tag. This is itself a cost to report.

## Predictions

**next:** as *upstream* in every test of both sets. The change concerns the reservation of numbers between tables, not the state of a process.

**dw2, derived from the source at the tag:**

| Test | Predicted | Why |
| --- | --- | --- |
| T01a, T01b, T01c, T02 | pass | each program opens a new state; a library that stays holds its own |
| T03a, T03b, T04, T18 | pass | the state goes with the program's opening; unloading a library touches only the library's |
| T11 | **fail** | errno is one variable in the state of the program, common to its threads |
| T12, T14 | pass | dos.library restores only task storage; `vfork` gives the child a temporary state |
| T07 *one* | pass, all six, continuity too | L's log is in L's state, B's file in B's |
| T07 *each* | *a* **fails** by continuity, isolation kept; *b*, *c* pass (continuity not judged) | B's opening of L has an empty table |
| T07 *share* | **fail**, all six, isolation violated | L's number is looked up in B's table and finds B's file |
| T08 *one*, *z1* | **fail**, all, the first client too; in *c_one* the text goes to A's output | L has another table than its client |
| T08 *each* | *a*, *b*, *d* **fail**; *c* passes | number 1 of L's new state is the output of the process that opened it |
| T08 *share* | pass, all | same table |
| T08 *half* | **fail** | falls back to a state of its own |
| T17 *one*, *each*, *half* | **fail** | the caller reads its own errno |
| T17 *share* | pass | same errno |
| T15, T16 | measured only. T16: large, at least 64 KiB for each program | `Exit()` skips the closing of the state |

If these hold, dw2 shows the same tension as upstream from the other side: no form of L in it passes T07 and T08 together. That would be a statement on the forms examined, not a proof that the two cannot be reconciled.
