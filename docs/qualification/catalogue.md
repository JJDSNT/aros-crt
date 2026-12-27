# Catalogue of qualification scenarios

> Written by `render.py` from [catalogue.tsv](catalogue.tsv). Do not edit. Purpose, rules and findings: [architectural qualification](../qualification-suite.md). Questions: [AQ](questions.md). Review of every expectation: [record](../evidence/expectation-review/README.md).

Numbers carry no meaning, tags are open, and a scenario may have several. Nothing here has been run as qualification: "present system" says what experiments, reports or the source tell, not a verdict of this suite.

**Above all scenarios:** [compatibility of behaviour](../behavioural-compatibility.md), an invariant. Legitimate behaviour that no scenario names is covered too, so passing the catalogue does not show it.

## Counts

| Role | Meaning | Scenarios |
| --- | --- | --- |
| `fault` | known or predicted fault must be gone | 44 |
| `keep` | legitimate behaviour must stay | 38 |
| `workaround` | consumer works without its workaround | 5 |
| `bound` | outside the contract; must not harm others | 2 |
| `decide` | need is real, expectation is not settled | 18 |

| Expectation | Meaning | Scenarios |
| --- | --- | --- |
| `grounded` | strong or medium foundation outside our own conditions | 61 |
| `assumption` | weak foundation, or only ours; may guide, may not decide | 20 |
| `open` | not determined | 25 |
| `withdrawn` | no longer a scenario | 1 |

| Class for acceptance | Meaning | Scenarios |
| --- | --- | --- |
| `mandatory` | guarantee; a violation excludes a solution | 57 |
| `conditional` | mandatory where the stated condition holds | 3 |
| `preserve` | present behaviour with known users; may be lost only by a decision | 5 |
| `proposed` | would be mandatory; waits for a decision | 13 |
| `quality` | measured, no limit yet | 2 |
| `unresolved` | reported, not judged | 21 |
| `trial` | consumer without its workaround; evidence, no verdict | 5 |
| `withdrawn` | not used | 1 |

| Present system | Meaning | Scenarios |
| --- | --- | --- |
| `failed` | seen failing in an experiment or an observed port | 30 |
| `reported` | failure reported upstream | 3 |
| `predicted` | failure predicted from the source, not run | 15 |
| `held` | seen holding in a run of ours | 6 |
| `unknown` | nothing run by us | 53 |

| Coverage | Meaning | Scenarios |
| --- | --- | --- |
| `test` | an upstream test checks it | 21 |
| `part` | a test checks part of it | 15 |
| `internal` | a test checks it by internals | 1 |
| `probe` | only our experiments | 20 |
| `none` | nothing | 50 |

Role against coverage:

| | `test` | `part` | `internal` | `probe` | `none` |
| --- | --- | --- | --- | --- | --- |
| `fault` | 10 | 5 | 1 | 12 | 16 |
| `keep` | 11 | 10 | 0 | 2 | 15 |
| `workaround` | 0 | 0 | 0 | 1 | 4 |
| `bound` | 0 | 0 | 0 | 2 | 0 |
| `decide` | 0 | 0 | 0 | 3 | 15 |

## By tag

| Tag | Scenarios |
| --- | --- |
| `abnormal` | [008](#qa-008) [009](#qa-009) [063](#qa-063) [085](#qa-085) |
| `binary` | [088](#qa-088) [089](#qa-089) [102](#qa-102) |
| `build` | [041](#qa-041) [098](#qa-098) |
| `callback` | [101](#qa-101) |
| `client` | [042](#qa-042) [043](#qa-043) [044](#qa-044) [045](#qa-045) [046](#qa-046) [047](#qa-047) [048](#qa-048) [049](#qa-049) [050](#qa-050) [051](#qa-051) [052](#qa-052) [101](#qa-101) |
| `compat` | [088](#qa-088) [089](#qa-089) [090](#qa-090) [097](#qa-097) [102](#qa-102) |
| `concurrency` | [046](#qa-046) [074](#qa-074) [079](#qa-079) [080](#qa-080) [081](#qa-081) [082](#qa-082) [083](#qa-083) [102](#qa-102) [104](#qa-104) |
| `cost` | [007](#qa-007) [037](#qa-037) [061](#qa-061) [099](#qa-099) [104](#qa-104) |
| `cxx` | [058](#qa-058) [059](#qa-059) [103](#qa-103) |
| `descriptors` | [021](#qa-021) [023](#qa-023) [026](#qa-026) [043](#qa-043) [081](#qa-081) [105](#qa-105) |
| `directory` | [004](#qa-004) [013](#qa-013) [032](#qa-032) |
| `driver` | [062](#qa-062) [068](#qa-068) |
| `end` | [004](#qa-004) [005](#qa-005) [006](#qa-006) [007](#qa-007) [022](#qa-022) [030](#qa-030) [035](#qa-035) [036](#qa-036) [057](#qa-057) [065](#qa-065) [067](#qa-067) [077](#qa-077) [080](#qa-080) [084](#qa-084) [103](#qa-103) [107](#qa-107) |
| `environment` | [017](#qa-017) [018](#qa-018) [033](#qa-033) |
| `errno` | [025](#qa-025) [045](#qa-045) |
| `exec` | [019](#qa-019) [020](#qa-020) |
| `expunge` | [011](#qa-011) [012](#qa-012) [013](#qa-013) [106](#qa-106) |
| `failure` | [064](#qa-064) |
| `group` | [066](#qa-066) [067](#qa-067) [092](#qa-092) |
| `handover` | [068](#qa-068) [069](#qa-069) [070](#qa-070) |
| `hosted` | [071](#qa-071) |
| `identity` | [040](#qa-040) |
| `inherit` | [015](#qa-015) [019](#qa-019) |
| `isolation` | [073](#qa-073) [105](#qa-105) [106](#qa-106) |
| `keys` | [038](#qa-038) [039](#qa-039) |
| `library` | [011](#qa-011) [012](#qa-012) [013](#qa-013) [042](#qa-042) [043](#qa-043) [044](#qa-044) [045](#qa-045) [046](#qa-046) [047](#qa-047) [048](#qa-048) [049](#qa-049) [050](#qa-050) [051](#qa-051) [052](#qa-052) [053](#qa-053) [054](#qa-054) [055](#qa-055) [056](#qa-056) [057](#qa-057) [058](#qa-058) [059](#qa-059) [060](#qa-060) [061](#qa-061) [062](#qa-062) [063](#qa-063) [064](#qa-064) [065](#qa-065) [087](#qa-087) [092](#qa-092) [093](#qa-093) [094](#qa-094) [098](#qa-098) [101](#qa-101) [105](#qa-105) [106](#qa-106) |
| `lifetime` | [052](#qa-052) |
| `locks` | [005](#qa-005) |
| `memory` | [007](#qa-007) [027](#qa-027) [044](#qa-044) [053](#qa-053) [066](#qa-066) [082](#qa-082) |
| `nested` | [010](#qa-010) [076](#qa-076) |
| `order` | [078](#qa-078) [103](#qa-103) |
| `own` | [053](#qa-053) [054](#qa-054) [055](#qa-055) [056](#qa-056) [057](#qa-057) [058](#qa-058) [059](#qa-059) [060](#qa-060) [105](#qa-105) |
| `paths` | [049](#qa-049) |
| `permissions` | [002](#qa-002) [029](#qa-029) [055](#qa-055) |
| `portability` | [091](#qa-091) |
| `process` | [034](#qa-034) [072](#qa-072) [073](#qa-073) [083](#qa-083) [086](#qa-086) [096](#qa-096) |
| `reference` | [086](#qa-086) [087](#qa-087) |
| `run` | [001](#qa-001) [002](#qa-002) [003](#qa-003) [004](#qa-004) [005](#qa-005) [006](#qa-006) [007](#qa-007) [008](#qa-008) [009](#qa-009) [010](#qa-010) [011](#qa-011) [014](#qa-014) [015](#qa-015) [016](#qa-016) [017](#qa-017) [018](#qa-018) [069](#qa-069) [070](#qa-070) [071](#qa-071) [072](#qa-072) [073](#qa-073) [074](#qa-074) [075](#qa-075) [076](#qa-076) [077](#qa-077) [102](#qa-102) [106](#qa-106) |
| `sequence` | [001](#qa-001) [002](#qa-002) [003](#qa-003) [008](#qa-008) [009](#qa-009) [047](#qa-047) |
| `shell` | [016](#qa-016) |
| `start` | [003](#qa-003) [015](#qa-015) [020](#qa-020) [060](#qa-060) [064](#qa-064) [075](#qa-075) [078](#qa-078) [079](#qa-079) |
| `streams` | [001](#qa-001) [006](#qa-006) [012](#qa-012) [028](#qa-028) [042](#qa-042) [048](#qa-048) [054](#qa-054) [077](#qa-077) [084](#qa-084) [097](#qa-097) |
| `task` | [014](#qa-014) [050](#qa-050) [056](#qa-056) [085](#qa-085) [095](#qa-095) |
| `trial` | [092](#qa-092) [093](#qa-093) [094](#qa-094) [095](#qa-095) [096](#qa-096) |
| `vfork` | [021](#qa-021) [022](#qa-022) [023](#qa-023) [024](#qa-024) |
| `worker` | [025](#qa-025) [026](#qa-026) [027](#qa-027) [028](#qa-028) [029](#qa-029) [030](#qa-030) [031](#qa-031) [032](#qa-032) [033](#qa-033) [034](#qa-034) [035](#qa-035) [036](#qa-036) [037](#qa-037) [038](#qa-038) [039](#qa-039) [040](#qa-040) [041](#qa-041) [100](#qa-100) [107](#qa-107) |

## Scenarios

### QA-001

**A program after one whose library stayed loaded writes to its own output**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, streams |
| Origin | R0 hold-*, shell; OpenAL F1; Inference 0029 (experiment) |
| Need | Every program starts with the streams it was given |
| Conditions | 1, 3 |
| Situation | Program A, output to file 1, uses a library that stays loaded. A ends. Program B runs in the same process, output to file 2 |
| Expected | All of B's output is in file 2, none of it lost; file 1 has only A's; B ends |
| Basis | `grounded`, strong, N,S: C: standard streams at startup; Shell redirection |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: r0:hold-*; r0:shell; openal:client base; q1:T01a T01b; q2:T01c |

### QA-002

**A program after one whose library stayed loaded has the default umask and its own user ids**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, permissions |
| Origin | R1; heir umask; OpenAL F2 (experiment) |
| Need | Permissions do not depend on who ran before |
| Conditions | 1, 3, 6 |
| Situation | Program A sets umask 077, changes its ids, uses a library that stays loaded, and ends. Program B runs in the same process |
| Expected | B does not have A's umask or ids. (Today a program starts with 022.) |
| Basis | `grounded`, medium, N,C: POSIX: inherited from the parent process, and A is not B's parent |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: r0:heir umask; r1:sequence; q1:T02 |

### QA-003

**A program after one whose library stayed loaded has the start state that C prescribes**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, start |
| Origin | promises 2.1; R1 (source read) |
| Need | A defined beginning |
| Conditions | 3, 6 |
| Situation | A sets locale, signal handlers, exit functions, errno and a strtok() position, uses a library that stays loaded, and ends. B runs in the same process |
| Expected | B: locale "C", default or ignored signals, errno 0, none of A's exit functions run |
| Basis | `grounded`, strong, N: C: program startup |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: stdc:locale_native (fresh program only); q5:T19 |

### QA-004

**The Shell is back in its directory after a program, also if a library stayed**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, directory |
| Origin | promises 2.1, prediction (source read) |
| Need | What acts outside ends with the program |
| Conditions | 3 |
| Situation | A calls chdir(), uses a library that stays, ends |
| Expected | The Shell's directory is as before A |
| Basis | `grounded`, strong, D: autodoc of chdir() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `part`: posixc:chdir (without a retained base) |

### QA-005

**File locks end with the program, also if a library stayed**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, locks |
| Origin | promises 2.1, prediction (source read) |
| Need | What acts outside ends with the program |
| Conditions | 3 |
| Situation | A locks a file with flock(), uses a library that stays, ends |
| Expected | Another program gets the lock at once |
| Basis | `grounded`, strong, D: autodoc of flock() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `part`: posixc:flock_description (without a retained base) |

### QA-006

**Files are closed and data written when the program ends, also if a library stayed**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, streams |
| Origin | promises 2.1 (source read) |
| Need | What acts outside ends with the program |
| Conditions | 3 |
| Situation | A writes with stdio, does not close the file, uses a library that stays, ends |
| Expected | The file is complete, and can be deleted or renamed |
| Basis | `grounded`, strong, N,D: C: exit() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-007

**Memory not freed by a program comes back**

| | |
| --- | --- |
| Role, tags | `fault`; run, end, memory, cost |
| Origin | R0 growth-*, leak-*; R1 pool (experiment) |
| Need | Many commands do not fill the memory |
| Conditions | 1, 3 |
| Situation | Many programs in one process, each leaves memory unfreed; the first uses a library that stays |
| Expected | When a program has ended, the memory that it left is back, also that of the first one, and also while the library stays. What the system and libraries keep for themselves is told apart, and does not grow with the number of programs |
| Basis | `grounded`, strong, D: autodoc of malloc() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-13 |
| Coverage | `test`: r0:growth-*; r1:pool; q1:T03a T03b |

### QA-008

**A program after one that left through Exit()**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, abnormal |
| Origin | R1 exitonly, exit (experiment) |
| Need | One program's way out does not harm the next |
| Conditions | 3 |
| Situation | A sets umask and locale, allocates, leaves by dos.library Exit(). B runs in the same process |
| Expected | B has a clean start state. A's own losses are allowed |
| Basis | `grounded`, strong, N,D: C for B; autodoc of Exit() for A |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-15 |
| Coverage | `probe`: r1:exitonly; r1:exit |

### QA-009

**A program after one that opened a CRT library and never closed it**

| | |
| --- | --- |
| Role, tags | `fault`; run, sequence, abnormal |
| Origin | R1 unclosed; principles 3 (experiment) |
| Need | One program's way out does not harm the next |
| Conditions | 3, 4 |
| Situation | A opens posixc.library by hand, does not close it, ends. B runs in the same process |
| Expected | B has a clean start state |
| Basis | `grounded`, strong, N: C: program startup |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-06 |
| Coverage | `probe`: r1:unclosed |

### QA-010

**A program finds its own state after a program that it ran**

| | |
| --- | --- |
| Role, tags | `fault`; run, nested |
| Origin | R0 parent-binding; R1 nested (experiment) |
| Need | A caller goes on undisturbed |
| Conditions | 2, 3 |
| Situation | A runs B through RunCommand() or a Shell in its own process; B uses a library that stays |
| Expected | A's umask, locale, streams, errno address, handlers and exit functions are as before |
| Basis | `grounded`, medium, N,C: C, POSIX: system(); purpose of the mechanism of 2012 |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: r0:parent-binding; r1:nested; q4:T10 |

### QA-011

**Unloading a library during another program does not disturb that program**

| | |
| --- | --- |
| Role, tags | `fault`; run, library, expunge |
| Origin | R0 late-close; R1 latenested, orphan (experiment) |
| Need | Nobody's cleanup is another's fault |
| Conditions | 3, 5 |
| Situation | A uses a library, ends. B runs and causes the library to be unloaded, then goes on |
| Expected | B's state is unchanged and B ends normally |
| Basis | `grounded`, medium, N,C: C: program state; corrections of upstream |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:late-close*; r1:latenested; r1:orphan |

### QA-012

**Unloading does not touch files opened by others**

| | |
| --- | --- |
| Role, tags | `fault`; library, expunge, streams |
| Origin | heir flush (experiment) |
| Need | Nobody's cleanup is another's fault |
| Conditions | 4, 5 |
| Situation | A writes to its redirected output and ends. Another program opens a file and leaves data in the buffer. A's library is unloaded |
| Expected | After A's output is closed, nothing is done through its handle; the other program's file and buffer are untouched |
| Basis | `grounded`, medium, C: corrections of upstream; use after Close() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: r0:heir flush; q1:T04 |

### QA-013

**Unloading does not change the directory or handles of the process that causes it**

| | |
| --- | --- |
| Role, tags | `fault`; library, expunge, directory |
| Origin | contracts; prediction in the register (source read) |
| Need | Nobody's cleanup is another's fault |
| Conditions | 5 |
| Situation | A changes directory, uses a library, ends. Another process, in another directory, causes the unloading |
| Expected | That process keeps its directory, handles and IoErr() |
| Basis | `assumption`, weak, V: condition 5 |
| Class | `proposed` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-014

**A task that outlives its command does not reach the next command's state**

| | |
| --- | --- |
| Role, tags | `fault`; run, task |
| Origin | basis 1.3; ISSUE-0008 (source read) |
| Need | Tasks belong to the run that started them |
| Conditions | 1, 4 |
| Situation | A starts a process, ends without waiting; B runs. The process goes on calling C functions |
| Expected | B's state is unchanged, always. If the process is a legitimate user of the memory it uses, that stays valid until it ends; its calls on files that were not handed to it fail cleanly |
| Basis | `grounded`, medium, C: contract of the life of tasks (owner, 2026-12-26): E1, E2, T3 |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | AQ-10 |
| Coverage | `probe`: slots:closed |

### QA-015

**A program gets its Shell's directory, variables and redirections**

| | |
| --- | --- |
| Role, tags | `keep`; run, start, inherit |
| Origin | state 9, 11, 12; compatibility (source read) |
| Need | Ordinary use of the Shell |
| Conditions | 6 |
| Situation | CD, Set and redirection in the Shell, then a C program |
| Expected | The program sees all three |
| Basis | `grounded`, medium, D,S: AmigaDOS; C |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: dos:run_redirection; dos:runcommandredir; stdc:environ |

### QA-016

**Programs that change the Shell on purpose still do**

| | |
| --- | --- |
| Role, tags | `keep`; run, shell |
| Origin | promises 2.3 (source read) |
| Need | CD, Set, Stack, Path must work |
| Conditions | 1 |
| Situation | A program calls CurrentDir() or SetVar() of dos.library |
| Expected | The change remains in the Shell |
| Basis | `grounded`, strong, D: autodoc of chdir(), which names CurrentDir() for this |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: dos:setenv; dos:dosvartest; q1:T12 |

### QA-017

**Changes to variables by a Unix-style program do not reach the Shell**

| | |
| --- | --- |
| Role, tags | `keep`; run, environment |
| Origin | promises 2.1 (source read) |
| Need | Ported programs do not alter their caller |
| Conditions | 1, 3 |
| Situation | A program built with nix=yes calls setenv() and ends, also with a library that stayed |
| Expected | The Shell's variables are as before |
| Basis | `grounded`, medium, C: comment and code of __posixc_nixmain(); POSIX: system() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-018

**Changes to variables by other programs**

| | |
| --- | --- |
| Role, tags | `decide`; run, environment |
| Origin | promises 2.3; state 12 (source read) |
| Need | Two needs: isolation, and preparing the Shell |
| Conditions | 1 |
| Situation | A program built without nix=yes calls setenv() and ends |
| Expected | Open. Today the Shell is changed |
| Basis | `open`: POSIX against present use |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-01 |
| Coverage | `none`: stdc:environ |

### QA-019

**exec() hands on what POSIX names**

| | |
| --- | --- |
| Role, tags | `keep`; exec, inherit |
| Origin | cases 7d724426ab, 397b5dde5f, 82a2f0a406, d649ad4cd3 (upstream's correction or a text) |
| Need | Programs that start programs |
| Conditions | 6 |
| Situation | A process sets ids, umask, directory, variables, closed and open descriptors, some of them marked close-on-exec, then calls exec(), which succeeds |
| Expected | The new program finds them as set; the marked descriptors are closed |
| Basis | `grounded`, strong, N: POSIX: exec |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: posixc:exec_credentials; posixc:exec_closed_stdin; posixc:exec_empty; posixc:execl2; q4:T09 |

### QA-020

**exec() does not hand on the rest**

| | |
| --- | --- |
| Role, tags | `keep`; exec, start |
| Origin | state 14, 16 (upstream's correction or a text) |
| Need | A clean program image |
| Conditions | 6 |
| Situation | Before exec(): caught signals, exit functions, unwritten stdio data, memory |
| Expected | Handlers are default; the old exit functions do not run |
| Basis | `grounded`, strong, N: POSIX: exec |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: q4:T09 |

### QA-021

**Parent and child after vfork() share files as copies**

| | |
| --- | --- |
| Role, tags | `keep`; vfork, descriptors |
| Origin | promises 2.2; case 75ad41e574 (upstream's correction or a text) |
| Need | Shells, build tools, pipes |
| Conditions | 1, 6 |
| Situation | The child closes and duplicates descriptors, then exec() or _exit(); the parent goes on |
| Expected | The parent's descriptors are unchanged; the pipe between them works and ends |
| Basis | `grounded`, strong, D: autodoc of vfork() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:vfork_execl; posixc:vfork_context; posixc:pipe; q1:T14 |

### QA-022

**A vfork() child that only calls _exit()**

| | |
| --- | --- |
| Role, tags | `keep`; vfork, end |
| Origin | heir vfork; #2337 (experiment) |
| Need | Shells, build tools, pipes |
| Conditions | 1, 4 |
| Situation | vfork(), then _exit(7) in the child |
| Expected | The parent reads 7 and goes on |
| Basis | `grounded`, strong, D,N: autodoc of vfork(); POSIX.1-2001 |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: posixc:vfork; r0:heir vfork; q1:T14 |

### QA-023

**Pipe closed by the parent after vfork() and exec()**

| | |
| --- | --- |
| Role, tags | `fault`; vfork, descriptors |
| Origin | #1993 (upstream report) |
| Need | Shells, build tools, pipes |
| Conditions | 1 |
| Situation | The parent closes its ends of a pipe after the child has called exec() |
| Expected | close() succeeds, and the child sees the end of data |
| Basis | `grounded`, strong, D,N: autodoc of vfork(); POSIX: close() |
| Class | `mandatory` |
| Present system | `reported` |
| Open | - |
| Coverage | `none` |

### QA-024

**What a vfork() child may change before exec()**

| | |
| --- | --- |
| Role, tags | `bound`; vfork |
| Origin | contracts 5 (experiment) |
| Need | none known |
| Conditions | 6 |
| Situation | The child calls umask() and then _exit() |
| Expected | Undefined by POSIX. No harm to others is required |
| Basis | `open`: POSIX leaves it undefined |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-21 |
| Coverage | `probe`: r0:heir vfork |

### QA-025

**Every thread and task has its own errno**

| | |
| --- | --- |
| Role, tags | `fault`; worker, errno |
| Origin | cases 5b334a663a, 7b8960692b, a819b99a68, 956444232f (upstream's correction or a text) |
| Need | Errors reach the one who called |
| Conditions | 1, 2 |
| Situation | Several pthreads, plain processes and plain tasks fail in different C, stdio and posixc functions at once |
| Expected | Each reads the error of its own call |
| Basis | `grounded`, strong, N,C: POSIX; comment in __stdc_threaderrno.c |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: stdc:errno_task; posixc:open_errno; posixc:remove_errno; q1:T11; q5:T17 |

### QA-026

**Workers share the program's descriptors**

| | |
| --- | --- |
| Role, tags | `keep`; worker, descriptors |
| Origin | promises 2.2 (upstream's correction or a text) |
| Need | Threaded programs |
| Conditions | 1, 2 |
| Situation | A file opened by one thread is used by another; the first ends |
| Expected | It works, and goes on working |
| Basis | `grounded`, strong, N: POSIX: pthread_exit() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:fd_concurrent |

### QA-027

**Memory passes between threads in both directions**

| | |
| --- | --- |
| Role, tags | `keep`; worker, memory |
| Origin | #1809; case 5e23fd2970 (upstream's correction or a text) |
| Need | Threaded programs |
| Conditions | 1, 3 |
| Situation | A worker allocates and ends; the program uses, resizes and frees the block; and the reverse |
| Expected | Contents are intact, nothing is lost |
| Basis | `grounded`, strong, N,C: POSIX: pthread_exit(); comment in malloc.c |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: posixc:mempool |

### QA-028

**A stream opened by a worker survives the worker**

| | |
| --- | --- |
| Role, tags | `fault`; worker, streams |
| Origin | found while writing this catalogue (source read) |
| Need | Streams belong to the program |
| Conditions | 1, 3 |
| Situation | A worker calls fopen(), hands the FILE over and ends. The program writes and closes it. Linked in the ordinary way (one C library base for the program) and with relbases.o (one for each thread) |
| Expected | Data is complete, no memory is damaged. fflush(NULL) and exit() include the stream |
| Basis | `grounded`, medium, N: POSIX: pthread_exit() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-029

**umask() of the program holds for its workers**

| | |
| --- | --- |
| Role, tags | `fault`; worker, permissions |
| Origin | found while writing this catalogue (source read) |
| Need | Permissions chosen by the program |
| Conditions | 1, 2 |
| Situation | The program calls umask(077); a worker creates a file. Both forms of linking, as in QA-028 |
| Expected | The file has no rights for others |
| Basis | `grounded`, medium, N: POSIX: umask belongs to the process |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-030

**An exit function registered by a worker runs at the program's end**

| | |
| --- | --- |
| Role, tags | `fault`; worker, end |
| Origin | found while writing this catalogue (source read) |
| Need | Cleanup asked for by a thread |
| Conditions | 1, 3 |
| Situation | A worker calls atexit() and ends; the program ends. Both forms of linking, as in QA-028 |
| Expected | The function runs once, at the program's end |
| Basis | `grounded`, strong, N: POSIX: pthread_exit() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-031

**Locale, random sequence and signal handlers are common to the program's threads**

| | |
| --- | --- |
| Role, tags | `fault`; worker |
| Origin | found while writing this catalogue (source read) |
| Need | State of the program is common to its threads |
| Conditions | 1, 2 |
| Situation | The program calls setlocale(), srand() and sigaction() *before* it starts a worker; the worker then uses them. Both forms of linking, as in QA-028 |
| Expected | The worker sees the program's settings |
| Basis | `grounded`, medium, N: POSIX; C99 |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none`: posixc:cunit-crt-uselocale |

### QA-032

**chdir() in one thread or process of a program**

| | |
| --- | --- |
| Role, tags | `decide`; worker, directory |
| Origin | state 11 (source read) |
| Need | POSIX programs against AmigaDOS processes |
| Conditions | 1, 2 |
| Situation | One worker calls chdir(), another opens a relative name |
| Expected | POSIX: the change is common. AROS: separate for each process |
| Basis | `open`: two texts disagree |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-02 |
| Coverage | `none`: posixc:chdir |

### QA-033

**setenv() in one thread or process of a program**

| | |
| --- | --- |
| Role, tags | `decide`; worker, environment |
| Origin | state 12; abc-shell, Radicle (source read) |
| Need | POSIX programs against AmigaDOS processes |
| Conditions | 1, 2 |
| Situation | One worker sets a variable, another reads it |
| Expected | POSIX: the change is common. AROS: separate for each process |
| Basis | `open`: two texts disagree |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-02 |
| Coverage | `none` |

### QA-034

**A process created with CreateNewProc() works for the program**

| | |
| --- | --- |
| Role, tags | `keep`; worker, process |
| Origin | external survey 3 (YAM, SimpleMail) (source read) |
| Need | Most Amiga applications |
| Conditions | 1, 2 |
| Situation | Such a process uses the program's code, C memory, streams and errno; the program waits for its end |
| Expected | errno of its own; memory, descriptors and streams of the program can be used; what the C library keeps for the task is released at its end |
| Basis | `grounded`, medium, B,C: contract of the life of tasks (owner, 2026-12-26): W1, T3, N1; comments in __stdc_threaderrno.c and __fdesc.c |
| Class | `preserve` |
| Present system | `unknown` |
| Open | AQ-12 |
| Coverage | `part`: stdc:errno_task |

### QA-035

**exit() in a pthread and in a plain process**

| | |
| --- | --- |
| Role, tags | `decide`; worker, end |
| Origin | cases a819b99a68, b3951a2e03 (source read) |
| Need | Programs that end from a worker |
| Conditions | 5 |
| Situation | A worker calls exit(3) |
| Expected | pthread: the program ends with 3 and its exit functions run (POSIX). Plain process: open |
| Basis | `open`: POSIX for threads; no text for processes |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-12 |
| Coverage | `none`: posixc:stdio_closed (not this case) |

### QA-036

**A program ends while its threads wait**

| | |
| --- | --- |
| Role, tags | `keep`; worker, end |
| Origin | cases c31d3294fb, 4d9c50bf86 (upstream's correction or a text) |
| Need | Programs return to the Shell |
| Conditions | 3, 5 |
| Situation | Threads wait on a condition, a mutex, a pipe; main() returns |
| Expected | The program ends in bounded time; nothing outside the program stays locked |
| Basis | `grounded`, strong, N: POSIX: return from main() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: misc:pthreadcondexit; q5:T05 |

### QA-037

**A worker leaves nothing behind**

| | |
| --- | --- |
| Role, tags | `fault`; worker, cost |
| Origin | OpenAL F8; ISSUE-0006; cases 419ab80da2, 8186b52d69, a2ff6390c8 (experiment) |
| Need | Long-running programs |
| Conditions | 1, 4 |
| Situation | Many tasks of each kind (pthread, plain process, plain task; returning or removed) use C functions and end |
| Expected | Memory in use does not grow with their number; nothing is freed twice |
| Basis | `grounded`, medium, C: corrections of upstream |
| Class | `mandatory` |
| Present system | `failed` |
| Open | AQ-13 |
| Coverage | `probe`: keys:leak; keys:end; keys:remove; keys:process; stdc:errno_task; posixc:mempool |

### QA-038

**A new thread key reads NULL everywhere**

| | |
| --- | --- |
| Role, tags | `fault`; worker, keys |
| Origin | OpenAL F9; ISSUE-0006 (experiment) |
| Need | Libraries test for NULL |
| Conditions | 4, 6 |
| Situation | Keys are deleted and created again; the library that made them is unloaded and loaded again |
| Expected | NULL in every thread. Tasks that pthread did not create: open |
| Basis | `grounded`, medium, N,D: POSIX: pthread_key_create() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: keys:basic; keys:threads; keys:foreign; keys:reload |

### QA-039

**Key destructors for tasks that pthread did not create**

| | |
| --- | --- |
| Role, tags | `decide`; worker, keys |
| Origin | register 4 (source read) |
| Need | Cleanup of values in plain processes |
| Conditions | 1, 5 |
| Situation | Such a task sets a value and ends |
| Expected | open. Its memory must come back in any case |
| Basis | `open`: POSIX does not say whether it is a thread |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-12 |
| Coverage | `probe`: keys:foreign |

### QA-040

**pthread_self() differs between any two living tasks**

| | |
| --- | --- |
| Role, tags | `keep`; worker, identity |
| Origin | cases c7deeb0682, b0f152d67e (upstream's correction or a text) |
| Need | Locks that record their owner |
| Conditions | 1 |
| Situation | Tasks of every kind compare their identities |
| Expected | All identities differ and stay the same *within one pthread library* |
| Basis | `grounded`, strong, D: autodoc of pthread_self() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `test`: misc:pthreadselftest |

### QA-041

**How a program was linked does not decide what its threads share**

| | |
| --- | --- |
| Role, tags | `fault`; worker, build |
| Origin | found while writing this catalogue (source read) |
| Need | Same source, same meaning |
| Conditions | 1, 2 |
| Situation | The threaded scenarios above, linked in the ordinary way and with relbases.o |
| Expected | For state that a standard gives to the program: the same results |
| Basis | `grounded`, medium, N: POSIX, as QA-028 to QA-031 |
| Class | `conditional` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-042

**A library uses the FILE of its caller**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, streams |
| Origin | C:bzip2; survey 1.2 (source read) |
| Need | bz2, png and others |
| Conditions | 2 |
| Situation | A program passes its FILE to a library that works on it, then goes on using it |
| Expected | One stream, in order, for both |
| Basis | `assumption`, weak, I,C: interfaces of the ported libraries |
| Class | `preserve` |
| Present system | `unknown` |
| Open | AQ-17 |
| Coverage | `none` |

### QA-043

**A library uses the descriptor of its caller**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, descriptors |
| Origin | zlib gzdopen(); survey 1.2 (source read) |
| Need | z1, usergroup |
| Conditions | 2 |
| Situation | An interface offers an operation on a descriptor that its client presents. A client, the first or a later one, passes one and then goes on using it; also from a pthread of the program |
| Expected | The operation reaches the client's file: one file position, in order, for both. However many bases the library has |
| Basis | `grounded`, medium, I: interfaces of the ported libraries |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: q2:T08; q4:T10 |

### QA-044

**Memory passes between a program and a library**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, memory |
| Origin | promises 2.2; #1809; owner 2026-12-26 (upstream's correction or a text) |
| Need | asprintf() style interfaces |
| Conditions | 1, 2 |
| Situation | The interface of a library states that one side allocates and the other releases, in either direction. Each client, the first or a later one, does so; also from a worker |
| Expected | No damage, nothing lost, by the rule of release that the interface states. Memory released by another way than the stated one is not covered |
| Basis | `grounded`, medium, I: interfaces of the ported libraries, as QA-043; QA-027 for the program itself |
| Class | `conditional` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: posixc:mempool (bases of one program); q5:T13 |

### QA-045

**The caller reads errno after a library call**

| | |
| --- | --- |
| Role, tags | `keep`; library, client, errno |
| Origin | promises 2.2; vc4, AmiSSL (upstream's correction or a text) |
| Need | Error reporting |
| Conditions | 2 |
| Situation | A library function fails in a C function |
| Expected | errno in the caller has the value |
| Basis | `grounded`, strong, N,C: POSIX; comment in __stdc_threaderrno.c |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: q2:T17; q5:T17 |

### QA-046

**Two programs use one library at the same time**

| | |
| --- | --- |
| Role, tags | `fault`; library, client, concurrency |
| Origin | #1699; Nouveau (upstream report) |
| Need | Each client is served for itself |
| Conditions | 2 |
| Situation | Two programs with different redirection, umask and directory make overlapping calls that act for the caller |
| Expected | What each client passes, and its errno, reach the right client |
| Basis | `assumption`, weak, I: interfaces of the ported libraries, for what is passed |
| Class | `proposed` |
| Present system | `reported` |
| Open | AQ-08 |
| Coverage | `none` |

### QA-047

**A library loaded by one program serves a later one**

| | |
| --- | --- |
| Role, tags | `fault`; library, client, sequence |
| Origin | workarounds 2.2 (Mesa, IntelGMA, Nouveau); survey 1.3 (experiment) |
| Need | A library is not its first client's |
| Conditions | 1, 2, 4 |
| Situation | A loads the library and ends; B calls the same functions, from the same and from another process |
| Expected | Functions that work on what the client passes behave as for A; no state of A is used |
| Basis | `assumption`, weak, C: comment on norootrellibs in genmodule |
| Class | `proposed` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:hold-*; openal:client base; inference-0029 |

### QA-048

**A message that a library writes to stderr**

| | |
| --- | --- |
| Role, tags | `decide`; library, client, streams |
| Origin | principles 1; Mesa log; Nouveau (source read) |
| Need | Diagnostics must reach somebody |
| Conditions | 2 |
| Situation | The library reports an error, during a call and from a thread of its own |
| Expected | During a call for a client: that client's stderr. Otherwise open. Never a closed handle |
| Basis | `open`: condition 4 for the last sentence |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-08 |
| Coverage | `none` |

### QA-049

**A library opens a name given by its caller**

| | |
| --- | --- |
| Role, tags | `decide`; library, client, paths |
| Origin | state 20; gzopen() (source read) |
| Need | Names mean the same on both sides |
| Conditions | 2 |
| Situation | A client with Unix-style paths passes "/RAM/x"; one without passes "RAM:x" |
| Expected | Today both work through the shared base |
| Basis | `open`: AROS only; whether it was intended is not known |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-18 |
| Coverage | `none` |

### QA-050

**A task that a library starts on behalf of a client**

| | |
| --- | --- |
| Role, tags | `fault`; library, client, task |
| Origin | workarounds 2.1 (FreeType, Regina, SDL) (source read) |
| Need | Libraries that work in the background |
| Conditions | 1, 2 |
| Situation | The library starts a task that reads the client's file and allocates memory for it |
| Expected | It works without passing private bases, and errors are not mixed |
| Basis | `assumption`, weak, V: condition 2 |
| Class | `proposed` |
| Present system | `predicted` |
| Open | AQ-12 |
| Coverage | `none` |

### QA-051

**Libraries that use each other in one program**

| | |
| --- | --- |
| Role, tags | `keep`; library, client |
| Origin | promises 3 (tiff with jfif and z1) (source read) |
| Need | Composition |
| Conditions | 2 |
| Situation | A program uses a library directly and through another one |
| Expected | Both work on the same contents; everything is released at the end |
| Basis | `grounded`, medium, B,C: header of the test pertaskvalue.h |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: library:cunit-genmodule-relbase; library:usereltest |

### QA-052

**Pointers returned by the C library, such as from getenv(), getpwnam(), asctime()**

| | |
| --- | --- |
| Role, tags | `decide`; library, client, lifetime |
| Origin | OpenAL F4; promises 2.2 (experiment) |
| Need | Pointers returned by the C library |
| Conditions | 1, 4 |
| Situation | A caller keeps the pointer while another task or library calls the same function |
| Expected | Valid as long as C and POSIX say. How far another *client* may invalidate it is open |
| Basis | `open`: C: until the next call or change |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-08 |
| Coverage | `probe`: openal:ctxprobe env |

### QA-053

**A library's own memory outlives its clients**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, memory |
| Origin | consumers; survey 1.2 (source read) |
| Need | Caches, tables, open devices |
| Conditions | 1 |
| Situation | The library allocates for itself while called by A; A ends; B uses the data |
| Expected | Intact |
| Basis | `assumption`, weak, V: condition 1; the autodoc of malloc() speaks against it |
| Class | `proposed` |
| Present system | `unknown` |
| Open | AQ-07 |
| Coverage | `none` |

### QA-054

**A library's own files and streams outlive its clients**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, streams |
| Origin | Mesa log; workarounds 2.2 (source read) |
| Need | Logs, open data files |
| Conditions | 1, 4 |
| Situation | The library opens a file for itself while called by A; A ends; it goes on writing |
| Expected | The need is real; the expected result depends on AQ-07 and AQ-08 |
| Basis | `open`, weak, V: only condition 1 |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-07, AQ-08 |
| Coverage | `test`: q2:T07 b c |

### QA-055

**What a library creates for itself does not depend on who loaded it**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, permissions |
| Origin | OpenAL F2; #1699 (experiment) |
| Need | Predictable libraries |
| Conditions | 1, 6 |
| Situation | Loaded once by a program with umask 077 in another directory, once by a plain one; it creates a file |
| Expected | The same result in both cases |
| Basis | `assumption`, weak, V: condition 6. Which values it starts from is open |
| Class | `proposed` |
| Present system | `failed` |
| Open | AQ-08 |
| Coverage | `probe`: openal findings F2 (observed in the port) |

### QA-056

**A library's own threads go on after its clients**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, task |
| Origin | Mesa; OpenAL; Inference (source read) |
| Need | Worker pools |
| Conditions | 1, 4 |
| Situation | The library starts tasks of its own while called by A; A ends; B uses them; unloading is asked for while they live |
| Expected | They work, with the library's own memory and files. While they live, unloading is refused at once; they end before the library is unloaded |
| Basis | `grounded`, medium, V,C: contract of the life of tasks (owner, 2026-12-26): W1, W3, U1, U3 |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none`: keys:mix |

### QA-057

**Exit functions that a library registers for itself**

| | |
| --- | --- |
| Role, tags | `decide`; library, own, end |
| Origin | workarounds 2.4 (Mesa, EGL, Regina, OpenAL) (experiment) |
| Need | A library must be able to clean up |
| Conditions | 1, 5 |
| Situation | The library calls atexit(); several clients come and go; it is unloaded |
| Expected | Open. A function must not be called after its code is gone |
| Basis | `open`, weak, V,N: the autodoc of atexit() names the end of the process |
| Class | `unresolved` |
| Present system | `failed` |
| Open | AQ-04 |
| Coverage | `probe`: openal:client state |

### QA-058

**Static C++ objects of a library**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, cxx |
| Origin | OpenAL F6, F7; ISSUE-0005 (experiment) |
| Need | A library must be able to clean up |
| Conditions | 1, 5 |
| Situation | A library has static objects with constructors and destructors; several clients come and go; it is unloaded |
| Expected | Built once before use, destroyed once at unloading |
| Basis | `assumption`, weak, N: C++ ABI: destructors when a shared object is unloaded |
| Class | `proposed` |
| Present system | `failed` |
| Open | AQ-04 |
| Coverage | `probe`: openal:client state; openal:client finalize |

### QA-059

**C++ exceptions inside a library**

| | |
| --- | --- |
| Role, tags | `fault`; library, own, cxx |
| Origin | OpenAL F5; ISSUE-0005 (experiment) |
| Need | C++ libraries |
| Conditions | 4 |
| Situation | A function throws and catches inside the library, for several clients in turn, and after a reload |
| Expected | Caught every time |
| Basis | `grounded`, medium, N: C++ |
| Class | `conditional` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: openal:client throw; cplusplus:exception (program) |

### QA-060

**A library loaded again starts afresh**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, start |
| Origin | R0 method; openzfs; ISSUE-0006 reload (experiment) |
| Need | Update and recovery |
| Conditions | 4, 6 |
| Situation | Load, use, unload, load again, with a client task that lives on |
| Expected | Nothing of the first load is seen |
| Basis | `assumption`, weak, V,C: condition 6 |
| Class | `proposed` |
| Present system | `unknown` |
| Open | - |
| Coverage | `probe`: posixc:random_state_release; keys:unload; keys:reload |

### QA-061

**A library that needs no state prolongs nobody's**

| | |
| --- | --- |
| Role, tags | `fault`; library, cost |
| Origin | survey 1.1 (28 of 49 modules) (source read) |
| Need | strlen() costs no program its memory |
| Conditions | 1, 3 |
| Situation | A uses much memory and a library that calls only string functions, and ends |
| Expected | A's memory is available again while the library stays |
| Basis | `grounded`, strong, D: autodoc of malloc() |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: r0:growth-freetype2 |

### QA-062

**C functions from a task without a client**

| | |
| --- | --- |
| Role, tags | `decide`; library, driver |
| Origin | survey 1.2; radeonsi; ACPICA (source read) |
| Need | Drivers, interrupts' helper tasks |
| Conditions | 1 |
| Situation | A task that is no DOS process calls time, memory, formatting, a log |
| Expected | Which functions are guaranteed is open |
| Basis | `open`: no text |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-19 |
| Coverage | `none`: stdc:errno_task (task of a program) |

### QA-063

**exit() or abort() is reached inside a library**

| | |
| --- | --- |
| Role, tags | `decide`; library, abnormal |
| Origin | workarounds 2.4; bz2, png, jfif defaults (source read) |
| Need | A library reports a fatal error |
| Conditions | 5 |
| Situation | A default error handler calls exit() for one client while another uses the library |
| Expected | The other client is not harmed. What happens to the caller is open |
| Basis | `open`: excluded by the autodoc; the need remains |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-05 |
| Coverage | `none` |

### QA-064

**Opening a library fails half way**

| | |
| --- | --- |
| Role, tags | `fault`; library, start, failure |
| Origin | cases 27865beb26, 2bcbac322e, d649ad4cd3 (upstream's correction or a text) |
| Need | Errors at the start leave no trace |
| Conditions | 4 |
| Situation | A dependency is missing or memory runs out at each step of opening |
| Expected | The open fails, everything is released, a second attempt works, other clients notice nothing |
| Basis | `grounded`, medium, C: corrections of upstream; OpenLibrary() returns NULL |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-065

**Libraries that hold each other are released**

| | |
| --- | --- |
| Role, tags | `fault`; library, end |
| Origin | case 7c52cd0353 (upstream's correction or a text) |
| Need | Unloading works |
| Conditions | 1 |
| Situation | A program uses posixc and usergroup and ends |
| Expected | posixc.library and usergroup.library can both be unloaded |
| Basis | `grounded`, medium, C: correction and test of upstream |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `internal`: posixc:usergroup_release (counts opens) |

### QA-066

**Memory passes between modules that different programs loaded**

| | |
| --- | --- |
| Role, tags | `fault`; group, memory |
| Origin | workarounds 2.3 (Mesa) (source read) |
| Need | Drivers in several modules |
| Conditions | 1 |
| Situation | Module 1 is loaded by A, module 2 by B; both programs end; a block of one is freed by the other |
| Expected | The need is real; the expected result is open |
| Basis | `open`, weak, V: only condition 1 |
| Class | `unresolved` |
| Present system | `predicted` |
| Open | AQ-07, AQ-09 |
| Coverage | `none` |

### QA-067

**The end of a group of modules**

| | |
| --- | --- |
| Role, tags | `decide`; group, end |
| Origin | principles 4 (source read) |
| Need | Drivers in several modules |
| Conditions | 1 |
| Situation | All modules of the group are unloaded, in any order |
| Expected | Common state is released with the last one. How the group is known is open |
| Basis | `open`: principle 3 |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-09 |
| Coverage | `none` |

### QA-068

**A driver stays after the program that started it**

| | |
| --- | --- |
| Role, tags | `keep`; handover, driver |
| Origin | IntelGMA; SDL and Cocoa display drivers (source read) |
| Need | Display drivers |
| Conditions | 1, 3 |
| Situation | A program installs a driver that uses C memory and streams, keeps its code loaded, and ends. Other programs run and use the driver |
| Expected | Later programs have a clean start state. A driver that is part of AROS goes on working. Whether any program may rely on this: open |
| Basis | `assumption`, weak, V,B: C for the later programs; for the driver, present use |
| Class | `preserve` |
| Present system | `unknown` |
| Open | AQ-06 |
| Coverage | `none` |

### QA-069

**A program detaches from the Shell**

| | |
| --- | --- |
| Role, tags | `keep`; handover, run |
| Origin | detach.c; GfxControl (source read) |
| Need | Background applications |
| Conditions | 1, 3 |
| Situation | A program built with detach returns to the Shell at once and goes on; the Shell runs others, then ends |
| Expected | The program works to its end; the others are not disturbed; its state ends with it |
| Basis | `grounded`, strong, D: documented startup option |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-070

**A program goes on in its own process without telling anybody**

| | |
| --- | --- |
| Role, tags | `decide`; handover, run |
| Origin | FileX; principles 2 (source read) |
| Need | Old applications |
| Conditions | 1 |
| Situation | main() starts a process with the program's own code, takes the code from the Shell and returns |
| Expected | Today it works if the C functions are linked statically |
| Basis | `open`: nothing can be observed |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-10 |
| Coverage | `none` |

### QA-071

**A library runs the main code of a program**

| | |
| --- | --- |
| Role, tags | `decide`; hosted, run |
| Origin | openzfs.library (source read) |
| Need | Command-line tools as a library |
| Conditions | 3, 5 |
| Situation | A library function runs such code for a client; it calls exit(); it is run again |
| Expected | The client goes on. Fresh state for each run. How a host asks for this is open |
| Basis | `open`: excluded by the autodoc; the need remains |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-11 |
| Coverage | `none` |

### QA-072

**A handler or service without a command**

| | |
| --- | --- |
| Role, tags | `keep`; run, process |
| Origin | ntfs-3g; survey 3 (source read) |
| Need | File systems |
| Conditions | 1, 3 |
| Situation | DOS starts a process whose code uses the C library; it ends or stays |
| Expected | It has a state of its own, complete start and end |
| Basis | `assumption`, weak, V: a run without a command |
| Class | `proposed` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-073

**Several sessions of one program at once**

| | |
| --- | --- |
| Role, tags | `decide`; run, process, isolation |
| Origin | sshd (source read) |
| Need | Servers |
| Conditions | 1 |
| Situation | A server starts one process of its own code for each session |
| Expected | Shared state, as for any worker. Whether a session can ask for its own is open |
| Basis | `open`: no text |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-11 |
| Coverage | `none` |

### QA-074

**The same program runs several times at once**

| | |
| --- | --- |
| Role, tags | `keep`; run, concurrency |
| Origin | compatibility (source read) |
| Need | Resident commands, pipelines |
| Conditions | 1 |
| Situation | One loaded code, started in several processes and nested in one |
| Expected | Separately loaded, or code made for shared use: all are independent |
| Basis | `grounded`, medium, N,S: condition 1 |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: r1:nested |

### QA-075

**Start from Workbench, from startup scripts and with Run**

| | |
| --- | --- |
| Role, tags | `keep`; run, start |
| Origin | compatibility (source read) |
| Need | All ways to start |
| Conditions | 1, 6 |
| Situation | The same program, started in each way |
| Expected | Start state as documented for each; clean end |
| Basis | `grounded`, medium, S: AmigaDOS |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: dos:runcommandredir; dos:run_handle_host |

### QA-076

**system(), Execute() and popen() from a C program**

| | |
| --- | --- |
| Role, tags | `keep`; run, nested |
| Origin | compatibility; case a20cd74ed3 (upstream's correction or a text) |
| Need | Programs that call programs |
| Conditions | 2, 5 |
| Situation | The program calls a command that does not read its input, then goes on |
| Expected | Arguments are not run as commands; environment, directory and state of the program are unchanged after system() |
| Basis | `grounded`, medium, N,D: C, POSIX: system() |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | AQ-03 |
| Coverage | `part`: stdc:system; dos:systemtags |

### QA-077

**Output that was not yet written at a program's end**

| | |
| --- | --- |
| Role, tags | `decide`; run, end, streams |
| Origin | state 8 (source read) |
| Need | Order of output |
| Conditions | 5 |
| Situation | A program and a command it runs write to the same handle, buffered |
| Expected | Order of writing is kept. Who may write another's buffer, and when, is open |
| Basis | `open`: condition 5 |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-03 |
| Coverage | `none`: dos:runcommandredir |

### QA-078

**C functions in the earliest code of a program**

| | |
| --- | --- |
| Role, tags | `fault`; start, order |
| Origin | cases 8dfbb66a89, 557dddb477, 2bcbac322e (upstream's correction or a text) |
| Need | Constructors, compiler-made calls |
| Conditions | 4 |
| Situation | Constructors, library initializers and startup call memset(), malloc(), errno |
| Expected | From startup code, constructors and code made by the compiler: they work |
| Basis | `grounded`, medium, N: GCC: functions required everywhere; C++ |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none`: linksets:linksets |

### QA-079

**First uses at the same moment**

| | |
| --- | --- |
| Role, tags | `fault`; start, concurrency |
| Origin | cases a98880a0a7, 1f01ff6df6, da83a4b7ec; ISSUE-0009 (experiment) |
| Need | Constructors, compiler-made calls |
| Conditions | 4, 5 |
| Situation | Many tasks open the same library, start threads, use a device for the first time together |
| Expected | All succeed or fail cleanly; none sees a half-made state |
| Basis | `grounded`, medium, N: POSIX: thread safety |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `part`: keys:first; dos-handler-start; smp:smppthreads |

### QA-080

**Unloading while others open**

| | |
| --- | --- |
| Role, tags | `fault`; end, concurrency |
| Origin | cases a98880a0a7, 6e771d4f6e (upstream's correction or a text) |
| Need | Memory shortage at any moment |
| Conditions | 4, 5 |
| Situation | One task forces unloading again and again while others open, use and close |
| Expected | Every open gives a working library or fails cleanly |
| Basis | `grounded`, medium, S: OpenLibrary() returns a usable base or NULL |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-081

**Descriptors under simultaneous use**

| | |
| --- | --- |
| Role, tags | `fault`; concurrency, descriptors |
| Origin | cases 2019d01939, dadc348f46, 321b7aae11; #2016 (upstream's correction or a text) |
| Need | Threaded programs |
| Conditions | 5 |
| Situation | Threads open, duplicate and close files, pipes and sockets at once, also with vfork() |
| Expected | No number is given twice; no data goes to a foreign file |
| Basis | `grounded`, medium, N,D: POSIX |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: posixc:fd_concurrent; posixc:fd_reservation; repro:fdtrace; q5:T06 |

### QA-082

**Memory functions under simultaneous use**

| | |
| --- | --- |
| Role, tags | `keep`; concurrency, memory |
| Origin | #1809 (source read) |
| Need | Threaded programs |
| Conditions | 5 |
| Situation | Threads and libraries allocate and free at once |
| Expected | No damage |
| Basis | `grounded`, strong, N: POSIX: thread safety |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: posixc:mempool; smp:smppthreads |

### QA-083

**C functions do not take the caller's signals, messages or IoErr()**

| | |
| --- | --- |
| Role, tags | `fault`; concurrency, process |
| Origin | cases d62046e69d, 97a5359165, 28f08102aa (upstream's correction or a text) |
| Need | Mixing C and AmigaDOS |
| Conditions | 5 |
| Situation | A program waits for its own messages and signals while it uses C functions, threads and library loading |
| Expected | A program loses no message or signal of its own. IoErr() after RunCommand() is that of the command |
| Basis | `assumption`, weak, V: condition 5; correction of upstream for RunCommand() |
| Class | `proposed` |
| Present system | `unknown` |
| Open | - |
| Coverage | `part`: dos:runcommandioerr; dos:exit |

### QA-084

**Settings of a borrowed console go back**

| | |
| --- | --- |
| Role, tags | `fault`; end, streams |
| Origin | case da9bbd01b5; case e574e01059 (upstream's correction or a text) |
| Need | The Shell stays usable |
| Conditions | 1, 5 |
| Situation | A program changes terminal mode and priority and ends, in every way |
| Expected | Only what it changed is taken back, nothing of others |
| Basis | `assumption`, weak, C: corrections of upstream |
| Class | `proposed` |
| Present system | `unknown` |
| Open | AQ-15 |
| Coverage | `part`: posixc:termios_tty |

### QA-085

**A task is removed from outside**

| | |
| --- | --- |
| Role, tags | `bound`; abnormal, task |
| Origin | contracts 2; case 79f9976d5b (experiment) |
| Need | Tools that remove tasks |
| Conditions | 3, 4 |
| Situation | RemTask() on a task that uses C functions |
| Expected | No damage to others. Loss of its own state is allowed |
| Basis | `assumption`, weak, V: condition 4 |
| Class | `proposed` |
| Present system | `unknown` |
| Open | AQ-22 |
| Coverage | `probe`: keys:remove; smp:smpremrun |

### QA-086

**A child outlives its parent**

| | |
| --- | --- |
| Role, tags | `fault`; process, reference |
| Origin | #2052; cases 2204990a5e, 5e554cad35 (upstream report) |
| Need | Background children |
| Conditions | 4 |
| Situation | The parent ends first; then the child exits, and others call wait() |
| Expected | No access to the parent; nobody else gets its signal |
| Basis | `grounded`, strong, N: POSIX: a parent may end first |
| Class | `mandatory` |
| Present system | `reported` |
| Open | - |
| Coverage | `none`: exec:childstatus; posixc:waitpid |

### QA-087

**A library never sees values that another module left**

| | |
| --- | --- |
| Role, tags | `fault`; reference, library |
| Origin | ISSUE-0007; ISSUE-0008 (experiment) |
| Need | Background children |
| Conditions | 4, 6 |
| Situation | Libraries are loaded and unloaded in changing order while a task that used them lives on |
| Expected | Each new library starts as in a fresh task |
| Basis | `grounded`, medium, C: corrections of upstream |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `probe`: slots:cross; slots:victim; slots:pthread; slots:closed |

### QA-088

**Programs built before the change**

| | |
| --- | --- |
| Role, tags | `keep`; compat, binary |
| Origin | V11; G-compat (inference) |
| Need | Software without source |
| Conditions | 1 |
| Situation | Real programs and libraries, not linked again, old libraries with new ones |
| Expected | Programs that use documented interfaces work as before; others are examined one by one |
| Basis | `assumption`, weak, B: public ABI |
| Class | `preserve` |
| Present system | `unknown` |
| Open | AQ-14 |
| Coverage | `none` |

### QA-089

**Public structures, vectors and calling conventions**

| | |
| --- | --- |
| Role, tags | `keep`; compat, binary |
| Origin | compatibility; basis 1.2 (source read) |
| Need | Software without source |
| Conditions | none; rule of the project |
| Situation | Compare interface before and after; use the published fields of the bases |
| Expected | Unchanged, or the change is approved |
| Basis | `grounded`, strong, B: working agreement |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | AQ-14 |
| Coverage | `none` |

### QA-090

**Existing upstream suites**

| | |
| --- | --- |
| Role, tags | `keep`; compat |
| Origin | criteria of upstream (source read) |
| Need | What works today |
| Conditions | none; rule of the project |
| Situation | Run the C library, dos, exec, library and pthread tests before and after |
| Expected | Every new failure is explained. A test of internals may fail; a test of behaviour may not |
| Basis | `grounded`, medium, B: working agreement |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | - |
| Coverage | `test`: upstream:all |

### QA-091

**Results do not depend on byte order, word size or number of CPUs**

| | |
| --- | --- |
| Role, tags | `keep`; portability |
| Origin | V11; G-arch (source read) |
| Need | All AROS targets |
| Conditions | none; rule of the project |
| Situation | The whole catalogue on each target |
| Expected | The same expectations; what a target cannot show is named |
| Basis | `withdrawn`, weak, B: working agreement |
| Class | `withdrawn` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-092

**Mesa and its drivers without their substitutes**

| | |
| --- | --- |
| Role, tags | `workaround`; trial, group, library |
| Origin | workarounds 2.2, 2.3, 2.4 (source read) |
| Need | No private C library in a driver |
| Conditions | 1, 2, 3 |
| Situation | Remove allocator, streams, base lookup, atexit() and abort() one at a time; run several GL programs in turn and at once |
| Expected | Each measure: superfluous, or its remaining reason is named |
| Basis | `open`, weak, V: conditions; parts open |
| Class | `trial` |
| Present system | `unknown` |
| Open | AQ-05, AQ-08, AQ-09 |
| Coverage | `none` |

### QA-093

**Libraries without norootrellibs**

| | |
| --- | --- |
| Role, tags | `workaround`; trial, library |
| Origin | bz2, z1, lzma, usergroup (source read) |
| Need | No special build option |
| Conditions | 1, 3 |
| Situation | Build them without the option; run programs in turn |
| Expected | No program is affected |
| Basis | `assumption`, weak, C,V: the needs above |
| Class | `trial` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none`: library:norootreltest (tests the option) |

### QA-094

**Inference and OpenAL without their own process**

| | |
| --- | --- |
| Role, tags | `workaround`; trial, library |
| Origin | OpenAL F2; Inference 0029 (experiment) |
| Need | No extra process and stack |
| Conditions | 1, 2 |
| Situation | Remove the runtime process; original sequences, several programs |
| Expected | Works, and umask and streams are right |
| Basis | `assumption`, weak, V: the needs above |
| Class | `trial` |
| Present system | `failed` |
| Open | AQ-08 |
| Coverage | `probe`: inference-0029; openal:client base |

### QA-095

**Threads of SDL and Regina without handing bases over**

| | |
| --- | --- |
| Role, tags | `workaround`; trial, task |
| Origin | workarounds 2.1 (source read) |
| Need | No private names in applications |
| Conditions | 2 |
| Situation | Remove the hand-over; run their thread tests |
| Expected | Works |
| Basis | `assumption`, weak, V: the needs above |
| Class | `trial` |
| Present system | `unknown` |
| Open | AQ-12 |
| Coverage | `none` |

### QA-096

**Servers and tools that isolate themselves**

| | |
| --- | --- |
| Role, tags | `workaround`; trial, process |
| Origin | sshd; arospkg; Unvanquished (source read) |
| Need | Isolation without a new program |
| Conditions | 1 |
| Situation | Remove the measure |
| Expected | Judged only when the related question has an answer |
| Basis | `open`: the CRT is only partly the cause |
| Class | `trial` |
| Present system | `unknown` |
| Open | AQ-11 |
| Coverage | `none` |

### QA-097

**The two forms of FILE**

| | |
| --- | --- |
| Role, tags | `decide`; streams, compat |
| Origin | survey 1.4; lcms2 (source read) |
| Need | Programs combine libraries |
| Conditions | 2 |
| Situation | A program with posixc passes its FILE to a library built with stdcio only |
| Expected | Works, or is refused in a defined way. Never a wrong handle |
| Basis | `open`: representation, no text |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-17 |
| Coverage | `none` |

### QA-098

**Variables of the link library**

| | |
| --- | --- |
| Role, tags | `decide`; library, build |
| Origin | state 21 (source read) |
| Need | tzname, optarg |
| Conditions | 1 |
| Situation | A library calls tzset(); the program reads tzname |
| Expected | Today each module has its own |
| Basis | `open`: POSIX knows one for each program |
| Class | `unresolved` |
| Present system | `unknown` |
| Open | AQ-20 |
| Coverage | `none` |

### QA-099

**Time and memory in ordinary use**

| | |
| --- | --- |
| Role, tags | `keep`; cost |
| Origin | survey 1.1; keys cost (experiment) |
| Need | Small systems (m68k) |
| Conditions | none; rule of the project |
| Situation | Start of a small program, opening a library, thread creation, common calls; before and after |
| Expected | Measured and reported. Limits are open |
| Basis | `open`: no text |
| Class | `quality` |
| Present system | `unknown` |
| Open | AQ-13 |
| Coverage | `probe`: keys:cost; bench:clib |

### QA-100

**Each thread has its own signal mask**

| | |
| --- | --- |
| Role, tags | `keep`; worker |
| Origin | state 15 (source read) |
| Need | Threads that handle signals |
| Conditions | 1, 2 |
| Situation | One thread blocks a signal, another does not; both forms of linking |
| Expected | Each keeps its own mask |
| Basis | `grounded`, strong, N: POSIX: pthread_sigmask() |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-101

**A callback that uses another library does not disturb the function that called it**

| | |
| --- | --- |
| Role, tags | `fault`; library, client, callback |
| Origin | reading of the binary interface (source read) |
| Need | A C function that calls back goes on for its own caller |
| Conditions | 2 |
| Situation | exit() runs two functions; the first uses a library that calls the C library through a base of its own, the second was registered with on_exit(). The same for other functions that call back |
| Expected | The second receives the exit status. In general: after the callback the C function works on the same state as before |
| Basis | `assumption`, weak, V: condition 2; on_exit() has no text in AROS |
| Class | `proposed` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |

### QA-102

**Existing programs that write into their base run side by side**

| | |
| --- | --- |
| Role, tags | `keep`; compat, binary, run, concurrency |
| Origin | reading of the binary interface (source read) |
| Need | Software that is not linked again |
| Conditions | 1 |
| Situation | Two programs linked before the change use posixc, ctype functions and standard streams, at the same time in two processes and nested in one |
| Expected | Each keeps its own streams, character tables and errno; neither changes what the other reads from its base |
| Basis | `grounded`, medium, D: public headers of the three bases: "take care of backwards compatibility" |
| Class | `mandatory` |
| Present system | `unknown` |
| Open | AQ-14 |
| Coverage | `none` |

### QA-103

**Destructors of a program can still use the C library**

| | |
| --- | --- |
| Role, tags | `keep`; end, cxx, order |
| Origin | reading of the binary interface (source read) |
| Need | C++ programs that write or free in static destructors |
| Conditions | 4 |
| Situation | A program ends by return from main(); a static destructor writes to a stream, frees memory and reads errno |
| Expected | It works, and the output arrives |
| Basis | `assumption`, weak, N: C++ and C on exit(), text not checked here; may become grounded |
| Class | `preserve` |
| Present system | `unknown` |
| Open | - |
| Coverage | `none` |

### QA-104

**Interruption of others, growth and scaling**

| | |
| --- | --- |
| Role, tags | `keep`; cost, concurrency |
| Origin | quality attributes K4 to K6 (inference) |
| Need | Input, sound and independent programs go on |
| Conditions | none; rule of the project |
| Situation | Programs start and end, threads allocate and open, with 1, 10 and 100 of each and on 1, 2 and 4 CPUs, while a task with high priority measures its delay |
| Expected | Measured and reported: longest time without task switching, shape of the growth, throughput. No limit is set |
| Basis | `open`: no text |
| Class | `quality` |
| Present system | `unknown` |
| Open | AQ-13 |
| Coverage | `none` |

### QA-105

**A library's own file stays usable while it is valid**

| | |
| --- | --- |
| Role, tags | `keep`; library, own, descriptors, isolation |
| Origin | decision E1; CS12.3 of the confrontation (inference) |
| Need | Logs, open data files |
| Conditions | 1, 2, 5 |
| Situation | During a call by A, a library opens a file for itself and keeps the number or the stream. A still runs. In a call by B, the library uses it |
| Expected | The library's file is reached, and no other. How long it stays after A's end is open (QA-054) |
| Basis | `grounded`, medium, N,D: POSIX: open(), close(): a descriptor stays until it is closed; decision E1 of the owner |
| Class | `mandatory` |
| Present system | `failed` |
| Open | - |
| Coverage | `test`: q2:T07 a |

### QA-106

**Supported operations of the C library do not change memory of others**

| | |
| --- | --- |
| Role, tags | `fault`; run, library, expunge, isolation |
| Origin | R1 errno; decision of 2026-12-25 to cover it (experiment) |
| Need | Nobody's cleanup is another's fault |
| Conditions | 3, 5 |
| Situation | A process uses a library, which is unloaded later by a command. Another owner allocates memory. A program runs and one of its C functions fails |
| Expected | Supported operations of the C library do not unduly change memory that belongs to other consumers; legitimate sharing is preserved. Here: the owner's memory is unchanged, and the program reads the errno of its failure |
| Basis | `grounded`, strong, D,C: autodoc of AllocMem(): memory belongs to the caller until it is freed; decisions E1 and E7 of the owner |
| Class | `mandatory` |
| Present system | `held` |
| Open | - |
| Coverage | `test`: r1:expunge (with R1: failed); q2:T18 |

### QA-107

**A program ends while a thread computes**

| | |
| --- | --- |
| Role, tags | `keep`; worker, end |
| Origin | contract of the life of tasks (owner, 2026-12-26): T1, limit L1 (source read) |
| Need | Programs return to the Shell |
| Conditions | 3, 5 |
| Situation | A thread computes and never comes to a point of cancellation, or waits by a function of exec or dos directly; main() returns |
| Expected | The program ends in bounded time; nothing outside the program stays locked. **Not met, no solution known (limit L1). The limit is not accepted; its way stays open until the evaluation of acceptance** |
| Basis | `grounded`, strong, N,C: POSIX: return from main(); contract of the life of tasks (owner, 2026-12-26) |
| Class | `mandatory` |
| Present system | `predicted` |
| Open | - |
| Coverage | `none` |
