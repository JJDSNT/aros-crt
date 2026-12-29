# `exit()`, `_exit()` and `abort()` in a library: an experimental policy

2026-12-29. **This is what the first experimental release does. It shows our direction. It is not an approved contract, and it is not qualified.** The owner decided to include it so that others can judge it. Ground: [slice 4](slice-4-libraries.md#5-abort-which-execution-who-says-so-who-ends-it). [Test](../tests/part-2/abrt.c), [output](evidence/part-2/ending-a-program.txt).

## 1. The question

C says that these functions end *the program*. A loaded library in AROS is not a program: it works for many, one after the other, in their tasks. **Which program is meant when a library calls them, may it be ended, and by whom?** C does not say, and AROS says "must not be used in a shared library".

## 2. What AROS does today

It takes the program from the *base* through which the call was made. The answer then depends on the way the call takes:

| Called in a library, for a program | Unchanged AROS |
| --- | --- |
| `exit(3)` | **the whole system stops** |
| `abort()` | a requester; once it is answered, **the whole system stops** |
| `_exit(4)` | **the program ends, with 4** |

The third goes through `posixc`, whose base belongs to the program, the first two through the library's own `stdc`. *So one question has two answers already, and one of them is ours.* We do not claim that this was intended.

## 3. The policy

1. **"The program" is the one for which the library is working** in that call. `task.resource` says which.
2. **It ends by its own exit point,** as if it had made the call itself: its exit functions run after `exit()`, not after `_exit()` or `abort()`; its handler for `SIGABRT` is asked, if the library has none. A program without a C library ends by `Exit()` of `dos`.
3. **In a thread of the program, the program's result is that of the call.** `main()` can not be stopped where it stands. It is asked to break, and what it returns later does not count.
4. **If the library works for itself,** there is no program to end. Then everything is as in unchanged AROS: the system stops. *That is not a good answer, only not a new one.*

**Who does what:** `task.resource` tells the fact; `stdc` decides what the call means; the program's own startup code, or `dos`, carries out the end. Nothing was added to `task.resource` or `dos` for this.

## 4. Why, and how sure

*For whom* a library works only tells **which** program is meant. **Whether** it may be ended has to come from the call itself.

| | Ground | How strong, in our view |
| --- | --- | --- |
| `abort()` | the caller states that going on is not safe | the stronger case |
| `exit()`, `_exit()` | the caller states that the program is *finished*. A library does not know that about its client | **weaker.** For it: on Unix systems a shared library's `exit()` ends the process, and ported code may expect it *(general knowledge, no survey of ours)*, and `_exit()` does it already |

**The other reading** is that a library must not do this at all. It stays possible. *Then the call should be refused in a way that does not stop the system.*

## 5. Results

Hosted x86_64, one CPU, one run each.

| | Unchanged | Experiment |
| --- | --- | --- |
| `exit(3)` in the program | 3, exit functions run | the same |
| `exit(3)` in a thread of it | **0**, exit functions run | **3**, exit functions run |
| `exit(3)` in a library, for the program | **the system stops** | **3**, exit functions run |
| the same, in a thread of the program | **the system stops** | **3**, exit functions run |
| `_exit(4)` in the program, in a library | 4, no exit functions | the same |
| `_exit(4)` in a thread, or in a library called by it | **0, exit functions run** | **4, none run** |
| `abort()` in the program | 20, no exit functions | the same |
| `abort()` in a thread | **0, exit functions run** | **20, none run** |
| `abort()` in a library, for the program | requester, then **the system stops** | requester, then **20**, none run |

In every case of the experiment another program could use the same library afterwards. `exit(3)` in a library was also right on m68k, native PC and AArch64.

**What can differ for programs that worked:** a program whose *thread* calls one of the three now returns that code, where it returned what `main()` gave. After `_exit()` and `abort()` in a thread its exit functions no longer run.

## 6. Open, and where we ask for judgement

1. **May a library end its client at all?** The same answer for the three, or `abort()` only?
2. **What the library held:** a lock stays held, work half done stays so. Should a library be able to say "not now", or to clean up?
3. **The library stays open** if the program had opened it by hand, as after any `Exit()` today.
4. **A library that works for itself,** its own thread or its setting up: what should happen instead of a stop of the system? A library's own handler for `SIGABRT` can end just that thread, today already.
5. **`main()` that does not listen to the break** goes on for as long as it likes. C expects the end at once. AROS has no safe way to do that from outside.
6. **Exit functions run while the library's call is still open,** below them on the stack. We have not tried an exit function that calls the same library again.
7. Signals other than `SIGABRT` still ask the library's own table.

*Known programs or libraries that rely on one or the other behaviour would help most.*
