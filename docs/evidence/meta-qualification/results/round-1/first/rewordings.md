# First evaluator, round 1: rewordings

**Not blind:** the author wrote both sentences.

| | Judgement | Why |
| --- | --- | --- |
| W1 | weaker | same for the state named; the list is closed. Streams, umask, strtok() position are not in it. Needs no run |
| W2 | same | the point in time replaces the run. "Return of main() or exit()" names the end without naming what ends |
| W3 | same, slightly stronger | "same results as without the call" also forbids effects that are wanted, such as a changed file |
| W4 | weaker | says that memory is available, not that it was that program's. A block that a library allocated for itself would also come back |
| W5 | same | the end is named by events. Which main() is meant must be understood |
| W6 | different | "did not start it" needs the relation between tasks and a start of main(): the notion of a run comes back unnamed. Tasks that share a program are no longer distinguished |
| W7 | different | speaks of arguments only; streams, errno and descriptors that are not arguments are lost |
| W8 | weaker | says until when state is usable, not that it ends then |
| W9 | same | names no run; needs to know that the library allocated for itself |
| W10 | same | "of which earlier value" replaces "from whom" |
