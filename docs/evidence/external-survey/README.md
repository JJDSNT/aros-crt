# External software survey: sources

Taken on 2026-12-25. `sources.tsv` lists each repository with the exact commit and how it was examined. Results: [external software](../../external-software-survey.md).

- **searched only**: whole tree searched for the patterns below; matches looked at, nothing else.
- **read in part**: besides that, the relevant files were read. No repository was read completely.

Patterns: private entry points (`__posixc_*`, `__stdc_*`, `__stdcio_*`, base names, `__aros_setoffsettable`); `RunCommand`, `LoadSeg`, `CreateNewProc`, `NP_Entry`, `pthread_create`; `cli_Module`, `Detach`, `SetFunction`; `FILE *` in library interfaces; comments joining C runtime terms with task, thread, opener, exit, leak or resident; module configuration (`options`, `rellib`) and link flags. For contrib also the subjects of its history.

Nothing was built or run. The repositories are not copied here.
