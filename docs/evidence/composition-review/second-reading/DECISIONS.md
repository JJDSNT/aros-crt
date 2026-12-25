# Decisions of the project owner, summarized by the author

- No mechanism is obligatory for all. Each composition defines its own way to objects; none is given a property whose mechanism it does not define.
- For memory the *property* is required, not a form of representing ownership.
- A library as a party of its own: only in compositions that know it so. Its life is different from that of the single states it answers for. Its own state must not depend on its first client.
- `vfork()`, `exec()`: tell apart what ends, is inherited, is transferred. The end of a run is not the end of everything that came from it. What the contract does not determine stays open.
- Running calls at an end: no common policy. Each composition states its own as its idea gives it; otherwise *postponed*. No artificial diversity. QA-036 is kept.
- Definitions special to AC3, AC4, AC5, AC6 are accepted as definitions, not as adequate. Operations that serve two responsibilities at once are not taken as solved.
- Streams 0 to 2: each composition states how it provides them. Linking or compiling again excludes nothing. The same limit gets the same treatment everywhere.
- Not calling exit functions after `Exit()` can be a composition's policy, not a guarantee. When exit functions of libraries run stays open (AQ-04, QA-057).
- Limits that are defined are a legitimate result. Definitions need not be perfect. Points still open stop only the judgements that depend on them.
