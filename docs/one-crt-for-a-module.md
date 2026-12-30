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
