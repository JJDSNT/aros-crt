# Two tasks start one DOS device

`devrace DEVICES TASKS [cold|loaded|warm]`: see the comment in `devrace.c` and [ISSUE-0009](../../../AI_context/issues/ISSUE-0009.md). Build with the target's compiler, run with [run.sh or run-raspi.sh](../pthread-keys). `warm` is the control and must report no failure. `STUCK` means that a task waits for a packet's reply; the program then does not end.
