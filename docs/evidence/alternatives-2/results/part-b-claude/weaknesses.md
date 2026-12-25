# Weaknesses side by side (written before the verdicts)

L is the library, A the earlier or outer program, B the later or inner one. Read only; nothing was run.

## Per design

| | P | Q | R | S |
| --- | --- | --- | --- | --- |
| **T1** | None for the listed state: each side changes only state behind its own base. B's leavings after `Exit()` stay behind B's bases. | None for the listed state. Depends on "running" being switched at start and return; both are stated. | As Q. | If A opened L first and L has one base, L stays bound to A. When B calls L, everything for which nothing is passed goes to A. Also: C state begins at the announcement, but bases are opened before it. `Exit()` skips the end announcement. |
| **T2** | L looks for B's number or memory behind L's own base. It failed for A in the same way. | Numbers 0, 1, 2 occur in every program; how a system-wide register tells them apart is not said. | B's objects are found. What L had set up for itself during A went with A. | With one base opened in A, L looks for B's objects in the state of the ended A. A's own objects were found there. |
| **T3** | Data is tied to one *opening* of the C library. If L opens it once per client, A's close takes the data. | Data is held until L is unloaded: growth, not loss. | L's data belongs to A and goes at A's end. | L's data belongs to the program in which L's base was opened; if that was A, as R. A new L can name itself. |
| **T4** | None: own state, begins fresh. The reverse cost lies outside T4: a file that L makes *for* a client ignores the client's umask. | L's own file gets the running program's umask. | As Q. | L's own file gets the umask of the program in which L was opened. A new L can name itself, but its initial umask is not stated. |

## Same structure

1. **"L acts for itself" is not known.** *Harmed:* L and its later clients. *Would supply it:* a mark, a named party, or a rule giving L an owner of its own.
   - R:T3, R:T2 (L's tables), S:T3 (L opened in A): a private object is given to a program that ends first.
   - Q:T4, R:T4, S:T4: a private action uses a program's umask.
   - Q escapes this for *objects* by joint ownership, but not for *state for which nothing is passed*. Hence Q:T3 and Q:T4 differ although the missing information is the same.
2. **The answer is fixed when a base is opened, although the client changes with each call.** *Harmed:* in S:T1 the outer program, in S:T2 the later client. *Would supply it:* determining the party at the call.
3. **A passed object is sought behind the called base, not where it was made.** P:T2 and S:T2. *Harmed:* the client that passes it. *Would supply it:* origin in the object, or a register.
4. **The holder of the data lives as long as an opening, not as long as L.** P:T3 (C library opened per client) and S:T3 (opened in A). *Harmed:* later clients. *Would supply it:* a holder belonging to the module and ended by its unloading.

## Only alike

- **P:T2 and S:T2.** In P the search leads to L's own live state and fails for A and B equally. In S it leads to A's state, works for A, fails for B, and may touch ended state. Structure 3 is shared; structure 2 is present only in S.
- **P:T4 and S:T4.** Both use the state behind the base. In P that is L's own; in S, without a name, a program's.
- **Q:T4/R:T4 and S:T4.** The same information is missing. But in Q and R the *caller at the time* decides, in S the *program that opened L*. In S the result can stay wrong for all later callers.
- **`Exit()` in P, S and in Q, R.** In all four A's state survives. In P and S B's end goes unnoticed and B's state remains. That is a weakness for condition 3, not for T1.
- **Q:T3 and P:T3 with one long-lived opening.** Both keep the data, Q by joint ownership, P by the opening that L still holds.
