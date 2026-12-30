# The form of a library and the five responsibilities that hang on it

2026-12-29, [asked by the owner](contract-decisions.md#2026-12-29-withdrawal-as-an-experiment-no-guarantee-is-given-up-for-simplicity). *Experiment and analysis; no contract is changed.* **Sections 1 to 4 were written and pushed before any run.**

## 1. A correction first

[The study of the seven](seven-libraries.md#4-the-three-exceptions) called a library "that says two things at once" if it has a base for each client and keeps a file of its own. **That was wrong.** It read ownership out of the form once more, which is what we want to leave behind. Such a library is legitimate, and that none of the seven is one does not close the gap.

## 2. The three exceptions, withdrawn

Branch `evolution` is `slice-4` and *one* commit, and that commit is the note with its three exceptions. **So withdrawing them is `slice-4` itself.** No new code; what it does is [known](a5-first-steps.md#4-step-1-what-came-out): T07 *each* fails in all six kinds, and **the library writes into a foreign file without a word.** *By the owner's word this can not be the end of the matter. The withdrawal is where the next trial begins, not a solution.*

## 3. What the form decides today, by reading

`lddemon` says of everything that a library opens while it is loaded: *this is the library's own* (`BeginTaskRun()` with the module's number). A library with one base opens its C library there. One with a base for each client opens it again for every copy, **and nobody says anything then,** so the opening counts as the client's.

| Responsibility | One base | A base for each client | Must the form decide it? |
| --- | --- | --- | --- |
| **organisation of data** | one copy | one for each client | **yes, this is what the form is** |
| **context of work:** for whom is this call? | the caller's name | the caller's name | no, it does not |
| **access:** whose numbers? | the library's *and* the client's | only the client's | no: *a consequence of who was named at the opening* |
| **ownership** of what is made | the library | the client | no: the same |
| **duration** | until the library goes | until the client goes | no: it follows from ownership |

**Three of five hang on one thing that was not said at one place.**

## 4. The trial

**The test library says at the opening for a copy what `lddemon` says at loading.** Nothing else. The declaration exists, the access rule for libraries with one base exists. *Only the generated start code of our own test library is edited ([script](../tests/part-2/clients.sh)); the system is `slice-4`, unchanged.*

| Form | |
| --- | --- |
| **own** | as above, and the root base opens its C library too, so the library holds it while it is loaded |
| **own2** | the same with `norootrellibs`, as `z1`: held only while a client has the library open |

| | Prediction |
| --- | --- |
| **P1** | *own:* T07 passes in all six kinds, without note, search or refusal of our own |
| **P2** | *own2:* passes while the first client lives; after his end the file is closed with the last copy, and **the silent writing is back.** *Duration is then a matter of who holds, not of the form* |
| **P3** | *own:* T08, T13, T17, T20, T23, T29, T30 *v, u*: no verdict worse than on `slice-4` |
| **P4** | **Against the hypothesis:** T30 *e*, a block that the client forgets: *own* leaves some 28 KB for each program, as one base does, not 2.6 KB. *Ownership has moved to the library altogether.* The trial frees access from the form; it does not say what is made **for a client** |
| **P5** | Memory for each further client: one base nearly nothing; a base for each client some KB; `evolution` and *own* some 20 KB more than that |
| **P6** | One base costs more with one client and less with many. The two meet at 8 clients or fewer. *Least certain* |

**Refuted if** *own* needs any exception to pass, if a verdict is worse, or if a library still writes silently into a foreign file.

**Memory is measured** by [`clients`](../tests/part-2/clients.c): 1, 2, 4, 8 programs that have the library open at the same time, with a C library of their own and without; unchanged AROS, `slice-4`, `evolution`, *own*. The seven real libraries are measured in the form they have. Hosted x86_64, one CPU, three runs.
