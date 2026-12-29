/* Original project material, MIT licence. A library with one base that uses the C library, by itself or in a thread that it makes in a client's call */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
static int op; static void *result; static FILE *f;
static void *act(void *a)
{
    switch (op) {
    case 'o': result = (void *)stdout; break;
    case 'u': umask(027); result = NULL; break;
    case 'U': result = (void *)(IPTR)umask(022); break;
    case 'f': result = (void *)(IPTR)open("T:tlib.f", O_CREAT | O_RDWR | O_TRUNC, 0644); if ((int)(IPTR)result >= 0) write((int)(IPTR)result, "abc", 3); break;
    case 's': f = fopen("T:tlib.s", "w+"); if (f) fputs("abc", f); result = f; break;
    case 'S': result = (void *)(IPTR)(f ? fclose(f) : -9); f = NULL; break;
    case 'e': errno = 77; result = NULL; break;
    case 'E': result = (void *)(IPTR)errno; break;
    case 'z': errno = 0; break;
    case 'h': result = malloc(5000); if (result) memset(result, 5, 5000); break;
    case 'H': free(result); result = NULL; break;
    }
    return NULL;
}
void *Act(int what, int inthread) { pthread_t t; op = what; if (!inthread) act(NULL); else if (pthread_create(&t, NULL, act, NULL)) return (void *)-99; else pthread_join(t, NULL); return result; }
void *Fd(int what, int fd) { char b[4]; return (void *)(IPTR)(what == 'r' ? (lseek(fd, 0, SEEK_SET) == 0 && read(fd, b, 3) == 3) : close(fd)); }
