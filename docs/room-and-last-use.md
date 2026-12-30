# Room, last use, and openings by hand

2026-12-30, agreed by the owner after [the seven cases on paper](relations-on-paper.md): its open points 1, 2 and 5, and Mesa again. **Reading and a model on the build machine. No code of AROS, no contract and no plan is changed.** *Read* means: in the source of `slice-4`, or of unchanged AROS where said.

> **Tried in the model of J the same day: [the record is handed on](handing-on-the-record.md).** The argument for the room (point 2) was wrong for libraries that are unloaded and still held; another rule holds. The question "does any task have the name?" is replaced by a ring.

## In short

1. **Room can be had without a new way to fail,** by reading, for every kind of owner but one. It lies in allocations that are made anyway, at the moment when somebody is born.
2. **The hardest open point has an answer on paper:** if a program ends and its threads go on, one of them takes its record. ~~*He always has room for it,* by the same argument that carries J.~~ *He has it if he was made with as much as the program's record.*
3. **The last use of a name is known today, by three parts, and told by nobody.** It becomes one fact if whoever makes a thread gives it its name before it runs. Then nothing has to be counted.
4. **Mesa's drivers are no case for a new interface.** Their memory does not come from the C library at all.
5. **`norootrellibs` is withdrawn as the word.** What a block is for stays a question of its own, and *it is the only thing that no part of the system can find out*.
6. **One change outside the C library is asked for:** `exec`'s record of a task would carry some bytes more. *It has a reason of its own there.*

## 1. Two things kept apart

**Who may hold** is a fact about the library: who opened it. **What a block is for** is a fact about the block. We had put the first at the library, rightly, *and the second was about to follow it into an option of the library's form.* The owner has stopped that:

> `norootrellibs` says how a library opens others. To let it also say whose blocks and files are would tie ownership to the form of opening once more. That tie is what we are taking apart.

So:

| | Without a statement | With one, by the author, for the resource |
| --- | --- | --- |
| **block** | the library's own. *Safe; if forgotten it stays until the library goes* | goes with the last holder |
| **file** | the library's own. **`gzopen()` of `z1` needs the other:** today a forgotten file ends with the client | ends with the client |

**This remains open, and it is small:** one fact, said where the resource is made. *How* it is said is an interface and is not proposed here. Until then a joined build has to leave `z1`'s files as they are today, or say it in our own copy of `z1`. *What it must not do is to guess it from the form.*

## 2. Where the room comes from

The rule is J's: **the younger of two brings the room for the pair,** one bit. So each owner and each library needs, at its birth, one bit for each of the other kind there is.

| Born | Allocation that is made anyway, and whose failure refuses the same thing today | Lasts as long as the name? |
| --- | --- | --- |
| **plain task, process, thread** | `exec`'s record of the task (`IntETask`) | the task's own name: **yes** |
| **program run by `RunCommand()`** | the stack that `RunCommand()` asks for | **not if threads go on:** section 3 |
| **child of `vfork()`** | its process is made in any case: the record of that task | yes |
| **library** | `lddemon`'s entry for the name, needed to load it. *It would stay instead of being freed* | yes, if it stays until the last holder has gone |
| **68k program in the emulation** | *none found:* `RunCommand()` asks for no stack there | **open** |

- **H5:** no new place where something can fail. Existing requests grow, by 1 bit for each partner. *That was accepted as a principle; the amount is to be measured.*
- **H6:** an opening sets a bit, an end clears bits. Neither asks for memory.
- **H8:** nothing is noted "if there is room". So nobody can be missing.
- **H9:** one bit for each owner alive at the loading.

**A side effect, by reading:** if the entry of a loaded library stays, opening it again needs no allocation either. That is [F90](../AI_context/findings.md), a defect of unchanged AROS, *for libraries loaded from a file*. We [refused before](step-5-contract.md#4-what-is-there-already) to build on the entry that each *opening* makes. This is the other one, which every *loading* needs.

### Why `exec`, and is that justified without us?

`task.resource` makes an entry for each task, in an allocation of its own, *and ignores it if that fails* (read, unchanged AROS). Such a task then is missing in the system's list of tasks. If the entry were part of `exec`'s record there would be one allocation in place of two, and no task without an entry. **That holds without the CRT.** The bits would be a second use. *It is a change to the core all the same: to be shown, and for upstream to judge.*

### Results for each client (point 1)

`gmtime()`, `strtok()` and their like need a place for each module *and* client.

| Library | Today | Where the piece is made |
| --- | --- | --- |
| **a base for each client** (`z1`, `png`) | at the client's opening a base *and* a C library are made. It can fail there | **at the same opening, in place of the C library.** The request gets smaller, and nothing can fail that could not before |
| **one base for all** | one place for all clients, mixed | **nothing is made:** as today. *A gap that stays, and no new one* |

*It ends with the client's last closing, as his base does today.* The C library has to be told both names at that moment, module and client. [For the loading that is done already](../AI_context/register.md) with a record that names who it is for; the same record serves. **Not made at the first `gmtime()`:** there it could fail where nothing fails today.

## 3. The last use of a name

### Who knows it today (read)

| | Knows | Does not know |
| --- | --- | --- |
| **`dos`** | that the program has returned, *and that a thread has left the code* | who else works in the name |
| **`task.resource`** | that a task was removed; which name each task has now | that a thread is being made for a name |
| **`libpthread`** | its threads, from before they exist | that a program or thread was removed too early to say so |

They meet in one count (`tp_Users`), kept in the *program's data* by `libpthread`, lowered by `dos` and `task.resource`. **When it reaches 0, the name is over. At that moment the code is let go, and nobody is told.**

### What the model says

*[Model](../tests/part-2/model/lastuse.py), [output](evidence/part-2/last-use-model.txt): a program, two threads, each may return or be removed at any moment, libraries come and go. Not predicted in writing beforehand.*

| "The name is over when" | Outcome |
| --- | --- |
| **the program returns** (the message there is today) | **too early** if a thread goes on |
| **the count is 0** (today) | never too early, but **sometimes never:** who is removed before his record says that he counts, is not counted off. That holds for a program that did not leave by `Exit()`, and for a thread between its making and its first steps |
| the same | **and nobody to take the record:** a thread that has not said its name yet can not be found by it |
| **no task has the name; who makes a thread gives it the name before it runs** | **right in all 25,173 states:** once, not early, not left out, and there is always somebody who takes the record |

*The first gap is partly covered today: the removal of a task is told by itself. But that message does not know that threads go on.* Whether the second can be met in AROS was not tried; the time is very short.

### The rule

> **A task has its name from before it runs, and `task.resource` answers one question: does any task still have this name?**

- **No count, so nothing to keep in step.** The name stands in the task's record already.
- **It needs no new interface for programs.** `pthread_create()` already holds its new thread back until it has noted it. In that time it can give it the name. *Today the thread takes it itself, afterwards.*
- **`dos`** goes on answering for the code. If it asks the same question, `tp_Users` could go. *To be shown:* `dos` has to ask when the thread is out of the code.
- A program that runs another one *still has its own name,* beneath. `dos` keeps a record for each, so it can be found. **Not found today:** the name of a plain task while a library is being unloaded in its call. *That place has to leave a record too.*

**Two moments and not one,** as the [contract](task-life-contract.md) has it (E1). The *run* is over when the program returns: files, directory, what acts outside. The *name* is over with its last task: what others may hold. *Today only the first is told.*

### The record is handed on

A program's record goes with its stack. If threads go on, one of them takes over its bits.

- **Is there always one?** Yes, if threads are named before they run (model).
- **Has he room?** *(Wrong as it stands: an unloaded library that is still held is not counted any more. This model did not have that case.)* A bit in the program's record stands for a library *older* than the program. A thread is younger than the program. So that library was there at the thread's birth and was counted for his room. *Libraries younger than the program carry the bit themselves.* The model finds nothing, and finds the fault when room is planted too small.
- **His own bits?** He has never had another name, so his room is free.

*With the corrected rule this answers the hardest point of J, in a model:* [a record that goes before its name](h1-and-what-is-left.md#the-two-open-conditions).

### Who answers for what

| | Answers for | Does not answer for |
| --- | --- | --- |
| `exec` | the record of a task, with room | names, owners |
| `task.resource` | which name a task has; is a name still used? *tells its end once* | what follows |
| `lddemon` | who opened which library | blocks, files |
| `dos` | begin and end of a run; the code while somebody is in it | who may hold memory |
| `libpthread` | giving a new thread its name | counting |
| `stdc`, `posixc` | what an end means for blocks, files, results | *seeing* it |

**Each fact has one keeper, and the C library keeps none about others.**

## 4. Openings by hand, and Mesa

**Corrected by reading.** We had called Mesa *not solved*. Three facts:

1. **Its drivers do not take memory from the C library.** `softpipe`, `llvmpipe`, `lavapipe`, `zink` and others link a `malloc()` of their own that asks `exec` (read, unchanged AROS). Nobody gives such a block back at any end. *The relation decides nothing about it, for good or bad.*
2. **Most openings by hand are made while a library sets itself up** (`egl`, `softpipe`). There `lddemon` works in the library's name. *They are noted rightly.*
3. **`gallium` opens its driver in a client's call** and keeps it until it goes itself.

For the third kind:

| Hidden from the relation | What there is without a new interface |
| --- | --- |
| **`gallium` itself** | `exec`'s count: while somebody has the driver open, nothing is given back. `gallium` closes it when it goes, *so there is no time in which it could still use a block without being seen* |
| **a later client,** who got a driver's block through `gallium` | **not protected once both libraries are gone.** By H1 he did not open the driver. A library that hands on another's blocks can open it at its set-up or by `rellib`, *but with one base for all that names the library and not its clients* |

**So the last row is a limit, and it lies in the text of H1 and not in the relations.** The system can not know that `gallium` hands on what it got; only `gallium` knows. *No library of the tree was found that does this with blocks of the C library; we looked at Mesa and at the seven, not at all.* **No new interface is proposed for it.**

The C library's own opening by hand stays [as it was judged](base-and-name.md): from outside it looks like the client's.

**The price of the count:** a client that forgets to close the library keeps what others forgot in it. That is short of H8, *if it is used where every opener is known.* So the count is asked only where an opening may have been made by hand, **and the system can not tell which those are.** *Open: either accept the price, or treat an opening in a call as the client's, as H1 says to the letter.*

## 5. Are the relations sufficient?

| Question | |
| --- | --- |
| Is a sixth relation needed? | **No case found.** Section 3 gives *works for* two moments, not a new relation |
| Is any fact kept twice? | **one could go:** the count beside the name. One stays on purpose: "has open" and "has opened" |
| Is a new interface needed? | **for who holds, for room and for ends: no.** *For what a resource is for: yes, in some form.* For the job of a worker: the private means are there, no library uses them |
| Is it simpler? | *By reading:* the three counters and notes of `libpthread`, `stdc` and `lddemon` become one question each to one keeper. **What is new is J's rule of the younger, and it is not simple.** It is asked for by H6 and H8 and by nothing else |

### What each line has given

- **M:** that a thread's belonging is said when it is made, and that a module is a holder of its own.
- **Slices:** names never used again, told openings, and `dos` speaking for code that can not speak for itself.
- **J:** room from birth. **Its model has shown that our argument for the handing on was wrong, and which rule holds.*

## 6. What is not shown

1. **None of it has run in AROS.** J's two sides, the handing on, and names from birth are paper.
2. **Several CPUs:** the question "does any task have this name?" while others begin and end. *The rule that only somebody who has a name can give it on is what makes it safe, by reading.*
3. **Time:** a look at all tasks at the end of each program and thread; m68k above all.
4. **The room in a program's stack:** the program must not get less.
5. **The 68k emulation** (section 2), and a plain task while a library is unloaded in its call.
6. **A worker that names a client** after that client's last task has gone. Nobody does it today.

## 7. What it means for the joined build

**The order gets clearer, because two steps no longer depend on J:**

| | Step | Needs |
| --- | --- | --- |
| **1**, [run: the ring](last-use-in-aros.md) | names from birth; the end of a name told once | `task.resource`, `libpthread`, `dos` |
| **2**, [run](who-opened-what.md) | *opened* kept by `lddemon`, one question | 1. *First with memory at the opening, counted as short of H6 and H8* |
| **3**, [run](one-c-library-in-the-joined-build.md) | one C library for each module, piece for results at the client's opening, other openings the client's | - |
| **4**, [run](keeping-and-streams.md) | a library's memory in two parts; a stream notes a name | 2, 3 |
| **5**, [on paper](what-a-resource-is-for.md), [H1 and H8 proposed](h1-h8-proposed.md), [M once more](who-asked-and-m.md) | what a resource is for | *the owner's decision on how it is said* |
| **6** | room from birth | 1, 2; a change in `exec`. **It replaces the inside of step 2 and nothing else** |

**Step 6 is the test of this whole page:** if it can be put in without touching steps 1, 3, 4 and 5, the exactness of H8 is really accommodated. If not, it was not.

**Added to the criteria proposed for closing A5:**

- the end of a name is told once, after its last use, also with threads that go on and with tasks that are removed;
- the handing on of a record is run in the model of J that exists, with its planted faults, before anything is built on it;
- each of the six points of section 6 has a result, or is accepted by name.
