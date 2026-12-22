/*
 * outprobe - at which layer does a program's output go wrong?
 * Part of aros-crt, MIT licensed.  See README.md.
 *
 * Every record goes to the debug (serial) output, which the host captures:
 * no guest file or handler takes part in the evidence.
 *
 * usage: outprobe TAG [ACTION...]          (first program: outprobe D dir=DIR ...)
 *   dir=DIR        directory of the output files of nested programs
 *   hold=LIBRARY   open and close LIBRARY (it stays resident)
 *   nest=ARGS      RunCommand() this program with ARGS (',' for spaces),
 *                  output redirected to DIR<first argument>.txt
 *   dos            Write() one line to Output(), without the C library
 *   stdio          printf() one line and flush it
 *   open=FILE      Open() FILE with dos.library and close it
 *   dump=TAG       read DIR<TAG>.txt back and report its lines
 */
#include <proto/exec.h>
#include <proto/dos.h>
#include <dos/dosextens.h>
#include <exec/memory.h>
#include <exec/rawfmt.h>
#include <libraries/posixc.h>
#include <stdio.h>
#include <string.h>

int __get_default_file(int fd, long *fh);

static const char *tag;
static const char *dir = "";

static void put(CONST_STRPTR format, IPTR *args)
{
    RawDoFmt(format, (RAWARG)args, RAWFMTFUNC_SERIAL, NULL);
}

/* Name of the handler process that serves a handle. */
static CONST_STRPTR handler(BPTR file)
{
    struct FileHandle *handle = BADDR(file);

    if (!handle || !handle->fh_Type || !handle->fh_Type->mp_SigTask)
        return (CONST_STRPTR)"none";
    return (CONST_STRPTR)((struct Node *)handle->fh_Type->mp_SigTask)->ln_Name;
}

/* Only the program's own, live Output() is dereferenced. */
static void state(const char *when)
{
    struct Process *me = (struct Process *)FindTask(NULL);
    long fd1 = 0;

    __get_default_file(1, &fd1);
    IPTR args[] = {
        (IPTR)tag, (IPTR)when, (IPTR)me, (IPTR)me->pr_ReturnAddr,
        (IPTR)__aros_getbase_PosixCBase(), (IPTR)Output(), (IPTR)fd1,
        (IPTR)handler(Output())
    };
    put((CONST_STRPTR)"\n@R0 state tag=%s when=%s task=%p retaddr=%p posixc=%p "
        "output=%p fd1=%p handler=%s\n", args);
}

static void nest(BPTR segment, char *value)
{
    char line[256], child[32], path[64];
    BPTR output, previous;
    char *c;
    LONG rc;

    snprintf(line, sizeof(line), "%s\n", value);
    for (c = line; *c; c++)
        if (*c == ',')
            *c = ' ';
    snprintf(child, sizeof(child), "%.*s", (int)strcspn(line, " \n"), line);
    snprintf(path, sizeof(path), "%s%s.txt", dir, child);
    output = Open((CONST_STRPTR)path, MODE_NEWFILE);
    if (!segment || !output)
        return;
    previous = SelectOutput(output);
    rc = RunCommand(segment, 65536, (STRPTR)line, strlen(line));
    SelectOutput(previous);
    Close(output);
    IPTR args[] = { (IPTR)child, (IPTR)(ULONG)rc };
    put((CONST_STRPTR)"\n@R0 nest child=%s rc=%p\n", args);
}

static void dump(const char *child)
{
    char path[64], text[512];
    BPTR file;
    LONG size = -1;
    int i;

    snprintf(path, sizeof(path), "%s%s.txt", dir, child);
    if ((file = Open((CONST_STRPTR)path, MODE_OLDFILE)))
    {
        size = Read(file, text, sizeof(text) - 1);
        Close(file);
    }
    text[size > 0 ? size : 0] = 0;
    for (i = 0; text[i]; i++)
        if (text[i] == '\n')
            text[i] = '|';
    IPTR args[] = { (IPTR)child, (IPTR)(ULONG)size, (IPTR)text };
    put((CONST_STRPTR)"\n@R0 file tag=%s size=%p text=%s\n", args);
}

int main(int argc, char **argv)
{
    BPTR segments[16] = { BNULL };
    int i, count = 0;

    /* Loaded before the first one runs, so that successive programs normally
       get the same stack block and with it the same pr_ReturnAddr. */
    for (i = 2; i < argc; i++)
        if (!strncmp(argv[i], "nest=", 5) && count < 16)
            segments[count++] = LoadSeg((CONST_STRPTR)"C:outprobe");
    count = 0;
    tag = argc > 1 ? argv[1] : "?";
    state("start");

    for (i = 2; i < argc; i++)
    {
        char *value = strchr(argv[i], '=');

        if (value)
            *value++ = 0;
        else
            value = "";
        if (!strcmp(argv[i], "dir"))
            dir = value;
        else if (!strcmp(argv[i], "hold"))
        {
            struct Library *library = OpenLibrary((CONST_STRPTR)value, 0);

            if (library)
                CloseLibrary(library);
            Forbid();
            library = (struct Library *)FindName(&SysBase->LibList, (CONST_STRPTR)value);
            Permit();
            IPTR args[] = { (IPTR)tag, (IPTR)value, library != NULL };
            put((CONST_STRPTR)"\n@R0 hold tag=%s library=%s after=%p\n", args);
        }
        else if (!strcmp(argv[i], "nest") && count < 16)
        {
            nest(segments[count], value);
            UnLoadSeg(segments[count++]);
        }
        else if (!strcmp(argv[i], "dos"))
        {
            char line[48];
            LONG size = snprintf(line, sizeof(line), "%s-dos\n", tag);
            IPTR args[] = { (IPTR)tag, (IPTR)(ULONG)Write(Output(), line, size), size };
            put((CONST_STRPTR)"\n@R0 dos tag=%s written=%p size=%p\n", args);
        }
        else if (!strcmp(argv[i], "stdio"))
        {
            IPTR args[] = { (IPTR)tag, 0 };
            put((CONST_STRPTR)"\n@R0 stdio-begin tag=%s\n", args);
            printf("%s-stdio\n", tag);
            args[1] = (IPTR)(ULONG)fflush(stdout);
            put((CONST_STRPTR)"\n@R0 stdio-end tag=%s rc=%p\n", args);
        }
        else if (!strcmp(argv[i], "open"))
        {
            BPTR file;
            IPTR args[] = { (IPTR)tag, 0 };
            put((CONST_STRPTR)"\n@R0 open-begin tag=%s\n", args);
            file = Open((CONST_STRPTR)value, MODE_OLDFILE);
            args[1] = file != BNULL;
            if (file)
                Close(file);
            put((CONST_STRPTR)"\n@R0 open-end tag=%s opened=%p\n", args);
        }
        else if (!strcmp(argv[i], "dump"))
            dump(value);
    }
    return 0;
}
