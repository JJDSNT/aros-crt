# Nobody can be noted and the block is forgotten: has it to stay for good?

2026-12-28. An assessment, asked for by the owner. *Nothing is implemented by it.* [Decided on it the same day](contract-decisions.md#2026-12-28-f91-is-a-mandatory-requirement-of-step-5-and-step-4-may-close): requirement of step 5, no accepted limit; D is a candidate, not approved. **Continued in the [contract of step 5](step-5-contract.md)**, which corrects section 3 on allocations 8, 9 and 16. The situation: step 4 with patch `0006`; there is no memory to note who opens a library, and a block that it handed out is never freed. The block and its pool stay for good, [78 KB on x86_64](handed-on-contracts.md#the-reserve-of-f87-three-guarantees-and-their-evidence), once for each loading in which both happen.

## 1. May `OpenLibrary()` refuse instead?

| | |
| --- | --- |
| **Documented** | zero is a legal answer: ["a library pointer for a successful open, else zero"](https://amigadev.grimore.org/Includes_and_Autodocs_3._guide/node0222.html); ["If any step of openlibrary() fails, it returns a null value"](https://scratch.grimore.org/Libraries_Manual_guide/node028e.html). AROS: "Pointer to library structure or NULL" |
| **Documented, on the other side** | the same autodoc: if the library exists and its version is sufficient, "then the open will succeed". It names no exception for memory |
| **Not found** | a list of reasons for failure; a word about memory; a promise for a library that is already open |
| **Classic, run** | [`open68`](../tests/reproducers/classic-open/open68.c) on Kickstart 2.0 and 3.1: `dos`, `utility`, `intuition`, opened again: **no allocation, and they open while every `AllocMem()` of the caller is refused.** Disk libraries not on those systems, so not run; a library's own `Open` may ask for memory |
| **Unchanged AROS, run** | m68k, seven libraries: opened again takes 2 allocations or more, and **not one opens without memory**. x86_64, `hand f`: with either of the two refused, not opened. The two are `lddemon`'s entry for the name |

So: no violation of the contract as to the result, but *a step away from classic behaviour*, by the permanent invariant a thing to avoid. AROS is there already, by another allocation: [F90](../AI_context/findings.md), inherited. A refusal of ours would add openings that succeed today and fail then, and would stay when somebody repairs F90.

## 2. Who depends on it?

*Nobody found; no proof that there is nobody.* A rough search of the AROS sources: 2 159 results of `OpenLibrary()` kept in a variable, 291 with no test near by. Of seven looked at, five do test, or need no test. Two do not look at the place: `narrator.device` and a process of the USB stack open `dos.library` and go on. `dos.library` hands out no memory of a C library, so a refusal of ours would not touch them. They show that code relies on the opening of what is there. Programs outside of the tree were not searched. A start-up code that opens libraries by itself ends the program when one is refused.

## 3. What would keep the block and give the memory back?

| | How | Block safe | Memory back | Cost | Shown |
| --- | --- | --- | --- | --- | --- |
| today | the reserve holds until `free()` | yes | no, if forgotten | none | yes |
| A | refuse the opening if he cannot be noted | yes | yes | openings that succeed today fail | no; the first two allocations behave like this already |
| B | make his record part of the entry that `lddemon` allocates for each opening | yes | yes | as A, but no new place to fail, only a somewhat larger one; ties us to F90 | no |
| C | room for some records in the owner itself, made when a program starts | yes | yes, until the room is full | memory for each owner; needs one of the others behind it | no |
| **D** | **remember it at the opener, not at the pair:** a mark in his owner, which needs no memory. The reserve holds until the last marked owner has ended, not for good | yes | yes, perhaps late: a marked program that lives long keeps what others left | none at the opening; a rule in `task.resource` | **no** |
| E | wait, or try again to note him at his next opening | yes | only if he comes again | may not wait under `Forbid()` | no; good as an addition to D |

*Open in D:* a task that has no owner yet, because the memory for that is missing (allocations 3 and 4 of an opening), has nothing to carry the mark. The end of the last marked owner must come once, under `Forbid()` too, and on several CPUs; the kind `TOK_HELD` fits, but its next use must need no memory. Whether D needs a change of the private contract of `task.resource` is to be found out before anything else.

**Two of the causes are simpler and need none of this.** The reserve itself (allocation 16) and the owner of what is handed out (8, 9) are allocated when the library is set up. Made at the beginning of the loading, or as a condition of it, their failure refuses the loading, as the failure of the first four allocations does today, on the unchanged system too for `stdc.library`. *Not shown.*

## 4. Inherent?

**Partly, and less than we said.** A block that is forgotten and one that an unknown holder still uses look the same: that is inherent, and it means that the block has to stay *as long as somebody unknown may live*. That it stays **for good** does not follow. It comes from our strategy: one record for each pair of opener and library, allocated at the opening, and nothing else that remembers the opener. *Our earlier text, that the only other way was to refuse the opening, was too narrow.*

The unchanged systems do not solve it: x86_64 gives everything back and loses the block while it is used; m68k keeps every forgotten block for good, with memory or without. So the retention under missing memory is *new on x86_64*, as the price of the block's safety, and *less than before on m68k*.

## 5. Step 4 or step 5?

**Recommendation: a requirement of step 5, mandatory, and no accepted limit.** Step 4 can close as a stage with it on record as an *open nonconformity*:

- no block is lost, nothing is left half done, and with memory nothing stays: the invariants hold in normal use;
- under missing memory the criterion of F79, that abandoned memory comes back, is **not** met. To say so is part of closing;
- step 5 decides the form of memory and its size, where the owner's data and the pool are allocated anyway. A repair now would have to be done again;
- D touches the end of owners, approved with four guarantees. It deserves a contract and red tests of its own.

*Before any integration it has to be resolved.* If the owner holds that the criterion must be met under missing memory too for step 4 to close, then it blocks, and D has to be designed first.

**Criterion, red today** (`hand` *q* and *z*, each allocation in turn): the block is whole while A lives; after the last possible holder has ended 0 bytes stay; repeated ten times, nothing grows; no opening that succeeds today is refused; also under `Forbid()` and on several CPUs.
