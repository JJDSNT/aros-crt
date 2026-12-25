# Report on part B

Read only. Nothing was built or run. No ranking follows from the verdicts.

## Ambiguities in the rules, and the reading chosen

1. **Failure of something not mandatory.** *Violates* is defined for "something mandatory", *partly* for something "really fulfilled in part". A non-mandatory expectation of which nothing is fulfilled has no verdict. I used *violates* (Q:T4, R:T3, R:T4, S:T4) and said so in the reasons, except in S:T4, where the unfounded part is explained.
2. **One verdict field for a divided result.** For mandatory cases a failing part decides. For *meets* I limited the reach and gave the rest its own verdict in `reach` (Q:T2). `insufficient_kind` is then filled although the main verdict is another; the same in S:T1 and S:T4.
3. **Dependence on configuration.** I counted "holds for one kind of library, fails for another" as fulfilled in part (P:T3, S:T2, S:T3).
4. **"Meets for the founded part" and "insufficient if one part cannot be judged"** pull in different directions. I applied the second only to mandatory cases. Applied everywhere, Q:T2 would be *insufficient*.

## Ambiguities in scenarios and definitions

- **T1, order of opening.** "A library that stays loaded" does not say who loaded it first. I included a library opened first by A, because the expectation is unconditional and one base for all clients is a stated fact. If only libraries opened first in B were meant, S:T1 would be *insufficient* (next point).
- **S, beginning.** A program begins with the announcement in its start code, but FACTS says that libraries are opened before that. Whether such a base was "opened in" the nested program or the outer one is not settled. The sentence on nested programs says when one stops running, not from when it runs.
- **T2, "behave as for A".** Equal treatment, or really working on B's contents? I took the second, because of condition 2 of the contract. With the first, P:T2 would be *meets*; the other verdicts would stay.
- **T2 and the library's own tables.** They overlap with T3. I counted a table that ended with A against R:T2, because the function then uses ended state of A. If T2 excludes such functions, R:T2 would be *meets*.
- **T3, library with a base per client.** The text does not restrict the library. I included those that share data through static storage; otherwise P:T3 would be *meets*.
- **Q, "a register of numbers for the whole system".** Numbers 0-2 exist in every program. The definition does not say how they are resolved.
- **Q, "a program's own base" and "a library's base".** FACTS says that in model A both share one base for `posixc`. I took the definition's distinction as given. Where the bases coincide, an allocation by the library would belong to the program alone, and Q:T3 would not hold.
- **"Whoever started it, when it returns".** For a program in a process of its own, the starter's call returns at once. Q and R do not say who then notices the end. This does not decide any of the four scenarios as I read them.
- **Q, `Exit()`** is not mentioned, unlike in R. `rom/dos/exit.c` and `runcommand.c` show that control returns to `RunCommand()`, so "when it returns" covers it.

## Wanting to give credit for something not contained

- **S:T1:** I wanted to assume that `RunCommand()` marks the nested program before its first opening. The definition names only the start code. Not credited.
- **S:T4:** I wanted to assume a fresh umask for a party that names itself. P says "fresh"; S does not. Not credited, but judged as an addition.
- **P:T3:** I wanted to assume that a library keeps one C base until it is unloaded. The definition binds data to the opening. Not credited in general.
- **Q:T2:** I wanted to resolve numbers 0-2 in the running program. Judged as an addition.
- **R:T3:** "End" could be read as merely "no longer findable", with memory left for later. The definition does not separate the two, and the data would not be findable either.

## Anything else

- The four scenarios leave some costs unseen: Q's holding of clients' results until unloading, P's disregard of the client's umask when acting for it, and what B leaves behind after `Exit()` in P and S. No verdict includes them.
- Limited confidence stands where a verdict depends on one of the readings above.
- **Isolation:** for part B I read only files in the work folder. A helper script that wrote the JSON was put in the scratchpad directory above it and then removed. My environment also contains the owner's message and project instructions already reported in part A; the message speaks of scope, coverage and reach, as `RULES.md` does. I took the rules from `RULES.md` only.
- I had written part A before; its vocabulary (attribution, reach, holding) may have influenced this part.
