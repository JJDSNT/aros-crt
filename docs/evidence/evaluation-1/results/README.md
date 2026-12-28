# The reports, word for word

Part 1 (sources only) and part 2 (with the contract), before any comparison. `SHA256SUMS` is of the files as they were given. Links that begin with `/work/` point into the container of the experimental evaluator; what lay there is in [`experimental-work/`](experimental-work).

*One interruption:* part 2 of the experimental evaluation was started twice. The first start was refused by the program because of an option of ours, before the evaluator saw anything; the session was then continued.

## The architectural report of the confronted stage

The first file `architectural-3.md` (commits `7232ccb` to `c608eda`) held only a message that a usage limit was reached. *The author published it as a report and said that all twelve were there, without looking.* The same question was then put again, in the same session of the evaluator, word for word ([TASK-3](../package/TASK-3.md)), with the same folder as before: the state of this repository at `0094f29` without `evaluation-1/`. So the evaluator saw none of the other reports, none of our later pages and none of the owner's later messages.

**Checked in the evaluator's own log before the report was read** ([audit_reads.py](../tools/audit_reads.py)): 378 readings and searches, none outside the folder, no trace of the other reports. The same for the systemic evaluator (396). *What differs from the others:* the question stands twice in the session, and about 60 steps of reading were done before the interruption. `ask.sh` allowed `Grep` and `Glob` without a limit on the path; that was a hole in the isolation, and by the log it was not used. For the two Codex evaluators the folder was the only one mounted.
