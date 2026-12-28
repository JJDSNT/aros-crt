# Step 5: the late pool, and what those pay who use nothing

2026-12-28. Continues the [investigation](step-5-investigation.md). **Models only. No code in AROS; J is not chosen.** [Output](evidence/part-2/step-5-costs.txt).

*A [simpler form of the same rule](who-is-responsible.md#5-j-confronted-with-something-simpler) exists since the same day: exact, faster, larger, and with a limit against H9.*

## 1. The pool of `stdc` made by the first `malloc()` (F93 b)

*The owner: compatible with H5 by the point, in principle. To be shown: same meaning, a new try after a failure, nothing half made, safe with several tasks.*

**The change, in words.** The opening makes the record and no pool. `malloc()` takes the lock of the record as it does today; if there is no pool, it makes one *under that lock*; then it goes on as today. If the pool can not be made, it gives NULL and `ENOMEM` and has changed nothing.

**The delicate point, by reading.** `__stdc_memctx_check()` uses "no pool" for "the pool has been deleted". From now on it can also mean "there never was one". The three uses were followed: without blocks nothing is deleted, the holders are let go and the record is freed, as it should be. *Taking the two for the same in the wrong way is planted as fault 4 and leaves memory behind.*

[`lazypool`](../tests/part-2/host/lazypool.c) follows the order of steps of our `malloc.c`. It plays every order of 8 calls with every set of 9 failing allocations, 131 072 lives for each form, and 8 threads that make the first call at the same moment.

| Asked | Model |
| --- | --- |
| **Same meaning** | with all memory the same answers in 256 of 256 orders |
| **No new refusal of an opening** | openings refused: 114 688 with the pool made at once, 65 536 with the late one, *none that was not refused before* |
| **New try after a failure** | succeeds always once there is memory |
| **Nothing half made** | after a NULL: number of blocks, pool and state as before; no pool without its index (*with the repair of F78; without it `CreatePool()` itself breaks this*) |
| **Several tasks** | 11 594 rounds of 8 threads, also with failing allocations: never two pools, nothing left. Again under both sanitizers |
| **Faults found** | not under the lock: two pools in 5634 of 5662 rounds; counted too early; gives up for good; "no pool" misread |

**What can be seen to differ:**

- *When* memory is asked for. If memory is there at the opening and gone at the first `malloc()`, that call gives NULL where the opening had already secured a pool. The other way round a program now starts that was refused before.
- A library or program that never calls `malloc()` keeps no pool: 8152 bytes less for each on x86_64. *Good for M6, not measured in AROS.*
- After a first `malloc()` whose block failed, an empty pool can stay until the end, as today.

*Limits:* a model of the steps, not the compiled function. `realloc()` and the aligned functions reach memory only through `malloc()` and `free()` (*read*). `__stdc_inherit_mempool()` hands on the record, not the pool (*read*).

## 2. Is the price for those who use nothing inherent?

**In time: no. In room: a little, and that little is.**

### Time

The second form of J made every owner look for a place and walk through all libraries at its end: 215 µs on m68k. Neither is needed.

- *A place serves only to be found by a **younger** library.* So a loading gives places to the owners that are there. Who comes and goes between two loadings never has one.
- *An owner counts what it holds.* With nothing, its end is over at once. Otherwise the walk stops at the last one.

[`younger3.h`](../tests/part-2/host/younger3.h), third form. m68k in Amiberry, 22 owners, two guests, in µs:

| | Second form, 8 libraries | **Third form, 0 to 50 libraries** | Today |
| --- | --- | --- | --- |
| **an owner that opens nothing** | 215 more | **63 to 64 in all, the same for any number.** 25 of it, number and link, is paid today: **38 to 40 more** | 556 to 574 |
| with 1 first opening | | 117 to 118 | 579 to 793 for the records alone |
| with 3 | 306 to 312 | 198 | three times that |
| a library loaded and unloaded | not measured | 190 to 193, with 22 owners that have places | |

*Predicted:* at most 40 more, and the same with any number. Held, *narrowly.*

**Against the start of a program.** `RunCommand()` of an empty program, 15 times in each guest: 3.74 to 3.85 ms in one, 2.31 to 2.37 in the other. *Steady within a guest, far apart between guests, reason not known.* 40 µs are 1.0 to 1.7 %, within the limit of 5 %.

**One step further:** an owner gets not even a number at birth. It is numbered when it first opens something, or by the next loading. If neither has come, no library was loaded in its time, so a number given now is as good. *Exact in the model.* What stays at birth is one comparison: is the room still enough at the moment the task enters the system's list? Leaving that out is found (fault 9).

### Room

*This can not be avoided under H5, H6 and H8.* After an owner's birth memory may be gone. It can still open any set of the *n* loaded libraries, and each set has to be told apart. So *n* bits for it must be there by then. What was put aside before could cover some owners, but their number has no limit. **So each birth has to bring, on average, one bit for each loaded library that hands out memory.** Nobody knows at birth who will open something.

*In numbers:* 4 bytes up to 31 such libraries; the idle m68k system has 8, with all libraries open 28. *The rest of the record* (54 bytes in the model on m68k) *is no consequence of the bound.* Runs have most of it already. For tasks without an owner it is new, and how small it can be is open.

## 3. Is the third form right?

| | |
| --- | --- |
| random lives with ends broken off, against the referee | exact |
| 8 threads, 5 to 10 s, also under both sanitizers | none early, none twice, none left |
| **every order with at most two interruptions** | 9000 scenes of three actors, 48.8 million orders: none wrong |
| **every order with at most three** | 100 scenes, 8.4 million orders: none wrong |
| numbered late | the same tests: exact; 2500 scenes with two, 12 with three interruptions |
| **ten planted faults** | all found |
| entries in one hold of the lock | 19 seen; by the code at most 32, *not 16* |

[`orders`](../tests/part-2/host/orders.c) is new: three actors, and wherever the lock is given back another may go on. *It answers the lesson of fault 6, which one thread at random had missed.* Before it could be trusted it was wrong itself three times, below.

## 4. Refuted, and errors of ours

| | |
| --- | --- |
| "Who opens nothing has to pay for the search and the walk" | section 2 |
| "An owner has to be numbered at birth" | numbered late, exact |
| The explorer's first form: all orders up to a limit | *no scene came to its end, and 3 of 8 faults were found. A clean result of it had meant nothing.* Now the number of interruptions is limited, and all orders within it are played |
| Rounding the room to 32 bits in the explorer | hid that there was too little |
| Fault 6 not found in 4000 scenes | it had been planted in one of the two searches only. Then a scene made for it, and chance too, found it |
| Our first number for J, 215 µs for each program | true for that form, not for the idea |

## 5. Not shown

- Anything on AROS SMP; memory order; a real Amiga; a loading with hundreds of owners.
- More than three interruptions, more than three actors.
- How often a birth may have to try again has no bound.
- A birth broken off by `RemTask()` leaves its structure in a list: memory is lost, the list stays whole (*read, not tested*).
- Where the records live and how long: [open as before](step-5-investigation.md#3-identity-use-of-places-again-duration).
