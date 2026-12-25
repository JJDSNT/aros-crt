/* Does nothing; linked with the relbase C library (compiler/startup/relbases.c)
 * or, as the control, the ordinary one. */
#include <stdio.h>
#include <stdlib.h>
int main(void) { free(malloc(100)); printf("ran\n"); return 0; }
