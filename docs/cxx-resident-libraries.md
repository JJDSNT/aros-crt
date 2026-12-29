# C++ in resident libraries

What a disk-loaded AROS library written in C++ gets from the toolchain, genmodule and the CRT, what it doesn't, and where each missing part belongs. Analysis only: nothing here is implemented or accepted. Baseline and markers are those of [the OpenAL findings](openal-findings.md).

## What a program gets and a library doesn't

| Step | Program | Library |
| --- | --- | --- |
| Unwind tables registered | `__startup_initexit()` | **no** |
| Global constructors | yes | yes, `_set_libinit()` |
| Destructors of static objects | at exit, `__callexitfuncs()` | **never** |
| A `__dso_handle` that identifies the module | not needed | **0 in every module** *(corrected below: its address identifies it)* |
| libstdc++'s emergency exception pool released | with the program's memory | **no** |
| `thread_local` destructors | threads from pthreads | same; **not for calling tasks** |

## F5. Unwind tables

`compiler/autoinit/initexitsets.c` calls `__register_frame()` for programs only. Its own comment says so: "C++ exceptions won't work inside shared libraries. This can be easily fixed in libraries' startup code."

A library that throws and catches inside one function never returned to its client. With the tables registered, the same library printed `caught 1` ([log](evidence/openal/cxx-lifetime.log)). OpenAL's first prototype failed the same way on its first exception, and `inference.library` had found it earlier ([its record](https://github.com/JJDSNT/aros-inference/blob/main/AI_context/research/2026-12-07-aros-cxx-runtime.md)). Each project wrote its own registration.

Exceptions that cross from one module to another are a separate question. Each module has its own copy of libgcc and its registry. A library's functions should not let them out.

## F6. Static destructors

GCC for AROS registers them with `__cxa_atexit(fn, object, &__dso_handle)`; they don't go to the `DTORS` set. The function adds them to a list in the `stdc.library` base. That list is only run by `__callexitfuncs()`, which only `__stdc_program_end()` calls, for a program. `_set_libexpunge()` runs `FINI_ARRAY`, `DTORS` and `EXIT`, but not that list.

The test library logs construction and destruction. The destructors did not run when clients exited, when the library was expunged, or when a client exited after the expunge. The library's `stdc` base differed from its client's. Calling `__cxa_finalize(NULL)` inside the library ran both, in the right order ([log](evidence/openal/cxx-lifetime.log)).

Consequences:

- **observed:** memory, threads or system objects held by static objects aren't released by the expunge, unless the port does it. OpenAL's own pool hides the memory part.
- **hypothesis:** in a layout where the library shares its client's base, the client's exit would destroy the objects of a library still in memory, or call code already unloaded. It wasn't seen here. The shared list and the zero handle don't exclude it.

`__dso_handle` was added for modules in upstream `728230df6f`, with the value 0. `__cxa_finalize()` treats 0 as "all", so one module can't be selected.

**Corrected, 2026-12-29:** the compiler passes the *address* of `__dso_handle`, not its content, and that differs for each module. One module can be selected; nobody did it. [Run](slice-4-libraries.md).

`inference.library` also measured 75,776 bytes kept for each load and expunge, from libstdc++'s emergency exception pool, until it called `__gnu_cxx::__freeres()` from an `EXIT` function. This was not measured again here.

## F7. Order

`_set_libinit()` opens the libraries, then runs `INIT`, `CTORS`, `INIT_ARRAY` and `INITLIB`; expunge does the reverse. A C++ library needs, inside `INIT`:

1. the C runtime's owner, if the library has one;
2. its allocator: a constructor's `malloc()` fails if a private pool doesn't exist yet;
3. the unwind tables: `__register_frame()` calls `malloc()`, so they come after 2;
4. constructors, which may throw and catch.

At expunge the destructors come first, then 3, 2 and 1. OpenAL expresses this with priorities -127, 0 and 1. Nothing in AROS reserves or documents these numbers, and a port that swaps two of them fails before its first call.

`__register_frame_info()` takes the caller's storage for its record and, in GCC 10.5, doesn't allocate at registration. That would remove the dependence of 3 on 2, and is what GCC's `crtbegin.o` does elsewhere. The hosted x86_64 toolchain has no `crtbegin.o`. **To check:** the record's size and the registry changed in later GCC versions, and AROS builds with several.

## F10, F11. Toolchain

- A library that supplies `malloc()` and `calloc()` has to be compiled with `-fno-builtin` (`-fno-builtin-malloc` was enough in this case): at `-O2`, GCC 10.5 compiles `calloc()` made of `malloc()` and `memset()` into `jmp calloc` ([log](evidence/openal/calloc.log)).
- Upstream CMake projects can ask for `-fPIC`, as OpenAL Soft does. The module links, and `LoadSeg()` then rejects it with `Unknown relocation … type 42` (`R_X86_64_REX_GOTPCRELX`), which reaches the user as "could not open library". The link should fail instead.

## Where should each part live?

| Part | genmodule | Link libraries of the module (`libautoinit`) | CRT libraries | Toolchain |
| --- | --- | --- | --- | --- |
| Unwind tables | no change: its code already calls `_set_libinit()` | **Best place.** One function serves every library and device, and programs already do it there with weak references | wrong side: `stdc.library` can't see a module's copy of libgcc | `crtbegin.o` would be the standard way, but adds a start file to every GCC and LLVM version |
| Static destructors | no change | **Best place:** a list private to the module, run by `_set_libexpunge()` before `FINI_ARRAY`. Independent of whose base is in use | could offer `__cxa_finalize(handle)` at expunge, but the entries live in a base that can belong to a client | `__dso_handle` unique for each module is needed only by the CRT solution |
| Emergency pool | no | after the destructors, through a weak reference | no | a libstdc++ change would be larger |
| Order and allocator | an option for a private pool could be considered later | **documented, reserved priorities** | no | `-fno-builtin` where a module supplies its allocator |
| Owner of the C runtime | possible option | possible shared code instead of a copy in each port | R4 decides | no |
| Position-independent code | no | no | no | **the linker wrapper `collect-aros`** should reject GOT relocations for targets whose loader has none |

**Recommendation to discuss.** The generic place for C++ is `_set_libinit()` and `_set_libexpunge()` in `libautoinit`, not genmodule's generator and not the CRT libraries. Reasons:

- genmodule already moved the sequence there, so no generated code, option or library vector changes;
- the code is linked into each module, next to that module's libgcc and tables, which the CRT libraries can't reach;
- weak references keep C modules free of the unwinder, as for programs today;
- a relink is enough for existing libraries, and unchanged binaries aren't affected.

The CRT should keep what is really shared: who owns a base (R4) and what happens to a task's storage when it ends (R5). The toolchain should catch at link time what the loader will refuse.

The point to settle first is a module-private `__cxa_atexit()`. It has to override the CRT's symbol in modules without changing programs.

## Questions before any implementation

1. Do existing C++ libraries depend on their destructors **not** running at expunge? Destructors that never ran may contain faults.
2. Function-local objects are created by the first calling task. Is their destruction in the task that expunges acceptable, for instance if they own signals or files?
3. What happens when initialization fails half-way, with some constructors done?
4. Do ports that already register their tables break if AROS registers them too? OpenAL and Inference both do. A second registration of the same table must be harmless or detectable.
5. How do `arm` (EHABI, `arm-exidx-unwind`), m68k and LLVM-built modules differ?
6. How large is the cost for a C++ module that never throws?

## Acceptance for a future correction

The [test library](../tests/reproducers/openal/README.md) without its `FRAMES` option has to catch its exception; both objects have to be destroyed once, at expunge and not at a client's exit; memory has to return to its level over repeated load and expunge; C libraries must not grow by the unwinder. All of it with GCC versions AROS supports, and again in Inference and OpenAL with their own workarounds removed.
