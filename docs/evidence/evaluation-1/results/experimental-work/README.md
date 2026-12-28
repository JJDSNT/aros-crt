# Host lifetime experiments

Run `python3 run.py` from this directory (or pass its full path).
Only the host models are compiled; these are not AROS integration tests.

Predictions recorded before execution:
- lookup: releasing the lookup lock without retaining its object permits UAF;
  acquiring an operation reference under that lock prevents this schedule.
- owner: a borrowed base pointer permits UAF if its owner is destroyed first;
  retaining the owner prevents this schedule.
- identity: address membership accepts a new object at a stale pointer's address;
  an independently stored generation rejects it.
- callback: unlocked snapshot invocation may follow unload; pinning residency
  at snapshot prevents this schedule.
- nested (added after the first four runs): replacing then clearing a context
  slot loses an outer program's context; restoring the previous binding retains it.

All bad versions must fail, all fixed versions must pass. The runner checks exit
codes, saves individual logs, and writes results.txt. Two failures are ASan UAFs;
three are explicit invariant violations. Initial LeakSanitizer execution failed
because of the execution environment's ptrace limitation; final runs disable leak
checking. No leak result is claimed. Final run completed in less than one second.

Limits: selected schedules, abstract allocation and unload, no AROS ABI, no Exec
scheduler or device emulation, no AArch64 memory model, no proof that a given
schedule is reachable on AROS. Fixed versions are demonstrations, not patches.
