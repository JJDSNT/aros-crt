/* Original project material, MIT licence. Bytes held in the worst cases by the records of plain.h (-DPLAIN) and younger3.h. No AROS.
 * "beyond" is what one library costs that is unloaded and kept for one forgotten block (H9: at most 5120). */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
typedef uint32_t y_u32; typedef uint64_t y_u64;
#define Y_LOCK(t) do { } while (0)
#define Y_UNLOCK(t) do { } while (0)
#define Y_BETWEEN() do { } while (0)
#ifdef PLAIN
#include "plain.h"
#define y_owner(t, x, r) y_enter(t, x, Y_OWNER, r)
#define y_load(t, x, r) y_enter(t, x, Y_LOADED, r)
#else
#include "younger3.h"
#endif
static struct ytable T; static long live;
static size_t size(struct y *x) { return Y_SIZE(x->room); }
static struct y *born(int k) { y_u32 b = Y_BITS(y_need(&T, k)); struct y *x = malloc(Y_SIZE(b)); if (!(k == Y_OWNER ? y_owner(&T, x, b) : y_load(&T, x, b))) abort(); live += size(x); return x; }
static void gone(struct y *m) { live -= size(m); free(m); }
static void end(struct y *o) { y_end(&T, o, gone); live -= size(o); free(o); }
int main(void)
{
    static const int O[] = { 40, 126, 127, 1000 }; static struct y *o[1000], *m[500]; int k, i, j;
    for (k = 0; k < 4; k++) {
        y_table(&T); live = 0; for (i = 0; i < O[k]; i++) o[i] = born(Y_OWNER); m[0] = born(Y_LOADED); y_open(&T, o[0], m[0]); y_drop(&T, m[0], 0, gone);
        printf("%4d owners alive at loading, 1 opened it: beyond the block %6zu bytes", O[k], size(m[0])); for (i = 0; i < O[k]; i++) end(o[i]); printf("; all ended: %ld left\n", live);
        y_table(&T); live = 0; for (i = 0; i < O[k]; i++) o[i] = born(Y_OWNER); m[0] = born(Y_LOADED); for (i = 0; i < O[k]; i++) y_open(&T, o[i], m[0]); y_drop(&T, m[0], 0, gone);
        printf("%4d owners alive at loading, all opened it: used of it %6zu bytes", O[k],
#ifdef PLAIN
            Y_SIZE(m[0]->used));
#else
            size(m[0]));
#endif
        for (i = 0; i < O[k]; i++) end(o[i]); printf("; all ended: %ld left\n", live); }
    y_table(&T); live = 0; for (i = 0; i < 40; i++) o[i] = born(Y_OWNER); { long at = live; for (j = 0; j < 500; j++) { m[j] = born(Y_LOADED); y_open(&T, o[0], m[j]); y_drop(&T, m[j], 0, gone); } printf("40 owners, 500 rounds, each forgets a block, one owner lives: %ld bytes more, %ld a round", live - at, (live - at) / 500); } for (i = 0; i < 40; i++) end(o[i]); printf("; all ended: %ld left\n", live);
    y_table(&T); live = 0; for (i = 0; i < 40; i++) o[i] = born(Y_OWNER); { long at = live; for (j = 0; j < 500; j++) { m[0] = born(Y_LOADED); y_open(&T, o[0], m[0]); y_drop(&T, m[0], 1, gone); } printf("the same, nothing forgotten: %ld bytes more", live - at); } for (i = 0; i < 40; i++) end(o[i]); printf("; all ended: %ld left\n", live);
    for (k = 0; k < 4; k++) {   /* the other way round: the library is OLDER than those who open it, so they carry the pairs */
        long with, without; for (j = 0; j < 2; j++) { y_table(&T); live = 0; m[0] = born(Y_LOADED); for (i = 0; i < O[k]; i++) o[i] = born(Y_OWNER); if (j) for (i = 0; i < O[k]; i++) y_open(&T, o[i], m[0]); y_drop(&T, m[0], 0, gone); *(j ? &with : &without) = live; if (j) for (i = 0; i < O[k]; i++) end(o[i]); }
        printf("%4d owners YOUNGER than the library, all opened it: what it leaves costs %ld bytes more than if nobody had\n", O[k], with - without); }
    { static const int n[][2] = { { 24, 9 }, { 24, 28 }, { 100, 50 }, { 1000, 200 } }; for (k = 0; k < 4; k++) { long a, b; y_table(&T); live = 0; for (i = 0; i < n[k][0]; i++) o[i] = born(Y_OWNER); for (j = 0; j < n[k][1]; j++) m[j] = born(Y_LOADED); a = live; y_table(&T); live = 0; for (j = 0; j < n[k][1]; j++) m[j] = born(Y_LOADED); for (i = 0; i < n[k][0]; i++) o[i] = born(Y_OWNER); b = live; printf("%4d owners with %3d libraries, nobody opens: %8ld bytes, owners first; %8ld, libraries first\n", n[k][0], n[k][1], a, b); } }
    return 0;
}
