# ISSUE-0010: AllocAbs() can create a free block of size 0

Status: open, **independent of the CRT, suspended**; mechanism demonstrated 2026-12-25. No fix designed; nothing reported upstream.

- `tlsf_allocabs()` in `rom/kernel/tlsf.c` (upstream `5e0716c030`; the tested kernel is `d02e9b6ff6`) splits a free block at the requested region. It does not check that the remainders are large enough. The test before the second split, `(SIZE_ALIGN + GET_SIZE(breg)) > region_size`, is always true, so the remainder can have size 0, or a negative size that wraps round.
- The next operation on that list stops with `free-list corruption` and an illegal instruction in the kernel.
- Seen in 12 guests of the R1 runs, with the unchanged and the experimental dos.library. In all 12 the reported block has `size=0`; in two the bucket is 57/31, which only a wrapped size gives ([extract](../../docs/evidence/r1/allocabs.txt)).
- Trigger: our probe `r1driver expunge` asks for 512 bytes at an address inside a small free area. An ordinary program rarely calls `AllocAbs()`.
- For the R1 evaluation these runs are excluded.

To resume: a small test that asks for the last bytes of a free block in steps of 16; then compare with `tlsf_malloc_aligned()`, which handles remainders.
