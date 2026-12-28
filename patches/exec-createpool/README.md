# F78: a pool without memory for its index is no pool

Independent repair for `exec`, base `5e0716c030`, branch `exec-createpool` of the working tree. **Candidate: in no base, not for upstream without the owner's authorization.**

**Cause.** With memory managed by TLSF each pool has an index of its own, in a separate allocation. `mhe_InitPool()` gives NULL if that fails; `AllocMemHeader()` did not look. `CreatePool()` then returned a pool without an index. *On x86_64 its first use crashes. On AArch64 (QEMU) it does not:* there the address 0 can be read and written, and the pool works in memory that belongs to somebody else.

**Repair.** `AllocMemHeader()` gives its block back and returns NULL. Its two callers, `CreatePool()` and `AllocPooled()`, handle NULL already.

| [`pool`](../../tests/reproducers/exec-createpool), 36 cases, each 20 times | Unchanged | Repaired |
| --- | --- | --- |
| x86_64 | crash in `tlsf_malloc()`, second case | 36 right, 0 bytes stay |
| AArch64, QEMU | 9 wrong: a pool is given that has no index | 36 right, 0 bytes stay |
| m68k, no TLSF | the first cases right; no allocation through the vector, so nothing to fail; *not run to the end within 100 s* | not touched by the change |

What a pool takes, and how many allocations it makes, is the same before and after on x86_64 and AArch64. [Output](../../docs/evidence/part-2/f78.txt).

*Compatibility:* a caller that is told NULL where it got an unusable pool before. The autodoc allows NULL.

**Open:** the suite on x86_64; the MungWall setting was read, not run.
