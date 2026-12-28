#!/bin/bash
# premise.sh REPO WORKDIR : what the evaluators predicted for loans.c, and the contract "who has it open holds it".
# WORKDIR gets a/ (owner_core of part 1) and b/ (with loan_core.diff), as loans_build.sh wants them.
set -u; R=$(realpath "$1"); W=$(realpath "$2"); cd "$W" || exit 2; M=$R/tests/part-2/model; mkdir -p v; n=${N:-10000}
py() { python3 -I - "$M/loans.c" "v/$1.c" "$1" <<'P'
import sys
s=open(sys.argv[1]).read(); k=sys.argv[3]
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(k,s.count(a),a[:60]); s=s.replace(a,b)
if k=='caller': r("x->c.oc_Flags = OCF_LENT; owner_Enter(&A, l->o, &x->c);","x->c.oc_Flags = OCF_LENT; owner_Enter(&A, caller ? caller : l->o, &x->c);")
if k=='poor': r("static void lib_open(struct lib *l, struct TaskOwner *o) { owner_Lend(","static void lib_open(struct lib *l, struct TaskOwner *o) { if (poor) return; owner_Lend(")
if k=='inside': r("static void loan_free(struct OwnerLoan *l) { ADD(accounts, -1);","static volatile ULONG touch; static void loan_free(struct OwnerLoan *l) { WHICH; ADD(accounts, -1);")
if k=='open':       # part 1's core alone: a library's memory is an ordinary thing of the library's account. No relation, no loan
    i=s.index("#if FORM == 2                                               /* ---- S ---- */"); 
    s=s[:i]+'''#if FORM == 3
static void heap_ends(struct OwnerClient *c, ULONG phase, ULONG how) { struct heap *x = (struct heap *)c; if (phase == OCP_GONE) { if (!x->gone) { pool_gone(x); if (owner_Release(&A, c)) bad("released while going", __LINE__); } } else if (phase == OCP_FREE) x->freed = 1; }
static void heap_new(struct lib *l, struct heap *x, struct TaskOwner *caller, int setup) { memset(x, 0, sizeof *x); pthread_mutex_init(&x->m, NULL); x->lib = l; x->c.oc_Function = heap_ends; owner_Enter(&A, l->o, &x->c); }
static void heap_done(struct heap *x) { pool_gone(x); if (owner_Release(&A, &x->c)) x->freed = 1; }
static void heap_close(struct heap *x) { int d; pthread_mutex_lock(&x->m); x->closed = 1; d = !x->blocks; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
static void block_free(struct heap *x, struct mem *b) { int d; pthread_mutex_lock(&x->m); block_out(x, b); d = !--x->blocks && x->closed; pthread_mutex_unlock(&x->m); if (d) heap_done(x); }
static void lib_open(struct lib *l, struct TaskOwner *o) { } static void setup_begin(struct lib *l) { } static void setup_end(struct lib *l) { } static void unload_begin(struct lib *l) { }
#elif'''+s[i+3:]
    r("held |= opened[q][i] && ALIVE(q);","held |= HOLDS && opened[q][i] && ALIVE(q);"); r("if (ALIVE(i) || left) for","if (FORM != 3 && (ALIVE(i) || left)) for"); r('N[] = "PRS"','N[] = "PRSO"')
open(sys.argv[2],'w').write(s)
P
}
mk() { # OUT VARIANT FORM CORE FLAGS
	o=$1 v=$2 f=$3 c=$4; shift 4; { sed -n '1,/^#include "owner_place.h"/p' v/$v.c; echo '#include "owner_core.c"'; sed '1,/^#include "owner_place.h"/d' v/$v.c; } > v/$o.c; gcc -std=gnu11 -g -w -DFORM=$f "$@" -I$c -I"$R/tests/part-1/host/stubs" v/$o.c -o v/$o -lpthread || echo "BUILD $o"; }
say() { printf '%-58s' "$1"; shift; timeout 100 "$@" 2>&1 | { /usr/bin/grep -E 'cases|8 threads|ERROR: Addr|: .*:[0-9]+$' || echo 'NO RESULT'; } | tail -1 | sed -E 's/^ +//; s/ \([0-9]+: too many.*on\)//; s/0x[0-9a-f]+//g; s/==[0-9]+==//' | cut -c1-190; }
for v in plain caller poor inside open; do py $v; done; S="-O1 -fsanitize=address,undefined"
mk p plain 0 a -O2; mk s plain 2 b -O2; mk sc caller 2 b $S; mk sf poor 2 b $S; mk il inside 2 b $S '-DWHICH=if(l->ol_Lender)touch=l->ol_Lender->to_Settled'; mk o open 3 a -O2 -DHOLDS=0; mk oh open 3 a -O2 -DHOLDS=1; mk os open 3 a $S -DHOLDS=0
{
echo "== is the lead of S over P given to it? (architectural 4.1, systemic 4a)"
CASES=gl say "P, right name and room granted, not reopened (gl)" ./v/p $n
CASES=rgl say "P, the same, C library opened again (rgl)" ./v/p $n
CASES=c say "S, memory noted for the caller (c)" ./v/sc 2000
CASES=f say "S, room can lack (f)" ./v/sf 2000
CASES=- say "S, neither" ./v/s $n
echo "== can the form of the relation really wait? a loan that lies in a record is touched when it is let go (architectural 4.2)"
say "loan in the lender's record" ./v/il 2000
echo "== contract 'who has it open holds it', with the core of PART 1, unchanged: no loans, no relation"
say "judge: open = holds; all cases" ./v/o $n; say "the same, sanitizers" ./v/os 3000
say "judge: H1 (what would be lost by it)" ./v/oh $n
}
