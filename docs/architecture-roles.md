# Roles of the architectures in development and qualification

Date: 2026-12-25. **Proposal, answering a question of the project owner; not decided.** Until it is, the rule in [AGENTS.md](../AGENTS.md) applies: x86_64 with one CPU is the primary reference and every other target must be free of regressions.

## What the work so far shows

| Finding | Seen first on | Who is affected |
| --- | --- | --- |
| Retention, loss of the parent's base, late close | x86_64, one CPU | all |
| ISSUE-0006, reused pthread keys | x86_64, one CPU | all |
| ISSUE-0008, closed base used as parent | m68k, where it fails often | all: on x86_64 it fails only when the freed memory is reused |
| ISSUE-0009, two DOS handlers | AArch64 SMP | all: one CPU is enough |
| Cost of patch 0001 (value tables doubled) | read from the source | matters most on m68k |

- Every cause was in generic code. An architecture mostly decides **how easily** a fault shows.
- m68k was slow because of unattended emulation, not because its findings were irrelevant: ISSUE-0008 came from it and is a dependency of the R1 experiment on x86_64. The open m68k question about reload rates, in contrast, has no relation to R1 and did not need to hold it up.
- So what makes an item block should be its **cause**, not the platform it was seen on.

## Proposed roles

| Role | Target | Used for | Limits |
| --- | --- | --- | --- |
| Functional reference | x86_64 hosted, one CPU | every experiment, first and complete | hides races, endianness, width |
| Concurrency reference | AArch64 SMP, upstream's system in QEMU | anything that touches locks, tasks, shared state | QEMU does not show faults of weak memory order; that needs hardware |
| Concurrency, second | x86_64 SMP | the same, much faster if virtualised | hides weak memory order as well. Upstream has no hosted SMP; our hosted SMP build is the owner's own and is weak evidence about upstream. Upstream's native `pc-x86_64` SMP variant would be the right reference: built and run in QEMU since 2026-12-28 |
| Portability | m68k (Amiga) | 32-bit, big endian, small memory, no memory protection, ROM build | slow in emulation, needs a quiet host |

**Added by the owner, 2026-12-26.** *Hosted SMP is exploratory only*, whatever it shows; it is no concurrency reference, and the row "Concurrency, second" holds for the native `pc-x86_64` variant alone. SMP is **qualified** on a native implementation that is mature enough, with programs shown to run on several processors, preferably on real hardware. The AArch64 system in QEMU is native, but no hardware: it can support a qualification, and what it cannot show (weak memory order) has to be stated. Its maturity has to be argued before it is used for this.

**2026-12-28:** [what each environment can show](validation-environments.md), four classes, a permanent criterion.

## Two decisions, kept apart

**Acceptance on an architecture:** the agreed tests pass there. The state is recorded for each target: qualified, not qualified, inconclusive, not run.

**Global acceptance** (the implementation is our solution, and may be proposed upstream with the owner's authorization) needs:

1. qualified on the functional reference;
2. qualified on a concurrency reference if it touches shared state;
3. on each portability target: it builds, its basic tests pass, and no regression is attributed to it;
4. everything not qualified or inconclusive is stated openly.

The code base is one, so a **demonstrated** regression on any architecture blocks global acceptance, m68k included. An **unexplained** failure there does not block for ever: see the next table.

## What blocks what

| Pending item on a secondary target | Next development step | Acceptance there | Global acceptance |
| --- | --- | --- | --- |
| Shows a fault in generic code or in the design (width, byte order, race, life cycle) | **blocks** | blocks | blocks |
| Regression attributed to the patch, only there | no | blocks | **blocks** |
| Fails without the patch too, mechanism known and outside it, not more often with it | no | noted | no |
| Unexplained, or perhaps more frequent with the patch | no | blocks | blocks until the agreed sample is done. If the sample shows no difference: no, but stated |
| Not run, too slow, or environment fault | no | blocks | no for portability targets if point 3 holds; yes for the references |
| Cost out of proportion for that target (memory, ROM) | no | blocks | needs the owner's decision |

## Keeping the effort in proportion

- Work on the reference first; go to the other targets when a candidate is stable, not after every change.
- On a portability target the sample and time limit are set before the runs. When they are used up, the result is recorded as it is.
- More effort there only if the finding would be a fault of generic code.
- Qualification runs of a secondary target never hold up the next front on the reference.

## What would change in the rules

AGENTS.md now says that a patch is not qualified "while a failure in its tests has an undetermined origin", on any target. The proposal keeps that for the two references, and for the acceptance on each target, and lets global acceptance go on with an unexplained failure on a portability target only after the agreed sample showed no difference from the unchanged code.
