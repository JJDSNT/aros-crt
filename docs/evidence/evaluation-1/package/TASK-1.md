# Task, part 1

You are one of several evaluators who work apart and do not know of each other's work. You get the sources of AROS, an operating system compatible with AmigaOS, at one fixed commit, in `src/`. Some evaluators also get other material; your perspective says so.

**The subject.** Programs and shared libraries in AROS use a C runtime (`stdc.library`, `posixc.library` and others). Memory, streams, descriptors, settings and code come into being on behalf of somebody, are passed on, and have to end at some time. Programs, tasks, threads, child processes, loaded libraries and devices all come and go, in any order.

**The questions.**

1. What does the system do today? Say what you found, and where (file, function).
2. Which responsibilities are there, by their nature? Who can know the facts that each of them needs?
3. What must a sound architecture guarantee, and from what do you derive that (a documented contract, compatibility, logic)? What is a matter of choice?
4. Which architecture would you propose, or which few if you see several that are really different? Say for each what it costs, whom it burdens, and what would show that it is wrong.
5. Which component should answer for what, and where in the system should that physically stand? These may be two questions.
6. What do you not know, and how would one find out?

**Rules.**

- Nobody has told you what is expected, and there is no preferred answer. "Nothing needs to change" and "the question is put wrongly" are answers, too.
- Read the sources; do not rely on comments alone. Mark each statement: **read** (with file and function), **tried**, **derived**, **known from elsewhere** (your general knowledge, not to be checked here), or **guess**.
- The present code is no proof that something is right, nor that it is wrong.
- Classic 68k AmigaOS programs and libraries, and existing AROS programs, have to go on working. Main target x86_64; also AArch64, several CPUs, and m68k with little memory.
- Work only in your folder. Do not change `src/`. Do not use the network.
- Your answer to this message is your report, complete, in simple English, as Markdown, 1500 to 3000 words. It is kept word for word. Name your three weakest points at the end.
