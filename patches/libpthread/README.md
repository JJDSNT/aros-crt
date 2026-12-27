# `libpthread` in libraries

Corrections of F54 and F55, for `5e0716c030`: [causes, alternatives, dependencies, results](../../docs/libpthread-in-libraries.md). **Candidates.** Independent of the prototype M. *Not submitted; nothing goes upstream without the owner's authorization.* `libpthread` has its own licence, which its files name; genmodule has AROS's.

**With the rework of the keys** ([0001, 0002](../pthread-keys/rework/)): apply those two first, then these three; no conflict. [Tested together](../../docs/libpthread-in-libraries.md#results-1), 2026-12-27.
