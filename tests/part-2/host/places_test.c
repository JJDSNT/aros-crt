/* Original project material, MIT licence. The core of the last use of a run (rom/task/places_core.c, branch experiment/last-use), word for word, against a
 * referee that knows nothing of places: for each run, who works in it. Random lives. cc -DCORE='"…/places_core.c"' [-DPLACES_SEARCH] places_test.c
 * usage: places_test LIVES STEPS | places_test cost */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#define PLACES_TYPES
typedef uintptr_t IPTR; typedef void *APTR; typedef short BOOL; enum { FALSE, TRUE };
struct MinNode { struct MinNode *mln_Succ, *mln_Pred; };
struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; };
struct Task;
struct TaskRecord { struct Task *tr_First, *tr_Plain; IPTR tr_Moved; };
struct TaskPlace { struct MinNode tl_Node; struct TaskPlace *tl_Next, *tl_Prev; struct Task *tl_Task, *tl_Maker; APTR tl_User; IPTR tl_Run; struct TaskRecord tl_Record; BOOL tl_Keeps; };
#include CORE
#define T 12
#define DEEP 4
#define RUNS 100000
struct Task { int state, deep, plain, maker; IPTR run[DEEP + 1]; struct TaskPlace *frame[DEEP + 1], *offer; };     /* 0 none, 3 being made, 1 made and not run, 2 runs */
static struct Task t[T]; static struct MinList all; static IPTR last;
static int works[RUNS], told[RUNS]; static struct Task *first[RUNS]; static long cut, tells, moved, stood, takes;
static void die(const char *w, IPTR r) { printf("WRONG: %s, run %lu\n", w, (unsigned long)r); exit(1); }
static void is(IPTR r, BOOL now, struct TaskRecord *rec)       /* the referee: works[] is already lowered */
{
    if (now != (works[r] == 0)) die(now ? "told too early" : "not told", r);
    if (!now) return;
    if (told[r]++) die("told twice", r);
    tells++;
    if (rec) { if (rec->tr_First != first[r]) die("another identity", r); if (rec->tr_Moved) moved++; }
}
static struct TaskPlace *fresh_(void) { struct TaskPlace *p = malloc(sizeof *p); memset(p, 0x5a, sizeof *p); return p; }
static void drop(struct TaskPlace *p) { memset(p, 0xa5, sizeof *p); free(p); }         /* as a frame that is gone */
static void enter(struct Task *m, BOOL fresh)
{
    struct TaskPlace *p = fresh_(); IPTR r = 0;
    if (!fresh) r = place_Take(&all, p, m, m);
    if (r) { takes++; if (r != m->run[0]) die("given another run", r); drop(m->offer); m->offer = NULL; }
    else { if (m->offer) die("its place is not found", m->run[0]); r = last += 2; place_Put(&all, p, m, r, fresh); works[r]++; first[r] = m; m->run[m->deep] = r; }
    m->frame[m->deep] = p;
}
static void leave(struct Task *m) { struct TaskPlace *p = m->frame[m->deep]; IPTR r = m->run[m->deep]; works[r]--; is(r, place_Leave(&all, p), &p->tl_Record); drop(p); m->frame[m->deep] = NULL; }
static struct Task *making(struct Task *m) { int i; for (i = 0; i < T; i++) if (t[i].state == 3 && t[i].maker == m - t) return &t[i]; return NULL; }
static int plainrun(struct Task *v) { return v->plain && v->run[0]; }
/* as places_OtherGoes() in run.c: v is struck out as a plain worker first, stops, and then its places are left */
static void others(struct Task *v, struct Task *me)
{
    struct TaskPlace p; int i; struct Task *b;
    if (place_StandIn(&all, &p, v, me)) { IPTR r = p.tl_Run; BOOL n; stood++; others(v, me); works[r]--; n = place_Leave(&all, &p); is(r, n, &p.tl_Record); return; }
    {
        IPTR r = plainrun(v) ? v->run[0] : 0; BOOL n = FALSE;
        if (r) { n = place_PlainEnds(&all, v, r); works[r]--; }
        for (i = 0; i <= DEEP; i++) { if (v->frame[i]) drop(v->frame[i]); }
        if (v->offer) drop(v->offer);
        if ((b = making(v))) { drop(b->offer); memset(b, 0, sizeof *b); cut++; }
        memset(v, 0, sizeof *v);
        if (r) is(r, n, NULL);
    }
}
static void life(int steps)
{
    int s, i;
    memset(t, 0, sizeof t); memset(works, 0, sizeof works); memset(told, 0, sizeof told); last = 1;
    all.mlh_Head = (struct MinNode *)&all.mlh_Tail; all.mlh_Tail = NULL; all.mlh_TailPred = (struct MinNode *)&all.mlh_Head;
    for (s = 0; s < steps || ({ int l = 0; for (i = 0; i < T; i++) l += t[i].state != 0; l; }); s++)
    {
        struct Task *a = &t[rand() % T], *b = &t[rand() % T]; int what = s < steps ? rand() % 10 : 5 + rand() % 4;
        if (a->state == 3) { struct Task *m = &t[a->maker]; if (rand() % 4) { if (place_Launch(&all, m, a, a) != a->run[0]) die("no place at the launch", a->run[0]); a->state = 1; } else { a->state = 2; enter(a, FALSE); } continue; }   /* else: it runs before that, on another CPU */
        if (making(a)) { if (what == 8 && b != a && b->state == 2 && !making(b)) others(a, b); continue; }
        if (a->state == 1) { a->state = 2; enter(a, FALSE); continue; }
        if (!a->state) { if (s < steps && what < 3) { a->state = 2; if (what) enter(a, FALSE); else { a->plain = 1; a->run[0] = last += 2; works[a->run[0]]++; first[a->run[0]] = a; } } continue; }
        if (what < 3 && !b->state)                                  /* a thread, for the run in which a works now */
        {
            IPTR r = a->run[a->deep]; struct TaskPlace *p = fresh_();
            place_Offer(&all, p, a, r, b, r); works[r]++;
            if (rand() % 8 == 0) { works[r]--; is(r, place_Leave(&all, p), &p->tl_Record); drop(p); continue; }      /* it can not be made */
            b->state = 3; b->maker = a - t; b->run[0] = r; b->offer = p;
        }
        else if (what < 5 && a->deep < DEEP && !a->plain) { a->deep++; enter(a, TRUE); }
        else if (what < 7 && a->deep) { leave(a); a->deep--; }
        else if (what == 7 && !a->deep && !a->plain) { leave(a); memset(a, 0, sizeof *a); }
        else if (what == 8 && b != a && (b->state & 3) && b->state != 3 && s % 3 == 0) others(b, a);
        else if (what == 8 && s % 3 == 1) others(a, NULL);
    }
    for (IPTR r = 3; r <= last; r += 2) if (told[r] != 1) die("never told", r);
    if (all.mlh_Head->mln_Succ) die("a place is left", 0);
}
static double now(void) { struct timespec q; clock_gettime(CLOCK_MONOTONIC, &q); return q.tv_sec * 1e9 + q.tv_nsec; }
int main(int argc, char **argv)
{
    if (argc == 2)
    {
        int n, i, k; static struct TaskPlace p[1025], x;
        for (n = 8; n <= 1024; n *= 2)
        {
            double b, o = 0, l = 0;
            all.mlh_Head = (struct MinNode *)&all.mlh_Tail; all.mlh_Tail = NULL; all.mlh_TailPred = (struct MinNode *)&all.mlh_Head;
            for (i = 0; i < n; i++) place_Put(&all, &p[i], (struct Task *)&p[i], 2 * i + 3, TRUE);
            for (k = 0; k < 200000; k++) { b = now(); place_Offer(&all, &x, NULL, 1, &x, 3); o += now() - b; b = now(); if (place_Leave(&all, &x)) die("cost", 3); l += now() - b; }
            { double e = 0; for (k = 0; k < 200000; k++) { b = now(); e += now() - b; } o -= e; l -= e; }
            printf("%5d places in the system: offer %7.1f ns, leave %7.1f ns\n", n, o / k, l / k);
        }
        printf("a place: %lu bytes\n", (unsigned long)sizeof(struct TaskPlace)); return 0;
    }
    int n = atoi(argv[1]), i; srand(4711);
    for (i = 0; i < n; i++) life(atoi(argv[2]));
    printf("%d lives: %ld last uses told, once each and at the right moment; %ld of a run whose record was handed on; %ld places taken by the task they were made for; %ld taken over in RemTask(), %ld makers removed in the middle of making\n", n, tells, moved, takes, stood, cut);
    return 0;
}
