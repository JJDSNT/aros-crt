# Discussion on upstream #2100: what we learn from it

Started 2026-12-25. Summaries of public comments, checked against the source; the originals are authoritative. The [roadmap](../roadmap-2026-12-26.md) was replaced on 2026-12-26.

## Decisions of the project owner, 2026-12-25

1. **Direction:** aligned with Kalamatee, the maintainer: keep the current model and define ownership and lifetime properly.
2. **Per-opener bases** as in deadwood2's line are **not pursued** here. The experience behind them stays useful as evidence.
3. **No further participation in the discussion until we have something new** to contribute. The reply drafted below is not sent.

How ownership and lifetime are to be defined is still open: no mechanism (restoration, slots per run, run identifier) is chosen by this, and no implementation starts.

## 1. deadwood2 and Kalamatee, 2026-12-25

**[deadwood2](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8059461291)** gave up per-task bases because a base can be used by unrelated code or after its task's death. Patching such edge cases would, in their analysis, add complexity and new edge cases. In the per-opener design the base always comes from the client code. The drawback named: a program and its libraries no longer share a base automatically (example: a `FILE *` opened by one and closed by the other); real cases were few and got workarounds.

**[Kalamatee](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8064050011)** answers that this exchanges lifetime edge cases for sharing ones, that stdc is already per-opener upstream and needed the shared pool of #1809, and that resident libraries would still hold their first opener's streams (#1699). They prefer to keep the current model and "define ownership and lifetime properly".

### Checked

| Statement | Result |
| --- | --- |
| stdc is per-opener upstream | **confirmed** at `6b205e2b6b`: stdc and stdcio `peropenerbase`, posixc `pertaskbase` |
| It needed a slot-based shared pool | **confirmed** by #1809. Limit: its first case comes from stdcio opening a stdc base of its own. deadwood2's line has one `crt.library`, so that case should not arise there. Worker threads and `vfork()` are the other two |
| Per-opener bases leave the streams of a resident library with its first opener | **confirmed by deadwood2's own line**: [cc7496c858](https://github.com/deadwood2/AROS/commit/cc7496c858) (2026-07-21) works around exactly this for Mesa ("when then opener is gone, streams become invalid"; crash on the second run) and says that a proper solution is still needed |
| Sharing needs further arrangements | supported: descriptors at exec ([c4af502d51](https://github.com/deadwood2/AROS/commit/c4af502d51), 2026-12-07), an experimental shared base ([7e33c68df6](https://github.com/deadwood2/AROS/commit/7e33c68df6)) |
| Patching edge cases creates new ones | our R1 results are an example: restoration ended contamination and brought errno in foreign memory and larger losses |

All by reading. Neither line was run for this.

### What it changes for us

- **Corrected:** we had written that per-opener bases satisfy requirement 6, ownership by the library. For the standard streams they do not. The [comparison](../r1-alternatives.md) is changed.
- **Strengthened:** resident ownership (#1699) is separate from the isolation of runs. Two different models of the CRT both have it.
- **Common ground:** both describe the problem as one of lifetime and ownership. They differ in the remedy: remove the implicit sharing, or define its rules.
- **Direction:** Kalamatee does not favour a conversion to per-opener bases. That is a preference with reasons, not a specification, and says nothing for or against restoration, slots per run or a run identifier.

### Still open

- What a slot value may rely on, and whether the end of a program run is something the system should know. Neither comment answers our two questions.
- What deadwood2's line needs the slots and their restoration for today. By reading: a program's context (`ProgCtx`), so that a nested program does not replace its caller's. Inference, not confirmed by the author.
- The idea behind the `NewStackSwap()` wrapper.
- No answer yet from tomaszstaniak, bsek and jonx.

Upstream master moved to `6b205e2b6b`. Of the files that matter here only posixc's descriptor reservation changed (`c74bd51a17`); slots, genmodule, `RunCommand()` and #2904 did not.

## Draft reply, not sent

**The owner decided on 2026-12-25 not to send it.** Kept as a record of the question.

> Thank you both, this helps a lot.
>
> @deadwood2, a base that stays usable after its owner is gone is what I see here too. Your warning about patching edge cases also fits my results: restoring the slots ended one fault and brought others.
>
> @Kalamatee, defining ownership and lifetime makes sense to me as the place to start. It is needed in either model: [cc7496c858](https://github.com/deadwood2/AROS/commit/cc7496c8583f61833f45fd17f5fdc0b3e5f6329f) works around the stream problem of #1699 with per-opener bases as well.
>
> Three lifetimes seem to be involved, as jonx also put it: the task, one run of a program, and a resident library. Slots know only the first. So the question I would start with is: should one run of a program, as started by `RunCommand()`, be a lifetime that the system itself knows, so that a slot value can be tied to it? Or should slots stay tied to the task, with each user responsible for the rest?
>
> If it helps, I can write down what each current slot user relies on today, and where these assumptions conflict, as a short text to discuss here before anyone changes code.

## 2026-12-29: a program that opens a GL library redirects those after it

[Comment](https://github.com/aros-development-team/AROS/issues/2100#issuecomment-8183423784) by tomaszstaniak, on an official nightly: after a GL program has run in a Shell, the redirected output of every later program goes to the console, though `Output()` is right; with the GL program in a process of its own it does not happen. *It is no new cause, but the plainest form of the known one so far.* Reproduced here with `freetype2.library` and `egl.library`, without a driver, and explained: [slice 2, 7.1](../slice-2.md#71-l1-the-new-report-reproduced-and-explained). **Nothing was answered there.**
