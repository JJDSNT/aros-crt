#!/bin/bash
# z1 and png in several forms, and slib in four, with their clients. MIT licence. Nothing of the build tree is written to.
# usage: BUILD=.../build/bin/linux-x86_64 forms.sh OUTDIR     makes OUTDIR/{orig,own,shared,zs,ps}: zs only z1 shared, ps only png
#        REAL=1 with ONLY: z1 and png too, as this build has generated them (docs/one-c-library-in-the-joined-build.md)
#        ONLY="one orig": only these forms of slib, for a system without the slices; into OUTDIR/orig
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); . "$here/../qualification/pair.sh"; mkdir -p "$1"; out=$(cd "$1" && pwd) B=$(realpath -e "$BUILD") g=$(mktemp -d); SDK=$B/AROS/Developer gm=$B/tools/genmodule
gcc=("$PAIR/crosstools/x86_64-aros-gcc" "--sysroot=$SDK" -O2 -w); rel=(-D__Z1_RELLIBBASE__ -D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__)
mkdir -p "$out"/{orig,own,shared,zs,ps}/{C,Libs}
real() {        # DIR NAME FORM LIBS
	local s=$B/gen/workbench/libs/$1/$2 d=$g/$2-$3 o; mkdir -p "$d"; cp "$s/$2_start.c" "$d/"; [ $3 = orig ] || python3 -I "$here/form.py" "$d/$2_start.c" $3
	"${gcc[@]}" -I"$s" -I"$s/include" -I"$B/gen/include" "${rel[@]}" -include "$s/include/$2_libdefs.h" -c "$d/$2_start.c" -o "$d/start.o"
	o=$(ls "$s"/*.o | /usr/bin/grep -v "/$2_\(start\|end\).o"); "${gcc[@]}" -nostartfiles "$d/start.o" $o "$s/$2_end.o" -o "$out/$3/Libs/$2.library" $4
}
state() {       # FORM
	local d=$g/s-$1 opt= f=$1; [ $1 = one ] || opt=$'options pertaskbase,rellinklib\n'; mkdir -p "$d"/{proto,clib,inline,defines}
	printf '##begin config\nbasename Slib\nversion 1.0\ndate 29.12.2026\n%srellib posixc\nrellib stdc\nforcebase PosixCBase\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nIPTR Do(int what, IPTR n, char *t)\n##end functionlist\n' "$opt" > "$d/s$f.conf"
	local m; for m in writelibdefs writefiles writeincludes; do "$gm" -c "$d/s$f.conf" -d "$d" $m s$f library; done
	case $1 in own|shared) python3 -I "$here/form.py" "$d/s${f}_start.c" $1;; esac
	for m in start end; do "${gcc[@]}" -I"$d" "${rel[@]}" -D__SLIB_NOLIBBASE__ -include s${f}_libdefs.h -c "$d/s${f}_$m.c" -o "$d/$m.o"; done
	"${gcc[@]}" -I"$d" "${rel[@]}" -c "$here/slib.c" -o "$d/x.o"
	"${gcc[@]}" -I"$d" -DSlibBase=NextBase -DDo=NextDo -c "$d/s${f}_Do_stub.c" -o "$d/n.o"
	"${gcc[@]}" -nostartfiles "$d/start.o" "$d/x.o" "$d/n.o" "$d/end.o" -o "$out/orig/Libs/s$f.library" -lposixc_rel -lstdc_rel
}
[ -n "${ONLY:-}" ] || for f in orig own shared; do real z z1 $f "-lpthread -lposixc_rel -lstdc_rel" & real png png $f "-lz1_rel -lposixc_rel -lstdc_rel" & done
[ -z "${REAL:-}" ] || { real z z1 orig "-lpthread -lposixc_rel -lstdc_rel" & real png png orig "-lz1_rel -lposixc_rel -lstdc_rel" & }
for f in ${ONLY:-one orig own shared}; do state $f & done
wait
C=$out/orig/C; "${gcc[@]}" "$here/pz.c" -o "$C/pz" -lpng -lz1 & "${gcc[@]}" -I"$g/s-one" "$here/suse.c" "$g"/s-one/sone_*stub.c -o "$C/suse" & 
"${gcc[@]}" -I"$g/s-one" "$here/streams.c" "$g"/s-one/sone_*stub.c -o "$C/streams" &
"${gcc[@]}" -I"$g/s-one" "$here/onecrt.c" "$g"/s-one/sone_*stub.c -o "$C/onecrt" -lpthread &
CC="$PAIR/crosstools/x86_64-aros-gcc" SDK=$SDK bash "$here/mlib.sh" "$out/orig" "$gm" & wait
[ -z "${ONLY:-}" ] || { rm -rf "${g:?}"; exit 0; }
for f in own shared zs ps; do cp "$C"/* "$out/$f/C/"; cp "$out"/orig/Libs/{mlib,s*}.library "$out/$f/Libs/"; done
cp "$out/shared/Libs/z1.library" "$out/zs/Libs/"; cp "$out/orig/Libs/png.library" "$out/zs/Libs/"; cp "$out/orig/Libs/z1.library" "$out/ps/Libs/"; cp "$out/shared/Libs/png.library" "$out/ps/Libs/"
rm -rf "${g:?}"; ls "$out"/*/Libs
