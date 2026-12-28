/* A library that closes its C library and opens it again while it stays loaded, for again.c. Original project material, MIT licence.
 * Its setup takes a block. If a public port "again3" is there, the setup then closes stdc, opens it again and takes a second block; without it both come from one opening. */
#include <stdlib.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#include <proto/task.h>
#include <resources/task.h>
extern struct Library *StdCBase; static APTR TRes, self; static unsigned char *volatile block[2];
static unsigned char *fresh(int size) { unsigned char *m = malloc(size); int i; if (m) for (i = 0; i < size; i++) m[i] = i * 7; return m; }
int Again(void) { CloseLibrary(StdCBase); StdCBase = OpenLibrary("stdc.library", 0); return StdCBase != NULL; }
/* the same, but the library says for whom: itself. With what part 1 has already; on a system without owners as Again() */
int AgainNamed(void)
{
    struct Library *TaskResBase = TRes; struct TaskContext *c = self ? BeginTaskContext(self, 0) : NULL; int ok = Again(); if (c) EndTaskContext(c, FALSE); return ok && (c || !self);
}
static int Init(struct Library *base) { struct Library *TaskResBase = TRes = OpenResource("task.resource"); struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(TRUE) : NULL; if (c && c->tcx_Kind == TOK_MODULE) self = c->tcx_Owner; block[0] = fresh(20000); if (FindPort("again3") && !Again()) return 0; block[1] = fresh(20000); return block[0] && block[1]; }
ADD2INITLIB(Init, 0);
void *Block(int which) { return block[which]; }
void *More(int size) { return fresh(size); }
void Give_Back(void *m) { free(m); }     /* for growth.c: a library that gives back what it took */
