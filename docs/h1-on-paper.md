# A5, step 3: H1 on paper

2026-12-29, [authorized by the owner](contract-decisions.md#2026-12-29-access-ownership-and-lifetime-are-three-questions-step-3-on-paper) as a conceptual step. **Reading and reasoning. Nothing was built or run, nothing is proposed for building, H1 to H9 stay as approved.** Marks: **run** (earlier), **read** in the code of the slices, **derived**, *open*.

## In short

1. **H1 says how long memory has to stay. It does not say whose it is.** Read as ownership it is a poor sign; read as caution it has a ground of its own.
2. **It needs two facts, not one:** *who opened the library*, and *which library made the block*. The second is the fact that [T07](a5-first-steps.md) lacked.
3. **H1, H6 and H8 do not contradict each other.** What they need together is a relation of owners and libraries. It is not a common account of resources.
4. **Inside this organization the relation has a place on the library's side, and only half of one on the owner's.** The record of a program ends before its name does, and a plain task of `exec` has none. *[Corrected by step 4](plain-process-on-paper.md#5-what-this-changes-for-h1): we had said the same of plain processes, and that was wrong.*
5. **So step 3 neither shows nor refutes H1 here.** It leaves one condition to be answered, and a price to be judged.

## 1. Three questions, for memory and for files

| | A block of memory | A file by its number |
| --- | --- | --- |
| **Who may use it?** | whoever has the pointer. *Nobody can check* | asked at every use: the number is looked up |
| **Whose is it?** | the block says which memory it is from | today: the table it lies in |
| **When does it end?** | custody: maker, and for whom it was asked | today: the same table |
| **What if it ended too early?** | the address is given to somebody else. *Silent, always* | the number can answer with an error, *as long as it was not given out again* |

**The last row is the difference that counts (derived).** The owner's principle is that an invalid resource never leads silently to another one. A file has a gate where it can be kept. Memory in C has none: a check at the use does not exist. The only way to keep the principle there is **not to give the address away while somebody may still have it**.

So the two need not share a mechanism. For files, ending early can be made honest. For memory, ending early can not, and only waiting is left.

## 2. What H1 is, in this light

- **Its ground.** We had [asked](ground-of-h1.md) whether any text promises that a block outlives its library, and found none. That was a question about a *right*. The principle gives another ground: *the program did not give the block back, and it can not see when a library is unloaded.*
- **Its limit.** The principle can not be kept for memory in general. A program that uses a block after its own `free()` is not covered by anything. And two losses are [accepted](contract-decisions.md#2026-12-28-c2-and-f85-are-accepted-differences): a client's plain block that a library keeps (F85), and *c2*. *They were accepted for want of a promise in any text, not in view of this principle.* We do not reopen them; we note that they are measured differently.
- **Opening is a bound, not a right.** To be given something by a library one normally has to open it. That is all that the word "opened" carries.

## 3. Two facts

**Who opened** is told by `lddemon` at every opening. **Which library made the block** is known only where the library has one base.

| Library | Its blocks belong to | Who opened can be noted |
| --- | --- | --- |
| one base for all | the library's own memory | yes |
| a base for each client | **the client's memory (read)** | **no: there is no memory of the library to note it at** |

In the second form a block goes with the client who caused it, whatever the setting for holders is. It was lost 6 of 6 times in one Shell, *also while the library was still loaded* ([**run**](a5-first-steps.md#5-step-2-what-came-out)). So there not only the caution after the unloading is missing, but the plain guarantee while the library is open (G1).

**Therefore H1 can not be closed before the second half of step 1,** the look at new blocks. As with files, the answer can not be "everything to the library": what `z1` takes for one client rightly goes with that client.

## 4. What the setting "who opened" does today

*It is not the default. By reading, it falls short of H1 in four ways:*

| | |
| --- | --- |
| room is asked for at the opening | against H6. If there is none, **the opener is not noted and nobody is told:** against H8 |
| `lddemon` notes which library a code belongs to in an allocation of its own | if that fails, **no opening of this library is ever told** |
| only an opener with a C library of its own is noted | H1 says *every* owner |
| the form with a base for each client | section 3 |

## 5. Can H1, H6 and H8 be had together?

**By information: yes.** One bit for each pair of living owner and loaded library is [necessary](step-5-contract.md#3-can-all-nine-be-had-together-what-can-be-shown), and enough. The room has to be there before the opening. [Model J](step-5-contract.md#5-the-alternatives-against-the-contract) does it: whoever is born later brings the room.

**It needs no common account of resources.** The relation knows names and openings, and neither blocks nor files. That was the refuting case of this step, and it does not occur by reasoning. *But somebody has to see all births of both kinds~~, which nobody does today~~.* *(Corrected 2026-12-30: AROS announces tasks; [what is missing is room](h1-and-what-is-left.md#1-h1-and-j).)*

**Where could the room lie in this organization?**

| Side | Record that is there anyway | Lasts long enough? |
| --- | --- | --- |
| **loaded library** | the entry of `lddemon`, needed for the loading | yes, if it stays as long as blocks are out |
| **program run by `dos`** | its record in the frame of `dos` | **no (read):** the record goes when the program returns. Its name goes on in its threads (`pthread_create()` gives it to them), and custody ends it with the last use of its C library |
| **plain process** | the same record as a program: `dos` starts both by one function. *Corrected 2026-12-29* | as above |
| **plain task of `exec`** | none. It gets a number when it is first asked for, *perhaps by that very opening* | **no place** |

The first row was open in the model and has an answer now. The second and third are a question of who keeps the record until the last thread is out. **The last is open,** with 68k programs under the emulation on another CPU ([step 4](plain-process-on-paper.md#5-what-this-changes-for-h1)).

## 6. Ways that do not help

| Way | Why not |
| --- | --- |
| a narrower sign: only who had it open at or after the block was made | [thought of earlier](rights-before-mechanisms.md#4-g3-h1-and-h8-in-this-light). It keeps less for too long. It needs the same pairs, so it saves no room |
| note it in the block when the library asks for memory | who opened *before* and was not noted is missing |
| note it at the closing, or at the unloading | the closing must not fail either; at the unloading only a count is left |
| use the base that some libraries give to each client | a rule for one form |
| keep it for everybody who lives, when memory was short | refused by the owner: [H8 is strict](contract-decisions.md#2026-12-28-h8-is-strict) |

"In whose name it was asked for" needs no room, for it lies in the block. It already serves whoever asked. **The relation is needed only for a block that reaches an opener who did not ask for it:** a stock, or a block handed on.

## 7. In the light of the purpose

[Coherence has to show in the implementation.](purpose.md#complement-coherence-has-to-show-in-the-implementation) J would be a mechanism for one guarantee: places, an order of birth, a search at each birth. No other guarantee asks for it. *That is a sign to be understood, and no verdict.* *(By the owner, 2026-12-30: a legitimate guarantee may need a duty of its own. [What kind of complexity it is](h1-and-what-is-left.md#2-what-kind-of-complexity-is-j).)*

What makes it necessary is not H1 alone. It is three demands together: **every opener** (H1), **no memory at the opening** (H6), **exact in both directions** (H8). Each has its own ground, and the owner has set all three. We know no simpler way that keeps all three, *which does not show that there is none*.

Nor is it a compensation for a misplaced duty, as far as we can see. The fact is new information that no part of AROS holds. *The missing second fact, section 3, is a misplacement, and the same one as in T07.*

## 8. What is left

| | Belongs to |
| --- | --- |
| new blocks of a library with a base for each client: which are the library's, which the client's? | T07, second half of step 1 |
| a name without a record: a plain task of `exec` | step 3. *Step 4 took plain processes off this row* |
| a program's record ends before its name | step 3, *after* step 4 |
| is the price of an exact relation worth paying? | the owner, once the three rows above are answered |

**What would refute this page:** an exact way without the pairs; an owner that opens a library and is seen by no part of the system; or a legitimate use where the sign "opened" keeps too little and "asked for" does too.

**Not recommended now:** building J. Two of its conditions are open, and it would settle by a mechanism what step 4 asks as a question.
