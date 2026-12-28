#!/bin/bash
# The account as a client of identity and ends: forms A and B under the unchanged referee of part 1's core. MIT licence.
# usage: run.sh AROS_SOURCE_TREE [ROUNDS]      a tree with patches/part-1 and part-2
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd); src=$(realpath -e "$1")/rom/task; rounds=${2:-2000}; host=$here/../../../part-1/host; d=$(mktemp -d); trap 'rm -rf "${d:?}"' EXIT
make() { # NAME FORM RESUME SANITIZER
	mkdir -p "$d/$1/resources"; cp "$here"/*.[ch] "$here/$2"/owner_core.[ch] "$host"/owner_place.h "$host"/owner_test.c "$d/$1"; cp "$src/task.h" "$d/$1/resources/"
	if [ "$2" = B ]; then python3 -I - "$d/$1/resources/task.h" <<'P'
# B: an ear lies at the beginning of a client. Its fields take the place of those that say the same
import re, sys
p = sys.argv[1]; s = open(p).read(); i = s.index('struct OwnerClient\n{'); j = s.index('};', i)
s = s[:i] + '''struct OwnerClient
{
    struct MinNode oc_Node; APTR oc_Owner; void (*oc_Hears)(struct Ear *, ULONG, ULONG); ULONG *oc_Users; UBYTE oc_EarFlags, oc_EarState;   /* struct Ear */
    struct MinNode oc_All; APTR oc_Key, oc_Key2; void (*oc_Function)(struct OwnerClient *client, ULONG phase, ULONG how); ULONG oc_Uses; UBYTE oc_State, oc_Flags;
''' + s[j:]
open(p, 'w').write('struct Ear;\n' + s)
P
	fi
	if [ "$2" = C ]; then cp "$here/C/account_place.h" "$d/$1"; opaque=-DLIFE_CLIENT; python3 -I - "$d/$1/resources/task.h" <<'P'
# C: an ear lies at the beginning of a client; the rest is the account's
import sys
p = sys.argv[1]; s = open(p).read(); a = 'struct OwnerClient\n{\n    struct MinNode      oc_Node;\n'; assert s.count(a) == 1
open(p, 'w').write('#include "life.h"\n' + s.replace(a, 'struct OwnerClient\n{\n    struct Ear oc_Ear;\n    struct MinNode oc_Entered;\n'))
P
	else opaque=; fi
	[ -z "${5:-}" ] || python3 -I -c "$5" "$d/$1/life.c"
	( cd "$d/$1" && gcc -std=gnu11 -O1 -g -w -DRESUME_FLAG="$3" -fsanitize="$4" -I. -I"$host/stubs" -c life.c owner_test.c && gcc -std=gnu11 -O1 -g -w $opaque -DRESUME_FLAG="$3" -fsanitize="$4" -I. -I"$host/stubs" -c owner_core.c && gcc -fsanitize="$4" life.o owner_core.o owner_test.o -o t -lpthread ) || { echo "$1 not built"; exit 1; }
}
cases() { # NAME ROUNDS
	local c w=0; for c in "rules" "held" "h1 8 $2 1" "h1 8 $2 2" "h1 3 $2 3" "h2 2 $(($2 / 10)) 1" "h3 2 $(($2 / 10)) 1" "h4 2 $2 1"; do
		timeout 100 setarch -R "$d/$1/t" $c > "$d/$1/log" 2>&1; local x=$?; [ $x = 0 ] || { w=1; echo "   $c: exit $x, $(grep -m1 -oE 'WRONG line.*|(Thread|Address)Sanitizer: [a-z-]+( [a-z]+)?' "$d/$1/log" || echo 'no message')"; }
	done; [ $w = 1 ] || echo "   all eight cases right"
}
one() { make "$1" "$2" "$3" "$4" "${6:-}" > "$d/$1.txt" 2>&1 && { echo "$5"; cases "$1" "$rounds"; } >> "$d/$1.txt" 2>&1; }
one At A EF_RESUME thread "A, the account is one ear; thread sanitizer" &
one Aa A EF_RESUME address "A; address sanitizer" &
one Ct C 0 thread "C, as B, but the account sees only what life.h shows to a client; own lock, own lists; thread sanitizer" &
one Ca C 0 address "C; address sanitizer" & wait
one Bt B 0 thread "B, each thing is an ear, no account; thread sanitizer" &
one Ba B 0 address "B; address sanitizer" & wait
one An A 0 address "A, but an ear is told once even if its teller is removed in the call (no EF_RESUME)" &
one Bm B 0 address "B, fault put in: an ear is moved only after its call" "import sys
p=sys.argv[1]; s=open(p).read(); a='''            list_Remove(&e->e_Node);
            if (e->e_Flags & EF_ONCE)'''; assert s.count(a)==1
s=s.replace(a,'''            if (e->e_Flags & EF_ONCE) list_Remove(&e->e_Node);
            if (e->e_Flags & EF_ONCE)''').replace('else { e->e_State = ES_IN; list_AddTail(&l->lf_Told, &e->e_Node); }','').replace('else { place_Lock(op); e->e_State = ES_TOLD; place_Unlock(op); }','else { place_Lock(op); list_Remove(&e->e_Node); list_AddTail(&l->lf_Told, &e->e_Node); e->e_State = ES_TOLD; place_Unlock(op); }')
open(p,'w').write(s)" &
one Bj B 0 address "B, fault put in: a life that is ending can be joined" "import sys
p=sys.argv[1]; s=open(p).read(); a='in->lf_State != LS_OPEN || '; assert s.count(a)==1; open(p,'w').write(s.replace(a,''))" &
one Cl C 0 thread "C, fault put in: deaf first, out of the owner's list after (this was a fault of ours)" "import sys,os
p=os.path.dirname(sys.argv[1])+'/owner_core.c'; s=open(p).read(); a='list_Remove(&c->oc_Entered); c->oc_State = OCS_ENDED; if (life_Deaf(op, &c->oc_Ear)) {'; assert s.count(a)==1
open(p,'w').write(s.replace(a,'c->oc_State = OCS_ENDED; int d_ = life_Deaf(op, &c->oc_Ear); list_Remove(&c->oc_Entered); if (d_) {'))" &
one Cm C 0 address "C, fault put in: the account lets go of its lock before it asks whether the end is on the way" "import sys,os
p=os.path.dirname(sys.argv[1])+'/owner_core.c'; s=open(p).read(); a='if (life_Deaf(op, &c->oc_Ear))'; assert s.count(a)==1
open(p,'w').write(s.replace(a,'if ((acc_Unlock(op), sched_yield(), ok_ = life_Deaf(op, &c->oc_Ear), acc_Lock(op), ok_))').replace('BOOL mine = FALSE;','BOOL mine = FALSE, ok_;'))" & wait
echo; echo "clients without an account, life.c alone"
for s in address thread; do gcc -std=gnu11 -O1 -g -w -DRESUME_FLAG=0 -fsanitize=$s -I"$d/Aa" -I"$host/stubs" "$here/clients.c" "$d/Aa/life.c" -o "$d/cl_$s" -lpthread || exit 1; done
setarch -R "$d/cl_address" 300000 & setarch -R "$d/cl_thread" -t 3000 & wait
echo
for x in At Aa Bt Ba Ct Ca An Bm Bj Cl Cm; do cat "$d/$x.txt"; done
