/* Original project material, MIT licence. Base of L in the form "share". */
#include <exec/libraries.h>
struct QShareBase { struct Library lib; struct Library *crt; BOOL own; };
