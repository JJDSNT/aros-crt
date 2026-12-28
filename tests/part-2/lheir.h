#include <exec/ports.h>
struct handed { struct MsgPort port; char name[16]; struct Library *std, *posix; struct Task *maker; volatile int done, right; };
