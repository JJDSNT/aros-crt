#!/bin/bash
# The core that decides how long a C memory lives, against its judge and with real threads; then with faults put in. MIT licence. usage: life.sh DIR_OF_life_core [STEPS]
set -uo pipefail; here=$(cd "$(dirname "$0")" && pwd); src=$(realpath -e "$1") n=${2:-1000000}; d=$(mktemp -d); trap 'rm -rf "${d:?}"' EXIT; bad=0
build() { gcc -std=gnu11 -g -w $3 -I"$d/$1" -I"$here/../../part-1/host/stubs" "$d/$1/life_core.c" "$here/life_test.c" -o "$d/$1/$2" -lpthread; }
mkdir "$d/good"; cp "$src"/life_core.[ch] "$d/good"; build good o -O2 && build good a "-O1 -fsanitize=address,undefined" && build good t "-O1 -fsanitize=thread" || exit 1
i=0; for m in "LOADER" "LOADER pass" "OPENERS" "OPENERS pass" "LOADER made" "LOADER pass made" "OPENERS made" "NOBODY made"; do i=$((i + 1)); timeout 60 "$d/good/o" judge $n $i $m > "$d/j$i" 2>&1 & done; wait; cat "$d"/j?; grep -q NOT "$d"/j? && bad=1
timeout 100 "$d/good/a" judge 50000 7 LOADER pass || bad=1; timeout 100 "$d/good/a" judge 50000 7 LOADER made || bad=1; timeout 100 "$d/good/a" threads 4 3000 1 || bad=1; timeout 100 setarch -R "$d/good/t" threads 6 2000 2 || bad=1
# number|what is wrong|old|new : each old text is there once
while IFS='|' read -r k what old new; do
	mkdir "$d/$k"; cp "$src"/life_core.[ch] "$d/$k"
	python3 -I - "$d/$k/life_core.c" "$old" "$new" <<'PY' || { echo "fault $k: NOT PUT IN"; bad=1; continue; }
import sys
p,a,b=[x.replace('@@','||').replace('\\n','\n') for x in sys.argv[1:]]; s=open(p).read(); assert s.count(a)==1,s.count(a); open(p,'w').write(s.replace(a,b))
PY
	build $k a "-O1 -fsanitize=address,undefined" 2> /dev/null || { echo "fault $k: NOT BUILT"; bad=1; continue; }; seen=
	for m in "LOADER" "LOADER pass" "OPENERS" "OPENERS pass" "LOADER made" "NOBODY made"; do timeout 10 "$d/$k/a" judge 300000 1 $m > "$d/log" 2>&1 || seen="$seen [judge $m]"; done
	timeout 10 "$d/$k/a" threads 4 1000 1 > "$d/log" 2>&1 || seen="$seen [threads]"
	echo "fault $k, $what: ${seen:-MISSED}"; [ -n "$seen" ] || bad=1
done <<'FAULTS'
1|a library's memory goes with its last base|if (life->li_Module) check(life, over);|if (0) check(life, over);
2|a use is not asked for|!life->li_Id && !life->li_Uses && ((|!life->li_Id && ((
3|blocks out are not asked for|__atomic_load_n(&life->li_Blocks, __ATOMIC_ACQUIRE) == 0|1
4|stays though nobody holds it|empty(&life->li_Holds)) @@ |0) @@ 
5|the end of a program is not told to those it holds|life_Ends(all, id, pass, over); }|(void)id; }
6|the owner's own share is not taken back|__atomic_sub_fetch(&own->li_Blocks, 1, __ATOMIC_ACQ_REL);|
7|the memory is not looked at when a holder has gone|drop(l, h, over); check(l, over);|drop(l, h, over);
8|holds of a memory that goes are not given back|while (!empty(&life->li_Holds)) {|while (0) {
9|the number of an ended module still names it|own->li_Id = 0;|
10|always passed on|heir = pass && own|heir = own
11|the first one's place is not free again|h->lh_Who = 0;|;
12|the same one put down twice|holds(life, who)) return FALSE;|0) return FALSE;
14|a block goes though the one it was made for lives|if (!life_Find(all, b->lb_Who))|if (1)
15|a block stays though the one it was made for has ended|if (!life_Find(all, b->lb_Who))|if (0)
16|blocks go though somebody holds the memory|life->li_Uses @@ !empty(&life->li_Holds)) return;|life->li_Uses) return;
17|blocks go though a base uses the memory|life->li_Id @@ life->li_Uses @@|life->li_Id @@
18|blocks go while the library is loaded|!life->li_Each @@ life->li_Id @@|!life->li_Each @@
19|the memory is not looked at after sweeping|ACQ_REL); }\n    check(life, over);|ACQ_REL); }
13|who had loaded it is forgotten if he had opened it as well|(other = holds(l, heir))|(0)
FAULTS
exit $bad
