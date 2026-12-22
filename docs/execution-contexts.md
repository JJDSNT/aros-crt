# Execution contexts

## Questions to settle before implementation

1. What is the existing AROS contract for identifying program instances vs tasks, including CLI, Workbench and Run?
2. Which slots and fields are intended to be inherited, preserved, rebound or restored by RunCommand, CreateNewProc, vfork and exec?
3. How are existing relative-base getters and per-task libraries affected if the program identity changes independently of pr_ReturnAddr?
4. Where can an execution identity be represented without breaking the public Process structure, ABI or assumptions of third-party code?

## Candidate model

A command activation has a unique logical identity within its task (potentially an opaque context object/generation). Enter establishes the frame; leave restores the enclosing frame on all normal and error paths. A worker receives the intended context according to explicit inheritance rules. The lifetime of an activation identity is separate from reference-counted retained base objects.

Investigate extending reuse checks only for affected runtime libraries vs a general opt-in genmodule contract. Do not change all pertaskbase libraries blindly. A generation counter is not sufficient if it permits stale pointer resurrection, wraps while references are live or fails to preserve nesting.

## Acceptance

Same Shell A/B must get independent program state even if return addresses repeat; open/close within A remains compatible. A nested command restores A's context. Late cleanup of a retained A base cannot modify B's binding. Worker startup, failure and teardown cannot leak or alias context IDs. Verify current TaskStorage behavior, locking and slot inheritance before any design commitment.
