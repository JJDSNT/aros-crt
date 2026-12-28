/* Original project material, MIT licence. Time and room of plain.h (-DPLAIN) and younger3.h, on the build machine. */
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef uint32_t y_u32; typedef uint64_t y_u64; static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
#define Y_LOCK(t) pthread_mutex_lock(&lock)
#define Y_UNLOCK(t) pthread_mutex_unlock(&lock)
#define Y_BETWEEN() do { } while (0)
#if defined ENTRY || defined PLAIN
#ifdef ENTRY
#include "entry.h"
#else
#include "plain.h"
#endif
#define y_owner(t, x, r) y_enter(t, x, Y_OWNER, r)
#define y_load(t, x, r) y_enter(t, x, Y_LOADED, r)
#else
#include "younger3.h"
#endif
static void gone(struct y *m) { }
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e9 + t.tv_nsec; }
static struct ytable T; static struct y *born(int k) { y_u32 b = Y_BITS(y_need(&T, k)); struct y *x = malloc(Y_SIZE(b)); if (k == Y_OWNER) y_owner(&T, x, b); else y_load(&T, x, b); return x; }
int main(void)
{
    static const int L[] = { 9, 28, 100, 9 }, O[] = { 40, 40, 40, 1000 }; int k, i, j, w, n; static struct y *m[200], *o[1000];
    printf("%s: fixed part %zu bytes\n", sizeof(void *) == 8 ? "64 bit" : "?", Y_SIZE(0));
    for (k = 0; k < 4; k++) { y_table(&T); for (i = 0; i < O[k]; i++) o[i] = born(Y_OWNER); for (i = 0; i < L[k]; i++) m[i] = born(Y_LOADED); for (i = 0; i < O[k]; i++) { free(o[i]); }
        y_table(&T); for (i = 0; i < L[k]; i++) m[i] = born(Y_LOADED); for (i = 0; i < O[k]; i++) o[i] = born(Y_OWNER);
        printf("   %4d owners, %3d libraries: record of an owner %5zu, of a library loaded now %6zu bytes; owner made and ended", O[k], L[k], Y_SIZE(Y_BITS(y_need(&T, Y_OWNER))), Y_SIZE(Y_BITS(y_need(&T, Y_LOADED))));
        for (n = 0; n <= 9; n += n ? 6 : 3) { double best = 1e18, a; for (w = 0; w < 300; w++) { a = now(); for (j = 0; j < 100; j++) { struct y *x = born(Y_OWNER); for (i = 0; i < n; i++) y_open(&T, x, m[i]); y_end(&T, x, gone); free(x); } a = (now() - a) / 100; if (a < best) best = a; } printf(", %d opened %4.0f ns", n, best); }
        { double best = 1e18, a; for (w = 0; w < 300; w++) { a = now(); for (j = 0; j < 20; j++) { struct y *x = born(Y_LOADED); y_drop(&T, x, 0, gone); free(x); } a = (now() - a) / 20; if (a < best) best = a; } printf("; load and unload %5.0f ns\n", best); } }
    return 0;
}
