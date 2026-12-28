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
	[ -z "${5:-}" ] || python3 -I -c "$5" "$d/$1/life.c"
	( cd "$d/$1" && gcc -std=gnu11 -O1 -g -w -DRESUME_FLAG="$3" -fsanitize="$4" -I. -I"$host/stubs" life.c owner_core.c owner_test.c -o t -lpthread ) || { echo "$1 not built"; exit 1; }
}
cases() { # NAME ROUNDS
	local c w=0; for c in "rules" "held" "h1 8 $2 1" "h1 8 $2 2" "h1 3 $2 3" "h2 2 $(($2 / 10)) 1" "h3 2 $(($2 / 10)) 1" "h4 2 $2 1"; do
		timeout 100 setarch -R "$d/$1/t" $c > "$d/$1/log" 2>&1; local x=$?; [ $x = 0 ] || { w=1; echo "   $c: exit $x, $(grep -m1 -oE 'WRONG line.*|(Thread|Address)Sanitizer: [a-z-]+( [a-z]+)?' "$d/$1/log" || echo 'no message')"; }
	done; [ $w = 1 ] || echo "   all eight cases right"
}
one() { make "$1" "$2" "$3" "$4" "${6:-}" > "$d/$1.txt" 2>&1 && { echo "$5"; cases "$1" "$rounds"; } >> "$d/$1.txt" 2>&1; }
one At A EF_RESUME thread "A, the account is one ear; thread sanitizer" &
one Aa A EF_RESUME address "A; address sanitizer" &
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
p=sys.argv[1]; s=open(p).read(); a='in->lf_State != LS_OPEN || '; assert s.count(a)==1; open(p,'w').write(s.replace(a,''))" & wait
echo; echo "clients without an account, life.c alone"
for s in address thread; do gcc -std=gnu11 -O1 -g -w -DRESUME_FLAG=0 -fsanitize=$s -I"$d/Aa" -I"$host/stubs" "$here/clients.c" "$d/Aa/life.c" -o "$d/cl_$s" -lpthread || exit 1; done
setarch -R "$d/cl_address" 300000 & setarch -R "$d/cl_thread" -t 3000 & wait
echo
for x in At Aa Bt Ba An Bm Bj; do cat "$d/$x.txt"; done
