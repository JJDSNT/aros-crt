# Who has opened what, kept in one place

2026-12-30, second step of a joined build, [authorized by the owner](contract-decisions.md#2026-12-30-the-ring-is-taken-for-the-experiment-the-second-step-is-opened). Branch `experiment/openings` on `experiment/last-use`. **Not a proposal, no contract changed, nothing upstream.** [Taken by the owner as the base](contract-decisions.md#2026-12-30-the-second-step-is-taken-as-a-base-the-third-is-opened) for the [third step](one-c-library-in-the-joined-build.md).

*Sections 1 to 4 were written and published before any code of this step (commit 92b24dd).*

## 1. The responsibility, without a mechanism

**Know, for each loaded library, whether somebody lives in whose name it was opened.** H1 defines the set: *every owner in whose name the library was opened, from that opening until nobody works in that name any more. Closing does not end it.*

Three things are kept apart:

| | Question | Who answers |
| --- | --- | --- |
| **who is it?** | in whose name does this task work, and when has the last one left it? | `task.resource`, `dos`, `libpthread` ([step 1](last-use-in-aros.md)) |
| **who has opened it?** | which names have opened this library | **`lddemon`: this step** |
| **what follows?** | which memory stays, which goes, and when | who has the resource: here `stdc` |

*Whose a block is* (made by, is for) is none of the three. It is step 5 and stays as it is.

## 2. What is there today

Read in `slice-4` and `experiment/last-use`:

1. `lddemon` knows which code each library came from, and says at each opening "it was opened". **It does not keep it.**
2. **`stdc` keeps a note of its own,** if the test setting asks for it (*opener*). The usual setting is another one: a block stays with whom it was asked for.
3. That note is narrower than H1. An opener counts only if he has C memory himself, *and only as long as he has it.* A program not written in C, and a thread that goes on after its program has closed the C library, are not in it.
4. **The name of a module is the address of its code.** After the unloading another library can get the same address, and so the same name, while somebody still holds memory of the first. `stdc` hides this by forgetting the name at the unloading. *A relation that outlives the module can not do that.*
5. `stdc` obtains a semaphore inside the message. Under `Forbid()` that may wait, and break the `Forbid()` of somebody else.

## 3. Form

**One keeper, one question.** `lddemon` keeps the relation. Outside there is one question, `LDModuleHeld(module)`: *is it loaded, or does somebody live who has opened it?* And one message, that the answer has become *no*. **Nobody outside sees an entry, a list or a count.** So the sixth step can replace the inside.

| | Alternatives | |
| --- | --- | --- |
| **who keeps it** | each consumer (today `stdc`) | each needs the same rule and the same moments; `posixc` would be the second. *This is the duplicate to be removed* |
| | the run (model J: the opener's record lists what he opened) | the place without a new reason to fail. **It is the inside of step 6,** and is not anticipated |
| | **`lddemon`** | sees each opening and each unloading already |
| **how it is found** | one list of all entries | the end of a program looks through the entries of the whole system. *We have just rejected that growth for step 1* |
| | **a table by the opener's name,** and a number at the library | an opening and an end look only at their own opener's few entries. Costs a fixed table |
| **the name of a module** | the address, forgotten at the unloading | wrong for a relation that goes on, see 2.4 |
| | **a number that is never used again** | like that of a run. Even for modules, odd for runs, as now |
| **the message alone, without a question** | it would do, if everybody who hears it could act at once | under a stranger's `Forbid()` he can not. *He has to be able to ask later* |

**The consequence under `Forbid()`** is a condition for ring and search alike. The relation ends with a few pointers, without waiting and without asking for memory. `stdc` *tries* its lock. If somebody has it, **that one asks the question before he goes,** as he does it for his own ends. No task, no timer, no list of things to do.

### Limits, named before

| | |
| --- | --- |
| **H6** | an entry asks for memory at an opening. *Against H6; until step 6* |
| **H8** | if that memory is missing, the library counts as held **for ever** (*in doubt*). A block may stay without a holder; none is lost. **Against H8, and against H3; until step 6** |
| **H5** | the opening itself does not fail for it |
| **not seen by `lddemon`** | an opening that does not go through `OpenLibrary()`; an opening by hand in a client's call is noted for the client ([case 7](relations-on-paper.md#4-the-seven-cases)) |
| **devices** | H1 says *library*. An opener of a device is not noted, as before. *Whether he should be is open* |
| **not in this step** | one C library for each module, memory in two parts (3, 4), what a resource is for (5), room from birth (6) |

## 4. Predictions, and what refutes them

| | Prediction | Refuted by |
| --- | --- | --- |
| **O1** | the answer is that of H1 after every event, in any order | a library that counts as held without a living opener, or the reverse, *with memory enough* |
| **O2** | two cases get right that are wrong with `stdc`'s note: an opener without C memory, and a thread that goes on after `main()` | one of them still loses its block |
| **O3** | two loadings of one library, one still held, are never taken for each other, also at the same address | a block of the first goes or stays because of the second |
| **O4** | an end under a stranger's `Forbid()` does not break it, and what is due is given back | a task switch in between; memory that stays although nobody holds it and something has ended since |
| **O5** | in all other cases the setting *opener* gives the verdicts it gave before. The usual setting changes nothing at all | another verdict in the suite |
| **O6** | neither an opening nor the end of a program gets slower with the number of processes that have opened something | a cost that grows with them |
| **O7** | without memory for an entry nothing is lost; what stays too long is counted | a block lost; a failed opening |
| **O8** | it is less in `stdc`: its note, its message and its rule for openers go | an exception, a second list or a second rule has to come instead |

**What would refute the form itself, also with all tests passing:**

- a consumer needs to know *who* the holders are, and not only whether there is one;
- the consequence needs an order between those who hear the message;
- `lddemon` has to know something about memory or files;
- the answer has to be corrected afterwards by somebody else.

## 5. What was built

[`openings.diff`](../patches/part-2/experiments/openings.diff) on `last-use.diff`. Hosted x86_64, one CPU. **`task.resource` is untouched:** the kernel is bit for bit the one of step 1.

- **[The relation](../patches/part-2/experiments/openings.diff)** is one file of 35 lines, `openers_core.c`: no memory asked for, no lock, no call. *A library is in its list exactly as long as it is held.* So the question is "is it in the list?", and there is no second state that could disagree.
- `lddemon` notes at an opening, strikes out at `TNA_LASTUSE` and at an unloading, and says `TNA_UNHELD`.
- `stdc` has given up its note of openers. For a module's memory it knows the module's number and nothing of who holds it.
- `TNA_OPENED` and the name by address are gone.

The setting is a test switch as before. *Usual* (a block stays with whom it was asked for) or *opener* (it stays while the library is held). **Only *opener* uses the relation.** Taking it for good belongs to step 4.

## 6. Results

[Output](evidence/part-2/who-opened-what.txt). *Before* = step 1 with `stdc`'s own note, setting *opener*. *New* = the same setting with the relation in `lddemon`.

### On the build machine

[The same file against a referee](../tests/part-2/host/openers_test.c) that is only a table "opened by, and lives": 3,000 random lives, 125,634 entries, 2,122 openings without memory; no difference. [Ten faults planted](../tests/part-2/host/openers_faults.py), ten found. *One was not found at first:* a library loaded without a record, at the address of one that is gone. The test had no such case; it has now.

### In AROS

[`openers`](../tests/part-2/openers.c) stands in front of `FreeMem()` and sees when a block goes. It knows no mechanism.

| Case | Before | New |
| --- | --- | --- |
| a program opened, closed, lives; ends | right | right |
| the same in a process without C memory | **block lost** | right |
| `main()` has ended, a thread goes on | right | right |
| two openers, one ends | **lost** | right |
| two loadings, one holder for each, both orders | **lost;** both loadings have the same number | right; same address, other number |
| the opener is a library | right | right |
| `free()` after the unloading | right | right |
| opener removed under `Forbid()`, 60 times, others busy in the C library | lost 60 times | right, given back before `Permit()` |
| the same while another task is stopped at each of 14 allocations of its opening of the C library | lost | right: 12 at once, **2 by the task that had the lock** |
| each of 3 allocations of an opening fails | lost 2 | none lost, **1 kept for ever** |
| each of 20 allocations of a loading fails | lost 12 | none lost, **2 kept for ever** |
| openings refused for want of memory | 9 | 9, *as in Slice 4* |
| growth in 60 rounds | 0 | 0 |

**Suite:** 248 cases on each of three systems (new with the usual setting, new with *opener*, before with *opener*), one run each. **None of the 240 verdicts differs,** neither among them nor from step 1. That is no Green: what fails in Slice 4 fails here too. *And it says little about the relation itself:* the suite does not tell *before* from *new*, though *before* loses blocks. Only `openers` does.

One number was different (T30, 27,900 bytes for each program became 28,000 while the library stays). Repeated three times on four systems: exactly it is 27,947 in step 1, 27,954 before, 27,957 to 27,962 new, that is 100 to 150 bytes in all for ten programs, by the size of the records; *the judge rounds.* After the unloading nothing is missing.

### Time

Median of 9, three rounds by turns. *Others:* processes that live and have opened five libraries each.

| us | Others | Step 1, usual setting | Before | New |
| --- | --- | --- | --- | --- |
| open again and close | 0 | 1.4 | 1.7 | 1.3 |
| | 100 | 1.4 | 1.7 | 1.4 |
| | 1000 | 1.4 | 1.7 | **1.8** |
| an empty program | 0 | 3.9 | 4.0 | 4.1 |
| | 100 | 4.0 | 4.0 | 4.2 |
| | 1000 | 4.0 | 4.1 | **5.7** |
| a program that opens a library | 0 | 5.6 | 6.0 | 5.8 |
| | 100 | 5.7 | 6.0 | 6.0 |
| | 1000 | 5.7 | 6.0 | **8.2** |

*Before does not grow because it does not count these processes, and that is its fault.*

### Memory and size

32 bytes for each program and library it has opened, while it lives; 48 for each loaded library; a table of 1.5 KB, once. `lddemon` + 3.2 KB, `stdc` + 0.7 KB of file.

## 7. The predictions

| | |
| --- | --- |
| **O1** | **holds** |
| **O2** | **half refuted.** The opener without C memory was wrong and is right. The thread that goes on was right already: *I had expected a fault that is not there* |
| **O3** | **holds,** and the danger is real: both loadings had the same address |
| **O4** | **holds.** With a wait planted in the message the test stands still, so it would see one. *Not shown by a test:* that `stdc` has to ask once more after letting go of the lock. Without that the test passes too; it closes a gap of a few instructions, by reading |
| **O5** | **holds:** 240 verdicts as before, in both settings |
| **O6** | **refuted.** A fixed table puts growth off and does not remove it. No difference up to 100 processes, + 1.6 us for a program with 1000 of them |
| **O7** | **holds.** Three failures leave something for ever: against **H8 and H3**, as named |
| **O8** | **refuted as I had put it.** The note, its message and its rule are gone from `stdc`, but its file has grown by some 30 lines, because the other settings stay beside the new one. *Whether it gets simpler is seen in step 4, when they go* |

**What would have refuted the form:** none has occurred. `stdc` does not need to know who the holders are; the order in which hearers are told makes no difference; `lddemon` knows nothing of memory or files; nobody corrects its answer.

## 8. How natural is it?

**What fits.** Three duties, three places. The rule of H1 is said once, in a sentence that the code repeats. A sixth step has to replace one file and the two places in `lddemon` that ask for memory.

**What does not, or not yet:**

1. **A message *and* a question.** The message alone would do, but for the `Forbid()` of others. *This is the price of telling an end where nobody may wait.* It is no exception for one case, and each consumer to come (files, results) will have to pay it.
2. **What `stdc` does at the end of a module still waits** for its lock, under the `Forbid()` of `CloseLibrary()`. This is as before, and against H7. *The way found here, try and ask later, would serve there too. Not done: not this step.*
3. **The table is a makeshift.** What an opener has opened belongs to the opener. Then his end would look at his own entries only, and O6 would hold. *It is where model J puts it.* So the growth measured here speaks for step 6, by another way than H6 and H8 do.
4. **Two lines of numbers,** odd from `task.resource` and even from `lddemon`. They can not collide, but only by agreement.

## 9. Limits

| | |
| --- | --- |
| **H6** | an entry and a library's record ask for memory. *Until step 6* |
| **H8, H3** | without that memory: kept for ever, never lost. Without a library's *record* nobody hears that it is unloaded, so `posixc` keeps its files too. *Until step 6* |
| **programs with an old `libpthread`** | the end of their run is [told too early](last-use-in-aros.md#6-limits). *In step 1 nobody acted on it. With the setting "opener" somebody does now: a block could go while such a program lives, silently.* **To be solved before that setting is used outside of tests;** in the usual setting nothing changes |
| **devices, openings by hand, openings past `OpenLibrary()`** | as in section 3 |
| **several CPUs** | read only: one short lock for the relation, never held while somebody is told. Not compiled |
| **m68k** | the relation alone compiles; not run. 68k programs in the emulation: not run |

*A side result:* a library that can not open another one for want of memory asks the user in a window and waits, if the process has no output. That is how AROS is, also without our changes. It made a test stand still until we saw the window.
