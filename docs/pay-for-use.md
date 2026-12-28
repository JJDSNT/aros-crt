# "Who does not use it does not pay": can this guide the architecture?

2026-12-28. An assessment asked for by the owner. **Agreed to by the owner the same day as a criterion of design below the contract, not as a requirement.** First applied to [part 1](part-1-revisited.md). Marks: *shown*, *model*, *read*, *open*.

**Short answer.** Yes, as a criterion of design *below* the contract, and it has already paid off. No, as an invariant: some of our guarantees are an insurance, and an insurance is paid by those too who never need it. The useful form is not "nobody pays" but **"each cost that all bear is named, together with the guarantee that forces it, and measured".**

## 1. Four kinds of cost

They behave differently, so one rule for "cost" is too coarse.

| Cost | Can it be moved to the user? | Evidence |
| --- | --- | --- |
| **Time** | nearly all of it | *model:* 215 µs for each owner became 38 to 40, whatever the number of libraries; numbered late, one comparison |
| **Memory** | all but the reservation | *shown by argument:* one bit for each loaded library, at each birth ([why](step-5-costs.md#2-is-the-price-for-those-who-use-nothing-inherent)) |
| **Reasons to fail** | yes, *but moved is not removed:* it comes later | the pool: from the opening to the first `malloc()` |
| **Complexity** | from many places into one | *model:* the code at a birth gets trivial, the code at a loading harder |

## 2. Where it meets the contract

**H5, H6 and H8 together are an insurance:** an opening must succeed, and be remembered exactly, also when there is no memory left. Who will open something is not known at birth. So the premium is due from all, before. The bound says how small it can be, and not that it can be nothing.

*A pure form of the principle would read:* no reservation; who opens finds the memory then. **That is step 4 as it is, and it is F91.** This is the strongest argument against making it an invariant: followed without a condition, it leads back to the defect.

So the order has to be: contract, compatibility, then this.

## 3. Who is "the user"?

Less clear than it sounds. In the third form *loading* a library pays for giving places to owners that may never open it. The one who loads pays for others. That is no "each pays for himself". It is **"the rare and dear event pays, not the frequent and cheap one"**. For us that is right: a loading reads files, and 289 owners had been made on the idle m68k system for some 15 loaded modules. *It would be wrong where loadings are frequent and owners few.*

Three rules that are easily mixed:

| | Example |
| --- | --- |
| the *beneficiary* pays | who opens writes the bit |
| the *cause* pays | a library that hands out memory causes the relation, its loading does the work |
| the *rare* event pays | the same; but on grounds of frequency, which has to be measured |

## 4. Our pieces, looked at this way

| Piece | Who pays today | With the principle | Judgement |
| --- | --- | --- | --- |
| **pool of `stdc`** | each opener, 8152 bytes, x86_64 | the first `malloc()` | **fits.** *Model;* [shown to keep the meaning](step-5-costs.md#1-the-pool-of-stdc-made-by-the-first-malloc-f93-b) |
| **holders of memory** | each first opening two allocations | the bit of the opener, places by the loading | **fits**, if J is taken |
| **owner of a run** | *every* program 535 µs on m68k, 70 % of it for two allocations, also without the C library | inside the stack block: no allocation. Made only when needed: *open* | **the first is worth looking at in any case.** The second is doubtful: a run needs a border, or what an inner program does counts for the outer one |
| **looking at each opening** in `lddemon` | *every* `OpenLibrary()` asks by name whether the library hands out memory (*read*) | libraries that do could be marked | *open:* what it costs against the unchanged system was not measured apart. **To be measured** |
| **room for tasks without an owner** | nobody; that is part of F91 | bits in each `IntETask`, and one comparison | **the irreducible part.** To be named and accepted as such, or not |

## 5. Does it make exec simpler?

*Less than hoped, by reading.*

| Way | Touches in exec | Price |
| --- | --- | --- |
| **today** | none but a field of `IntETask` that is there | a task without an owner is not covered |
| **owner in each `IntETask`, numbered at birth** | size, birth, end, duration | code of `task.resource` on exec's most frequent path |
| **numbered late** | size, one comparison when the task enters the list, end if it was numbered | *small, not nothing.* The loading must be able to walk exec's lists of tasks, on SMP under their locks |
| **entry of a task in `task.resource`** | none; it hooks into the making of tasks already | if that allocation fails, *the task runs without an entry, today too.* Then there is no room: H5 or H8 fails after such a double failure |

The principle takes *work* out of exec, not the *knowledge* that something has to be reserved. The last row would keep exec wholly free of it, and pays with a gap. *By the contract as approved that gap is not allowed.*

## 6. For and against

**For:**

- Small and old systems gain most: cost follows use, not the number of features.
- Compatible with what classic systems do: libraries that are there are opened without an allocation ([F90](holder-without-memory.md)).
- Fewer reasons to fail at the start of a program.
- It asks a good question. *"Why does somebody who opens nothing pay 215 µs?" led to the third form.*

**Against:**

- **"Later" is harder than "at once".** The pool needed four planted faults to be trusted, the late numbers two more, the search in steps crashed with 8 threads. Each late step brings a race and a state "not yet".
- **Failures come where nobody expects them**, in the middle of work and not at the start.
- **Time becomes uneven.** One loading pays for many owners. Under `Forbid()` on one CPU that is felt by all, and by what has to be on time, as sound.
- **Hidden cost.** Memory that comes with the first use makes measuring harder: M1 and M6 have to say *when* they measure.
- **Asking "is it used?" costs too.** Where the common cost is a few instructions, doing it always is cheaper and simpler.
- **It can be used to excuse a regression:** "only users pay" says nothing about how much. Users of the C library are nearly all programs.

## 7. What it could look like

*A proposal for discussion.* A criterion that chooses between ways that **all** meet the contract and keep legacy behaviour:

1. Is there a cost for those who do not use the thing? Name it: time, memory, reasons to fail, complexity.
2. Which guarantee forces it? *None: move it.* One: show the least it can be, and measure what we take.
3. If it is moved: who pays now, how often does that happen, what is the longest single step, and what new state "not yet" comes into being? *Test that state for itself.*
4. If moving costs more in complexity than it saves: leave it, and write that down.

**It should not** go before correctness, compatibility or evidence; replace the limits for users; or become a reason to break up something that is simple and cheap.

## 8. Consequences if it were followed

- The three problems of F91 and F93 stay apart, *and get an order:* pool late (small, for itself); records of runs and modules inside allocations that exist (no J needed); the relation last.
- Part 1 would have to be looked at again: its owner for each run was measured and accepted under limits of its own. *That would reopen a closed part, and needs a decision.*
- The room in each task becomes a visible price that somebody has to accept, in place of a cost hidden in the design.
- F90 would gain weight. An allocation for each opening of a loaded library is the clearest breach of the principle in the inherited system.

**Our recommendation:** use it as a criterion for steps 5 and 6 on trial, by the four questions above, and judge after step 5 whether it has earned a place among the principles. *One good case is not enough evidence for a rule.*
