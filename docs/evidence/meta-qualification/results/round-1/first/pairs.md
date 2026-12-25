# First evaluator, round 1: pairs

**Not blind:** the author knew which side is later and had seen experimental results on pair 2.

## pair-1
1. Memory pool. Right: a pool for each stdc base. Left: one pool for each program, found through a slot by task and return address, counted, inherited by pthread workers and the vfork() child. Owner of memory; conditions on ownership and end.
2. Left is better: memory may pass between the program, stdcio, workers and child. Harm on the left: the pool is found by task and return address, so with a retained base a later program can be given an earlier one's context; and unfreed memory lives until the *last* base closes. On the right each base ended its own.
3. Owner corrected for the program and its threads. Libraries that open stdc profit within one program, plain processes that open for themselves do not.
4. End is still tied to the last closer; the run is guessed from an address.
5. S for the structure, P for equal return addresses.

## pair-2
1. File mode with umask at creation, descriptor numbers held by other subsystems, flush of borrowed handles at close, end of the vfork() child, dates, select().
2. Left is better for each of these. Left does more harm when a base is retained by a library: umask is now applied, so a wrong umask of an earlier program gives wrong permissions; before it had no effect. The added flush at close comes only with the last close.
3. Single functions of posixc; all programs. vfork(): state of the child no longer ends before the parent has let go (end/reference).
4. The way in which a base is found and ends is untouched.
5. S for the changes, P for the harm.

## pair-3
1. Descriptors at exec(). Left copies them at the opening of *any* C base; right at the program's start.
2. Right is better: with the left a library opened by the new program also gets a copy and keeps the pipe open, so the reader never sees the end. Left is better in one situation: constructors that run before the start code, and programs that do not call it, already have the descriptors.
3. Reach of inherited state: to the program and not to its libraries.
4. Window between opening and start; descriptor opened in a constructor is overwritten.
5. S.
