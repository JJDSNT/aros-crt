/* libl          list libraries with their open counts
   libl NAME...  expunge these, one after the other, and say so before and after */
#include <proto/exec.h>
#include <proto/dos.h>
#include <exec/execbase.h>
#include <string.h>
static void say(const char *f, IPTR a, IPTR b) { BPTR h = Open("SYS:out/libl.log", MODE_READWRITE); IPTR v[2] = {a, b}; Seek(h, 0, OFFSET_END); VFPrintf(h, f, v); Close(h); }
int main(int c, char **v)
{
    static struct { char n[40]; LONG o; } t[200]; int n = 0, i; struct Node *l;
    if (c < 2) {
        Forbid(); for (l = SysBase->LibList.lh_Head; l->ln_Succ && n < 200; l = l->ln_Succ, n++) { strncpy(t[n].n, l->ln_Name, 39); t[n].o = ((struct Library *)l)->lib_OpenCnt; } Permit();
        for (i = 0; i < n; i++) say("%s %ld\n", (IPTR)t[i].n, t[i].o);
        return 0;
    }
    if (!strcmp(v[1], "all")) {
        /* what a lack of memory does: every library and device without a user, until nothing changes */
        int round, dev, gone = 1;
        for (round = 0; round < 6 && gone; round++) for (gone = 0, dev = 0; dev < 2; dev++) {
            struct List *q = dev ? &SysBase->DeviceList : &SysBase->LibList;
            Forbid(); for (n = 0, l = q->lh_Head; l->ln_Succ && n < 200; l = l->ln_Succ) if (!((struct Library *)l)->lib_OpenCnt) strncpy(t[n++].n, l->ln_Name, 39); Permit();
            for (i = 0; i < n; i++) { struct Library *b;
                say("%s, round %ld\n", (IPTR)t[i].n, round);
                Forbid(); if ((b = (struct Library *)FindName(q, t[i].n)) && !b->lib_OpenCnt) { if (dev) RemDevice((struct Device *)b); else RemLibrary(b); } b = (struct Library *)FindName(q, t[i].n); Permit();
                if (!b) { gone++; say("  gone\n", 0, 0); }
                if (c > 2) Delay(10);
            } }
        say("all done\n", 0, 0);
        return 0;
    }
    for (i = 1; i < c; i++) {
        struct Library *b;
        say("expunge %s\n", (IPTR)v[i], 0);
        Forbid(); if ((b = (struct Library *)FindName(&SysBase->LibList, v[i]))) RemLibrary(b); Permit();
        Delay(25);
        Forbid(); b = (struct Library *)FindName(&SysBase->LibList, v[i]); Permit();
        say("%s %s\n", (IPTR)v[i], (IPTR)(b ? "still there" : "gone"));
    }
    return 0;
}
