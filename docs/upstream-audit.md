# Upstream audit

Refreshed 2026-12-22 against upstream master `d02e9b6ff6`. Coverage: the 75 open PRs, 113 open issues, 400 PRs closed since #2410 and 187 closed issues, searched by keyword; older closed PRs by keyword; and the git history of the relevant paths since 2026-08-15. Discussions were read for the items below. Diffs were read for #2335, #2855 and the vfork, thread hook and nixmain parts of #2014; other entries rest on descriptions, file lists, discussions and current source. No patch was built or applied.

"Relation" says how an item relates to the defects seen in R0: **partial** (fixes part of it), **complementary** (needed, but a different defect), **overlap** (same code or purpose), **conflict** (would clash with a likely fix), **none**.

## What has upstream already solved?

| Item | Merged | What it solves | Relation |
| --- | --- | --- | --- |
| [#1253](https://github.com/aros-development-team/AROS/pull/1253) norootrellibs (tomaszstaniak) | 2026-09-19 | A per-opener or per-task library no longer retains its first client's posixc. Describes the reuse mechanism exactly. Rejected by genmodule for single-base libraries. | partial, opt-in |
| [#1254](https://github.com/aros-development-team/AROS/pull/1254) bz2, lzma; [#1302](https://github.com/aros-development-team/AROS/pull/1302) z1 | 2026-09 | Apply norootrellibs | partial |
| [#1255](https://github.com/aros-development-team/AROS/pull/1255) | 2026-09 | posixc releases usergroup at program exit | partial |
| [f83161c21e](https://github.com/aros-development-team/AROS/commit/f83161c21e) | 2026-09-13 | A base closed by another task is marked dead, so it is not reused | partial: same-task reuse and same-task late close remain |
| [#1303](https://github.com/aros-development-team/AROS/pull/1303) pthread leave hook (Ashahell) | 2026-09-24 | A worker closes the base it opened, not its creator's | complementary |
| [#1809](https://github.com/aros-development-team/AROS/pull/1809) one malloc pool per program (bsek) | 2026-10-25 | Memory can cross between a program's bases | overlap: uses the same task and return address key, and relies on slot restoration that is inactive |
| [#2028](https://github.com/aros-development-team/AROS/pull/2028) | 2026-11-05 | Expunge no longer writes flags into closed file handles | partial: one consequence |
| [#2438](https://github.com/aros-development-team/AROS/pull/2438), [#2514](https://github.com/aros-development-team/AROS/pull/2514) | 2026-11-30, 12-09 | Slot storage, including saved copies, is freed with the task | complementary: makes save and restore safer to use |
| [#2587](https://github.com/aros-development-team/AROS/pull/2587) (tomaszstaniak) | 2026-12-13 | A retained base gets its own stdc and stdcio bindings back at program exit; random state and path buffer outlive the program. Clients must be relinked. | partial: the reuse check is unchanged |
| [#2240](https://github.com/aros-development-team/AROS/pull/2240), [75ad41e574](https://github.com/aros-development-team/AROS/commit/75ad41e574) | 2026-11-24, 12-19 | Descriptor reservation and inheritance | complementary |
| [#2355](https://github.com/aros-development-team/AROS/pull/2355) | 2026-12-03 | Own `pthread_self()` value for tasks that are not pthreads, kept in a slot | complementary: another slot user to respect |
| [#2752](https://github.com/aros-development-team/AROS/pull/2752), [#2808](https://github.com/aros-development-team/AROS/pull/2808), [#2829](https://github.com/aros-development-team/AROS/pull/2829) | 2026-12-20 | task.resource iterators, init failure; lddemon resident type | none |
| [46b7022a6e](https://github.com/aros-development-team/AROS/commit/46b7022a6e) per-thread locales; [2204990a5e](https://github.com/aros-development-team/AROS/commit/2204990a5e) exit-time faults; [#2589](https://github.com/aros-development-team/AROS/pull/2589) process streams at exit | 2026-12 | Neighbouring exit and thread state | complementary |
| [#2075](https://github.com/aros-development-team/AROS/pull/2075) | 2026-11-03 | Normal placement of command stacks | none directly: may change how often return addresses repeat |

No merged change alters the identity test or restores the slots after a command. The files that decide reuse (`writestart.c`, `runcommand.c`, `exit.c`, stdc's `malloc.c`) did not change between the two R0 revisions.

*Later:* [#2514, #2683, #2719, #2632](upstream-prs-2026-12-27.md), 2026-12-27.

## What are other developers solving?

| Item | State | Content | Relation and suggested conduct |
| --- | --- | --- | --- |
| [#2100](https://github.com/aros-development-team/AROS/issues/2100) (tomaszstaniak) | open | Same defect, traced in Mesa/OpenGL and FreeType. "The fix needs a design decision." | **The main place to converge.** Offer the R0 evidence there. No PR is attached. |
| [#1699](https://github.com/aros-development-team/AROS/issues/1699) (Ashahell) | open | A resident library's streams stay tied to its first opener; a small test library is proposed | Resident ownership half. Reuse that test library. |
| [#2014](https://github.com/aros-development-team/AROS/pull/2014), [#2025](https://github.com/aros-development-team/AROS/pull/2025) (tomaszstaniak) | draft, conflicts with master | Descriptor lifetime. #2025 depends on #2014. #2014 adds a task slot naming the real vfork parent. To be rebased after #2240. | complementary, possible conflict: that slot would be saved and restored too. Coordinate before touching `__vfork.c` or `__threadhook.c`. |
| [#2335](https://github.com/aros-development-team/AROS/pull/2335) (danilos) | draft, untested | Only pthread workers may borrow a descriptor table | complementary. A maintainer has said drafts are not reviewed. |
| [#2855](https://github.com/aros-development-team/AROS/pull/2855) (bsek) | open | Thread index in a task slot | complementary: a further slot user |
| [#2812](https://github.com/aros-development-team/AROS/pull/2812), [#2856](https://github.com/aros-development-team/AROS/pull/2856), [#2857](https://github.com/aros-development-team/AROS/pull/2857) (bsek) | open | pthread initialisation, timer, timedlock; split from one PR at a maintainer's request | none |
| [#2549](https://github.com/aros-development-team/AROS/pull/2549) (WDrijver) | open, changes requested | Shell chooses the stack size passed to `RunCommand()` | none directly: affects whether addresses repeat |
| [#2464](https://github.com/aros-development-team/AROS/pull/2464) (JJDSNT) | open | Per-base arc4random state | none |
| [#2383](https://github.com/aros-development-team/AROS/pull/2383) (terminills) | closed unmerged 2026-12-22, no comments | norootrellibs for zstd, with a umask test showing the same reuse | partial; reason for closing unknown |
| [#1928](https://github.com/aros-development-team/AROS/issues/1928) | open discussion | Testing CRT allocation failures | useful for R1's failed-save case |
| [#1968](https://github.com/aros-development-team/AROS/issues/1968) | open | Asks for a safe way to identify the program running in a process | related need: AROS has no program identity to query |
| [#1987](https://github.com/aros-development-team/AROS/issues/1987), [#1993](https://github.com/aros-development-team/AROS/issues/1993), [#2016](https://github.com/aros-development-team/AROS/issues/2016), [#2337](https://github.com/aros-development-team/AROS/issues/2337), [#2052](https://github.com/aros-development-team/AROS/issues/2052) | open | kill, vfork, descriptor and process exit faults | complementary; possible confounders in vfork tests |
| [#182](https://github.com/aros-development-team/AROS/issues/182), [#2071](https://github.com/aros-development-team/AROS/issues/2071), [#2114](https://github.com/aros-development-team/AROS/issues/2114), [#2226](https://github.com/aros-development-team/AROS/issues/2226) | open | Relinking, init sets, version checks, unclosed Vulkan libraries | none; #182 matters when rebuilding test clients |

## What is left for aros-crt?

1. **Isolation between consecutive commands in one task.** Nobody has an open proposal. It needs the design decision asked for in #2100. The strongest candidate is an existing mechanism: [task storage restoration](task-storage-restoration.md).
2. **Late close.** A retained base closed in the task that opened it writes an old value over the running command's slot. No upstream item covers it. The correction would be in genmodule's `CloseLib`.
3. **Ownership for single-base resident libraries.** norootrellibs cannot be used by at least 19 of them (FreeType, Mesa, expat and others). Issues exist, but no proposal.
4. **#1809's assumption.** Its nested case depends on the inactive restoration. To be reproduced, then raised with its author.
5. **Shared evidence and tests.** The R0 scenarios run on unmodified system libraries and could be offered upstream.

Not for aros-crt: pthread initialisation, descriptor tables, vfork, `kill()`, or converting individual libraries to norootrellibs.

## Dependencies between items

- #2025 depends on #2014, which must be rebased on #2240.
- #2812, #2855, #2856 and #2857 come from one PR and are otherwise separate.
- #1254 and #1302 depend on #1253.
- #1809 depends functionally on slot restoration, which is disabled; #2514 repaired the functions it would use.
- No competing proposals were found for item 1 above.

## Conduct for R1

- Take the design question to #2100 before writing a patch, and involve tomaszstaniak, bsek and Kalamatee, whose work it touches.
- Prefer small separate changes: restoration, late close, ownership.
- Submit finished, tested PRs; drafts are not reviewed upstream.

## Update 2026-12-24

Upstream master `8ccf1f6826`; the 85 open PRs by title and changed files, and the diffs of #2904 and #2855. Nothing was built.

| Item | Content | Relation |
| --- | --- | --- |
| [#2904](https://github.com/aros-development-team/AROS/pull/2904) (metaneutrons), open | genmodule keeps a list of open per-task bases, and looks a slot's pointer up there before using it. A base inherited from the parent task is no longer written into the child's slot | **overlap, complementary.** By reading, R0's faults stay: a retained base is still open, with the same task and return address; `CloseLib` still replaces the slot when another base is current. It would catch a restored slot that names a closed base, one of the risks listed for R1. Rebase R1 on it |
| [#2812](https://github.com/aros-development-team/AROS/pull/2812), [#2855](https://github.com/aros-development-team/AROS/pull/2855), [#2856](https://github.com/aros-development-team/AROS/pull/2856), [#2857](https://github.com/aros-development-team/AROS/pull/2857) (bsek), open | static initialisation, thread index, timer, timedlock | none corrects [ISSUE-0006](pthread-keys.md); #2855 touches neighbouring code |
| [#2898](https://github.com/aros-development-team/AROS/pull/2898), [#2892](https://github.com/aros-development-team/AROS/pull/2892) (metaneutrons), open | printf results and typed output | none |

`RunCommand()`, the disabled `NewStackSwap()` wrapper and the reuse check are unchanged on master. `RunCommand()` has two ways to run a command, `NewStackSwap()` and `RunHunk()` for 68k programs: a restoration has to enclose both.

**PomAROS** ([pomaros/aros-core](https://github.com/pomaros/aros-core) `09c4333db4`, a public fork of upstream) also compares `pr_CIS`, `pr_COS` and `pr_CES` before it reuses a base. Its comment describes the fault seen in R0. Consecutive commands with the same handles still match. Its `RunCommand()` does not restore the slots and its `CloseLib` has the same missing check. Read, not run.

## Commits db5ca25612 to 5e0716c030 (2026-12-25)

Read on 2026-12-25; nothing was built or run with them at that time (tests: see the end of this section). The eight commits prepare AROS as its own build machine. They touch none of `compiler/pthread`, `tools/genmodule`, `rom/task`, `compiler/crt/stdc`, `compiler/crt/stdcio`, `compiler/startup`, `rom/dos` or `rom/exec`. Patches of `patches/pthread-keys` and PR #2904 apply unchanged (checked).

| Subject | Read in the source | For this project |
| --- | --- | --- |
| retained per-task base (R0, ISSUE-0002, ISSUE-0003) | no change in the code that selects, keeps or releases a base | expected unchanged |
| `vfork()` without `exec` | the child now keeps its bases open until the parent has stopped using them | candidate correction of the `vfork` and `mempool` test crashes seen here with unchanged libraries |
| `close()` of a standard stream | new `Flush()` of a handle that belongs to somebody else | **risk with a retained base**: R0 showed that such a base holds the handle of a program that has ended; closing it now accesses that handle |
| new files | permissions are now set from the mode and the base's `umask` | **a retained base's `umask` now also decides the permissions of a later program's files** |
| `select()`, `pselect()` | did nothing and returned 0; now files and sockets are always ready, only one interactive stream is waited for | programs that wait for sockets must keep using the network library's functions |
| `dup2()` to a number another subsystem holds | now succeeds, local to the table | also when the socket belongs to the same process; the socket is then hidden, not closed |
| `utimes()` | walks the descriptor table without its lock | possible race with a thread that closes a file |

Repeat before the next base is used: all R0 scenarios, `vfork`, `mempool`, `wait`, `waitpid`, `exec*`, `fd_concurrent`, `fd_reservation`, `stdio_closed`, `pipe_no_reader`, on x86_64 with one CPU first, then raspi-aarch64 SMP and m68k.

Tested on 2026-12-25: [what these changes do with a retained base](crt-contracts.md#5-retained-base-and-upstreams-recent-changes). The predicted effects of `Flush()` and of the umask occur; `vfork()` without exec no longer traps.

## Update 2026-12-26

Pull requests of jonx, read by the owner's wish: [triage](upstream-prs-2026-12-26.md).

## Commits 5e0716c030 to 229291c002, 2026-12-26

24 commits, 96 files; the trees `compiler`, `rom/{exec,task,dos,lddemon,kernel,filesys}`, `tools`, `config`, `arch/{all-unix,all-hosted,all-linux,x86_64-all}`, `workbench/libs/{z,freetype2}` compared file by file. Relevant:

- `c74bd51a17` posixc 0.57: `__getfdslot_from()` acts on each answer of `fd.library` by itself, so a number that is released in between is reserved again. **Already in our base:** `5e07` is made with it ([recipe](../tests/qualification/recipes.tsv)).
- `293cdf9999` `collect-aros` merges section groups in the final link of a program. Of interest for C++.

Open and new: [#2940](https://github.com/aros-development-team/AROS/pull/2940) (late flush, F50), [#2904](https://github.com/aros-development-team/AROS/pull/2904) unchanged since 2026-12-24.

**Later, 2026-12-27:** [29 open pull requests, seen from M](upstream-prs-2026-12-27.md#29-open-ones-second-reading), with the moment for each.
