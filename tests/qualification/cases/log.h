/* Original project material, MIT licence.
 *
 * append_() adds one record to a log. Several tasks and processes may write to
 * the same log at once: "go to the end, then write" is two steps, so without a
 * lock one record can overwrite another. The lock is a directory: making one
 * either works or fails, in dos.library alone, and nothing stays in memory.
 * A writer that waits for 10 s writes anyway and says so; judge.py then treats
 * the run as broken. Compile with -DLOG_WITHOUT_LOCK for the wrong case.
 */
#ifndef LOG_H
#define LOG_H
#include <proto/dos.h>
#define LOG_LOCK (CONST_STRPTR)"SYS:out/log-lock"
static void append_(const char *path, const char *format, IPTR *args)
{
    LONG error = IoErr();
    BPTR f, held = BNULL;
#ifndef LOG_WITHOUT_LOCK
    int i;
    for (i = 0; i < 500 && !(held = CreateDir(LOG_LOCK)); i++) Delay(1);
    if (held) UnLock(held);
#endif
    if ((f = Open((CONST_STRPTR)path, MODE_READWRITE))) {
        Seek(f, 0, OFFSET_END);
#ifndef LOG_WITHOUT_LOCK
        if (!held) FPuts(f, (CONST_STRPTR)"LOG LOCK TIMEOUT\n");
#endif
        VFPrintf(f, (CONST_STRPTR)format, (RAWARG)args);
        Close(f);
    }
    if (held) DeleteFile(LOG_LOCK);
    SetIoErr(error);
}
#endif
