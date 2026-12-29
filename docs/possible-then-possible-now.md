# What was possible then, what is possible now, what stays necessary

2026-12-29. The owner added a principle ([17 in the working agreement](../AGENTS.md)): *architectural intention and the means of an age are two things.* Applied here to our guarantees. **Reading of the history; no contract changed.**

## 1. How an intention may be read

"They would have wanted it" can not be refuted, and so proves nothing. We rank what the sources show:

| | Evidence | Allows us to say |
| --- | --- | --- |
| **a** | the aim is stated | intention |
| **b** | it was built, even if taken back | intention, *and what stopped it, if they say so* |
| **c** | a workaround was made for lack of it | a need |
| **d** | its lack is named as a limit | a question that was seen |
| **e** | silence | **nothing**, neither wish nor refusal |

And "it was too hard then" needs evidence of its own: a reason given at the time, or a means that did not exist. *If others did it in those years, it was technically possible.* **That is not yet practicable for AROS:** [section 6](#6-four-questions-not-one).

## 2. Our guarantees, judged so

| Guarantee | Evidence | What stopped it | Today |
| --- | --- | --- | --- |
| **G1**, a library's memory is its own while it is open | **a, b, c** ([2010 to 2013](precautions-of-2013.md)) | the state hung on the caller's task; solved in 2013 | kept; even again |
| **What a program forgot comes back** (H3) | **a, b**: [1996, 1997](convergence-1997.md) | the last step was not written; no reason on record | runs in test builds |
| **Whoever holds a block may free it** | **a, b**: [2001](https://github.com/aros-development-team/AROS/commit/fdb65cc756), see 3 | taken back in 2002 | works in our lines, *not yet a guarantee* |
| **A block outlives who asked for it** | **d**: the same message | *named by the author:* one pool for each process | runs in test builds |
| **G2, G3**: it outlives the *library* | **e** | - | option in the synthesis |
| **No new refusal; exact also without memory** (H5, H8) | **e**; in 1997 the opposite, the allocation was refused | - | met by M's form of the memory |

**So the answer is mixed.** Four of six unfold aims that the history shows. For G2 and G3 the *general* thought, a block that outlives who asked for it, was seen in 2001. *Its use for libraries was not:* the same functions said then that they must not be used in one.

## 3. 2001: we had read it and not understood it

The change of 2001 puts in front of each block *the pool it came from*, so that `free()` works from another process, "with the limitation that the other process must be still alive when its memory get freed, because we use mempools and clib's mempools are allocated on a per-process basis". In 2002 it was [taken back](https://github.com/aros-development-team/AROS/commit/50c2934aeb): "there's no need ... at the moment, and because the way it was done wasn't the correct one anyway".

- **The block that knows where it belongs is the idea of our lines, 25 years earlier.** We came to it by another way; this shows that the place is real, not descent.
- The author names the open half, and its cause. *By that word the limit was circumstance.*
- Taken back for two reasons: no need then, and a fault that is not described. **What was not correct we do not know.** *By reading, one candidate:* nothing keeps the pool alive while another process frees.

**Corrections:** [the page on 2013](precautions-of-2013.md) counted a common `free()` among what was no aim. *It was one, in 2001.* [The page on parallels](parallels-by-question.md) said that no limit stood in the way of blocks outliving their library. *Too short:* the pool for each owner did. Nobody is on record who wanted to change that **for libraries**.

## 4. What the years have really changed

| | |
| --- | --- |
| **Not changed: that it could be built** | Counting holders was common: COM and Plan 9 did it in the 1990s. Nothing in our mechanisms needs a machine or a language of today |
| **Changed: that it can be shown** | the whole history searched in minutes; the same histories on six systems; a judge that finds 19 of 19 faults put in; a million steps of a model; the pools of 2013 put into today's system and run |
| **Changed: what is asked** | several CPUs; libraries with the C library inside, by the dozen; threads |
| **Changed: what others have learned** | order at an end, hooks that take themselves out: faults of years, written down |

**Our advantage is mainly in demonstrating, not in inventing.** Two cautions follow:

- *Being able to build and check more is no reason to build more.* What is built has to make the system simpler.
- Our means have limits as well: one CPU so far, emulation, and errors of our own. Today alone two conclusions fell by a second reading, one by a run.

## 5. What stays necessary, whatever the means

- **One address space: a pointer handed on leaves no trace.** No search and no computing power brings back what nobody noted.
- **To know who holds costs memory** for each pair that may differ.
- **Classic contracts**, and that exec and dos do not take on what belongs to a library.
- **Small machines.** On m68k bytes and cycles are a present condition, not a memory of the past.

*Possible today and once out of reach is not yet right.* G2 and G3 are still to be judged by their need. **Silence in the history does not count against them any more than for them.**

## 6. Four questions, not one

*Added the same day, after the owner's objection:* section 4 weighed only whether a thing **could be built**. Whether these people could build, show and keep it is another question.

| | Asks | Is answered by |
| --- | --- | --- |
| **Intention** | what did they want? | their words and code. *Binds nobody* |
| **Need** | what fails without it, for whom? | a failure, reproduced today. **The only one that can ground a guarantee** |
| **Technical possibility** | does anything exclude it? | the intrinsic limits |
| **Practicability** | can it be built, shown, brought in **and kept** by those who are there? | effort, people, tests; *it changes with the years* |

**What the history shows of practicability (read):** the split of the C library was [decided on 2008-12-14](https://github.com/aros-development-team/documentation/commit/753c815), stood as done in a branch in [January 2011](https://github.com/aros-development-team/documentation/commit/af049ca), and came into the main line in September 2013: *nearly five years, more than half of them after it was built.* All 30 commits of the last series were entered by one person, with others credited in some messages. **The dear part was not the idea but bringing it in.** For 1997 and 2002 no such reason is on record; for 2002 the message says that there was no need. *We do not fill that in.*

### The three initiatives and we

| | Problem they met | What they left open | Ours |
| --- | --- | --- | --- |
| 1996, 1997 | a program ends and leaves things behind | whose they are when one task runs many programs; who still uses them | life after an end |
| 2001, 2002 | memory crosses from one owner to another | the owner may end first | handing on, freeing |
| 2008 to 2013 | a module lives longer than the task that calls | what a module *gives* to its client | identity |

They did not seek one design, and no line of descent joins them. **What converges is the problem: in one address space with shared libraries, who asks, who uses and who ends are different parties.** Each initiative held one of the three and let the others go. *This is our reading, made knowing the end;* its test is whether the synthesis needs all three facts. So far it does: it notes who asked, lets others free, and hears of ends.

### What it means for the synthesis

1. **Need decides.** G1 and F20 have failures that can be reproduced. For G2 and G3 no real library was found that needs them. *That, and not the history, is what they lack.*
2. **History gives test cases.** Each reason for stopping is a question to us: 1997, does it work for a program that never asked; 2001, does the holder outlast the end; 2013, does the module need to know about it.
3. *Withdrawn the same day:* practicability as a criterion of the comparison. By the [owner](contract-decisions.md#2026-12-29-the-purpose-overcome-compromises-and-lower-the-complexity), no limits are set in advance by conjecture about what the community can understand, bring in or keep; that is judged on concrete solutions. **In its place: does the system really get [simpler](compromises-to-overcome.md)?**
4. **AI changes the cost of searching, building and checking. It does not change** who has to agree, who maintains, or what only hardware can show.
