/* Original project material, MIT licence. Step 5 of part 2: way J in its third form, EVERY order of short scenes. No AROS.
 * Three actors, each with a script; wherever the lock is given back, any of them may go on. Played is every order in which an actor is interrupted at
 * most BREAKS times in all (when one has ended, any other may follow). After each step a referee compares. A hold of the lock looks at one entry only, so that there are as many points as possible.
 *   orders SCENES BREAKS [FAULT [SEED [LONGEST SCRIPT]]]
 *   -DPLAIN: plain.h in place of younger3.h; faults 1 to 6 as marked there
 *   LATE=1 in the environment: owners are numbered late, see younger3.h
 *   orders = BREAKS FAULT SCRIPT SCRIPT SCRIPT   one scene. Fault 6 needs: orders = 3 6 LULNBacUWE M X
 * Script: B born, E ends, a b c opens library 0, 1 or 2, L M N loads it, U V W unloads it, X frees the last block of one that is unloaded and kept. What is impossible at that moment is left out. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint32_t y_u32; typedef uint64_t y_u64;
/* Three stacks and a switch without a system call; x86_64 only, as swapcontext() is too slow for millions of orders */
#ifndef __x86_64__
#error this test is for a build machine with x86_64
#endif
void swap(void **from, void *to);
asm(".text\nswap:\n push %rbp\n push %rbx\n push %r12\n push %r13\n push %r14\n push %r15\n mov %rsp,(%rdi)\n mov %rsi,%rsp\n pop %r15\n pop %r14\n pop %r13\n pop %r12\n pop %rbx\n pop %rbp\n ret\n");
static void *mainc, *ctx[3]; static char *stack[3]; static int now_at;
static void yield(void) { swap(&ctx[now_at], mainc); }
#define Y_LOCK(t) do { } while (0)
#define Y_UNLOCK(t) do { } while (0)
#define Y_BETWEEN() yield()
#define Y_BATCH 1
#define Y_BITS(need) (need)       /* no rounding: it would hide that there is too little room */
#if defined ENTRY || defined PLAIN
#ifdef ENTRY
#include "entry.h"
#else
#include "plain.h"
#endif
#define y_owner(t, x, room) y_enter(t, x, Y_OWNER, room)
#define y_load(t, x, room) y_enter(t, x, Y_LOADED, room)
static int y_late;
#define Y_LISTED(x) 1
#define Y_LEFT() (T.owners || T.loaded)
#else
#include "younger3.h"
#define Y_LISTED(x) ((x)->next)
#define Y_LEFT() (T.owners.next != &T.owners || T.waiting.next != &T.waiting || T.loaded.next != &T.loaded || T.kept.next != &T.kept || T.wait)
#endif
static char script[3][24]; static int finished[3]; static struct ytable T;
static struct { struct y *y; int alive, ending; } own[3]; static struct { int state; int obj; struct y *y; } slot[3]; static struct { int alive, loaded, holders, freed; struct y *y; } obj[64]; static int nobj; static long early, late, noroom, twice, again;
static void gone(struct y *m) { int i = (int)(intptr_t)m->user, k; if (!obj[i].alive) twice++; obj[i].alive = 0; if (obj[i].loaded) early++; if (!obj[i].freed) for (k = 0; k < 3; k++) if (obj[i].holders >> k & 1 && !own[k].ending) early++; free(m); }
static void referee(void) { int i; for (i = 0; i < nobj; i++) if (obj[i].alive && !obj[i].loaded && !obj[i].holders) late++; }
static void op(int me, char c)
{
    int s = c == 'b' || c == 'M' || c == 'V' ? 1 : c == 'c' || c == 'N' || c == 'W' ? 2 : 0, i; y_u32 b;
    switch (c) {
    case 'B': if (own[me].alive) return; for (;;) { b = Y_BITS(y_need(&T, Y_OWNER)); yield(); own[me].y = malloc(Y_SIZE(b)); if (y_owner(&T, own[me].y, b)) break; free(own[me].y); again++; } own[me].alive = 1; own[me].ending = 0; return;
    case 'E': if (!own[me].alive) return; own[me].ending = 1; y_end(&T, own[me].y, gone); for (i = 0; i < nobj; i++) obj[i].holders &= ~(1 << me); free(own[me].y); own[me].alive = own[me].ending = 0; return;
    case 'a': case 'b': case 'c': if (!own[me].alive || slot[s].state != 2) return; obj[slot[s].obj].holders |= 1 << me; if (!y_open(&T, own[me].y, slot[s].y)) noroom++; return;
    case 'L': case 'M': case 'N': if (slot[s].state || nobj == 64) return; slot[s].state = 1; i = nobj++; memset(&obj[i], 0, sizeof obj[i]); for (;;) { struct y *m; b = Y_BITS(y_need(&T, Y_LOADED)); yield(); m = malloc(Y_SIZE(b)); m->user = (void *)(intptr_t)i; if (y_load(&T, m, b)) { slot[s].y = m; break; } free(m); again++; } obj[i].alive = obj[i].loaded = 1; obj[i].y = slot[s].y; slot[s].obj = i; slot[s].state = 2; return;
    case 'X': for (i = 0; i < nobj; i++) if (obj[i].alive && !obj[i].loaded && obj[i].y->kind == Y_KEPT && Y_LISTED(obj[i].y) && !obj[i].freed) { int d = 0, k; for (k = 0; k < 3; k++) d |= own[k].alive && own[k].y->dying == obj[i].y; if (d) continue; obj[i].freed = 1; y_drop(&T, obj[i].y, 1, gone); return; } return;
    case 'U': case 'V': case 'W': if (slot[s].state != 2) return; slot[s].state = 0; obj[slot[s].obj].loaded = 0; y_drop(&T, slot[s].y, 0, gone); return; }
}
static void actor(int me) { char *p; for (p = script[me]; *p; p++) { op(me, *p); referee(); yield(); } finished[me] = 1; yield(); }
static void begin(void) { actor(now_at); abort(); }
static int breaks, longest = 4;
static unsigned char choice[4000], options[4000];
static int once(void)                       /* returns the number of steps */
{
    int i, n = 0, live, which, cur = -1, broke = 0; y_table(&T); memset(own, 0, sizeof own); memset(slot, 0, sizeof slot); nobj = 0; memset(finished, 0, sizeof finished);
    for (i = 0; i < 3; i++) { void **sp = (void **)(((uintptr_t)stack[i] + 65536) & ~15ul); *--sp = NULL; *--sp = (void *)begin; for (n = 0; n < 6; n++) *--sp = NULL; ctx[i] = sp; } n = 0;
    while ((live = !finished[0] + !finished[1] + !finished[2])) { if (n >= 4000) { printf("no end\n"); exit(3); } which = choice[n]; if (cur >= 0 && !finished[cur]) { options[n] = broke < breaks ? live : 1; if (!which) i = cur; else { broke++; which--; for (i = 0; ; i++) if (i != cur && !finished[i] && !which--) break; } } else { options[n] = live; for (i = 0; ; i++) if (!finished[i] && !which--) break; } cur = now_at = i; n++; swap(&mainc, ctx[i]); }
    /* what is left ends in one piece */
    for (i = 0; i < 3; i++) if (slot[i].state == 2) { obj[slot[i].obj].loaded = 0; y_drop(&T, slot[i].y, 0, gone); }
    for (i = 0; i < 3; i++) if (own[i].alive) printf("script without end\n");
    referee(); if (Y_LEFT()) late++;
    return n;
}
int main(int c, char **v)
{
    if (getenv("LATE")) y_late = 1; int given = c == 7 && *v[1] == '=', scenes = given ? 1 : c > 1 ? atoi(v[1]) : 100, i, k, n, full = 0, found = 0; long total = 0; breaks = c > 2 ? atoi(v[2]) : 2; if (c > 5 && !given) longest = atoi(v[5]); if (c > 3) y_fault = atoi(v[3]); srand(c > 4 && !given ? atoi(v[4]) : 1); for (i = 0; i < 3; i++) stack[i] = malloc(65536);
    while (scenes--) { static const char pick[] = "aabbccLMNUVWEBXLMNUVW"; long plays = 0, bad = early + late + noroom + twice;
        for (i = 0; i < 3; i++) { int len = 1 + rand() % longest; script[i][0] = 'B'; for (k = 1; k <= len; k++) script[i][k] = pick[rand() % (sizeof pick - 1)]; script[i][k] = 'E'; script[i][k + 1] = 0; } if (rand() % 2) memmove(script[0] + 1, script[0], strlen(script[0]) + 1), script[0][0] = 'L';
        if (given) for (i = 0; i < 3; i++) snprintf(script[i], sizeof script[i], "%s", v[4 + i]);
        memset(choice, 0, sizeof choice);
        for (;;) { n = once(); plays++; while (n && choice[n - 1] + 1 >= options[n - 1]) choice[--n] = 0; if (!n) { full++; break; } choice[n - 1]++; if (y_fault && early + late + noroom + twice > bad) break; }
        total += plays; if (early + late + noroom + twice > bad) { found++; if (found == 1) printf("   first scene that is wrong: %s | %s | %s\n", script[0], script[1], script[2]); } }
    printf("   %ld orders; scenes %d; wrong scenes %d: too early %ld, too late %ld, no room %ld, twice %ld; births tried again %ld\n", total, full, found, early, late, noroom, twice, again); return found != 0;
}
