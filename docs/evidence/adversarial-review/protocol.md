# Adversarial review: protocol

Written on 2026-12-25 **before the cases were read**. Only their numbers were known. By reading; nothing is run.

## Under test

- **H1, common cause:** the owner of CRT state is inferred from circumstances (opening task, process, module of the call), and this inference is inadequate. ([workarounds](../../workaround-patterns.md#3-one-deficiency-behind-several))
- **H2, separation:** need, sharing and duration are separate responsibilities; with references and execution there are five. ([basis](../../architectural-basis.md#2-one-problem-or-three))

## Samples, chosen by rule

| | Sample | Size |
| --- | --- | --- |
| **A** | every upstream commit of 2026 up to `5e0716c030`, without merges, that touches `compiler/crt`, `compiler/pthread`, `compiler/startup`, `compiler/autoinit`, `tools/genmodule`, `rom/task`, or `runcommand.c`, `exit.c`, `createnewproc.c` in `rom/dos` | 292 |
| **B** | every upstream issue found by searching for posixc, stdc, pthread or genmodule | about 30 |
| **C** | clib2, another C runtime for Amiga systems, cloned for the external survey and not read then | 1 |
| **D** | every place in the AROS tree where a program detaches its code or stays resident (`cli_Module`, `pr_SegList` set to nothing), or a library asks to be expunged (`LIBF_DELEXP`) | by search |

Commits and issues that our documents already cite are marked **used** and do not count as a test.

## Classes for A and B

A case is kept if it corrects or reports wrong behaviour of *state*: its owner, contents, life, references or concurrent use. All others are counted and set aside (conformance, arithmetic, build, new functions). One class each, by what the correction had to change:

| | Class | Question that decides |
| --- | --- | --- |
| **O** | owner | was state attached to the wrong owner, or to none, because of the circumstances? |
| **E** | end | was the owner right, and the end missing, late, early or in the wrong order? |
| **R** | reference | was the state gone or replaced while something still pointed to it? |
| **X** | execution | was owner and life right, and two tasks used it at once, or the wrong one acted? |
| **V** | value | owner, life and access right; the value itself was initialized, inherited or represented wrongly |
| **M** | several | cannot be divided without arbitrariness |

## Predictions, and what counts against them

| | If H1 or H2 is right | Against it |
| --- | --- | --- |
| **P1** | class O is frequent | O is rare: H1 describes our selection, not the CRT |
| **P2** | in class O the correction supplies the owner from outside the guess | corrections improve the guess, and the case does not return |
| **P3** | E, R and X contain cases with a single, unambiguous owner | all E, R and X cases also have a wrong owner: then H1 is more general than we said |
| **P4** | M is small | M is large: the responsibilities of H2 are not separable in practice |
| **P5** | every case fits a class | cases fit none: a dimension is missing |
| **P6** | clib2, whose state belongs to the linked program, lacks the faults of class O and still has some of E, R, X | it has the same faults of class O: then the shared base is not the reason. Or it has none of E, R, X |

Classification is by one reader, who also formed the hypotheses. The list with one line of reason per case is published, so that others can disagree.
