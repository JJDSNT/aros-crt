/* Two libraries for hand.c. Original project material, MIT licence.
 * giveone gives blocks of its own malloc(), and keeps one of its client's. givetwo gets one from giveone while it is set up, closes giveone, and keeps the block. */
#include <stdlib.h>
#include <aros/symbolsets.h>
#include <proto/exec.h>
#ifdef TWO
struct Library *GiveoneBase; extern void *Give(int); static unsigned char *block;
static int Init(struct Library *base)
{ int i; if (!(GiveoneBase = OpenLibrary("giveone.library", 0))) return 0; block = Give(20000); CloseLibrary(GiveoneBase); if (!block) return 0; for (i = 0; i < 20000; i++) block[i] = i * 7; return 1; }
ADD2INITLIB(Init, 0);
static void *volatile use; int UseC(void) { use = malloc(1); free(use); return 0; }
void *Two(void) { return block; }
#else
static void *volatile kept;
void *Give(int size) { return malloc(size); }
void Take(void *block) { kept = block; }
void Drop(void *block) { free(block); }
/* a block for later, and then the C library is closed: from here on this library has none */
extern struct Library *StdCBase; static unsigned char *volatile stock;
void Stock(int size) { int i; if (stock || !(stock = malloc(size))) return; for (i = 0; i < size; i++) stock[i] = i * 7; CloseLibrary(StdCBase); StdCBase = NULL; }
void *Stocked(void) { return stock; }
#endif
