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
#ifdef TASKRES_HASRUNS
static IPTR number;     /* test builds with a number for each run instead of owners */
int AgainNamed(void)
{
    struct Library *TaskResBase = TRes; APTR words = SaveTaskStorage(); IPTR former = BeginTaskRun(number); int ok = Again(); BeginTaskRun(former); RestoreTaskStorage(words); return ok;
}
#else
int AgainNamed(void)
{
    struct Library *TaskResBase = TRes; struct TaskContext *c = self ? BeginTaskContext(self, 0) : NULL; int ok = Again(); if (c) EndTaskContext(c, FALSE); return ok && (c || !self);
}
#endif
#ifdef TASKRES_HASRUNS
#define SETUP_NAME number = CurrentTaskRun();
#elif !defined(TASKRES_HASOWNERS)
#define SETUP_NAME ;
#else
#define SETUP_NAME struct TaskContext *c = TASKRES_HASOWNERS(TaskResBase) ? CurrentTaskContext(TRUE) : NULL; if (c && c->tcx_Kind == TOK_MODULE) self = c->tcx_Owner; 
#endif
static int Init(struct Library *base) { struct Library *TaskResBase = TRes = OpenResource("task.resource"); SETUP_NAME block[0] = fresh(20000); if (FindPort("again3") && !Again()) return 0; block[1] = fresh(20000); return block[0] && block[1]; }
ADD2INITLIB(Init, 0);
void *Block(int which) { return block[which]; }
void *More(int size) { return fresh(size); }
void Give_Back(void *m) { free(m); }     /* for growth.c: a library that gives back what it took */
/* for keepx.c: a stock. Taken in one client's call, given to another; asked: with realloc() at the giving */
static unsigned char *stock;
void Fill(int size) { stock = fresh(size); }
void *Take(int asked) { unsigned char *m = stock; stock = NULL; return asked && m ? realloc(m, 5000) : m; }
/* for restq.c: 1 closes the C library and leaves it closed, 0 opens it again in the library's own name */
int Rest(int on)
{
    if (on) { CloseLibrary(StdCBase); StdCBase = NULL; return 1; }
#ifdef TASKRES_HASRUNS
    { struct Library *TaskResBase = TRes; APTR words = SaveTaskStorage(); IPTR former = BeginTaskRun(number); StdCBase = OpenLibrary("stdc.library", 0); BeginTaskRun(former); RestoreTaskStorage(words); }
#else
    { struct Library *TaskResBase = TRes; struct TaskContext *c = self ? BeginTaskContext(self, 0) : NULL; StdCBase = OpenLibrary("stdc.library", 0); if (c) EndTaskContext(c, FALSE); }
#endif
    return StdCBase != NULL;
}
