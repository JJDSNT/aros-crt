/* Original project material, MIT licence. Four threads of an ordinary C program allocate, grow and free, and free what another thread allocated.
 * mrace [ROUNDS [lock|own|make]]   lock: only the mutexes. own: no mutex, each thread frees its own. make: only starts and joins threads
 *   Each block carries its size and a pattern. Reported: blocks damaged, allocations refused, time. */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <proto/dos.h>
#define T 4
#define SLOTS 64
static struct { unsigned char *m; int n; } slot[SLOTS]; static pthread_mutex_t lock[SLOTS]; static int rounds = 20000, bad[T], no[T], mode; static volatile int at[T];
static int whole(unsigned char *m, int n) { int i; for (i = 0; i < n; i += 1 + n / 16) if (m[i] != (unsigned char)(n + i)) return 0; return 1; }
static void fill(unsigned char *m, int n) { int i; for (i = 0; i < n; i++) m[i] = (unsigned char)(n + i); }
static void *work(void *arg)
{
    int me = (int)(long)arg, i; unsigned r = 12345 + 77 * me;
    for (i = 0; i < rounds; i++) {
        int s, n, on; unsigned char *m, *o; at[me] = i; if (mode == 'm') break; if (mode == 'l') { s = (i * 7 + me) % SLOTS; pthread_mutex_lock(&lock[s]); slot[s].n++; pthread_mutex_unlock(&lock[s]); continue; } r = r * 1103515245 + 12345; s = (r >> 16) % SLOTS; n = 1 + (r >> 8) % ((r & 31) ? 300 : 9000);
        m = (r & 0x40000000) ? malloc(n) : aligned_alloc(64, n); if (!m) { no[me]++; continue; } fill(m, n);
        if (!(i & 7)) { unsigned char *g = realloc(m, n + 500); if (!g) { no[me]++; free(m); continue; } if (!whole(g, n)) bad[me]++; m = g; n += 500; fill(m, n); }
        if (mode == 'o') { if (!whole(m, n)) bad[me]++; free(m); continue; }
        pthread_mutex_lock(&lock[s]); o = slot[s].m; on = slot[s].n; slot[s].m = m; slot[s].n = n; pthread_mutex_unlock(&lock[s]);
        if (o) { if (!whole(o, on)) bad[me]++; free(o); }
    }
    return NULL;
}
int main(int argc, char **argv)
{
    pthread_t t[T]; int i, b = 0, f = 0; struct DateStamp x, y; if (argc > 1) rounds = atoi(argv[1]); if (argc > 2) mode = argv[2][0]; for (i = 0; i < SLOTS; i++) pthread_mutex_init(&lock[i], NULL);
    DateStamp(&x); for (i = 0; i < T; i++) if (pthread_create(&t[i], NULL, work, (void *)(long)i)) { printf("NOT: no thread\n"); return 20; }
    printf("started\n"); fflush(stdout);
    for (i = 0; i < T; i++) { pthread_join(t[i], NULL); b += bad[i]; f += no[i]; printf("joined %d\n", i); fflush(stdout); } DateStamp(&y);
    for (i = 0; i < SLOTS; i++) if (slot[i].m) { if (!whole(slot[i].m, slot[i].n)) b++; free(slot[i].m); }
    printf("%s race: %d damaged, %d refused; %ld ticks\n", b || f ? "NOT" : "ok ", b, f, (long)((y.ds_Minute - x.ds_Minute) * 3000 + y.ds_Tick - x.ds_Tick)); return b || f ? 10 : 0;
}
