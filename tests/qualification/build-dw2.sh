#!/bin/bash
# Builds the programs for the line dw2 (ABIv11), whose C library is one
# crt.library with a state for each opening. See ../../docs/reference-models.md.
# usage: SDK=.../Development GENMODULE=... CRT_CONF=... build-dw2.sh NEW_OUTDIR
#   GENMODULE, CRT_CONF  genmodule and compiler/crt/crt.conf of the same tag. The
#                        SDK has no relative stubs (crt_rel); they are made here.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); x=$(realpath -e "$HOME/aros-sdk/hosted-x86_64/current/crosstools")
[ ! -e "$1" ] || { echo "$1 exists" >&2; exit 2; }
mkdir -p "$1"/{C,Libs,gen}; out=$(cd "$1" && pwd); d=$(realpath -e "${SDK:?}") gen=$out/gen
gcc=("$x/x86_64-aros-gcc" -mcmodel=large -mno-red-zone -ffixed-r12 -nostdinc -isystem "$d/include/aros/posixc" -isystem "$d/include/aros/stdc"
	-isystem "$d/include" -isystem "$("$x/x86_64-aros-gcc" -print-file-name=include)")
cc=("${gcc[@]}" -O2 -Wall -Wno-pointer-sign)
# Full paths: with -l the compiler finds the libraries of its own SDK first.
libs=(); for l in arossupport amiga m stdlib @crt@ intuition dos utility exec autoinit libinit; do
	[ "$l" = @crt@ ] && libs+=(@crt@) || libs+=("$d/lib/lib$l.a"); done
link() { # KIND(prog|mod|rel) OUT OBJECTS...: libraries in the order of the SDK's compiler
	local kind=$1 o=$2 c l=(); shift 2
	case $kind in prog) c="$d/lib/libcrtprog.a $d/lib/libcrt.a";; mod) c="$d/lib/libcrtmod.a $d/lib/libcrt.a";; rel) c="$d/lib/libcrtmod.a $gen/libcrt_rel.a";; esac
	l=(${libs[@]//@crt@/$c}); "${gcc[@]}" -nostartfiles -nostdlib "$@" -Wl,--start-group "${l[@]}" -Wl,--end-group "$d/lib/gcc/x86_64-aros/10.5.0/libgcc.a" -o "$o" 2>&1 | tee -a "$out/link.log"; }
prog() { local o=$1; shift; "${cc[@]}" -c "$1" -o "$gen/$(basename "$o").o" "${@:2}"; }
start=("$d/lib/elf-startup.o" "$d/lib/startup.o")
"${gcc[@]}" -O2 -Wall -fno-builtin -nostartfiles -nostdlib "$here/driver/qdriver.c" -o "$out/C/qdriver"
for p in qprog t09 t10 t12 t14 after3 t11 where; do prog $p "$here/cases/$p.c"; link prog "$out/C/$p" "${start[@]}" "$gen/$p.o" $([[ $p != t11 && $p != where ]] || echo "$d/lib/libpthread.a"); done
prog t09s "$here/cases/t09.c" -DAT_START; link prog "$out/C/t09s" "${start[@]}" "$gen/t09s.o"
module() { # NAME CONF: files of genmodule
	local g=$gen/$1 m; for m in writelibdefs writefiles writeincludes; do "${GENMODULE:?}" -c "$2" -d "$g" $m "$1" library; done; }
mkdir -p "$gen"/{crt,keyprobe,qone,qeach,qshare}/{proto,clib,inline,defines,interface}
module crt "${CRT_CONF:?}"
ls "$gen"/crt/*_relstub.c "$gen"/crt/crt_rel{autoinit,getlibbase}.c | xargs -P 8 -I{} "${gcc[@]}" -O2 -w -c {} -o {}.o
"$x/x86_64-aros-ar" rcs "$gen/libcrt_rel.a" "$gen"/crt/*.c.o
k=$here/../reproducers/pthread-keys/keylib g=$gen/keyprobe; module keyprobe "$k/keyprobe.conf"
for f in start end; do "${gcc[@]}" -O2 -w -I"$g" -include keyprobe_libdefs.h -c "$g/keyprobe_$f.c" -o "$g/$f.o"; done
"${cc[@]}" -Wno-int-to-pointer-cast -I"$g" -c "$k/module.c" -o "$g/module.o"
link mod "$out/Libs/keyprobe.library" "$g/start.o" "$g/module.o" "$g/end.o" "$d/lib/libpthread.a"
prog qkey "$here/cases/qkey.c" -I"$g"; for s in "$g"/keyprobe_*_stub.c; do "${gcc[@]}" -O2 -w -I"$g" -c "$s" -o "$s.o"; done
link prog "$out/C/qkey" "${start[@]}" "$gen/qkey.o" "$g"/*_stub.c.o
for l in qone qeach qshare; do
	g=$gen/$l opt= priv= def=() kind=mod extra=()
	case $l in
	qeach) opt='options peropenerbase,rellinklib\nrellib crt' kind=rel def=(-D__CRT_RELLIBBASE__ -D__CRT_NOLIBBASE__);;
	qshare) opt='options peropenerbase\nlibbase QShareBase\nlibbasetype struct QShareBase\nlibbasetypeextern struct Library' kind=rel def=(-D__CRT_RELLIBBASE__ -D__CRT_NOLIBBASE__)
		priv='##begin cdefprivate\n#include "qshare.h"\n##end cdefprivate';;
	esac
	sed "s/@OPTIONS@/$opt/; s/@PRIVATE@/$priv/; /^$/d" "$here/library/qlib.conf" > "$g/$l.conf"; module $l "$g/$l.conf"
	for f in start end; do "${gcc[@]}" -O2 -w -I"$g" -I"$here/library" "${def[@]}" -include ${l}_libdefs.h -c "$g/${l}_$f.c" -o "$g/$f.o"; done
	"${cc[@]}" -I"$g" "${def[@]}" -c "$here/library/qlib.c" -o "$g/qlib.o"
	[ $l != qshare ] || { "${cc[@]}" -I"$g" "${def[@]}" -c "$here/library/qshare.c" -o "$g/share.o"; extra=("$g/share.o"); }
	link $kind "$out/Libs/$l.library" "$g/start.o" "$g/qlib.o" "${extra[@]}" "$g/end.o"
done
g=$gen/qone; for s in "$g"/qone_*_stub.c; do "${gcc[@]}" -O2 -w -I"$g" -c "$s" -o "$s.o"; done
prog quse "$here/cases/quse.c" -I"$g"; link prog "$out/C/quse" "${start[@]}" "$gen/quse.o" "$g"/*_stub.c.o
prog qallow "$here/cases/quse.c" -I"$g" -DALLOW_SHARE; link prog "$out/C/qallow" "${start[@]}" "$gen/qallow.o" "$g"/*_stub.c.o
prog qz "$here/cases/quse.c" -DUSE_Z; link prog "$out/C/qz" "${start[@]}" "$gen/qz.o" "$d/lib/libz1.a"
cp "$here"/scripts/*.step "$out/C/"; [ -n "${KEEP_GEN:-}" ] || rm -r "$gen"
[ ! -s "$out/link.log" ] || { echo "messages of the linker: $out/link.log" >&2; exit 1; }
