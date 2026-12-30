# A5, step 4: the plain process, on paper

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-step-4-on-paper-identity-rights-and-resources-are-dimensions-of-their-own) as a conceptual step. **Reading and reasoning. Nothing was built or run, no contract is changed, no interface is proposed.** Marks: **run** (earlier), **read** in the code of the slices, **derived**, *open*.

*A plain process:* made with `CreateNewProc()` or `AddTask()`, not with `pthread_create()` and not run by a Shell. Nobody says for whom it works.

> **Answered by the owner on the same day** as an [experimental direction](contract-decisions.md#2026-12-29-a-process-that-nobody-spoke-for-and-the-right-to-what-it-was-handed); F128 stays open. **Corrected by the [next page](rights-to-files-on-paper.md#3-a-right-that-was-said-and-is-ignored):** that the base of the call leads to the program's state holds today only for a process without a state of its own.

## In short

1. **The question was put too narrowly.** "For whom does it work?" asks for one answer to three things: under which name it runs, what it may use, and when that ends.
2. **AROS already answers them apart, for the kinds of thing that `dos` keeps.** `CreateNewProc()` says for each kind whether it is copied, lent, handed over or left out.
3. **There seems to be one rule for silence, and not only cases:** *who says nothing has a name of its own, and only what it was given.* All known cases fit it (section 3).
4. **F125 is not a question of the plain process. It is H1.** F128 is the price of the rule, and the owner's to accept or not.
5. **One case is left that no rule for silence can settle:** a bare number that is handed to somebody who runs under another name. F128 and F129 are both of that kind.

## 1. What `CreateNewProc()` says today (read)

| Kind | If nothing is said | Can be said | In our words |
| --- | --- | --- | --- |
| current directory, home directory | a lock of its own | `NP_CurrentDir`, `NP_HomeDir` | copy |
| local variables | copied | `NP_CopyVars` | copy |
| input, output, error | `NIL:` | a handle, *and whether the process closes it* (`NP_CloseInput` ...) | handed over, or lent |
| code | - | `NP_Seglist` with `NP_FreeSeglist`; or `NP_Entry` | handed over, or somebody else's |
| console's handler | the maker's | `NP_ConsoleTask` | shared |
| memory | nothing | - | one memory for all, no owner |

**So "who made it" never means "it has what the maker has".** Each kind has its own answer and its own default. *This corrects [our page on other systems](other-systems.md#plan-9), which said that in AROS nobody says at the birth of a child what it shares. `dos` does, for its own kinds. The C library's numbers are not among them.*

## 2. Who could say for whom it works?

| Who | What it knows | Enough? |
| --- | --- | --- |
| its maker | everything | it says nothing, and old code never will |
| `dos`, `exec` | who made it, and in whose name that one worked at that moment | no: a library that makes its own worker in a client's call would name the client |
| `NP_Entry` or `NP_Seglist` | whether the code is the maker's or was handed over | a sign and no right: `dos` itself uses both together for the Shell |
| **the base through which it calls** | whose state is meant | **yes, for state.** Whoever uses the program's base should get the program's state, without a guess. *Today not if he has a state of his own ([correction](rights-to-files-on-paper.md#3-a-right-that-was-said-and-is-ignored))* |

The last row works today: a plain process and a plain task that call functions of their program get its memory, files and `errno` right ([**run**, `bare` *p, t*](slice-4-libraries.md#8-tasks-without-a-program-blocked-threads)).

## 3. The rule for silence

> **A process that nobody spoke for has a name of its own. It uses the state to which the base of its call leads, and what was given to it. Its end ends what is its own, and nothing else.**

| Case | Unchanged AROS | Under the rule | |
| --- | --- | --- | --- |
| calls through the program's base | right | right | **run** |
| opens `posixc` itself | borrows its maker's table by a guess; nothing keeps that table, and it can crash (F52) | own table, own 0, 1, 2 from its own handles | **run**: no crash seen |
| then uses a number of its maker's (**F128**) | works | **an error** | **run**, 5 cases. *`write()` gave -1 each time ([lines](evidence/part-2/after-exit-bases.txt)); which `errno`, the test does not show* |
| goes on after its program, whose Shell runs the next one (F08) | gets the next program's table | its own name does not change | *read* |
| a whole program started without a CLI | borrows its starter's files | its own | *derived* |
| a library makes a worker by `CreateNewProc()` and uses its own base | - | the library's state | *derived;* a base for each client: [T07](closing-the-evolution.md#7-pending-of-t07) |
| has a library make a block, gives it to the program, ends (**F125**) | whole, if the program had loaded the library | see below | |

**F125.** The process asked, so by our default its end takes the block. But the program *had opened the library itself*, so by H1 it may hold the block. **The contract covers this case, and our default does not.** Nobody has to know for whom the process worked.

*Seen while reading, not run:* the default asks whether who asked still lives by looking for his **C memory**. A process that never opened a C library has none. So the block should be lost when the library goes, *even while that process lives*. This is a fault of the test build, and the other half of what [H1 on paper](h1-on-paper.md#4-what-the-setting-who-opened-does-today) says about openers.

## 4. What the rule does not settle

A number is passed to somebody who runs under another name:

| Who gets it | Finding |
| --- | --- |
| a plain process with a C library of its own | F128 |
| a library's worker | F129 |
| a library with one base, called by a plain process with a number of its program | *derived, not run:* the library looks in the table of the caller's name, and that is not the program |

**One cause:** the table is found by *identity*. So the right to use a file hangs on who runs, and not on what was handed over. The owner has [called such a use legitimate](contract-decisions.md#2026-12-29-realloc-confirmed-a-librarys-worker-a-descriptor-that-is-no-longer-valid) for a library's worker, without its becoming the client.

**It is tempting to ask for the number alone,** since numbers above 2 are given out once in the whole system. *We do not propose it:*

- a number that has ended can be given out again, and then leads silently to a foreign file, against the principle;
- a program that closes all numbers from 3 upwards, as some do before starting another, would close those of others;
- a child of `vfork()` has the same numbers as its parent.

So to *use*, to *close* and to *replace* a number are different rights. **A copy made in the giver's call works today** ([**run**](a5-first-steps.md#5-step-2-what-came-out), T31 *c2, e2*): it makes the handing over visible, with what is there.

For **memory** none of this arises. A pointer needs no table and no name; there the only question is how long the block stays (H1).

## 5. What this changes for H1

[H1 on paper](h1-on-paper.md#5-can-h1-h6-and-h8-be-had-together) said that a process nobody named has no record. **That was wrong for processes.** `dos` starts them through the same function as a program that a Shell runs, takes their name at the start and has a record in its frame (*read*).

| Owner | Record |
| --- | --- |
| program, plain process, thread | **yes,** in the frame of `dos`. *It still ends before the name, if threads go on* |
| plain task of `exec` | none |
| 68k program under the emulation on another CPU | none: it does not go through that function |

So the gap on the owner's side is smaller than we wrote, *and not closed*.

## 6. The references of the owner, for this question

*No comparison of its own was begun; [more on them](parallels-by-question.md#6-added-by-the-owner-identity-rights-and-the-resource).* All three keep apart who runs, what it may use, and the object. For the plain process they say:

- **None of them lets a bare number carry a right into another context.** Plan 9 and Linux share a whole table, *said at the making*. Zircon moves a handle from one process to another by an act of its own.
- **Plan 9 says it for each kind of resource,** and so does `CreateNewProc()`. That is the nearest thing to a structure that AROS has already.
- *Not transferable as such:* there the kernel stands between process and resource. In AROS that holds for files, and not for memory.

## 7. In the light of the purpose

The rule needs no mechanism of its own. It takes a guess *out*, and it is what the slices do already. **That speaks for it.** Against it stands that F128 is a change which somebody can see.

The number that is handed over is another matter. Three findings want the same thing, and each could be given an exception. *That would be the sign that the purpose warns of.* It belongs together with [what is pending of T07](closing-the-evolution.md#7-pending-of-t07): who may use a file, whose it is, and when it ends.

## 8. For the owner

**F128.** Shall a plain process that opens the C library itself have files of its own? Then a number of its maker's gives it an error, where unchanged AROS lends the table and can crash.

- *For it:* the convention of `dos` for files; [no user of the loan was found](processes-without-a-cli.md) in AROS or its contributions, and `thread.library` promises the opposite. Two ways to share stay: the program's base, and `pthread_create()`.
- *Against it:* a behaviour that can be seen goes away, and programs outside those trees were not searched.

*We lean to yes.*

**What would refute this page:** a plain process that has to be given its program's name to work rightly, though it uses neither the program's base nor anything handed to it; or a case that needs a second rule for silence.
