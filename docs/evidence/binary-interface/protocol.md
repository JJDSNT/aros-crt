# Binary interface and quality attributes: protocol

Written on 2026-12-25 and committed **before** the reading. By reading only; nothing is built or run. Source: upstream `5e0716c030`. No mechanism is compared or preferred.

## 1. Questions

| | Question | Serves |
| --- | --- | --- |
| **B1** | What of the C library is fixed inside an existing program, library or driver, and what is looked up at run time? | AQ-14 |
| **B2** | What does a call carry that could say for whom it is made? | AQ-07, AQ-08 |
| **B3** | Which parts of the state objects are public, and who reads them directly? | need apart from state |
| **B4** | Which code runs at the start and end of a program or library, and whose binary is it in? | AQ-04, 05, 06; end of *findable* |
| **B5** | Can a function be used without the state that comes with opening its library? Can state come into being at first use? | G-feasible |
| **B6** | What can be known about a caller that says nothing? | AQ-12, 19 |
| **B7** | What differs between processors? | G-arch |
| **Q1** | Which qualities decide whether a solution is viable, why, and what evidence would a limit need? | AQ-13 |

## 2. Classes of restriction

| Class | Test | Refuted if |
| --- | --- | --- |
| **fundamental** | follows from the processor, from Exec's or DOS's model, or from the language; no CRT can change it | a way around it exists in AROS or in another runtime we have read |
| **public commitment** | published in headers or documentation for use by others | no consumer could have relied on it, or the text excludes use |
| **compatibility need** | not promised, but contained in or used by existing binaries | the binaries contain nothing of it |
| **historical convention** | general practice, without a text and not fixed in binaries | a text, or a binary dependence, is found |
| **present implementation** | could be different without anything outside noticing | something outside does notice |

For each restriction also: **what would have to follow if it were changed.** "Can be changed" is never written without this.

## 3. AQ-07 and AQ-08

Three outcomes were named beforehand: a call can show for whom it is made *always*, *in some cases*, or *not at all*. What counts is what arrives at the function, not what a programmer could know.

- *always* is refuted by one ordinary call that arrives identically for both purposes.
- *not at all* is refuted by one ordinary case in which it arrives differently.

## 4. Predictions

1. The answer to B2 is *in some cases*.
2. At least one restriction that we treated as fixed is only present implementation.
3. At least one thing that we treated as free is fixed in existing binaries.
4. Part of the end of a program is in the program's own binary. Corrections there would not reach programs that are not linked again.

## 5. Responsibility and ending

The owner asks whether three things have to be told apart: responsibility for state, authority to decide its end, and the duty to carry the end out. Test: find cases in which each pair differs, and see whether the distinction explains something that one responsible does not. If every case can be described without it, it is dropped.

## 6. Limit

Same hand as before; no independent reader.
