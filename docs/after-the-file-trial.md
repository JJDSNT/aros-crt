# Three questions after the trial for one file

2026-12-30, [asked by the owner](contract-decisions.md#2026-12-30-three-observations-on-the-trial-for-one-file). **Reading and reasoning. Nothing was built or run for this page; no contract is changed.** Marks: **run** (in [the trial](file-for-whom.md) or earlier), **read** in the code, **derived**, *open*. A, B are programs, X a library, `z1` the library that X calls.

## In short

| | Question | Answer |
| --- | --- | --- |
| **1** | Who is the immediate client: is a relation missing? | **No relation, but a link.** `z1` knows who opened the copy of its base through which a call comes. That no longer reaches the C library, *and it was our step 3 that cut it.* For a library with **one** base the fact does not exist |
| **2** | Can the end of a right be separated from closing the file? | **Yes, and the contract asks for it already** ([E1](task-life-contract.md)). What stands in the way is an old fault, F05: a running `read()` is not counted as a user |
| **3** | Must numbers pile up? | **That something stays taken is unavoidable** while somebody may still hold the number. **That it is a scarce number is not:** it comes from one small space for the whole system. For a `FILE` there is a way out; for a bare number none was found that is free of harm |

**So 1 and 2 can be answered with what exists, as far as reading shows. 3 only in part.** None of the three asks for a list, a keeper or an exception.

## 1. Who is the client in this call?

### Three participants, not two

| | Question | In the example | Known by |
| --- | --- | --- | --- |
| **made by** | whose C library is it? | `z1` | the base of the C library |
| **works for** | which program runs? | A | `CurrentTaskRun()` |
| **called by** | who is the client of the library that asks? | **X** | **`z1`'s own base,** see below |

*The trial asked the second question and needed the third.* When a program calls `z1` itself, both have the same answer. That is why everything came out right there.

**They do not replace each other.** For memory (K6) *works for* is right: A may have been given the block, whoever stands between. For what a library does **on behalf of its client** it is *called by*.

### Where the fact is, and where it is lost

- A library with a base for each client makes a copy at each opening and notes in it who opened (`dupbase->run`, **read**). X opened `z1` when it was loaded, in its own name: *its copy says X.*
- X calls `z1` through that copy, and `z1`'s own code can find it at any time (**read**).
- **Before step 3** each copy also opened a C library of its own, in that name. So the C library knew it too. This is why X's log is whole on unchanged AROS, and why a number handed on worked [with `mlib`](shared-opening-client-state.md#composition).
- **Step 3** gave a module one C library. It was right for ownership and for memory. *It took this link away with the copy, and we did not list that among the losses.*

**So the architecture has the information; the border between library and C library no longer carries it.** *F135 for numbers is the same gap:* `z1` is given a number by X, and nobody tells the C library to look with X.

### How far it carries

| Library that makes the file | Client | Does its copy say so? |
| --- | --- | --- |
| a base for each client (`z1`) | a program | **yes** |
| the same | X, that opened it for itself | **yes** |
| the same | X, that opens it *in A's call* (X has a base for each client too) | **no: it says A.** As in unchanged AROS. *X can open one for itself* |
| **one base for all** | anybody | **no.** All calls look alike |

**The last row is no gap in our records.** AmigaOS does not tell a library who calls. Its own means is that `OpenLibrary()` may return another base to each opener. *An opening is therefore the native form of "client",* and a library with one base has chosen not to tell them apart. There the author has to say it, or it stays unknown.

**What is not answered:** by which way the C library is told, without tying it to the form again; and when a file for the client X ends. X is no program. It can *close* `z1`, and the C library hears of that already (`__posixc_client()`, step 3, **read**). *Open.*

*To be refuted by:* a call that comes through a copy which is not the caller's; or if the link needs a search or a rule for one library.

## 2. The right ends, the file closes later

**The contract has the three steps:** logical end, withdrawal (*nobody can find it any more*), release (*when the last legitimate user is gone*). The trial does the first two at once and in the right order: the descriptor has let go of its file before anything is closed (**read**). **Only the third is done by the wrong one:** A's program closes, and has to wait until the other's read is over.

**The rule needed exists:** *the last one closes.* The open file counts its descriptors, and the last to go closes it. A running `read()` is a user too, *but is not counted.* So whoever closes takes a lock and waits.

> **This is [F05](../AI_context/findings.md), known since the beginning:** "`read()`, `write()` and others use a descriptor after the look-up without holding it". There it was a danger of using memory that was given back. **Here is its second consequence: a program that can not end.** One cause, two faults.

**If a running operation holds a reference:**

| | |
| --- | --- |
| A ends | at once: he gives up his reference and waits for nobody |
| the read that has begun | goes on and gives its data. *It began while the right was valid* |
| the next one | `EBADF` |
| the file | closed by the reader, when it is done |
| **what remains** | the file, *with its lock,* as long as that one read takes. Nobody can take a waiting packet back from a DOS handler; *this is a border of the system, no choice of ours* |

**No new mechanism:** the function that looks up and counts in one step is there (`__retainfd()`), so is the one that gives up and closes last; `dup()` uses both (**read**). It would even take away a wait.

**But it is not small,** and it is a repair of its own:

- 39 source files look a descriptor up, 16 take its lock.
- `close()` would return while another thread still reads. *That can be observed,* so [principle 12](behavioural-compatibility.md) has to be answered.
- Two short steps more for each read and write. *Not measured.*
- The reader closes: in a task that may be no process, and an error in closing is told to nobody. *Open.*
- A reader removed by `RemTask()` leaves its reference behind; the file stays open. *Today whoever closes hangs instead.*

**It does not belong to the statement of purpose.** It would be right without it, and the statement has only made it visible.

## 3. Numbers

### What is unavoidable

A number is bare. If it is given out again while somebody has the old meaning, *nothing in the number tells the two apart.* So as long as somebody may hold it, one of three has to be:

1. it is not given out again;
2. it carries more than its value, for instance a generation;
3. a use can lead to somebody else's file.

The third is excluded by the owner. **So yes, a trace has to stay.** It is of the same kind as a forgotten block, with the same possible holders and the same end: the library closes it, or nobody is left. *For `z1` the forgotten `gzFile` itself stays by H1 all the same, up to 312 KB. The number is the smaller part.*

### What is not

**That the trace takes something that others need.** The numbers are one space for programs, libraries and sockets, and a set for `select()` has 64. *That is a property of the present form, not of the guarantee.* On systems with processes each has a space of its own.

| Way | |
| --- | --- |
| **generation in the number** | numbers become large. `FD_SET()` writes into a set of 64 without asking: damage in silence |
| **high numbers for such files** | the same. [Known from M](m2-directed-checks.md), where libraries had numbers from 16384 on. *Not to be taken up again without another `select()`* |
| **free it for the others, keep it in the library's table** | then a program can get that number and hand it to the library rightly: the two can not be told apart, and he is refused. **Harm to one who does everything right** |
| **give it out again as late as possible** | makes the fault rare and not impossible. *Not a guarantee* |
| **free it when no possible holder is left** | right, and of no use where `png` keeps `z1` open |
| **a space of numbers for each holder** | goes to the root. *Changes what a number means between program and library, and the agreement with sockets. Far beyond this* |
| **a `FILE` instead of a number** | **works with what exists,** next paragraph |

**For a `FILE` the trace can lie elsewhere.** The library holds a pointer to a stream, and that memory stays until the library closes it. It can say "ended", and the number behind it is free at once. *One condition:* nobody was told the number; only `fileno()` does that, and there the C library is present. **This is also the way of AROS:** DOS gives out handles and not numbers. *Derived, not tried.*

For `open()` it does not help, *and `z1` uses `open()`.* To change `z1` for it would be a rule for `z1`.

### How bad is it?

One number for each file **forgotten by a program that has ended**, not for each file. Who closes leaves nothing. *After some 60 such faults programs get numbers that do not fit a set for `select()`.* Before the trial it was the same, with the files still open on top. **On unchanged AROS `z1` leaves nothing,** so it stays on the list for the audit.

## 4. `umask()`

The owner sees in it a confirmation that the statement of purpose is useful. *With one precision from question 1:* it is right because the mask belongs to **whom it is for**. In a chain that is X and not A, and then X's mask is the right one. **So the mask is right as far as the client is.**

## 5. With the existing foundations?

| | Existing | Missing | Compensation? |
| --- | --- | --- | --- |
| **1** client | the copy, its note of who opened, the notice of clients coming and going | **a link** from the copy to the C library | no, if it is one fact for all; it would serve F135 as well |
| **2** end | the three steps, the count, both functions | that a running operation is counted | **no: it removes a wait.** A repair of its own (F05) |
| **3** numbers, `FILE` | the stream as a trace | that it is told "ended" | no |
| **3** numbers, `open()` | - | a larger or a separate space of numbers | *every small remedy found is one, or does harm.* **To be named as a limit** |

**What they have in common:** somebody has a legitimate part in a thing, and the one who decides does not know him: X in the first, the reader in the second, the holder of a number in the third. *In the first the system knows, in the second it can, in the third it can not.*

## 6. For the owner

*Nothing is to be decided before the suite has ended.* Then, with [the questions of the trial](file-for-whom.md#9-for-the-owner):

1. The link of question 1: a proposal on paper, with predictions, **before the statement is used by any library that others use.**
2. F05: as a repair of its own, *before or in the consolidation?*
3. Numbers of `open()`: a known limit?

*My recommendation:* 1 now on paper, since it also bears on F135; 2 in the consolidation, unless step 6 comes to need it; 3 as a limit.
