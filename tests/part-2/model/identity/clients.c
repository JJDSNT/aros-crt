/* Original project material, MIT licence. A MODEL: clients of life.c that keep no account of resources.
 * clients LIVES [SEED]   random lives, one thread. Shells run programs inside programs, programs start threads, tasks end or are removed. After each step a referee knows
 *    which sessions (as those of dnssd) have to be open and which value errno has. Compared: FOR WHOM a service notes them: the task (AROS today), the run, or this task in this run.
 * clients -t ROUNDS      threads: a service leaves (its code is unloaded) while the lives that it listens to are ending */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "owner_place.h"
__thread int locked; static int errors; void bad(const char *w, int l) { if (__atomic_add_fetch(&errors, 1, 5) < 6) printf("   WRONG line %d: %s\n", l, w); }
static struct OwnerPlace A = { .lock = PTHREAD_MUTEX_INITIALIZER };
#define NT 6
#define NS 40
struct run { struct Life l; int n; };
struct ctx { struct TaskContextNode c; struct run *r; int err; int part; };           /* errno: a field in the participation */
struct task { struct Task t; int alive, slot_err; struct ctx *stack[4]; int top; } T[NT];
enum { TASK, RUN, PART, BOTH, WAYS };
struct sess { struct Ear e; int used, open[WAYS], task, run, part; } S[NS];
static int runs, parts, room_r, room_c; static int alive_run[4000], alive_part[4000], alive_task[4000];
static void room_run(struct OwnerPlace *op, struct Life *l) { __atomic_sub_fetch(&room_r, 1, 5); free(l); }
static void room_ctx(struct OwnerPlace *op, struct Life *l) { room_c--; free((char *)CTX((struct Part *)l)); }
static void hears(struct Ear *e, ULONG m, ULONG how) { struct sess *s = (struct sess *)e; if (m == LM_ENDS) { if (!s->open[PART]) bad("told twice", __LINE__); s->open[PART] = 0; } }
static struct ctx *begin(struct task *t, struct run *join)
{
    struct ctx *c = calloc(1, sizeof *c); struct run *r = join; room_c++;
    if (!join) { r = calloc(1, sizeof *r); room_r++; life_Begin(&A, &r->l, FALSE); r->l.lf_Room = room_run; r->n = ++runs; alive_run[r->n] = 1; }
    c->r = r; c->part = ++parts; alive_part[c->part] = 1; c->c.tcn_Part.p_Life.lf_Room = room_ctx;
    if (!part_Begin(&A, &t->t, &c->c.tcn_Part, &r->l, join != NULL)) { alive_part[c->part] = 0; room_c--; free(c); return NULL; }
    t->stack[t->top++] = c; return c;
}
static void gone(struct ctx *c) { alive_part[c->part] = 0; if (c->c.tcn_Part.p_Responsible) alive_run[c->r->n] = 0; }
static void leave(struct task *t) { struct ctx *c = t->stack[--t->top]; gone(c); part_Leave(&A, &t->t, &c->c.tcn_Part, FALSE); }
int lives(int n, unsigned seed)
{
    long late[WAYS] = { 0 }, early[WAYS] = { 0 }, err[2] = { 0 }, asked = 0, sess = 0; static const char *name[] = { "the task (dnssd, v3d, vc4 today)", "the run", "this task in this run", "that, or the run, whichever ends first" };
    int i, k, x, w; static int ids;
    for (x = 0; x < n; x++)
    {
        int tid[NT]; runs = parts = 0; memset(S, 0, sizeof S); memset(T, 0, sizeof T); memset(alive_task, 0, sizeof alive_task);
        for (i = 0; i < 1; i++) { T[i].alive = 1; T[i].t.id = tid[i] = ++ids % 3999 + 1; alive_task[tid[i]] = 1; begin(&T[i], NULL); }     /* the Shell */
        for (k = 0; k < 14; k++)
        {
            struct task *t = &T[rand_r(&seed) % NT]; int o = rand_r(&seed) % 10;
            if (!t->alive) continue;
            if (o < 2 && t->top < 4) begin(t, NULL);                                                    /* runs a program */
            else if (o < 4 && t->top > 1) leave(t);                                                     /* that program ends */
            else if (o < 6) { for (i = 0; i < NT && T[i].alive; i++) ;                                  /* a thread for the program */
                if (i < NT) { memset(&T[i], 0, sizeof T[i]); T[i].t.id = tid[i] = ++ids % 3999 + 1; if (begin(&T[i], t->stack[t->top - 1]->r)) { T[i].alive = 1; alive_task[tid[i]] = 1; } } }
            else if (o == 6 && t != &T[0]) { while (t->top) leave(t); t->alive = 0; alive_task[tid[t - T]] = 0; }          /* the task ends */
            else if (o == 7 && t != &T[0]) { for (i = 0; i < t->top; i++) gone(t->stack[i]); part_TaskGone(&A, &t->t, t->t.id); t->t.context = NULL; t->top = 0; t->alive = 0; alive_task[tid[t - T]] = 0; }     /* is removed */
            else { struct ctx *c = t->stack[t->top - 1]; struct sess *s; for (i = 0; i < NS && S[i].used; i++) ; if (i == NS) break; s = &S[i];
                s->used = 1; for (w = 0; w < WAYS; w++) s->open[w] = 1; s->task = tid[t - T]; s->run = c->r->n; s->part = c->part; s->e.e_Function = hears; sess++;
                if (!life_Listen(&A, &c->c.tcn_Part.p_Life, &s->e)) bad("a participation that is there cannot be heard", __LINE__);
                c->err = c->part; t->slot_err = c->part; }                                              /* the call has set errno */
            for (i = 0; i < NS && S[i].used; i++)
            {   /* right: open as long as the task that opened it works in that run, and the run has not ended */
                struct sess *s = &S[i]; int right = alive_part[s->part] && alive_run[s->run] && alive_task[s->task];
                s->open[TASK] = s->open[TASK] && alive_task[s->task]; s->open[RUN] = s->open[RUN] && alive_run[s->run]; s->open[BOTH] = s->open[PART] && s->open[RUN];
                for (w = 0; w < WAYS; w++) { late[w] += s->open[w] && !right; early[w] += !s->open[w] && right; }
            }
            for (i = 0; i < NT; i++) if (T[i].alive) { struct ctx *c = T[i].stack[T[i].top - 1]; asked++; err[0] += T[i].slot_err != (c->err ? c->part : 0); err[1] += c->err != (c->err ? c->part : 0); }
        }
        for (i = NT - 1; i >= 0; i--) while (T[i].alive && T[i].top) leave(&T[i]);
        for (i = 0; i < NS; i++) if (S[i].used && S[i].open[PART]) bad("a session is open after all have ended", __LINE__);
        if (room_r || room_c) { bad("room not given back", __LINE__); room_r = room_c = 0; }
    }
    printf("   %d lives, %ld sessions, %ld looks at errno\n", n, sess, asked);
    for (w = 0; w < WAYS; w++) printf("   a session noted for %-39s open too long %8ld, closed too early %4ld\n", name[w], late[w], early[w]);
    printf("   errno kept for the task: another program's value %ld; for this task in this run: %ld\n", err[0], err[1]);
    return errors;
}
/* ---- a service that leaves ---- */
struct service { ULONG code; int unloaded; struct Ear e[8]; int told[8]; }; static struct service *V; static pthread_barrier_t bar; static struct Life *L[4];
static void s_hears(struct Ear *e, ULONG m, ULONG how) { struct service *v = V; if (__atomic_load_n(&v->unloaded, 5)) bad("called after it was unloaded", __LINE__); if (m == LM_ENDS) __atomic_add_fetch(&v->told[e - v->e], 1, 5); }
static void *ender(void *a) { struct Life *l = L[(long)a]; pthread_barrier_wait(&bar); life_End(&A, l, HOW_OWN); life_Drop(&A, l); return NULL; }
int leaves(int n)
{
    long told = 0, deaf = 0; int i, k;
    for (i = 0; i < n; i++)
    {
        pthread_t t[4]; ULONG left; V = calloc(1, sizeof *V); pthread_barrier_init(&bar, NULL, 5);
        for (k = 0; k < 4; k++) { L[k] = calloc(1, sizeof **L); life_Begin(&A, L[k], FALSE); L[k]->lf_Room = room_run; }
        for (k = 0; k < 8; k++) { V->e[k].e_Function = s_hears; V->e[k].e_Code = &V->code; if (!life_Listen(&A, L[k % 4], &V->e[k])) bad("not entered", __LINE__); }
        for (k = 0; k < 4; k++) pthread_create(&t[k], NULL, ender, (void *)(long)k);
        pthread_barrier_wait(&bar); if (i % 3) usleep(i % 3 * 20);
        for (k = 0; k < 8; k++) if (life_Deaf(&A, &V->e[k])) { deaf++; __atomic_add_fetch(&V->told[k], 1, 5); } else told++;
        do { place_Lock(&A); left = V->code; place_Unlock(&A); } while (left);
        __atomic_store_n(&V->unloaded, 1, 5); for (k = 0; k < 8; k++) if (__atomic_load_n(&V->told[k], 5) != 1) bad("not exactly once: told, or taken out", __LINE__);
        for (k = 0; k < 4; k++) pthread_join(t[k], NULL); free(V);
    }
    printf("   a service leaves while four lives end, %d rounds: %ld ears told, %ld taken out before\n", n, told, deaf); return errors;
}
int main(int c, char **v)
{
    setvbuf(stdout, NULL, _IOLBF, 0); list_: { struct MinList *l = PLACE_PARTS(&A); l->mlh_Head = (struct MinNode *)&l->mlh_Tail; l->mlh_Tail = NULL; l->mlh_TailPred = (struct MinNode *)&l->mlh_Head; }
    if (c > 2 && !strcmp(v[1], "-t")) leaves(atoi(v[2])); else lives(c > 1 ? atoi(v[1]) : 10000, c > 2 ? atoi(v[2]) : 1);
    printf("   %s\n", errors ? "WRONG" : "right"); return errors != 0;
}
