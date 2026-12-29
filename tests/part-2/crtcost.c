/* Original project material, MIT licence. What calls of the C library cost that must find whose state they work on. usage: crtcost    ns for each call, the best of 4 rounds */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
static int fd; static void *volatile sink;
static double now(void) { struct timeval t; gettimeofday(&t, NULL); return t.tv_sec * 1e9 + t.tv_usec * 1e3; }
#define TIME(name, N, what) { double best = 1e18, t; int r, i; for (r = 0; r < 4; r++) { t = now(); for (i = 0; i < N; i++) { what; } t = now() - t; if (t < best) best = t; } printf("  %s: %.0f", name, best / N); }
static void *all(void *who)
{
    printf("%s", (char *)who); TIME("malloc+free 32", 2000000, sink = malloc(32); free(sink)) TIME("umask", 2000000, umask(022)) TIME("fcntl", 2000000, fcntl(fd, F_GETFD)) TIME("getpid", 2000000, getpid()) TIME("errno", 2000000, errno = i) printf("\n"); fflush(stdout); return NULL;
}
int main(void)
{
    pthread_t t; fd = open("T:crtcost", O_CREAT | O_RDWR, 0644); all("main  "); pthread_create(&t, NULL, all, "thread"); pthread_join(t, NULL); close(fd); return 0;
}
