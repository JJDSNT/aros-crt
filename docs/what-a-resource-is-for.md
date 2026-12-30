# What a resource is for: the fifth step, on paper

2026-12-30, [asked by the owner](contract-decisions.md#2026-12-30-the-fourth-step-is-taken-as-a-base-its-memory-on-condition-the-fifth-is-studied-on-paper). **Reading and reasoning. Nothing was built or run, no contract is changed, no interface is decided.** Marks: **run** (earlier), **read** in the code of the joined build, **derived**, *open*. X and Y are libraries, A and B programs.

> **Corrected on the same day, after questions of the owner:** [three clarifications](h1-h8-proposed.md). *C3* gives more than K6 needs: a memory for each asker is more exact. The act of section 6 mixes context and purpose. The period of section 5 is withdrawn. *Then [M once more, and F135](who-asked-and-m.md):* C3 is M.2's rule, and section 4 is withdrawn. **Sections 5, 6 and the last of 6, on files, are replaced by [where is a declaration needed at all?](purpose-of-a-resource.md)** *The text below is left as it was judged.*

## In short

1. **K6 is a question of custody, and the purpose alone does not answer it.** What we lost is a fact: *in whose name Y was working when it made the block*. It fits into the relation of step 2 as a second way in, without a note on each block (section 2).
2. **Every way back for K6 touches one sentence of H1 and one of H8,** "who never opened it does not count". So it needs the owner. *We found no way around that* (section 3).
3. **A number (F135) needs X to say that it is X who asks.** A function for that exists in our build, and the finder of numbers already follows it. Nothing is guessed, and a forgotten word is an error (section 4).
4. **The missing message is not only a message.** "Nobody is left who opened it" can become untrue again while the library is loaded. What is missing is *a name for the time between the first holder and the last* (section 5).
5. **The purpose can be said with one act and one promise.** The act: *I work for myself now.* The promise, once for a library: *what I make otherwise is for whom I serve.* Neither depends on the form. The promise is new (section 6).

## 1. Four questions, kept apart

| | Question | Who knows | Decides |
| --- | --- | --- | --- |
| **ownership** | whose memory or table is it in? | the C library: the module that made it | where it is given back |
| **purpose** | for the library itself, or for whom it serves? | **only the author** | whether it may go while the library is loaded |
| **custody** | who may still have it? | who opened (step 2). *Who asked: known at the making, noted no more* | until when it must stay |
| **right of access** | who may use it now? | a stream says whose it is; a number does not | whether a call is answered or refused |

**Purpose never shortens custody.** A block made "for A" stays while B may have it, by H1.

## 2. K6: custody

**Two different things are called K6:**

| | What happens | Seen |
| --- | --- | --- |
| **a chain** | A opens X. X opened Y at its own loading, so *X* is the opener of Y. X gives A a block of Y. X and Y are unloaded, A lives | *derived:* `lddemon` strikes X out as an opener when X is unloaded (**read**) |
| **a borrowed opening** | A uses the base of Y that somebody else opened | **run,** `openers asker` |

*In the chain the form decides again:* if X has a base for each client and opens Y in A's call, A is an opener, and the block stays. With one base he is not.

### Ways

| | Way | Chain | Borrowed | Silent libraries | Against it |
| --- | --- | --- | --- | --- | --- |
| **C1** | X counts as an opener of Y *as long as X itself is held*, not only while it is loaded | yes | **no** | yes | two libraries that have opened each other would hold each other for ever. Needs a search from the living, or a handing on, which is the rule of heirs that step 4 took out |
| **C2** | only a block that is *said* to be for A puts A among the holders | yes | yes | **no** | the loss stays for every library that says nothing, and that is all of them today |
| **C3** | **who had the library make something is among its holders,** unless the library was working for itself | yes | yes | yes | keeps for somebody who asked and was given nothing |
| **C4** | the asker's name on each block, as before step 4 | yes | a C program only | yes | 16 bytes for a block, a walk at each end, a second rule beside H1 |

**C3 is the natural one.** The relation of step 2 stays the only one, with the same end and the same notice; it gets a second way in. *Opened* and *was served* are two grounds for the same possibility: he may have a block. It would also cover the process without a C memory, which the setting before did not, and by the same reasoning F125 (*both derived*).

**What C3 is not.** Not ownership: the block stays Y's. Not proof: that somebody asked is a sign that he *may* have it. We hold [a sign is not the right](h1-on-paper.md) against ourselves here. *It errs on the side of keeping, and the act of section 6 makes it exact where the author speaks.*

**What it costs:**

- one look-up for each allocation *in a library*; none for a program. Not measured.
- **It keeps more than the setting before.** There a stranger kept his own blocks. Here he keeps the whole memory of Y, as every opener does. A task that never ends, and asks once, keeps all that others forgot in Y.
- **Room for the entry can be missing.** Today the library is then in doubt and stays. That is short of H8, as with an opening. *Whether step 6 covers an entry that comes with a block and not with an opening was not examined.*

## 3. Where the contracts stand

| Sentence, in force | Meets K6 how |
| --- | --- |
| H1: "Who never opened it does not count" | A never opened Y |
| H8: "No block stays because of an owner who did not open that library, not even for a time" | the same, more strictly |
| [criterion 4 for closing A5](a5-confrontation.md#7-criteria-for-closing-proposed), *proposed:* in doubt nothing is lost | speaks for A |
| [principle 12](behavioural-compatibility.md) | by our [earlier reading](convergence.md#a-question-it-brought-to-light) unchanged AROS keeps the block of the chain for A |

**C1, C2 and C3 all disagree with the first two by the letter.** To call A "given" instead of "opener" does not remove that. The question was seen [before](convergence.md#a-question-it-brought-to-light), and the case was then [accepted as lost](closing-step-4.md); the owner has now opened it again.

*What a wording might have to say, for the owner, not proposed as a text:* that a holder is who opened the library **or for whom it made something**, and that H8 asks for exactness about both. **Until that is decided K6 stays open, and so does the condition on the memory of step 4.**

## 4. F135: a number

A number says nothing about who gave it. In a call A → X → Y the system knows A (the name) and Y (whose C library). **X is not known, and only X can say it.**

**The way that exists (read):** X calls `BeginTaskRun()` with its own number before it calls Y, and again with the former one after it.

| | With X's name around the call |
| --- | --- |
| **finding** | `__posixc_stateoffd()` asks for the caller's name: it finds X's table, and the number in it. *No change in the finder* |
| **isolation** | Y reaches X's files and its own. Not A's, not those of any other library |
| **an old number** | can lead only to another file of X, never of A or B. *Better than today, where it can meet a file of A* |
| **the word forgotten** | `EBADF`. While X has the number open no other table is given it by the system-wide register (*read; not so where `fd.library` is missing*) |
| **what Y makes meanwhile** | is asked for by X. **Right:** X is Y's client here |
| **the end of A** | is not told too early: his place in the ring is not touched (**read**) |

**Its price, and it is X's:**

- *Every* later call that uses the number needs it, not only the first. With `gzdopen()` that means each `gzread()`.
- 0, 1 and 2 are X's meanwhile, so Y does not write to A's output.
- `errno` must be read before the name is put back (*our earlier reading, to be checked again*).
- If Y calls a function of A meanwhile, that one runs under X's name. By the base it still finds A's files; `exit()` from there was not examined.

| Other way | Why not |
| --- | --- |
| search every module for the number | anybody could use any library's file, and an old number leads in silence to another holder's. *Decided against* |
| whoever opened Y is meant | with one base Y has many openers |
| hand on a `FILE` | **right since step 4, and to be preferred** where the interface takes one |
| a descriptor handed over, as `ReleaseSocket()` and `ObtainSocket()` do for sockets on the Amiga | exact, and native in style. But it moves the thing, and is a new interface. *Noted, not proposed* |

**So F135 for numbers can be answered, not healed:** code that says nothing stays refused, with an error. No library of the AROS tree was found that needs it. The same act would serve a library's worker that uses a client's number (F129): there the name said is the client's.

## 5. The missing message

**What step 2 gives:** the question "is it loaded, *or* does an opener live?", and one message when both have become false.

**Why that is not enough for the second part.** What was made for clients may go when no opener is left, *although the library is loaded*. Three things stand in the way:

| | |
| --- | --- |
| **1. the two facts are merged** | while it is loaded the answer is always yes, whoever lives. `lddemon` does know the number of openers; it does not say it |
| **2. it is told only once, after unloading** | the core looks for the end only of what is not loaded (**read**) |
| **3. the answer would not be final** | "held no more" never becomes untrue again, and all that hears it relies on that. "No opener is left" does: B can open the library a moment later |

**The third is the real one.** With a mere message: the last opener A ends, the message is on its way, B opens the library and is given a block, and then the memory "for clients" is given back, *B's block with it*. A second check only makes the gap smaller.

**What would close it: a name for the period.** From the first holder to the last is one *period* of the library. `lddemon` gives it a number that is never used again, as it does for a loading.

- What is made for clients goes into the memory of the present period.
- When the last holder ends, *that* period is over for good. B begins the next one, with another number.
- **So the message and the question of step 2 can be used as they are,** with another number in them. `life_core` too: a period is held, and never loaded (*derived*).
- With C3, whoever has something made is a holder, so there is no block without a period.

**New is:** one number for each loaded library that has a holder, and a way to ask for the present one. *That is a change to step 2.* It adds and takes nothing away, but the plan said that only step 6 would touch its inside.

**What it does not give.** A library that always has some holder is always in the same period, and what is forgotten in it stays. This follows [from H1](what-is-forgotten-and-h1.md#5-what-it-means-for-memory), not from the mechanism.

## 6. Saying what it is for

**That it has to be said is shown:** a library that calls `malloc()` twice in one call, once for itself and once for A, [looks the same twice](for-whom-a-resource-is-made.md#4-the-information-is-not-enough).

### The act: "I work for myself now"

The same as in section 4: the library's own name around what it does. **One act answers for every kind of resource,** and all of it follows from questions that are asked already:

| Done in its own name | Follows |
| --- | --- |
| a block | nobody was served, so nobody is added to the holders |
| a file | its own, with its own `umask()` |
| a number handed on | found in its own table |
| a library opened by hand | *it* is the opener, not the client who happened to call (`gallium`) |

`lddemon` says exactly this when it loads a library. *So the act is no new idea; only that a library may do it later is.*

### The promise: "what I make otherwise is for whom I serve"

| What the library says | What it makes in A's call without the act | When it may go |
| --- | --- | --- |
| **nothing** (all today) | *not known.* Kept for all who may have it, **and for the library** | after unloading, with the last holder |
| **the promise** | for A | **with the last holder, also while the library is loaded** |

**Silence stays safe.** No library loses anything by saying nothing. *The word permits a return and is never needed to prevent a loss.*

**It is not about the form.** `z1`, `png`, `bz2`, `lzma` could promise it with one base or with many. A library that has a cache can promise it too, and uses the act for the cache.

**Wrong use is dangerous.** Who promises, and forgets the act for a cache, finds it gone when no holder is left. In memory that is silent. *This risk is the author's alone and can not be taken from him; the documentation has to say it plainly.*

### Where the promise could be said

| | Way | For | Against |
| --- | --- | --- | --- |
| **a** | a line in the library's `.conf` | beside the other statements of the author, readable | it would stand beside `pertaskbase` and be taken for one more form; `genmodule` has to know it |
| **b** | **a variable in the library's source,** as `__nocommandline` for a program | a custom of AROS; the program that builds is not touched; an old library simply has none | seen only by who reads the source |
| **c** | a call when the library is set up | explicit | a new function |
| **d** | another `malloc()` for each purpose | exact for each block | ported code would have to be changed throughout, and files would need the same again |

**I lean to *b*.** *How the C library gets to see such a variable was not worked out.*

### Is it natural, or one more compensation?

**For:** one act for four kinds of things; one bit for a library; no exception by form, by library or by case; silence is safe.
**Against:** the act is needed around *each* use of an own number; it is invisible to who reads the call; and `BeginTaskRun()` with a raw number is a tool for the system, not for an author. *A public form would need two small functions, "for myself" and "back". That is an interface, and the owner's decision.*

**It becomes a compensation if** a kind of resource needs an act of its own; if a library has to say something only because it has one base or many; or if silence loses something.

### Files stay partly open

A file that A forgot in X holds a lock that others feel. Whether it ends with A or with the last holder [is not said by any contract](what-is-forgotten-and-h1.md#5-what-it-means-for-memory). The promise says *for whom* it is, not *until when*. **To be decided before that part is built.**

## 7. If it is built: parts, and what would refute them

| | Part | Needs | Refuted if |
| --- | --- | --- | --- |
| **5a** | **the act:** own name around own work and own numbers | what exists; test libraries only | Y does not find the number; anything of A's is reached; A's end is told too early; something right today fails |
| **5b** | **custody by being served** (C3) | the decision on H1 and H8 | a second rule or a note on each block is needed; a program's `malloc()` gets slower; `openers asker` still loses |
| **5c** | **the promise and the period** | 5b; the decision on the word | a block of B's goes with A's period; a silent library loses anything; the message of step 2 has to be changed |

*5a needs no decision on a contract and no new interface. 5c rests on 5b.* Each with predictions of its own before any code. Several CPUs and m68k stay open in all three.

## 8. For the owner

1. **K6:** may a holder also be *for whom the library made something?* Without a yes, K6 can not be brought back for silent libraries, and the loss would have to be accepted by name.
2. **The promise:** is "said once by the author, silence stays safe" the right direction?
3. **The period:** may step 2 be given this addition?
4. **Files that a client forgot:** with him, or with the last holder?
