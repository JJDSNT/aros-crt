# The contract against which is judged

The AROS C libraries keep *state* for the programs and libraries that use them: memory, streams, descriptors, errno, locale, exit functions and so on.

**Words.** A *run* is one execution of a program's main code, from its start to its end, in whatever processes it uses. The *responsible* is the party whose state it is and who decides about its end. *Findable*: a call can still reach the state.

## Conditions

1. Every kind of state has one responsible at any time, and it is known from what this follows.
2. Code that acts for a client reaches that client's contents, at the time of the call.
3. What is promised to a run does not depend on whether others have let go.
4. State is findable only while it is ready.
5. What another task or process may do to state, and in whose context cleanup runs, follows a rule.
6. For each kind of state it is fixed whether it starts fresh or inherited, and from whom.

## Principles

1. One responsible at any time. It may be a group, never nobody and never two.
2. The responsible follows from the nature of the state; where that does not settle it, from its creation. It changes only by an act of the present one.
3. The kind of responsible decides the end. What runs ends by an event, what is used ends by disuse.
4. There are two ends: no longer findable, and gone. The first is due at the event. The second may come later, never before the last use.
5. What acts outside (locks, current directory, unwritten output) ends at the event itself.
6. Running somewhere says nothing about owning, except for state that is defined by the thread or process.

## Whose is what, where a text settles it

| State | Responsible | Text |
| --- | --- | --- |
| allocated memory, streams, global locale, signal handlers, exit functions, random sequence | program | C |
| descriptors, umask, user ids | program | POSIX |
| errno, a thread's locale, signal mask | thread | C11, POSIX |
| file lock | the open file | documentation of `flock()` |
| current directory, environment | in dispute: program (POSIX), DOS process (AROS) | - |
| exit functions of a library, memory that a library allocates | not settled by a text | - |

**AmigaDOS.** `RunCommand()` runs a program in the calling process. `Exit()` ends a program at once; its documentation announces that libraries are not closed and memory is not freed.
