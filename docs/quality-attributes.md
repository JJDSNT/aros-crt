# Quality attributes

Date: 2026-12-25, at the project owner's request. What has to be measured, why, and which evidence a future limit would need. **No limit is set, nothing was measured.** Class `quality` in the [rules for a verdict](qualification-suite.md#32-a-solution).

## 1. Where quality ends and a guarantee begins

A quality attribute has *more* and *less*. A guarantee holds or does not. The border matters, because quality may never buy off a guarantee.

| Looks like quality | Is a guarantee, because |
| --- | --- |
| memory left after each program | without a bound the system ends sooner or later: QA-007, QA-061. How *much* one program needs is quality |
| results under simultaneous use | a lost or mixed-up result is wrong at any speed: QA-079 to 082 |
| a program that waits for ever | QA-036: bounded time. How long the bound is, is quality |
| behaviour when memory is short | a reported failure is right, a wrong file is not |

## 2. What to measure

| | Attribute | Why it can decide | What varies between designs | Measure |
| --- | --- | --- | --- | --- |
| **K1** | **Memory for each program, module and thread** | AROS runs on small m68k systems. The C libraries give every opener a base, a program a memory pool that grows in pieces of 64 KiB, and a thread a base of its own | number of objects for each run; state created at opening or at first use | bytes held after start, after opening a library, after creating a thread; largest value during start |
| **K2** | **Cost of starting and ending a program** | a Shell script starts many small programs; most of their time is start and end | saving and restoring, number of openings, cleanup at the end | time from start to end of a program that does nothing, one that prints a line, one that opens libraries; nested; first and later start |
| **K3** | **Cost of an ordinary call** | it is paid all the time. Today each call to posixc and stdio, and to all but 51 of the 482 functions of stdc, writes a slot before the function starts, and each function that needs state reads it again | how the run and the thread are found: register, slot, list, lock | time of a call that needs no state, errno, small `malloc()` and `free()`, `getc()`; ordinary and relative way of linking |
| **K4** | **Longest interruption of others** | AROS serves input, sound and network by priorities. `Forbid()` or `Disable()` during a search stops everybody, also programs that never use C | length of protected sections, and whether it grows with tasks, programs or keys | longest time with task switching or interrupts off; delay of a task with high priority while programs start and end |
| **K5** | **Growth with number** | a list searched at each start is harmless with 5 entries, not with 500 | lists of programs, contexts, tasks, slots | K1 to K4 with 1, 10, 100 programs, threads and openings: is the curve flat, linear or worse? |
| **K6** | **Scaling with CPUs** | independent programs should not wait for each other | common locks, common memory lines | throughput of independent programs and of threads of one program, on 1, 2 and 4 CPUs; time spent waiting |
| **K7** | **What it asks of a target** | a design that needs thread registers or special atomic operations excludes systems, or needs a second path that is tested less | assembler, atomic operations, compiler features | list for each processor; number of lines that differ |
| **K8** | **Cost of change** | somebody has to maintain it. A solution that few understand comes back as a fault | number of concepts, of places that must agree, of modules to be linked again | not a number: list of rules that an author of a library must know, and of binaries that gain nothing without linking |

K8 is a judgement and is reported as one. It belongs here because it would otherwise be missing from the comparison.

**Left out,** with reason: throughput of file access and formatting (decided elsewhere, watched by K3); size of the libraries on disk (reported, no known need); energy (nobody asked, follows K2 and K3).

## 3. Relevance by system

| | Small m68k | Hosted, one CPU | Native, one CPU | Several CPUs |
| --- | --- | --- | --- | --- |
| K1 memory | **decides** | little | medium | medium, by threads |
| K2 start | **decides** | medium | medium | medium |
| K3 call | **decides** | comparison only | matters | matters |
| K4 interruption | **decides** | not measurable in earnest: the host interferes | **decides** | matters |
| K5 growth | small numbers, dear steps | convenient place to see the *shape* | as hosted | matters |
| K6 scaling | does not apply | does not apply | does not apply | **decides** |

An estimate of ours, to be corrected by evidence. It says where evidence is worth most, not which system counts more.

## 4. When may a number become a limit?

A limit needs all of these, recorded **before** a solution is evaluated:

1. **A baseline** with its spread: the unchanged system, same target, several runs. Without the spread a difference means nothing.
2. **A need** that says where harm begins: a real program or a system that no longer works, or a user who notices. "As fast as today" is a comparison and needs no reason to be *reported*. As a *limit* it needs one, because today's speed includes the faults.
3. **A target on which the number is true.** Emulated and hosted systems show relations and shapes. Memory in bytes can be trusted there; time and interruption cannot be carried over to hardware.
4. **A decision by the owner.**

Until then an attribute is reported as: baseline, result, spread, and the shape of the growth.

**Without a limit, three things can still be said:** that a cost grows without bound (this touches a guarantee), that one design is worse than another in every attribute and gains nothing for it, and that a cost falls on programs that do not use the C libraries at all. The third needs a reason of its own, whatever its size.

## 5. Evidence that we need

| | Exists | Missing |
| --- | --- | --- |
| K1 | growth for each command, with and without restoring slots ([R1](r1-results.md)) | memory of a program that ends properly; for each library and thread; m68k |
| K2 | nothing | everything |
| K3 | upstream has small measuring programs for stdio, strings and memory; two costs of pthread keys on SMP in QEMU ([keys](pthread-keys.md#cost-on-smp-2026-12-25)) | errno, `malloc()`, both ways of linking; m68k |
| K4 | nothing | everything, on hardware |
| K5 | keys with 32 further tasks: no growth seen | programs, openings, contexts |
| K6 | nothing for the C libraries | everything |
| K7 | [registers by processor](binary-interface.md#6-processors) | depends on the design |
| K8 | - | depends on the design |

- **The baseline can be measured without any candidate** and would serve every comparison. It needs the owner's authorization, since it means running something.
- **Hardware is the hard part.** For K3 and K4 on a small m68k, an emulator with exact timing would be the least that says something.
- **What a comparison on paper can use already:** K5 and K7, and for K1 to K3 the *number* of objects, steps and locks for each start and call. This separates many designs without any measurement.

## 6. In the catalogue

[QA-099](qualification/catalogue.md#qa-099) covers K1 to K3, [QA-104](qualification/catalogue.md#qa-104) K4 to K6. K7 and K8 are not scenarios: they are part of what a solution declares.

## 7. Limits of this list

The attributes were chosen by us from the design of the C libraries and from the systems that AROS supports. No user of a small system was asked. The question how much correctness may cost (AQ-13) is prepared by this, not answered.
