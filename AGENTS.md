# Working agreement

This project aims to improve upstream AROS, not replace its CRT. Begin with docs/root-cause-analysis.md, docs/upstream-audit.md and docs/roadmap.md; treat AI_context/current_state.md as the checkpoint.

- Distinguish observations, source-derived hypotheses, proposed designs and qualified results. No completion claim without evidence.
- Pin upstream revision, SDK, toolchain, image, target, CPU count and all applied patches for each experiment. Prefer a matched SDK/image from aros-sdk.
- Reproduce the original failure and a negative control before changing behavior; retest with a current CRT including #2587 and relink absolute-startup clients.
- Audit prior art and active upstream work. Do not submit or combine unrelated changes, or silently modify other repositories.
- Preserve native AROS conventions, public ABI, vector offsets, existing ownership contracts and library lifecycle. Propose any contract change explicitly before implementation; discuss with upstream maintainers.
- Design endianness-agnostic and pointer-width-agnostic code; do not assume x86 ordering, atomics or TLS behavior. Verify UP and SMP separately.
- Keep tests bounded, with logs of expected versus actual outcomes; use isolated hosted guests or QEMU. A timeout, crash or skipped test is not a pass.
- Original project material is MIT; preserve original upstream license and notices in derived files and patches. Do not duplicate third-party source unnecessarily.
- Document findings, alternative solutions, limitations, and follow-up issues; update current_state and roadmap after each evidence gate.
