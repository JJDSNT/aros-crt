# Evidence that a later discussion could rest on

2026-12-28, asked for by the owner. **No draft and no message. Nothing has been sent, and nothing will be without the owner's authorization.** In [#2100](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8165765667) Kalamatee asks for two things before a responsibility is moved: *to demonstrate an understanding of the existing boundaries*, and *to explain precisely how the change addresses the observed failure*. This page collects what we could answer with, **and what we could not.** It is kept up to date.

| Statement | Evidence | How strong | What is missing |
| --- | --- | --- | --- |
| **1. The fault is no speciality of the C library** | F102: `bsdsocket.library`, unchanged AROS, no C library: a base of a dead program is handed on; two tidy programs lose `errno` ([run](identity-in-aros.md#1-f102-run)) | **shown,** x86_64, one CPU | a report of a user; a second component *run* (`dnssd` only read) |
| **2. The missing fact is "which run", and dos knows it** | [failure and fact](facts-and-levels.md#2-failure-and-fact); the suite with names alone ([section 4](one-mechanism.md#4-which-failures-go-with-names-alone)) | **shown** for the cases listed | FreeType and gl.library as in the report; threads |
| **3. The boundary was at this place before** | `RunCommand()` saved and restored the task's state in 2012; in 2023 that moved to `NewStackSwap()`, **where it has been switched off from the first day.** So nobody puts the words of the task back today; seen as a lost `errno` ([T23](one-mechanism.md#4-which-failures-go-with-names-alone)) | **read** in the history; the consequence **run** | the reason for the move is not written down |
| **4. It can be done by a small change of what exists** | [one mechanism](one-mechanism.md): some 260 lines added, no change to public structures. *And four places that guess had to be changed, two of which we found only by running it* | **run,** x86_64, one CPU | several CPUs; other targets; old binaries with their own copy of the genmodule code keep guessing |
| **5. The present hooks can hang** | F103, two ways, unchanged AROS | **shown.** *The second way was provoked by a wait that the documentation forbids* | a case in practice |
| **6. The field `iet_RT` was made for the same question** | [what it was](what-iet-rt-was.md), [the code of 1998, run](tracking-of-1998-run.md) | **read** and run on the build machine | *no argument for a design: it shows a need, not a solution* |

**What this would change in responsibilities:** dos says when a program begins and ends, as it does for `security` already. `lddemon` says that a set-up belongs to the library. `task.resource` keeps the number and tells. Exec: nothing with one CPU; on several, one call.

**What speaks against us, and has to be said along with it:**

- **Names alone are not enough and can harm:** a library that closes its C library and opens it again loses memory that it keeps today, and a block that a library gave away goes with it ([run](one-mechanism.md#what-the-suite-does-not-see)).
- Libraries that shared the files or `errno` of their first client by accident do not any more (F76). [How many](external-software-survey.md) depend on it is not known.
- *Per opener*, the other line in the discussion, stops the same faults without any of these facts, and pays with sharing ([comparison](facts-and-levels.md#3-does-a-step-remove-the-complexity-or-move-it)).
- Our parts 1 and 2 add 3172 lines. **Names alone take a small part of that. What the rest is for has to be justified apart** (memory that outlives its library, H1), and is not ready.
