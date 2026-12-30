#!/bin/bash
# forwhom.library, its clients, and a copy of z1.library whose gzopen() says for whom. MIT licence. Nothing of the build tree is written to.
# usage: BUILD=.../build/bin/linux-x86_64 CC= forwhom.sh PROGDIR
set -euo pipefail; here=$(cd "$(dirname "$0")" && pwd); mkdir -p "$1"/{C,Libs}; out=$(cd "$1" && pwd) B=$(realpath -e "$BUILD") g=$(mktemp -d) n=forwhom; SDK=$B/AROS/Developer gm=$B/tools/genmodule; mkdir -p "$g"/{proto,clib,inline,defines}
printf '##begin config\nbasename Forwhom\nversion 1.0\ndate 30.12.2026\nrellib z1\nrellib posixc\nrellib stdc\nforcebase PosixCBase\n##end config\n##begin cdef\n#include <exec/types.h>\n##end cdef\n##begin functionlist\nIPTR Fw(int what, IPTR n, char *t, int len)\n##end functionlist\n' > "$g/$n.conf"
printf '#include <exec/types.h>\nIPTR Fw(int what, IPTR n, char *t, int len);\n' > "$g/forwhom_client.h"
gcc=("$CC" "--sysroot=$SDK" -O2 -w "-I$g"); rel=(-D__Z1_RELLIBBASE__ -D__POSIXC_RELLIBBASE__ -D__STDC_RELLIBBASE__)
for m in writelibdefs writefiles writeincludes; do "$gm" -c "$g/$n.conf" -d "$g" $m $n library; done
for f in start end; do "${gcc[@]}" "${rel[@]}" -include ${n}_libdefs.h -c "$g/${n}_$f.c" -o "$g/$f.o"; done; "${gcc[@]}" "${rel[@]}" -c "$here/forwhomlib.c" -o "$g/x.o"
"${gcc[@]}" -nostartfiles "$g/start.o" "$g/x.o" "$g/end.o" -nostdc -Wl,--start-group -lz1_rel -lposixc_rel -lstdc_rel -Wl,--end-group -o "$out/Libs/$n.library"
"${gcc[@]}" "$here/forwhom.c" "$g"/${n}_*stub.c -o "$out/C/forwhom" -lz1
for f in "$here/forwhomdos.c" "$g"/${n}_*stub.c; do "${gcc[@]}" -fno-builtin -c "$f" -o "$g/d_$(basename "$f" .c).o"; done; "${gcc[@]}" -nostartfiles -nostdc "$g"/d_*.o -o "$out/C/forwhomdos" -lamiga -lexec -ldos -lutility
/usr/bin/grep -q O_FORCALLER "$SDK/include/aros/posixc/fcntl.h" || { rm -rf "${g:?}"; exit 0; }      # unchanged AROS: its own z1
# z1: the source of this build, one word more in the flags of gzopen()
s=$B/gen/workbench/libs/z/z1 z=$B/Ports/zlib/zlib; mkdir "$g/z"; cp "$z"/*.h "$g/z/"; python3 -I - "$z/gzlib.c" "$g/z/gzlib.c" <<'P'
import sys; t=open(sys.argv[1]).read(); a="    oflag =\n"; assert t.count(a)==1; open(sys.argv[2],"w").write(t.replace(a,a+"        O_FORCALLER |\n"))
P
diff "$z/gzlib.c" "$g/z/gzlib.c" || true
"${gcc[@]}" "${rel[@]}" -I"$g/z" -I"$s/include" -I"$B/gen/include" -D__Z1_NOLIBBASE__ -c "$g/z/gzlib.c" -o "$g/gzlib.o"
o=$(/usr/bin/find "$s" -maxdepth 1 -name "*.o" | /usr/bin/grep -v "/gzlib.o\|/z1_start.o\|/z1_end.o"); "${gcc[@]}" -nostartfiles "$s/z1_start.o" $o "$g/gzlib.o" "$s/z1_end.o" -o "$out/Libs/z1.library" -lpthread -lposixc_rel -lstdc_rel
rm -rf "${g:?}"; ls -la "$out"/{C,Libs}
