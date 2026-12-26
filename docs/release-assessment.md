# Could the suite be a first release?

2026-12-26, at the owner's request. **Assessment only: no tag, no release, no publication was made or is authorized.**

## Answer

**Yes, as a release of the qualification suite, not of a CRT; and not today.** Content and evidence are ready. What is missing is that somebody else can run it: nobody but us, on this machine, ever has. That is the one thing a release promises.

## What it would be

*AROS CRT qualification suite*, version equal to the suite's own. Proposed name `suite-2.0`; "2.0" of the *suite* would mislead as the first release of the *project*, so the text has to say so at the top.

| Part | State |
| --- | --- |
| tests, controls, judge | ready, MIT |
| catalogue, expectations with grounds, coverage, named gaps | ready |
| evidence of all results | ready, 4 MB |
| reference bases | as patches and checksums; **not as binaries** |
| the proposals and the prototype | stay outside: they are work in progress |

**Without AROS binaries.** They are under the AROS Public License, which brings duties of its own, and the suite does not need them if the way to build them is described.

## What stands in the way

*Update, 2026-12-26:* 2, 3 and 4 are done ([how to run it](run-the-suite.md)); 7 is done; 1 in part (one variable, `PAIR`; the pair itself is not to be had). The criterion below was met on our own machine with our own pair ([trial](evidence/clean-trial/README.md)); the same by somebody else is open. The version would be 2.2 or later.

| | Finding | Needed |
| --- | --- | --- |
| **1** | Scripts expect the pair at `~/aros-sdk/hosted-x86_64/current`, and the pair embeds its own path. aros-sdk is public, but guest and toolchain are not in its repository's files | one variable for the pair; instructions that build it from upstream's revision; or the pair as a download of aros-sdk, a separate decision |
| **2** | How a base is built (worktree, patches, `make compiler-posixc-quick`, `genmodule`) is known to scripts in the ignored `.work/` only | a script `make-base.sh` in the repository |
| **3** | One command that runs everything and compares with the stored verdicts does not exist; comparison was done by hand | `run-suite.sh`; the comparison exists since today (`compare.py`) |
| **4** | Requirements of the host are unwritten: user namespaces, overlay mounts, Xvfb, Python 3, `ip`, about 10 GB, no KVM | a list and a check at the start |
| **5** | The guest's launcher lives below `reproducers/pthread-keys` | move, or name it |
| **6** | README and early documents speak of stages that are over | a short entry page: what, how, results, limits |
| **7** | **The public history holds local paths** (one commit, 62 generated files). A tag pins history | the owner decides *before* the first tag; afterwards a rewrite would break it |
| **8** | Correspondence of third parties in `docs/community` | already cleared by the owner for the repository; to be confirmed for a release |

**The criterion:** a fresh clone, in an empty home directory, without `.work/`, following only the written instructions, gives the stored verdicts of `5e07`. Best by a person or agent who has not worked here. Until then "reproducible" is an assumption.

## When

**Recommended: prepare 2 and 3 now, the rest and the release after the first prototype.**

- *For 2 and 3 now:* the prototype needs both itself. Each version of it is a base to build, name and compare.
- *Against the release now:* the first line to be tested is the first real use of the suite on a system it was not made on. Suite 1 needed repairs at every round. A release before that would probably be followed soon by another.
- *For a release soon after:* others could check our expectations, which is what we lack most. All tests are ours.
- *Against waiting until a solution exists:* the suite is useful without one, and independent of which line is chosen.

**A risk to state in it:** the suite would be read as an authority. Its expectations are partly not grounded (of 106 entries of the catalogue 57 are grounded, 22 assumptions, 26 open, 1 withdrawn), tested on one target with one CPU. The release has to show that at the top, not in an appendix.
