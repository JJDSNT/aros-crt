# The core's own tests of the prototype M.1

`run.sh` builds a small library and a client, and prints facts for each system. `FORM=each` builds the library with a base for each client; it must be written by the genmodule of the system (`GENMODULE=SYSTEM/genmodule`).

| Line | Expected |
| --- | --- |
| `first`, `second` | each program's file has its own line and the library's: the library prints for whoever calls it |
| `kept`, `early memory` | 1: what the library keeps is whole after its first client has ended |
| `early file` | more than 0: a file opened while the library was loaded can still be written to (only `FORM=one`; -2 means that there is none) |
| `errno` | 2, the error of the library's call |
| `cycle` | unloaded 25 (`0x19`) of 25 times, nothing lost but noise (256 bytes) |
| `outlive` | unloaded 1, block whole 1, then `freed`: a block that the library gave to a program is the program's, also after the library has gone |
| `r:` (release) | the library stays after its first program (`after` 1). A client without a C library uses it (`mnative rc 0`), then it is unloaded (`end` 0). The memory of the first program belongs to somebody else by then: `changed` 0 both times |
| `w:` | the wrong case: the first program leaves its C library bases entered in the `posixc` base. Where the library shares that base, `changed` is not 0, or it crashes. Where it has its own (line M) nothing can be left behind |
| `l:` | `cycle` as a program, five times: whatever a run holds back comes back at its end: `missing` 0 |
| `tidy` | as `cycle`, but the library gives back what it keeps: 0. In `cycle` it forgets a block, and nobody can tell it from one that the program was given: from M.2 on it stays until the program ends |
| `x:` | programs that leave by `Exit()` with `mown.library` and the stock `z1.library` open: later programs work, `changed` 0 |
| `n:` | openings of the C libraries (`mcount`, an internal fact): *count1* and *count2* equal, ten programs left by `Exit()` in between. *count3*, after ten more that leave `z1` open: with fault f3 it is lower, for the base was freed under `z1` |
| `ONLY=k` | cost in time. Alone on the host |
