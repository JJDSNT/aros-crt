#!/bin/bash
# MIT licence.
# W= T= kbuild.sh NAME: the changes in T as patch, kernel, dos and headers into systems/5e07+close1+NAME
set -euo pipefail
C=$(cd "$(dirname "$0")/../.." && pwd) T=${T:?AROS tree with the changes} W=${W:?WORKDIR of make-base.sh, with systems/5e07+close1+k}; cd $T; git add -A rom compiler tools arch; git -c core.pager=cat diff --cached 5e0716c030 -- rom compiler tools arch > $W/p1.patch
H="clib/task_protos.h defines/task.h defines/task_LVO.h inline/task.h proto/task.h resources/task.h"; b=$W/build/bin/linux-x86_64 I=$b/AROS/Developer/include K=$W/inc-base
[ -d $K ] || { (cd $I; cp -p --parents $H $W/inc-tmp.$$ 2>/dev/null || { mkdir $W/inc-tmp.$$; cp -p --parents $H $W/inc-tmp.$$; }); mv $W/inc-tmp.$$ $K; }
src() { git -C $W/src checkout -q -- rom compiler tools arch; git -C $W/src clean -fdq rom compiler tools arch; }
mk() { make -j7 "$@" >> $W/kb.log 2>&1 || { tail -30 $W/kb.log | strings | cut -c1-300; return 1; }; }
back() { local r=$?; trap - EXIT; src; cp -p $K/. $I -r; cd $W/build; mk kernel-task-kobj-quick; mk kernel-link-unix-quick; mk kernel-dos-quick; mk kernel-lddemon-quick
	[ $(cmp -l $b/AROS/boot/linux/kernel $W/kernel.before | wc -l) -le 2 ] && ! grep -q BeginTask $I/defines/task.h && echo "tree, headers and kernel are back (but for the date)"; exit $r; }
trap back EXIT; : > $W/kb.log
git -C $W/src apply $W/p1.patch; cd $W/build; mk kernel-task-kobj-quick; mk kernel-link-unix-quick
n=$W/inc-$1; rm -rf "${n:?}"; mkdir $n; g=$b/gen/include; (cd $b/gen/rom/task/task/include; cp --parents clib/task_protos.h defines/task{,_LVO}.h inline/task.h proto/task.h $n); mkdir $n/resources; cp $W/src/rom/task/task.h $n/resources/; cp -r $n/. $I
mk kernel-dos-quick; mk kernel-lddemon-quick; strings $W/kb.log | grep -a "warning: \|error: " | grep "rom/dos/\|rom/task\|rom/lddemon" | sort -u | cut -c1-200 || true
! strings $W/kb.log | grep -q "implicit declaration" || { echo "implicit declaration"; exit 1; }
d=$W/systems/5e07+close1+$1; rm -rf "${d:?}"; cp -r $W/systems/5e07+close1+k $d; cp $b/AROS/boot/linux/kernel $d/boot/linux/kernel; cp $b/AROS/Libs/dos.library $d/Libs/; mkdir -p $d/Devs; cp $b/AROS/Devs/lddemon.resource $d/Devs/; echo "5e07+close1+$1" > $d/C/system.txt; echo "$1: built"
