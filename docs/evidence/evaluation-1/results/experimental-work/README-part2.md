# Contract model predictions (before first execution)

Run python3 contract_models.py. No AROS code is compiled by this script.

1. Erasing all opener-history information when the last block is freed merges
   histories that H1/H8 distinguish. Keeping that information avoids collision,
   but deliberately does NOT satisfy literal H3's all-accounts-erased reading.
2. Injected tracking allocation failure: omitting the opener violates exactness;
   using all owners violates exactness too. Preexisting exact state avoids both.
3. CRT-close reclamation violates safety in at least one ordering; ignoring
   CRT-close and reclaiming only after free or unload+last-owner-end passes all
   120 serial orderings. This does not model concurrent implementation races.
4. Five independent membership bits cannot be truncated to four without merging
   histories. This is a witness; the general lower bound is a counting argument.
5. Growth of an original allocation can introduce failure under literal identical
   free-byte conditions. The contract explicitly allowing growth may instead
   intend only prohibition of additional allocation sites.

Expected: every faulty mechanism is rejected; corrected mechanisms pass their
local checks. They are not asserted to satisfy the entire approved contract.
