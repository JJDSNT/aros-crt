#!/bin/bash
# clients, clientc, clientb and, with OWN=1, a third form of the test library. MIT licence. usage: SDK= GENMODULE= [OWN=1|2|3] clients.sh PROGDIR
#   OWN=1  "qeach" is built so that what it opens for a copy is opened in the library's name, with the declaration that lddemon makes at
#          loading; and its root base opens too, so that the library itself holds its C library while it is loaded
#   OWN=2  the same without the root base's opening (norootrellibs, as z1)
#   OWN=3  as M: one C library for the module. The root base opens it at loading; a copy opens and closes none, it has the root's by being a copy
# Only the generated start code of this library is edited. Neither genmodule nor the system is changed.
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); . "$here/../qualification/pair.sh"; q=$here/../qualification; g=$(mktemp -d)
mkdir -p "$1"/{C,Libs} "$g"/{one,each}/{proto,clib,inline,defines}; out=$(cd "$1" && pwd); gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$(realpath -e "$SDK")"); cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign "-I$here")
sed 's/@OPTIONS@//; /@PRIVATE@/d; /^$/d' "$q/library/qlib.conf" > "$g/one/qone.conf"
for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$g/one/qone.conf" -d "$g/one" $m qone library; done
"${cc[@]}" -nostartfiles -nostdlib -fno-builtin "$here/clients.c" -o "$out/C/clients"
"${cc[@]}" -nostartfiles -nostdlib -fno-builtin -DBARE "$here/clientc.c" -o "$out/C/clientb"
"${cc[@]}" -I"$g/one" "$here/clientc.c" "$g"/one/qone_*_stub.c -o "$out/C/clientc"
if [ -n "${OWN:-}" ]; then
	d=$g/each opt='options pertaskbase,rellinklib\n'; [ "$OWN" != 2 ] || opt+='options norootrellibs\n'
	def=(-D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__QLIB_NOLIBBASE__)
	sed "s/@OPTIONS@/${opt}rellib posixc\nrellib stdc\nforcebase PosixCBase/; /@PRIVATE@/d; /^\$/d" "$q/library/qlib.conf" > "$d/qeach.conf"
	for m in writelibdefs writefiles writeincludes; do "$GENMODULE" -c "$d/qeach.conf" -d "$d" $m qeach library; done
	python3 -I - "$d/qeach_start.c" "$OWN" <<'PY'
import sys
p=sys.argv[1]; t=open(p).read()
def once(a,b):
    global t
    assert t.count(a)==1,(a,t.count(a)); t=t.replace(a,b)
if sys.argv[2]=='3':
    once('if (!(set_open_rellibraries(newlib)\n              && set_call_libfuncs','if (!(set_call_libfuncs')
    once('    set_close_rellibraries(LIBBASE);\n    __aros_setoffsettable((char *)dupbase->oldbase);','    __aros_setoffsettable((char *)dupbase->oldbase);')
    open(p,'w').write(t); sys.exit()
own='''
#include <resources/task.h>
/* In the library's own name, as lddemon does while it loads it */
static int own_rellibs(LIBBASETYPEPTR root, APTR base, int open)
{
    struct TaskWords saved; int ok = 1; IPTR former = CurrentTaskRun();
    KeepTaskWords(&saved); BeginTaskRun(TASKRES_MODULERUN(GM_SEGLIST_FIELD(root)));
    if (open) ok = set_open_rellibraries(base); else set_close_rellibraries(base);
    BeginTaskRun(former); PutBackTaskWords(&saved); return ok;
}
'''
k='AROS_LH1 (LIBBASETYPEPTR, GM_UNIQUENAME(OpenLib),'
once(k,own+k)
once('if (!(set_open_rellibraries(newlib)','if (!(own_rellibs(LIBBASE, newlib, 1)')
once('    set_close_rellibraries(LIBBASE);\n    __aros_setoffsettable((char *)dupbase->oldbase);','    own_rellibs(rootbase, LIBBASE, 0);\n    __aros_setoffsettable((char *)dupbase->oldbase);')
open(p,'w').write(t)
PY
	for f in start end; do "${gcc[@]}" -O2 -w -I"$d" "${def[@]}" -include qeach_libdefs.h -c "$d/qeach_$f.c" -o "$d/$f.o"; done
	"${cc[@]}" -I"$d" "${def[@]}" -c "$q/library/qlib.c" -o "$d/q.o"
	"${gcc[@]}" -nostartfiles "$d/start.o" "$d/q.o" "$d/end.o" -o "$out/Libs/qeach.library" -lposixc_rel -lstdc_rel
fi
rm -rf "${g:?}"
