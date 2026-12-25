# Author's draft of the space, before the evaluators' answers

## Four things that a call or an event can ask for
1. USE BY HANDLE: something arrives that names the object: block, FILE, descriptor number, locale object.
2. USE OF AMBIENT STATE: nothing arrives: umask, errno, locale, directory, variables, stderr, handlers.
3. CREATION: a new object: malloc, open, atexit, thread. Whose will it be?
4. AN END: somebody is over. What goes, who notices, who does it?
Our alternatives RUN, DECLARED, OPENER, PROCESS give one answer to all four. Nothing forces that.

## Responsibilities (candidates for independent)
R1 assignment at creation: execution | calling module | client named by caller | process | kind of state | joint (client and library: goes when both are gone) | nobody (until freed)
R2 reach by handle: table/pool of the base called (today) | the object knows its place (provenance in block header; number known system-wide, fd.library has such a registry) | translated by the client
R3 reach of ambient state: base that arrives | task's binding | link from creator | explicit context | copy in module
R4 noticing the end: last user | end code | whoever started it | end of process or task | the next beginning | unloading | several together, the first counts
R5 doing the end: in the ending process | by whoever notices | deferred; two ends: unfindable, gone; order against destructors
R6 start content: fresh | inherited | copied | at opening, declaration, first use
R7 deviation from the default: none | statement at opening | statement at use | hand-over | group membership
R8 protection against other tasks
R9 identity: what R1, R3, R4 mean by "the same party". Not a mechanism, but they must agree. Today: base (return address), errno (slot only), memory context (task and return address), locale (context) use different ones.

## Dependencies expected
- R2 independent of R1 if the object knows its place. Then a descriptor does not separate designs, and free() works whoever owns the block. What remains of AQ-07 is only: who cleans up when nobody frees.
- R1 -> R4: the party decides which event counts, not how it is noticed.
- R3 needs a binding that is put back after nesting and callbacks. R1 by execution needs the same binding; R1 by module does not.
- Clean start (R6) does not need a noticed end; external effects do.
- R4 by last user cannot serve a party that ends by event (condition 3).
- R7 needed for every default, since no default is right for all silent calls.
- R9 is the coupling.

## Asymmetry for silent creation in a library
client's: cache dies in use. library's: client's block dies when the library is unloaded, else waste. joint: neither dies; waste while library stays. nobody: never dies; waste for ever.
So "no rule serves both" holds for full service, not for safety.

## Questions: before / by the confrontation
before: scope of silent libraries (which failures are inadmissible: safety or also promptness); may AROS outside the C libraries take part; does an existing sign count as hand-over.
by the confrontation: AQ-12, detection, cost, identity.
