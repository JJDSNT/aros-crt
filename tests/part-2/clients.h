/* Original project material, MIT licence. Where clients.c and its clients meet */
#include <exec/semaphores.h>
#define MEET "crt.clients"
struct meet { struct SignalSemaphore sem; volatile LONG here, gone, go, failed; };
