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

## 5. Results

Written after the runs. [Evidence](evidence/part-2/form-and-responsibility.txt). Hosted x86_64, one CPU. T07 and memory three runs (*own2* memory: one), the rest of the tests one.

| | Outcome |
| --- | --- |
| **P1** | **held.** *own* passes T07 *each* in all six kinds, 3 of 3, and the library's log goes on after its first client's end. **No note, no search, no refusal of our own.** `slice-4` as it is fails all six |
| **P2** | **held in part.** *own2* passes while the first client lives. Afterwards it writes silently into B's file with a plain number (*bn, cn*). With a stream (*bs, cs*) it does not; *that was not predicted.* The log ends in all four |
| **P3** | **held.** 88 judged lines pass on both, none fails |
| **P4** | **held, against the hypothesis.** T30 *e*: 27,100 bytes left for each program that forgets a block of 20,000; 2,600 on `slice-4` |
| **P5** | **wrong for clients without a C library** (below) |
| **P6** | **held:** they meet at 8 clients, or at the first |

### Memory: what the library adds, KB

| | Client is a C program: 1 / 2 / 4 / 8 | each further | Client without a C library: 1 / 2 / 4 / 8 | each further |
| --- | --- | --- | --- | --- |
| one base, `slice-4` | 73 / 73 / 74 / 74 | **0.2** | 73 / 73 / 73 / 73 | **0** |
| a base for each, `slice-4` | 31 / 37 / 50 / 74 | 6 | 142 / 258 / 491 / 957 | **117** |
| the same, `evolution` | 52 / 78 / 132 / 238 | 27 | 142 / 259 / 492 / 958 | 117 |
| the same, *own* | 91 / 118 / 172 / 279 | 27 | 91 / 118 / 172 / 278 | 27 |
| one base, unchanged AROS | 37 / 37 / 37 / 37 | 0 | 146 / 146 / 146 / 146 | 0 |
| a base for each, unchanged AROS | 31 / 37 / 49 / 73 | 6 | 140 / 256 / 487 / 950 | 116 |

*Unchanged AROS with one base refuses the number of every client but the first:* 7 of the 8 C clients failed. It is no working alternative there.

**The seven as they are,** each further client without a C library: `jfif` 90, `z1`, `bz2`, `lzma`, `zstd` 117, `png` 125, `tiff` 138 KB; unchanged AROS the same within 2 KB. **Upper bound of what one base could save, not a promise:** they were not converted, and how many real clients have no C library was not counted.

*Why 117:* by reading, the client's name then gets a heap of its own, whose first piece is 64 KB. In *own* the heap is the library's.

## 6. What it means for the five responsibilities

| | Says it | State |
| --- | --- | --- |
| **organisation of data** | the option of the library | *only this should be left of `pertaskbase`* |
| **context of work** | the caller's name | there |
| **access** | who was named when the C library was opened, plus the caller | **shown: does not need the form** |
| **duration** | who holds it: with the root base's opening, the library while it is loaded | **shown:** *own* and *own2* have the same form and differ here |
| **ownership** | *nobody.* It falls to whoever was named at the opening, **all of it to one side** | **open** |

**The hypothesis is confirmed for access and duration, and not yet for ownership.** The declaration moves everything to the library: its log, rightly, and what it makes for clients, wrongly. *On `slice-4` everything goes to the client: the reverse.* **What is missing is one distinction: made for myself, or made for whom I serve.** No form can say it, for one library may do both.

### Is the fact there? Partly, by reading

- **Memory: yes.** `malloc()` of the slices already notes with each block of a library *in whose name it was asked for*. It is used when the library goes, not when the client does.
- **An act of the library's own: yes.** A library that takes its own name around an act has said "for myself". `BeginTaskRun()` exists.
- **That the rest is for the client: no.** Only the author knows. `z1` would say it; `freetype2` and Mesa must not.
- **Files: no.** A number of a library does not say for whom it was made.

### And the silent writing, if a file is made for a client?

If such a file ended with the client and its number were free again, **the hole of *bn* would be back.** The library still holds that number and has not closed it. So its place has to stay taken until the library itself closes it, and answer with an error until then. *This is the owner's distinction between a number closed by its holder and one whose right was ended by somebody else.* **A hypothesis, nothing built.**

## 7. Simplicity, and M

- **Fewer parts:** three exceptions and the note in `posixc` have no reason left in these tests. One existing declaration, made in one more place, does more than they did.
- **Not free:** each C client costs 27 KB, as on `evolution`. The copy opens a C library of its own again. One base does not.
- **M's list of bases was not rebuilt.** But *a library has its own files whatever its form* is what M held too. This is material for the [convergence](contract-decisions.md#2026-12-29-m-and-the-slices-may-converge-a-hypothesis-kept-open) the owner wants to keep open; it is not assessed here.

## 8. Limits and open points

- Our test library, not a real one. `z1` was not built this way. A declaration that is right for the test library would be **wrong for `z1` as it stands**: what clients forget would stay.
- Libraries linked before say nothing: they behave as `slice-4` does, **with the silent writing.** Not solved.
- Not run: a client that puts a file on the number of its *own* library, SMP, other targets, failure while a copy is opened, `exit()` in this form beyond T27.
- **A stop without an explanation (F134).** On unchanged AROS the measurement with `tiff.library` did not end in 3 of 12 guests, and in one of the campaign. We first took it for the time limit, then for the known [stall of the overlay](../AI_context/issues/ISSUE-0004.md). *Both are refuted:* other runs end in 70 s, and with the file in the writable layer 2 of 12 stopped too. Two of the five stops kept show a trap in the emul-handler. A message about a handler port that holds the text `.strtab` points to memory used after it was freed, but it also comes in runs that end. `slice-4`: 0 of 6, and no such message. *The log of the campaign's stop was deleted when the run was repeated; only one line is kept.* The numbers above come from runs that ended, and those agree within 0.1 KB.

## 9. What would come next

**On paper:** where the distinction *for myself, for whom I serve* belongs, tried on `z1`, `tiff`, `freetype2`, Mesa and a library that does both; and what the end of a client does to each. *Only then a trial.* The guarantee to test first is the one that failed here: forgotten things come back **and** no silent writing, in both forms.
