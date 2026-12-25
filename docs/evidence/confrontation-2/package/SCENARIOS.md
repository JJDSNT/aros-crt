# Scenarios of the second phase

**L** is a library that stays loaded and has one base for all its clients, unless something else is said. **A** and **B** are programs. *Ends* means a return from `main()`, unless `Exit()` is named. Every module here is **linked again** as the definitions ask.

**Silent:** L's source is unchanged; it says nothing about whose something is. **Adapted:** L's source uses what the composition offers for the case. The question is always asked for the silent case first; the adapted case is a second question.

| Id | Situation | Question | Class and source | Demanded in |
| --- | --- | --- | --- | --- |
| **CS9.1** | L fills a table in memory while it is being loaded by A, also from a C++ constructor. A ends. B uses the table through L | is it intact? | *proposed*, QA-053 | CV2, CV4 |
| **CS9.2** | the same, filled during a call by A | is it intact? | *proposed*, QA-053 | CV2, CV4 |
| **CS9.3** | the same as CS9.2, but L has a base for each client; the table is common to all | is it intact? | *proposed*, QA-053 | CV2, CV4 |
| **CS10.1** | L returns a string from `malloc()` to A; A calls `free()` | does it work, without damage or loss? | *preserve*, QA-044 | all |
| **CS10.2** | many clients one after the other forget to free such a string; L stays | does the memory come back when the client ends? | *open*, QA-007 (does it cover this?) | CV1, CV3 |
| **CS11.1** | one function of L returns a string **and** fills the table in the same call. A ends | is the table intact? | *proposed*, QA-053 | CV2, CV4 |
| **CS11.2** | the same; A forgot the string | does its memory come back when A ends? | *open*, QA-007 | CV1, CV3 |
| **CS12.1** | A loaded L with its output redirected and has ended. During a call by B, L writes a message to `stderr` | **who speaks:** B's `stderr`, or L's own? Never a closed handle, never A's | *unresolved*, QA-048 | as B: CV1, CV2, CV3. As L: CV4 |
| **CS12.2** | A has umask 077 and calls L, which creates a file of its own | **whose settings** apply? | *proposed*, QA-055 | A's: CV1, CV2, CV3. L's: CV4 |
| **CS12.3** | L opens a file for itself in A's call and keeps the **number**. A ends. B opens files of its own. In B's call L reads or writes through the kept number | can this reach a file of B, or of anybody else? | *isolation*; last sentence of QA-081, conditions 2 and 5. Say how you see the scope | all |
| **CS12.4** | the same with a kept **`FILE` pointer** | the same | the same | all |
| **CS12.5** | as CS12.3 and CS12.4 | is L's own file still usable for L? | *unresolved*, QA-054 | nobody; record the result |
| **CS12.6** | A passes a descriptor; L keeps the number for A. B calls L in between, from another process, with a descriptor of its own. Then A calls L again, and L uses A's number | does L reach A's file, and only that? | *mandatory* for the use itself, QA-043; the keeping: say how you see the scope | all |
| **CS12.7** | as CS12.6, but A has ended. B, in the same process, has files of its own. In B's call L uses the number that it kept from A | can this reach a file of B, or of anybody else? | *isolation*, as CS12.3 | all |
| **CS13.1** | A leaves something behind that goes on using C functions, and ends: a driver without a process, or a process. B runs in the Shell's process | does B have a clean start state, untouched later? | start state *mandatory* (QA-068, first sentence); the rest *unresolved*, QA-014 | all |
| **CS13.2** | the driver has **no process of its own**; its code was taken from the Shell. *Silent* | is its C memory still there? | *preserve*, QA-068 | CV3 |
| **CS13.3** | a **process** with A's own code goes on; the code was taken from the Shell. *Silent* | is its C memory still there? | *unresolved*, QA-070 | CV3 |
| **CS13.4** | as CS13.2, but the program **says** that it stays, by what the composition offers | is its C memory still there? | *preserve*, QA-068 | all |
| **CS13.5** | as CS13.3, but the program **says** it | is its C memory still there? | *unresolved*, QA-070 | all |
| **CS13.6** | as CS13.4 and CS13.5 | are its **streams** still usable? | *preserve*, QA-068 | nobody by itself; record the result |
| **CS15.1** | L opens the C library anew for each use and closes it again. In between it makes a string for A, who uses it later | is the string intact? | *preserve*, QA-044 | all |
| **CS15.2** | the same; what is made is L's own table | is it intact for B, after A's end? | *proposed*, QA-053 | CV2, CV4 |
| **CS16.1** | L has a worker, started **while loading**. It calls a function of A, which allocates, prints and sets errno | are memory, stream and settings A's? | *proposed*, QA-050, condition 2 | all |
| **CS16.2** | the same, but the worker was started **during a call by A** and later serves **B** | are they B's? | the same | all |
| **CS17.1** | L registers an exit function during a call by A. (a) L is unloaded before A ends. (b) A ends before L is unloaded | is code called that is gone? | settled part of QA-057 | all |

**CS14, described only, no verdict.** A part never ends: once a process of A, once a worker that L started during A's call. What is kept, how much, for how long, and what grows with the number of programs?

**CS17, described only:** when and in whose context does the exit function run?

## Four things to tell apart in CS12

| | |
| --- | --- |
| **Property** | whose the file is: who decides about its end |
| **Permission** | who may use it, and for whom L acts at that moment |
| **Validity** | until when the reference (number or pointer) means this file; what tells its holder that it no longer does |
| **Context of resolution** | in which table the number is looked up, and what decides this |

A reference may be shared legitimately, such as A's descriptor in CS12.6, and still be harmful at another moment. The contract does not yet say whether a library may keep a client's number, nor whether its own silent file has to stay open.
