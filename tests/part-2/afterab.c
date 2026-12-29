/* Original project material, MIT licence. Does a program's exit function run, and does what it printed arrive, after another program of the same Shell has ended by abort()? afterab a: abort()   afterab: says so */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
static void bye(void) { printf("      exit function ran\n"); }
int main(int argc, char **argv) { atexit(bye); if (argc > 1) { signal(SIGABRT, SIG_IGN); abort(); } printf("      printed\n"); return 0; }
