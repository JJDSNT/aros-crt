# Report

## Ambiguities and the reading chosen

- **C01**: "memory" may include what the staying library allocates for its clients. The contract does not settle this; listed as undetermined.
- **C02**: the title and the situation name unwritten data and memory, the expected column only handlers and exit functions. Judged by the expected column. Whether destructors count as exit functions is open.
- **C03**: "wholly usable" read as: usable in every task that may open it again, not only in fresh ones.
- **C04**: "the change" is not defined, and the binaries are missing.
- **C05**: "locale" read as both the global one (program) and the thread's (thread). Only the second fails. With the global one alone the finding would not hold. The violation does not need the staying library that the situation names.
- **C06**: the expected text runs two sentences together ("nothing lost This holds for a library that this program opens"). It leaves open whether a library that was already loaded counts. Not repaired; both readings are given. The judgement holds under both, because of the case after a nested program.
- **C08**: "others" may mean other children of the grandparent or any process.
- **C09**: any module, or only the C libraries.
- **C10**: "C functions" read as including the functions of libpthread. Without them only the path buffers of plain tasks remain, whose growth is bounded by reused task addresses.
- **C13**: "as documented for each": no document is in the folder.
- **C15**: "a library" read as any library built in a way that the generator allows. If only the ported libraries in the folder count (zlib), I found no break.
- **RULES.md section 3**: "admissible needs a ground" does not say whether the default behaviour of a tool is a sufficient ground when no concrete module of that kind is in the folder. I took it as sufficient (C12, C15), and marked C15 as limited.

## Where a rule pushed towards a verdict that I find doubtful

- **C14**, and partly **C09** and **C13**: the source looks defective, but one precondition (compiler flags, creating process, order of loading) could not be established, so the rules lead to *insufficient*. The word does not show how close these are to a violation; the paths are therefore described.
- **C15** is the opposite: *violates* because a permitted way of building fails, although the only example at hand works.
- **C05** and **C11**: one element of a list decides the verdict, although most of the list is preserved. The lists *violated* and *preserved* carry this.
- C09 and C15 rest on similar preconditions about modules that are not in the folder, and I came to different verdicts. In C15 the contents of the preconditions are named by the source (posixc_startup.c:16, generator default); in C09 the module that leaves the values was missing. A reader may draw this line elsewhere.

## Not judged, and why

- C04: no binaries, no statement of what is installed. C13: the Workbench side is missing. C14: compiler flags are missing. C09: see the case.
- Frequencies: no evidence for any case.
- The assembler stubs `aros/<cpu>/genmodule.h` (they make a library's base the current one on a call) are not in the folder. C10, C12, C15 and the pair rely on their described behaviour (BACKGROUND.md).
- C05, C06, C11: they hold only if nothing saves the task storage around `RunCommand()`. The code for that exists (`rom/task/task_execfuncs.c`, `NewStackSwap()`), but its installation is under `#if (0)` (`rom/task/task_init.c:86-88`). I noticed this code late and checked these cases again because of it. The kernel's own `NewStackSwap()` is not in the folder.
- C03: which old slot number is given to which variable depends on link order.

## Material and surroundings

- Files read outside the folder: none deliberately. No network, no helper agents, nothing built or run from the sources. My own small Python helper wrote `judgements.json`; it was removed.
- The environment showed me other information that I did not use: global instructions and those of a repository about the AROS C runtime (AGENTS.md with working principles), the titles of its last commits, and a message in Portuguese about a new check of these rules (treatment of *partly*, two rules, six open decisions, number of judgements). They name no result for a case. I cannot exclude that knowing of such a check influenced me.
- My work was interrupted once by a compression of the conversation; the first seven judgements were made before it, and I continued from a summary of my own notes. The sources of these seven were not read again in full.
- The shell shortened some long outputs and stored the full text outside the folder; I did not open those files but read the places again in parts.
- Some line numbers are approximate, above all in C01, C02, C07 and C08 and where "about" is written.
