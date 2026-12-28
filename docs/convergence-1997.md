# Did we find again what was sought in 1997?

2026-12-28, a question of the owner: *do our findings continue, in concept, the initiative behind `iet_RT`? The answer must come out of the investigation, and must not be wished for.* It changes no invariant and favours no solution. [History of the field](what-iet-rt-was.md).

> **This page compares histories. Whether the architecture of 1997 can be evolved to carry what we need is another question, and the more important one: [resource tracking, completed](resource-tracking-evolved.md).** Differences listed below are no evidence against it.

*Weakness of this page:* the points of comparison were written **after** reading the texts. They could not be a prediction.

## The sources

- **Paper on AROS for the IPISA conference**, by Aaron Digulla, dated 26 October 1997, in AROS's own history (`docs/other/ipisa.tex`, [43ebaaf374](https://github.com/aros-development-team/AROS/commit/43ebaaf374)). *New to us today.*
- Manual and code of 1997; the first commit, *"Began work on ressource tracking"*, 1996-08-23 ([630461a3a3](https://github.com/aros-development-team/AROS/commit/630461a3a3)).
- **`arp.library`**, an older library of the Amiga community. Its header came to AROS in 1998 and describes *lists of tracked resources for each task*. *So the need was known on the Amiga before AROS, too.*

## Point by point

| | 1996 to 1998 | We | Same? |
| --- | --- | --- | --- |
| **The failure** | *"it exited without freeing them"* (manual) | bases, memory and streams that stay after a run | **yes** |
| **The system answers, not the program** | *"The OS closes resources if they are no longer used"* | dos, `lddemon` and exec tell of ends | **yes, as an aim.** They built it into the program, and planned to *"merge all this with AROS"* |
| **Who cleans up must not need the one that ended** | paper: *"stop a process at any time ... and free all allocated resources"*. ARP: *"things in this list must not depend on the task still existing"* | our I5, now S3 | **yes.** ARP says it as a rule |
| **Using is not owning** | a window's port is tracked as something that may be used and *must not be freed* ([cdc4befca7](https://github.com/aros-development-team/AROS/commit/cdc4befca7)) | borrowed handles; responsible party | **yes** |
| **Whose** | the *task* or process | the *run*, the module; a task has many runs | **no.** This is where our work began |
| **Who still has it after the end?** | not asked | the centre of step 5 | **no** |
| **Without memory to note it** | the allocation is **refused** (`RT_IntAdd()`) | must not be refused, H5 | **the opposite** |
| **What for** | above all to find errors in programs | correct programs must not harm each other | **different** |
| **The place, `iet_RT`** | the record of the task in exec | we used the same field | *no evidence:* it was free |

## Verdict

**Demonstrated:** the *need* is the same, and three principles agree: the system answers, the one who cleans up must not depend on the ended one, using is not owning.

**Not demonstrated:** that our architecture continues theirs. Subject, purpose and treatment of missing memory differ. The hard part of our problem, holders after the end, does not occur in their texts.

**A plainer explanation has to be named:** each system that lets programs end without cleaning up meets this need. Unix solved it with the end of a process. *That we meet at the same place shows that the place is real. It does not show descent.* Nor were we wholly independent: we knew the field, though not these texts, before today.

**A fair wording, then:** *a convergence of need and of some principles, reached by another way; no continuation of the design.*

## Correction, in their favour

We had written that their design *could not* have cleaned up after a dead task, because the program's own code did the freeing. **That was too strong.** The data hung on exec's record of the task *so that others could reach it*, and the paper says for what: to stop a process and free what it had. The last step was not written. *That it could not have been is not shown.*

## Recognition

Aaron Digulla, and those who worked with him on resource tracking in 1996 and 1997, named a need of AROS that was still open when we came upon it from the side of the C library. The authors of ARP had written down one of its rules before that. **The need was seen first by them. What is missing in the code of that time says nothing against it.**
