/* Original project material, MIT licence. X of chain.c: a library that uses another one, Y (givethree.library). In its set-up it opens Y for its own use, unless there is a
 * public port "chainlate"; then it does so in the first call that needs it. It closes Y when it is unloaded */
#include <stdlib.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#define Y "givethree.library"
#define More(b, n) ((unsigned char *(*)(int))__AROS_GETVECADDR(b, 7))(n)
static struct Library *y; static unsigned char *mine;
static int Init(struct Library *base) { if (FindPort("chainlate")) return 1; if (!(y = OpenLibrary(Y, 0))) return 0; mine = More(y, 5000); return mine != NULL; }
static int Expunge(struct Library *base) { if (y) CloseLibrary(y); y = NULL; return 1; }
ADD2INITLIB(Init, 0); ADD2EXPUNGELIB(Expunge, 0);
/* a block of Y, by X's own opening; a block of X's own; the block that X took from Y for itself in its set-up; Y opened for the caller, who has to close it */
void *Handed(int size) { if (!y) y = OpenLibrary(Y, 0); return y ? More(y, size) : NULL; }
void *Own(int size) { unsigned char *m = malloc(size); int i; if (m) for (i = 0; i < size; i++) m[i] = i * 7; return m; }
void *Private(void) { return mine; }
void *ForYou(void) { return OpenLibrary(Y, 0); }
void KeepOne(void) { if (!y) y = OpenLibrary(Y, 0); if (y && !mine) mine = More(y, 5000); }
/* closes Y, and goes on with the block that it took from it: allowed only if somebody still answers for the block */
void Shut(void) { if (y) CloseLibrary(y); y = NULL; }
