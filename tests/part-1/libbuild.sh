#!/bin/bash
# MIT licence. stdc.library, and libraries with a base for each task, linked again with the genmodule and libpthread of step 4.
# usage: W= T= [INCS=system whose headers kbuild.sh left] libbuild.sh FROM NAME: a copy of systems/5e07+close1+FROM with those libraries as systems/5e07+close1+NAME. After kbuild.sh, not at the same time
set -euo pipefail
KEEP57=${BASE57:-}   # BRANCH57=1: the branch brings posixc 0.57 itself, the base restored afterwards has it all the same
C=$(cd "$(dirname "$0")/../.." && pwd) T=${T:?AROS tree with the changes} W=${W:?WORKDIR of make-base.sh}; b=$W/build/bin/linux-x86_64 g=$b/tools/genmodule I=$b/AROS/Developer/include L=$W/lb.log
H="clib/task_protos.h defines/task.h defines/task_LVO.h inline/task.h proto/task.h resources/task.h"
libs="stdc stdcio posixc z1 png jfif tiff lzma zstd bz2 usergroup"
targets="compiler-stdc-quick compiler-stdcio-quick compiler-posixc-quick workbench-libs-z-quick workbench-libs-png-quick workbench-libs-jpeg-quick workbench-libs-tiff-quick workbench-libs-lzma-library-quick workbench-libs-zstd-library-quick external-bz2-lib-quick workbench-libs-usergroup-quick"
conf="compiler/crt/stdc/stdc.conf compiler/crt/stdc/stdcio.conf compiler/crt/posixc/posixc.conf workbench/libs/z/z1.conf workbench/libs/png/png.conf workbench/libs/jpeg/jfif.conf workbench/libs/tiff/tiff.conf workbench/libs/lzma/lzma.conf workbench/libs/zstd/zstd.conf external/bz2/bz2.conf workbench/libs/usergroup/usergroup.conf"
[ "${ONLY:-}" != posixc ] || { libs=posixc targets=compiler-posixc-quick conf=compiler/crt/posixc/posixc.conf; }   # ONLY=posixc: that library alone
[ "${ONLY:-}" != stdc ] || { libs=stdc targets=compiler-stdc-quick conf=compiler/crt/stdc/stdc.conf; }
[ "${ONLY:-}" != stdcio ] || { libs=stdcio targets=compiler-stdcio-quick conf=compiler/crt/stdc/stdcio.conf; }
src() { git -C $W/src checkout -q -- rom compiler tools arch; git -C $W/src clean -fdq rom compiler tools arch; [ -z "${BASE57:-}" ] || git -C $W/src apply $C/patches/bases/5e07-posixc-0.57.patch; }   # BASE57=1: with posixc 0.57 as in system 5e07, not for branches that bring it themselves
mk() { local t; for t in $targets; do make -j${J:-7} $t >> $L 2>&1 || { echo "$t failed"; tail -30 $L | strings | cut -c1-300; return 1; }; done; }
back() { local r=$?; trap - EXIT; cp -p $W/genmodule.before $g; src; cp -r -p $W/inc-base/. $I; (cd $W/src; touch $conf); (cd $W/build; mk) || r=1; BASE57= src
	for l in $libs; do cmp -s $W/libs.before/$l.library $b/AROS/Libs/$l.library || echo "$l is not as before: $(cmp -l $W/libs.before/$l.library $b/AROS/Libs/$l.library | wc -l) bytes"; done; exit $r; }
[ -e $W/genmodule.before ] || cp -p $g $W/genmodule.before; mkdir -p $W/libs.before; for l in $libs; do [ -e $W/libs.before/$l.library ] || cp -p $b/AROS/Libs/$l.library $W/libs.before/; done
trap back EXIT; : > $L; BASE57=${BRANCH57:+} ; [ -n "${BRANCH57:-}" ] || BASE57=${KEEP57:-}; src; BASE57=${KEEP57:-}; git -C $T diff 5e0716c030 HEAD -- compiler/pthread compiler/crt tools/genmodule rom/task > $W/lb.patch
git -C $W/src apply $W/lb.patch; [ -n "${OWNRACE:-}" ] || git -C $W/src apply $C/patches/posixc-close-race.patch   # OWNRACE=1: the branch brings its own form of it
gcc -O1 -w -I$W/src/tools/genmodule -o $g $W/src/tools/genmodule/*.c; cp -r $W/inc-${INCS:-P1-h}/. $I; cd $W/src; touch $conf; cd $W/build; mk
d=$W/systems/5e07+close1+$2; rm -rf "${d:?}"; cp -r $W/systems/5e07+close1+$1 $d; for l in $libs; do cp $b/AROS/Libs/$l.library $d/Libs/; printf '%s: ' $l; strings $d/Libs/$l.library | grep -c "task.resource" || true; done; echo "5e07+close1+$2" > $d/C/system.txt; echo "$2: built"
