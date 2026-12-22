/*
 * crtprobe - report which C runtime instance a program was given.
 * Part of aros-crt, MIT licensed.
 *
 * Observations are written through dos.library to SYS:out/probe.log, never
 * through the C library, whose streams may be the damaged part.  The single
 * printf() goes to the program's stdout so that the host can check where the
 * line really ended up.
 *
 * Every number is logged with %p: hexadecimal and as wide as a pointer.
 *
 * usage: crtprobe TAG [ACTION...]
 *   hold=LIBRARY   open and close LIBRARY (it stays resident)
 *   flush=LIBRARY  expunge LIBRARY from this task (late close of its bases)
 *   settle=TICKS   wait (50 ticks a second) for the system to become quiet
 *   leak=KIB       malloc() KIB and do not free it
 *   nest=STACK:ARGS  RunCommand() this program with ARGS (',' for spaces),
 *                  output redirected to SYS:out/<first argument>.txt
 *   share=STACK:ARGS  the same without redirection: the program writes to
 *                  this one's output, which outlives it
 *   passive        (first action only) never reopen posixc.library
 *   silent         (anywhere) make no stdio call at all
 *   mark           leave umask 0123 behind (the default umask is 022)
 */
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dosextens.h>
#include <exec/execbase.h>
#include <exec/memory.h>
#include <libraries/posixc.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int __get_default_file(int fd, long *fh);

static const char *tag;
static BOOL passive;
static BOOL silent;

static void put(CONST_STRPTR format, IPTR *args)
{
    BPTR log = Open((CONST_STRPTR)"SYS:out/probe.log", MODE_READWRITE);

    if (!log)
        return;
    Seek(log, 0, OFFSET_END);
    VFPrintf(log, format, (RAWARG)args);
    Close(log);
}

static BOOL loaded(const char *name)
{
    struct Node *node;

    Forbid();
    node = FindName(&SysBase->LibList, (CONST_STRPTR)name);
    Permit();
    return node != NULL;
}

/* Open count of a library's root base: one for each base made from it. */
static IPTR opens(const char *name)
{
    struct Library *library;
    IPTR count;

    Forbid();
    library = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)name);
    count = library ? library->lib_OpenCnt : 0;
    Permit();
    return count;
}

/*
 * The base OpenLibrary() gives this program must be the one it started with.
 * When it is not, the open itself changes the task's storage slots, so a
 * passive program does not try and logs reopen=0.
 */
static void state(const char *when)
{
    struct Process *me = (struct Process *)FindTask(NULL);
    struct PosixCBase *mine = __aros_getbase_PosixCBase();
    struct PosixCBase *again = passive ? NULL : (struct PosixCBase *)
        OpenLibrary((CONST_STRPTR)"posixc.library", 0);
    mode_t mask = umask(0);
    long fd1 = 0;

    umask(mask);
    __get_default_file(1, &fd1);

    if (again)
        CloseLibrary((struct Library *)again);
    IPTR args[] = {
        (IPTR)tag, (IPTR)when, (IPTR)me, (IPTR)me->pr_ReturnAddr,
        (IPTR)mine, (IPTR)again, (IPTR)__aros_getbase_StdCBase(),
        (IPTR)mine->StdCBase, (IPTR)mask, (IPTR)Output(), (IPTR)fd1,
        AvailMem(MEMF_ANY), opens("posixc.library"), opens("stdc.library"),
        opens("stdcio.library")
    };
    put((CONST_STRPTR)"state tag=%s when=%s task=%p retaddr=%p posixc=%p "
        "reopen=%p stdc=%p posixc_stdc=%p umask=%p output=%p fd1=%p free=%p "
        "opens_posixc=%p opens_stdc=%p opens_stdcio=%p\n", args);
}

/*
 * Run a program the way the Shell does: same task, its own output file, a
 * stack allocated by RunCommand().  The segments are loaded before the first
 * one runs, so that successive commands with the same stack size normally get
 * the same stack block, and with it the same pr_ReturnAddr.
 */
static void nest(BPTR segment, char *value, BOOL share)
{
    char *arguments = strchr(value, ':');
    char line[256], child[32], path[64];
    LONG rc = -1;
    char *c;
    BPTR output = BNULL, previous = BNULL;

    if (!segment || !arguments)
        return;
    *arguments++ = 0;
    snprintf(line, sizeof(line), "%s\n", arguments);
    for (c = line; *c; c++)
        if (*c == ',')
            *c = ' ';
    snprintf(child, sizeof(child), "%.*s", (int)strcspn(line, " \n"), line);
    if (!share)
    {
        snprintf(path, sizeof(path), "SYS:out/%s.txt", child);
        output = Open((CONST_STRPTR)path, MODE_NEWFILE);
        if (!output)
            return;
        previous = SelectOutput(output);
    }
    rc = RunCommand(segment, atoi(value), (STRPTR)line, strlen(line));
    if (!share)
    {
        SelectOutput(previous);
        Close(output);
    }
    IPTR args[] = { (IPTR)tag, (IPTR)child, (IPTR)(ULONG)rc };
    put((CONST_STRPTR)(share ? "share tag=%s child=%s rc=%p\n" : "nest tag=%s child=%s rc=%p\n"), args);
}

int main(int argc, char **argv)
{
    BPTR segments[16] = { BNULL };
    int i, count = 0;

    for (i = 2; i < argc; i++)
        if ((!strncmp(argv[i], "nest=", 5) || !strncmp(argv[i], "share=", 6)) && count < 16)
            segments[count++] = LoadSeg((CONST_STRPTR)"C:crtprobe");
    count = 0;

    tag = argc > 1 ? argv[1] : "?";
    passive = argc > 2 && !strcmp(argv[2], "passive");
    for (i = 2; i < argc; i++)
        if (!strcmp(argv[i], "silent"))
            silent = TRUE;
    state("start");
    if (silent)
    {
        IPTR args[] = { (IPTR)tag };
        put((CONST_STRPTR)"silent tag=%s\n", args);
    }
    else
        printf("%s: printf line\n", tag);

    for (i = 2; i < argc; i++)
    {
        char *value = strchr(argv[i], '=');

        if (value)
            *value++ = 0;
        if (!strcmp(argv[i], "hold") && value)
        {
            BOOL before = loaded(value);
            struct Library *library = OpenLibrary((CONST_STRPTR)value, 0);
            if (library)
                CloseLibrary(library);
            IPTR args[] = { (IPTR)tag, (IPTR)value, before, library != NULL, loaded(value) };
            put((CONST_STRPTR)"hold tag=%s library=%s before=%p opened=%p after=%p\n", args);
        }
        else if (!strcmp(argv[i], "flush") && value)
        {
            BOOL before = loaded(value);
            struct Library *library;

            Forbid();
            library = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)value);
            if (library && library->lib_OpenCnt == 0)
                RemLibrary(library);
            Permit();
            IPTR args[] = { (IPTR)tag, (IPTR)value, before, loaded(value) };
            put((CONST_STRPTR)"flush tag=%s library=%s before=%p after=%p\n", args);
        }
        else if (!strcmp(argv[i], "leak") && value)
        {
            size_t size = (size_t)atoi(value) * 1024;
            char *block = malloc(size);
            if (block)
                memset(block, 0x5a, size);
            IPTR args[] = { (IPTR)tag, size, (IPTR)block };
            put((CONST_STRPTR)"leak tag=%s size=%p block=%p\n", args);
        }
        else if ((!strcmp(argv[i], "nest") || !strcmp(argv[i], "share")) && value)
        {
            if (count < 16)
            {
                nest(segments[count], value, !strcmp(argv[i], "share"));
                UnLoadSeg(segments[count++]);
            }
        }
        else if (!strcmp(argv[i], "settle") && value)
            Delay(atoi(value));
        else if (!strcmp(argv[i], "mark"))
            umask(0123);
        if (strcmp(argv[i], "silent") && strcmp(argv[i], "passive"))
            state(argv[i]);
    }
    return 0;
}
