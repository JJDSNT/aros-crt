#!/bin/bash
# tliba, tlibs, tlibo, tlibt.library: tlib.c linked in four ways. MIT licence. usage: CC= SDK= [PTHREAD=pthread_create.o] tlib.sh PROGDIR GENMODULE
# PTHREAD: a changed pthread_create() for the relative forms, see pthread-says-base.patch
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1/Libs"; out=$(cd "$1" && pwd) gm=$(realpath "$2")
for form in a s o t; do n=tlib$form g=$(mktemp -d); mkdir -p "$g"/{proto,clib,inline,defines}
case $form in a) opt= rel=;; s) opt= rel=y;; o) opt="options peropenerbase" rel=y;; t) opt="options pertaskbase" rel=y;; esac
{ printf '##begin config\nbasename Tlib%s\nversion 1.0\ndate 29.12.2026\n' $form; [ -z "$opt" ] || echo "$opt"; [ -z "$rel" ] || printf 'rellib posixc\nrellib stdc\nrellib stdcio\nforcebase PosixCBase\n'
printf '##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin cfunctionlist\nvoid *Act(int what, int inthread) (D0,D1)\nvoid *Fd(int what, int fd) (D0,D1)\n##end cfunctionlist\n'; } > "$g/$n.conf"
gcc=("$CC" "--sysroot=$SDK" ${INC:+"-I$INC"} -O2 -w "-I$g"); [ -z "$rel" ] || gcc+=(-DRELATIVE -D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__ -D__STDCIO_RELLIBBASE__)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for f in start end; do "${gcc[@]}" -include ${n}_libdefs.h -c "$g/${n}_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" -c "$here/tlib.c" -o "$g/x.o"
if [ -z "$rel" ]; then l=(-lpthread); else l=(-nostdc -lpthread -Wl,--start-group -lposixc_rel -lstdcio_rel -lstdc_rel -Wl,--end-group); fi
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" ${rel:+${PTHREAD:-}} "$g/end.o" "${l[@]}" -o "$out/Libs/$n.library"; rm -rf "${g:?}"; done
