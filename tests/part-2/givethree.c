/* A library that closes its C library and opens it again while it stays loaded, for again.c. Original project material, MIT licence.
 * Its setup takes a block. If a public port "again3" is there, the setup then closes stdc, opens it again and takes a second block; without it both come from one opening. */
#include <stdlib.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
extern struct Library *StdCBase; static unsigned char *volatile block[2];
static unsigned char *fresh(int size) { unsigned char *m = malloc(size); int i; if (m) for (i = 0; i < size; i++) m[i] = i * 7; return m; }
int Again(void) { CloseLibrary(StdCBase); StdCBase = OpenLibrary("stdc.library", 0); return StdCBase != NULL; }
static int Init(struct Library *base) { block[0] = fresh(20000); if (FindPort("again3") && !Again()) return 0; block[1] = fresh(20000); return block[0] && block[1]; }
ADD2INITLIB(Init, 0);
void *Block(int which) { return block[which]; }
void *More(int size) { return fresh(size); }
