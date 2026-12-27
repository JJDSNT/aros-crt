/* Original project material, MIT licence. pthread.h of AROS brings the types of exec, and among them a
 * signed BYTE; zstd has an unsigned one. The header is read first, with that name out of the way. */
#define BYTE AROS_BYTE
#include <pthread.h>
#undef BYTE
