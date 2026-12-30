# One C library for a module, whatever its form

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-one-c-library-for-a-module-is-tried-silence-and-lifetime-stay-open). *Experiment; no contract is changed, H1 stays as it is.* **Sections 1 and 2 were written and pushed before any run.**

## 1. What is tried

M gave a module one base of our C libraries, however many copies of its own base it has. [The study](for-whom-a-resource-is-made.md#3-what-exists-already) found that the slices could have the same without M's list of modules:

- the root base opens the C library while the library is loaded. *`lddemon` declares then that this is the library's own;*
- **a copy opens nothing and closes nothing.** It is made by copying the root base, and has the root's C library by that.

*Only the generated start code of our test library is edited: two calls are taken out ([script](../tests/part-2/clients.sh), `OWN=3`), and the option `norootrellibs` with them. The system is `slice-4`, unchanged.* We call the form **shared**. The earlier trial, [*own*](form-and-responsibility.md#4-the-trial), opened the C library once more for each copy.

**Hypothesis used, not decided:** what a library makes without a word is its own.

## 2. Predictions

| | | |
| --- | --- | --- |
| **Q1** | **isolation:** T07 *each* | passes in all six kinds; the log goes on after its first client |
| **Q2** | a client puts a file on the number of its *own* library's log (*self*, new) | refused, and the log is right. *`slice-4`: not refused, the library writes into the client's file* |
| **Q3** | **keeping:** the library's own block, made in A's call; A ends; 3 MB are taken and written over; B asks (*kept*, new) | intact. *`slice-4`: lost* |
| **Q4** | all other tests with a base for each client | no verdict worse than on `slice-4` |
| **Q5** | **cost of each further client** | below 1 KB, with a C library of his own and without. *`slice-4`: 6 and 117 KB; own: 27* |
| **Q6** | cost of the first | near one base, 73 KB |
| **Q7** | 50 clients one after the other | nothing grows |
| **Q8** | **what is not reached:** T30 *e* | 27 KB for each program that forgets 20,000 bytes |

**Refuted if** a call through a copy does not find its C library; if a verdict is worse; if something in `stdc`, which is made for each opening, turns out to be needed for each copy; or if an exception has to be added.

## 3. Results

[Evidence](evidence/part-2/one-crt-for-a-module.txt). Hosted x86_64, one CPU. Three runs for T07, memory and the new cases, one for the rest.

| | Outcome |
| --- | --- |
| **Q1** isolation | **held:** all six kinds of T07 *each*, 3 of 3; the log goes on after its first client's end |
| **Q2** *self* | **held:** refused, log and client's file are right. `slice-4`: the library's line lands in the client's file, 3 of 3. *`evolution` did not stop this either* |
| **Q3** keeping | **held:** intact, 3 of 3. **`slice-4`: lost, 3 of 3, without a word.** *Only the third form of this test could show it* (below) |
| **Q4** other tests | **held:** 88 lines pass, none fails, as on `slice-4` |
| **Q5** each further client | **held: 0.7 KB,** with a C library of his own and without |
| **Q6** first client | 65 KB; one base 73 |
| **Q7** 50 clients | nothing grows |
| **Q8** not reached | **as said:** 27,100 bytes stay for each program that forgets 20,000, as long as the library is loaded |

**Q3, two tests that showed nothing.** The first took 3 MB and wrote over it: the block looked intact on `slice-4` too. It was memory given back that nobody had written over, *the weakness that T27 m has had [on record](../AI_context/findings.md)*. The second took all memory, and so forced the library out: nothing was left to ask for. The third takes all free memory *without* unloading anything ([`churn`](../tests/part-2/churn.c)). **T27 *m* can not tell the two apart, and should not be read as "kept".**

### What a client costs, KB

| | First | Each further, C program | Each further, without a C library |
| --- | --- | --- | --- |
| one base | 73 | 0.2 | 0 |
| a base for each, `slice-4` | 31 / 142 | 6 | **117** |
| the same, *own* | 91 | 27 | 27 |
| **the same, shared** | **65** | **0.7** | **0.7** |

*Dearer in one respect:* with no client left, the library goes on holding its C library while it is loaded, 65 KB instead of 25. That is what `norootrellibs` was made to avoid.

## 4. The four questions of the owner

| | |
| --- | --- |
| **Isolation** | reached, in the form with a base for each client as with one base, by the same means |
| **Keeping of resources** | the library's own file and memory are kept. *What a client forgot does not come back before the library goes* |
| **Cost of each further client** | nearly nothing |
| **Simplicity** | **two calls taken out, nothing put in.** No note, search, refusal, list or bracket. It is less code than AROS has today, in the generated part of this form |

**A base for each client is now what its name says:** a copy of the library's data, and no statement about files or memory. *Access and keeping no longer depend on the form, by run.*

**Two gaps close on the way, for this form (derived):** the library has a memory of its own at which openers can be noted, which [H1 on paper](h1-on-paper.md#3-two-facts) had missed; and *which module calls* is known without a base of 21 KB for it.

## 5. What it says about M

- **The principle was M's and it holds:** *a module is one owner, however many copies of its base there are.* It did more here than our own three exceptions.
- **The mechanism was not needed.** M had a list of modules with an allocation for each, hooks around each opening, and a function to forget. The slices find state by name and memory by name, so the copy itself carries what is needed.
- *One case of convergence, and no judgement of the whole.* It worked by **taking the duty and leaving the means**. Whether that is so for other parts of M is not known.

## 6. What contradicts us, and limits

- **Silence as *mine* would harm the seven real libraries.** What `z1`'s clients forget comes back today and would not then. *For them this form is no improvement as long as the word is missing.* The trial shows where the word is needed. It does not make it unnecessary.
- **But the seven are not right as they are either:** what one of them kept for itself would be lost as in Q3. None was found that does, apart from the codecs of `tiff` (F132).
- *For whom* and *how long* stay two questions. Nothing here decides the second. A block still lives as with one base: while the library is loaded, and then as long as the one lives who had asked. **H1 is neither met nor weakened by this.**
- **Exit functions, locale and what else `stdc` keeps for each opening** are now common to all copies. As with one base; but for this form it is a change that somebody could see. *Not examined.* `usergroup` has data of its own for each client and none in the C library, by reading.
- Not run: a real library; `stdcio` (`jfif`); a library with this form that opens another one (`png` opens `z1`); its own threads; a failure while a copy is made; SMP; other targets.
- Libraries linked before keep the old start code, with the silent writing and the loss of Q3.

## 7. What is left

*Followed by [`z1`, `png` and what an opening holds](shared-opening-client-state.md#5-results): for those two the form loses results, `umask()`, files handed on and what is forgotten. "No statement about files or memory" in section 4 is too much: the copy also says who opened it.*

Of the five demands four are met by what exists, in our test library. **The fifth is the word "for whom I serve".** It can now be examined alone. *Before that, two things would tell whether this ground carries:* the same trial with a real library of this form and one that opens another, `z1` and `png`, as builds of our own that go nowhere; and what `stdc` keeps for each opening.
