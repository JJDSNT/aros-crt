# ISSUE-0009 — two tasks that use a DOS device first at the same time start two handlers

Status: cause demonstrated on 2026-12-25 with unmodified system files. No fix designed; nothing submitted. Independent of the CRT defect: proposed for suspension. Not a fault of libpthread or the C libraries, but it made their tests fail.

## Problem

`GetDeviceProc()` (`rom/dos/getdeviceproc.c`) finds a device without a running handler, gives up the DOS list lock, and calls `RunHandler()`. Nothing marks the device as "being started", and `RunHandler()` does not look again. A second task that arrives before the handler has set `dn_Task` starts another handler. The first task uses the port `RunHandler()` or `dn_Task` gives it at that moment; later calls all use the last handler's port.

Two consequences, both seen:

1. **Failed `Open()`**: a task creates an object in one handler and looks for it in the other: `ERROR_OBJECT_NOT_FOUND` (205). `pipe()` then returns -1 with `errno` 0, because its clean-up overwrites `IoErr()` before it is translated.
2. **A task waits for ever**: if the handler's code was loaded already (`dn_SegList` set), both processes run the same copy with the same variables. pipe-handler keeps its port in a variable (`PipePort`): the first process then reads the second's port, and packets sent to its own are never taken.

## Evidence

`tests/reproducers/dos-handler-start/devrace.c` uses dos.library and exec.library only in its tasks. Log: [results.log](../../docs/evidence/dos-handler-start/results.log).

| Devices without exactly one handler | hosted x86_64, one CPU | raspi-aarch64 SMP (QEMU) |
| --- | --- | --- |
| code not loaded, 4 tasks | 4 of 12 | 3 of 12 |
| code not loaded, 8 tasks | 18 and 16 of 40 | 1 and 3 of 25 |
| code loaded, 4 tasks | 0 of 25, twice | 0 of 25; in a second guest device 18, where a packet stayed in the first handler's port and the task waited for ever |
| handler running (control) | 0 of 12, 0 of 40 | 0 of 12 |

The wait for ever was not seen on one CPU. By reading, the window is there too, but smaller.

Upstream's `fd_concurrent` on raspi-aarch64 SMP failed because of this, not because of libpthread:

| | unchanged libpthread | reworked libpthread |
| --- | --- | --- |
| `PIPE:` not started before | 11 of 12 pass, 1 hung | 8 of 11 pass, 3 with one failed call |
| `PIPE:` started before | 12 of 12 pass | 12 of 12 pass |

The failures are not spread evenly over the two libraries; with this few runs that does not show a difference, and the trace below gives the same failures and hangs with the unchanged library alone. One of the 24 guests is not counted: it trapped in the system's boot, "Stack extends out of range" on CPU 1; not investigated. The trace `fdtrace` shows the failing call (`pipe`, or by dos.library calls the `Open()` for reading) and, in the guests that hang, threads that wait for the DOS packet signal in `pipe()` and `close()`.

## Layer and contract

dos.library: at most one handler may be starting for a device node, and a task that arrives meanwhile waits for the result. Points a design has to settle:

- Some handlers leave `dn_Task` empty on purpose so that each open starts a new process (con-handler says so in a comment). Waiting tasks must look again at `dn_Task` and start one of their own if it is still empty.
- A handler may take DOS list locks while it starts, so the wait cannot hold them.
- A handler that uses its own device while starting must not deadlock.
- A failed start must wake the waiting tasks.

Alternatives not yet compared: state in the device node (its layout is public), a private list of starts in dos.library, one semaphore for all starts (simple, but a handler that opens another device while starting would need it recursively from another process).

`pipe()` losing the error is a separate, small fault in posixc.

## Use in tests

Tests of other layers start `PIPE:` first; the runner does not do it, so that this fault stays visible.
