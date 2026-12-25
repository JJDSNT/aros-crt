# Background needed to read the sources

Facts about mechanisms, no evaluation. Check them where they matter.

- **Library base.** `OpenLibrary()` returns a base; calls go through its vector table. Exec counts openings; at zero a library may be *expunged*, usually when memory is short, by whichever task needs memory.
- **`tools/genmodule`** makes the opening and closing code of libraries from a `.conf` file. `options`: no option: one base for all; `peropenerbase`: a new base for each opening; `pertaskbase`: one for each task, with rules for when an existing one is handed out again; `rellinklib` and the relative link libraries: a library's calls find the base through the task or through the library's own current base; `norootrellibs`: the library's root base opens none of them.
- **Task storage** (`rom/task`, structures in `rom/exec`): each task has an array of values. A slot number is given out once and valid for all tasks. Programs started by `RunCommand()` run on their caller's task and use the same array, unless something changes this.
- **Start of a program:** `compiler/startup`, `compiler/autoinit` (sets of functions, called by priority; the list of libraries is opened first), then the C library's own start code, then `main()`.
- **Ways to run a program:** `RunCommand()` (`rom/dos/runcommand.c`) in the caller's process; `CreateNewProc()` in a new one. `pthread_create()` uses `CreateNewProc()`.
- **C libraries:** in some sources three (`stdc`, `stdcio`, `posixc`), in others one (`crt`, with its parts in subdirectories). Read the `.conf` files first.
- **exec() and vfork():** the parent's task pretends to be the child until exec or exit; then a child process takes over.
- A library that the program opened may itself open the C library.
